import React, { useCallback, useEffect, useMemo, useRef, useState } from 'react';
import { api, type FriendChatAction, type FriendChatSnapshot, type FriendsLists, type FriendWhiteListId, type Options, type Status } from '../api';
import { DesktopFriendId, DesktopSortHeader, matchesDesktopFriend, useDesktopRowOrder } from './DesktopList';
import { FriendInspectModal, type FriendTarget } from './FriendInspectModal';
import { IconMore, IconPlus, IconRefresh, IconTrash, IconUsers } from './Icons';
import { ContextMenu, EmptyState, MacSwitch, SearchField, SegmentedControl, TablePager, useContextMenu, usePagination } from './MacControls';
import { GearConfigButton, TabConfigModal, type TabConfigSpec } from './TabConfigModal';
import { friendListTime, useFriendListClock } from '../utils/friendListTime';

interface FriendsViewProps {
  id: number;
  status: Status;
  options?: Options;
  onSavedOptions?: (o: Options) => void;
}

type FriendListTab = 'white' | 'bless';
type FriendsTab = 'all' | FriendListTab | 'chat';
type FriendColumn = 'position' | 'nick' | 'farmLevel' | 'time';

interface RealFriend {
  qq: string | number;
  uid: string;
  ranchUid?: string;
  ranchNick?: string;
  nick: string;
  farmQq?: string;
  farmPosition?: number;
  farmLevel: number;
  ranchLevel: number;
  fishLevel: number;
}

const LIST_TABS: Record<FriendListTab, string> = {
  white: '白名单',
  bless: '祝福名单',
};

export function FriendsView({ id, status, options, onSavedOptions }: FriendsViewProps) {
  const [tab, setTab] = useState<FriendsTab>('all');
  const [whiteDomain, setWhiteDomain] = useState<'farm' | 'ranch'>('farm');
  const [lists, setLists] = useState<FriendsLists>({
    white: [],
    bless: [],
    gift: [],
  });
  const [friends, setFriends] = useState<RealFriend[]>([]);
  const [selectedGiftQqs, setSelectedGiftQqs] = useState<string[]>([]);
  const [gifting, setGifting] = useState(false);
  const giftPending = useRef(false);
  const [chat, setChat] = useState<FriendChatSnapshot | null>(null);
  const chatInvites = useRef(new Set<string>());
  const [newQq, setNewQq] = useState('');
  const [search, setSearch] = useState('');
  const [loading, setLoading] = useState(false);
  const [msg, setMsg] = useState('');
  const [inspectTarget, setInspectTarget] = useState<FriendTarget | null>(null);
  const [configSpec, setConfigSpec] = useState<TabConfigSpec | null>(null);
  const [ctx, openCtx, closeCtx] = useContextMenu();

  const runFriendAction = async (label: string, channel: 'farm' | 'ranch', targetId: string | number) => {
    try {
      const res = await api.action(id, label, channel, { targetId, menu: 'WhiteMenu' });
      setMsg(res.message || `已执行：${label}`);
    } catch (e) {
      setMsg(`操作失败：${String(e)}`);
    }
  };

  const sendWorkshopGifts = async (targetIds: string[]) => {
    if (!targetIds.length || giftPending.current) return;
    giftPending.current = true;
    setGifting(true);
    try {
      const result = await api.action(id, '赠送加工次数', 'farm', { targetIds, menu: 'WhiteMenu' });
      setMsg(result.message || (result.ok ? '已赠送加工次数' : '服务端未确认赠送成功'));
      if (result.ok) setSelectedGiftQqs((selected) => selected.filter((qq) => !targetIds.includes(qq)));
    } catch (error) {
      setMsg(`操作失败：${String(error)}`);
    } finally {
      giftPending.current = false;
      setGifting(false);
    }
  };

  const inviteChatFriend = async (qq: string) => {
    const key = `${id}:${qq}`;
    if (chatInvites.current.has(key)) return;
    chatInvites.current.add(key);
    try { await runFriendAction('加好友', 'farm', qq); }
    finally { chatInvites.current.delete(key); }
  };

  const load = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.friends(id);
      setLists(r.lists);
      setFriends(Array.isArray(r.friends) ? r.friends : []);
    } catch (e) {
      setMsg(String(e));
    } finally {
      setLoading(false);
    }
  }, [id]);

  useEffect(() => {
    setSelectedGiftQqs([]);
    void load();
  }, [load]);

  useEffect(() => {
    if (tab !== 'chat') return;
    let current = true;
    const hide = () => {
      void fetch(`/api/accounts/${id}/friend-chat`, {
        method: 'POST', headers: { 'content-type': 'application/json' }, body: JSON.stringify({ action: 'hide' }), keepalive: true,
      }).catch(() => {});
    };
    const refresh = async () => {
      try {
        const next = await api.friendChat(id);
        if (current) setChat(next);
      } catch { /* polling resumes on the next tick */ }
    };
    setChat(null);
    void api.friendChatAction(id, 'open').then((result) => {
      if (current) setChat(result.chat);
      else hide();
    }).catch((error) => { if (current) setMsg(String(error)); });
    const timer = window.setInterval(() => void refresh(), 1_000);
    window.addEventListener('pagehide', hide);
    return () => {
      current = false;
      window.clearInterval(timer);
      window.removeEventListener('pagehide', hide);
      hide();
    };
  }, [id, tab]);

  const chatAction = async (action: FriendChatAction, enabled?: boolean) => {
    try {
      const result = await api.friendChatAction(id, action, enabled);
      setChat(result.chat);
      if (result.message) setMsg(result.message);
    } catch (error) {
      setMsg(String(error));
    }
  };

  const ranchList = tab === 'white' && whiteDomain === 'ranch';
  const listFriends = useMemo(() => {
    if (!ranchList) return friends;
    const contacts = new Map(friends.filter(friend => friend.ranchUid).map(friend => [friend.ranchUid, friend]));
    return status.ranch.friends.flatMap(row => {
      if (!row.uid) return [];
      const qq = row.exactQq ?? row.qq ?? 0;
      const contact = contacts.get(row.uid);
      return [{ farmLevel: 0, fishLevel: 0, uid: row.uid, ...contact, qq, ranchUid: row.uid,
        nick: row.nick, ranchNick: row.nick, ranchLevel: row.level }];
    });
  }, [friends, ranchList, status.ranch.friends]);
  const friendById = useMemo(() => {
    const m = new Map<FriendWhiteListId, RealFriend>();
    for (const friend of listFriends) {
      if (!ranchList && friend.farmPosition === undefined) continue;
      if (friend.qq && (tab === 'bless' || typeof friend.qq === 'number')) m.set(friend.qq, friend);
      if (tab === 'bless') {
        if (friend.farmPosition !== undefined) m.set(`uid:${friend.uid}`, friend);
        continue;
      }
      const uid = ranchList ? friend.ranchUid : friend.uid;
      if (uid) m.set(uid, friend);
    }
    return m;
  }, [listFriends, ranchList, tab]);

  const save = async (next: typeof lists, label?: string) => {
    setLists(next);
    await api.saveFriends(id, next, label);
    if (label) setMsg(`已执行：${label}`);
  };

  const switchFarmFriendSteal = async (friend: RealFriend, allowSteal: boolean) => {
    try {
      const label = allowSteal ? '从白名单去除' : '加入白名单';
      const result = await api.action(id, label, 'farm', { targetUid: friend.uid, targetId: friend.qq, menu: 'WhiteMenu' });
      if (result.lists) setLists(result.lists);
      if (result.message) setMsg(result.message);
    } catch (error) {
      setMsg(`操作失败：${String(error)}`);
    }
  };

  const wishId = (friend: RealFriend) => friend.farmPosition !== undefined && friend.uid ? `uid:${friend.uid}` : friend.qq;
  const inWishList = (friend: RealFriend) => lists.bless.includes(wishId(friend)) || lists.bless.includes(friend.qq);
  const inFarmWhiteList = (friend: RealFriend) => lists.white.includes(friend.uid)
    || (typeof friend.qq === 'number' && lists.white.includes(friend.qq));
  const toggleBlessList = (friend: RealFriend) => {
    const qq = friend.qq;
    const has = inWishList(friend);
    const bless = has ? lists.bless.filter(entry => entry !== qq && entry !== wishId(friend)) : [...lists.bless, wishId(friend)];
    void save({ ...lists, bless }, `${has ? '移出' : '加入'}祝福名单 (${qq})`);
  };

  const activeListKey: FriendListTab = tab === 'bless' ? 'bless' : 'white';
  const cur = lists[activeListKey];
  const q = search.trim();
  const friendsFiltered = useMemo(() => search ? friends.filter(f => matchesDesktopFriend(search, f.nick, f.farmQq || f.qq)) : friends,
    [friends, search]);
  const farmNow = useFriendListClock(status.farm.essence?.serverTime ?? status.serverTime, tab === 'all');
  const timeOf = (friend: RealFriend) => friendListTime(
    friend.farmPosition === undefined ? undefined : status.farm.friendTimings?.[friend.uid], farmNow,
  );
  const keyOf = (friend: RealFriend) => JSON.stringify([friend.uid, friend.ranchUid, friend.qq]);
  const sortValue = (friend: RealFriend, column: FriendColumn) => {
    if (column === 'position') return String(friend.farmPosition ?? '');
    if (column === 'time') return timeOf(friend).text;
    return String(friend[column]);
  };
  const mainTable = useDesktopRowOrder(friends, id, friends, keyOf, sortValue);
  const searchTable = useDesktopRowOrder(friendsFiltered, id, friendsFiltered, keyOf, sortValue);
  const friendTable = search ? searchTable : mainTable;
  const selectedGiftTargets = friendsFiltered.flatMap(({ farmQq }) => farmQq && selectedGiftQqs.includes(farmQq) ? [farmQq] : []);
  const listedEntries = useMemo(() => cur.filter(entry => {
    const friend = friendById.get(entry);
    if (!friend || (!ranchList && friend.farmPosition === undefined)) return false;
    const uid = ranchList ? friend.ranchUid : friend.uid;
    return !!uid && (activeListKey === 'bless' || typeof entry === 'number' || entry === uid);
  }), [ranchList, cur, friendById, activeListKey]);
  const positions = useMemo(() => new Map(listedEntries.map((entry, index) => [entry, index + 1])), [listedEntries]);
  const levelKey = ranchList ? 'ranchLevel' : 'farmLevel';
  const nickKey = ranchList ? 'ranchNick' : 'nick';
  const listTable = useDesktopRowOrder(listedEntries, id, cur, entry => entry, (entry, column: 'position' | 'nick' | 'level') =>
    String(column === 'position' ? positions.get(entry) : friendById.get(entry)?.[column === 'level' ? levelKey : nickKey] ?? '—'), ranchList ? 'ranch-white' : activeListKey);
  const curFiltered = q ? listTable.rows.filter(entry => {
    const friend = friendById.get(entry);
    return String(entry).includes(q) || String(friend?.qq ?? '').includes(q) || (friend?.[nickKey] ?? '').includes(q);
  }) : listTable.rows;
  const chatRows = chat?.rows ?? [];
  const chatFiltered = q ? chatRows.filter((row) => row.nick.includes(q) || row.qq.includes(q)) : chatRows;

  const friendsPager = usePagination(friendTable.rows, 20, `all|${search}|${id}|${friendTable.sort?.column}|${friendTable.sort?.direction}`);
  const chatPager = usePagination(chatFiltered, 20, `chat|${q}|${id}`);
  const listPager = usePagination(curFiltered, 20, `${activeListKey}|${q}|${id}`);
  const [selectedEntries, setSelectedEntries] = useState<FriendWhiteListId[]>([]);
  const anchor = useRef<FriendWhiteListId>();
  useEffect(() => {
    setSelectedEntries([]);
    anchor.current = undefined;
  }, [tab, ranchList, q, id, listPager.page, listPager.pageSize, cur]);

  function selectEntry(entry: FriendWhiteListId, toggle: boolean, range: boolean) {
    const rows = listPager.pageItems;
    const start = anchor.current === undefined ? -1 : rows.indexOf(anchor.current);
    if (range && start >= 0) {
      const end = rows.indexOf(entry);
      const span = rows.slice(Math.min(start, end), Math.max(start, end) + 1);
      setSelectedEntries(previous => toggle ? [...new Set([...previous, ...span])] : span);
      return;
    }
    anchor.current = entry;
    setSelectedEntries(previous => !toggle ? [entry] : previous.includes(entry)
      ? previous.filter(value => value !== entry) : [...previous, entry]);
  }

  function removeEntries(entries: readonly FriendWhiteListId[]) {
    if (entries.length) void save({ ...lists, [activeListKey]: cur.filter(item => !entries.includes(item)) },
      `移出${LIST_TABS[activeListKey]}`);
  }

  const addQq = () => {
    const text = newQq.trim();
    if (!/^[1-9]\d*$/.test(text)) return;
    const matches = listFriends.filter(row => String(row.qq) === text && (ranchList || row.farmPosition !== undefined));
    if (tab === 'white' && !ranchList && !matches.length) {
      setMsg('农场名册中找不到这个 QQ 对应的好友');
      return;
    }
    if (ranchList && matches.length > 1) {
      setMsg('这个 QQ 对应多位牧场好友，请在牧场好友主表中选择对应行加入白名单');
      return;
    }
    const friend = matches[0];
    let n: FriendWhiteListId | undefined;
    if (ranchList && friend?.ranchUid) n = friend.ranchUid;
    else if (tab === 'white' && !ranchList && friend?.uid) n = friend.uid;
    else if (activeListKey === 'bless' && friend) n = wishId(friend);
    else if (Number.isSafeInteger(Number(text))) n = Number(text);
    else n = activeListKey === 'bless' ? text : friend?.uid;
    if (!n) { setMsg('请从好友名册选择该 QQ 对应的账号'); return; }
    if (cur.includes(n) || (activeListKey === 'bless' && friend && inWishList(friend)) || (activeListKey === 'white' && friend && lists.white.some((entry) => friendById.get(entry) === friend))) {
      setMsg(`${n} 已在${LIST_TABS[activeListKey]}中`);
      return;
    }
    void save({ ...lists, [activeListKey]: [...cur, n] }, `加入${LIST_TABS[activeListKey]}`);
    setNewQq('');
  };

  const move = (entry: FriendWhiteListId, qq: string | number) => {
    const friend = friendById.get(entry);
    if (!friend) return;
    const next = activeListKey === 'white'
      ? { ...lists, white: lists.white.filter((item) => item !== entry), bless: friend && inWishList(friend) ? lists.bless : [...lists.bless, friend ? wishId(friend) : qq] }
      : { ...lists, white: inFarmWhiteList(friend) ? lists.white : [...lists.white, friend.uid], bless: lists.bless.filter((item) => item !== entry) };
    void save(next, activeListKey === 'white' ? '加入祝福列表' : '加入白名单');
  };

  return (
    <div className="mac-stage-scroll">
      <div className="mac-subbar">
        <SegmentedControl
          ariaLabel="好友名单分类"
          value={tab}
          onChange={setTab}
          options={[
            { value: 'all', label: '全部好友', badge: friends.length || undefined },
            { value: 'white', label: '白名单', badge: lists.white.length || undefined },
            { value: 'bless', label: '祝福名单', badge: lists.bless.length || undefined },
            { value: 'chat', label: '互加好友', badge: chatRows.length || undefined },
          ]}
        />

        <div className="mac-subbar-group">
          <SearchField
            value={search}
            onChange={(value) => {
              setSearch(value);
              setSelectedGiftQqs([]);
            }}
            placeholder={tab === 'white' ? '搜索 QQ 号、UID 或昵称…' : '搜索 QQ 号码或好友昵称…'}
            style={{ width: 220, maxWidth: '100%' }}
          />
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => {
            if (tab === 'chat') void api.friendChat(id).then(setChat).catch((error) => setMsg(String(error)));
            else void load();
          }} disabled={loading}>
            <IconRefresh size={12} />
            <span>{loading ? '同步中…' : '刷新'}</span>
          </button>
          {tab === 'all' && selectedGiftTargets.length > 0 && (
            <button type="button" className="mac-btn mac-btn--sm" disabled={gifting}
              onClick={() => void sendWorkshopGifts(selectedGiftTargets)}>
              {gifting ? '正在赠送…' : `赠送加工次数（${selectedGiftTargets.length}）`}
            </button>
          )}
          {options && onSavedOptions && (
            <GearConfigButton
              title="配置好友互动与白名单策略"
              onClick={() =>
                setConfigSpec({
                  title: '好友名单 · 配置',
                  subtitle: '好友增删、好友互动与白名单策略',
                  domain: 'farm',
                  scope: '1.0',
                  allowedTabIds: ['Base', 'WhiteList'],
                  initialTab: tab === 'white' ? 'WhiteList' : 'Base',
                  allowedSubTabIds: ['Friends_Pages', 'FriendFarmPage'],
                  initialSubTab: 'Friends_Pages',
                })
              }
            />
          )}
        </div>
      </div>

      {tab !== 'all' && (
        <div className="mac-card" style={{ padding: '10px 14px' }}>
          <div className="mac-subbar">
            {tab !== 'chat' && <div className="mac-subbar-group" style={{ flex: 1 }}>
              <input
                type="text"
                className="mac-input mono"
                placeholder="输入 QQ 号码…"
                value={newQq}
                onChange={(e) => setNewQq(e.target.value)}
                onKeyDown={(e) => {
                  if (e.key === 'Enter') addQq();
                }}
                style={{ width: 180, maxWidth: '100%' }}
              />
              <button type="button" className="mac-btn mac-btn--primary" onClick={addQq}>
                <IconPlus size={13} />
                <span>加入{LIST_TABS[activeListKey]}</span>
              </button>
            </div>}

            {tab === 'chat' && (
              <div className="mac-subbar-group">
                <button
                  type="button"
                  className="mac-btn mac-btn--sm"
                  disabled={chat?.connection !== 'online' || chat.nextSendAt > Date.now()}
                  onClick={() => void chatAction('send')}
                >
                  发送(5秒一次)
                </button>
                <div style={{ display: 'inline-flex', alignItems: 'center', gap: 6, fontSize: 12.5 }}>
                  <span>接收</span>
                  <MacSwitch checked={Boolean(chat?.receiving)} onChange={(enabled) => void chatAction('receive', enabled)} ariaLabel="接收互加好友消息" />
                </div>
                <div style={{ display: 'inline-flex', alignItems: 'center', gap: 6, fontSize: 12.5 }}>
                  <span>每5分钟发送一次</span>
                  <MacSwitch checked={Boolean(chat?.automatic)} onChange={(enabled) => void chatAction('automatic', enabled)} ariaLabel="每5分钟发送一次" />
                </div>
                <button
                  type="button"
                  className="mac-btn mac-btn--sm mac-btn--ghost"
                  onClick={() => void chatAction('clear')}
                >
                  <IconTrash size={12} />
                  <span>清空</span>
                </button>
              </div>
            )}
          </div>
        </div>
      )}

      {msg && (
        <div
          className={msg.includes('失败') ? 'mac-notice mac-notice--danger' : 'mac-notice'}
          role={msg.includes('失败') ? 'alert' : 'status'}
        >
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>
            关闭
          </button>
        </div>
      )}

      {tab === 'all' ? (
        <>
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact mac-friend-table">
            <thead>
              <tr>
                <th aria-label="选择赠送对象" style={{ width: 36 }} />
                <DesktopSortHeader column="position" label="偷/ID" width={66} sort={friendTable.sort} onSort={friendTable.toggle} />
                <th style={{ width: '16%' }}>QQ 号码</th>
                <DesktopSortHeader column="nick" label="好友昵称" sort={friendTable.sort} onSort={friendTable.toggle} />
                <DesktopSortHeader column="farmLevel" label="农场等级" width={88} sort={friendTable.sort} onSort={friendTable.toggle} />
                <DesktopSortHeader column="time" label="成熟倒计时" width={108} sort={friendTable.sort} onSort={friendTable.toggle} />
                <th style={{ width: '12%' }}>牧场等级</th>
                <th style={{ width: '10%' }}>鱼塘等级</th>
                <th style={{ width: '26%', textAlign: 'right' }}>快捷分组</th>
              </tr>
            </thead>
            <tbody>
              {friendsPager.pageItems.map((f) => {
                const time = timeOf(f);
                const inWhite = inFarmWhiteList(f);
                const inBless = inWishList(f);
                const giftQq = f.farmQq;
                const pastureUid = f.ranchUid;
                const giftSelected = !!giftQq && selectedGiftQqs.includes(giftQq);
                const menuItems = [
                  { label: inWhite ? '从白名单去除' : '加入白名单', onClick: () => void switchFarmFriendSteal(f, inWhite) },
                  ...(pastureUid ? [{ label: '给好友加满牧草', onClick: () => void runFriendAction('给好友加满牧草', 'ranch', pastureUid) }] : []),
                  { label: inBless ? '从祝福名单去除' : '加入祝福名单', disabled: !f.qq, onClick: () => toggleBlessList(f) },
                  ...(giftQq ? [{ label: '赠送加工次数', disabled: gifting,
                    onClick: () => void sendWorkshopGifts(giftSelected ? selectedGiftTargets : [giftQq]) }] : []),
                  { label: '删除好友', danger: true, onClick: () => void runFriendAction('删好友', 'farm', f.qq) },
                ];
                return (
                  <tr
                    key={keyOf(f)}
                    className={time.pending ? 'is-friend-time-pending' : undefined}
                    onContextMenu={(e) => openCtx(e, menuItems)}
                    onDoubleClick={() => setInspectTarget(f)}
                    title="双击查看对方农场与牧场，右键打开好友菜单"
                    style={{ cursor: 'pointer' }}
                  >
                    <td onDoubleClick={(e) => e.stopPropagation()}>{giftQq && (
                      <input type="checkbox" className="mac-checkbox" aria-label={`选择好友 ${f.nick || giftQq}`}
                        disabled={gifting} checked={giftSelected} onChange={(e) => {
                          const checked = e.currentTarget.checked;
                          setSelectedGiftQqs((selected) => checked ? [...selected, giftQq] : selected.filter((qq) => qq !== giftQq));
                        }} />
                    )}</td>
                    <DesktopFriendId position={f.farmPosition} name={f.nick || f.uid}
                      inWhiteList={inWhite}
                      onChange={(allow) => void switchFarmFriendSteal(f, allow)} />
                    <td className="mono">{giftQq || f.qq}</td>
                    <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'pre-wrap' }}>
                      {f.farmPosition !== undefined ? f.nick : f.nick || '—'}
                    </td>
                    <td className="tabular">Lv.{f.farmLevel}</td>
                    <td className="tabular">{time.text}</td>
                    <td className="tabular">Lv.{f.ranchLevel}</td>
                    <td className="tabular">Lv.{f.fishLevel}</td>
                    <td style={{ textAlign: 'right' }}>
                      <div className="mac-table-actions">
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => setInspectTarget(f)}
                        >
                          查看
                        </button>
                        <button
                          type="button"
                          className={`mac-btn mac-btn--sm ${inWhite ? 'mac-btn--primary' : ''}`}
                          onClick={() => void switchFarmFriendSteal(f, inWhite)}
                        >
                          {inWhite ? '已白名单' : '白名单'}
                        </button>
                        <button
                          type="button"
                          className={`mac-btn mac-btn--sm ${inBless ? 'mac-btn--primary' : ''}`}
                          disabled={!f.qq}
                          onClick={() => toggleBlessList(f)}
                        >
                          {inBless ? '已祝福' : '祝福'}
                        </button>
                        <button
                          type="button"
                          className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                          aria-label="好友快捷操作"
                          onClick={(e) => openCtx(e, menuItems)}
                        >
                          <IconMore size={14} />
                        </button>
                      </div>
                    </td>
                  </tr>
                );
              })}
              {friendsFiltered.length === 0 && (
                <tr>
                  <td colSpan={9} className="mac-empty-cell">
                    <EmptyState
                      icon={<IconUsers size={18} />}
                      title={loading ? '正在拉取 QQ 农牧好友列表…' : '暂无好友数据'}
                      desc="点击右上角「刷新」重新同步好友名单。"
                    />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
        <TablePager pagination={friendsPager} />
        </>
      ) : tab === 'chat' ? (
        <>
          <div className="mac-notice" style={{ fontSize: 12 }}>
            <span>{chat?.connection === 'online' ? '互加好友平台已连接' : chat?.connection === 'connecting' ? '正在连接互加好友平台' : '互加好友平台未连接'}</span>
            {chat?.notice && <span style={{ whiteSpace: 'pre-wrap' }}>{chat.notice}</span>}
            {chat?.profile && <span>我的信息：{chat.profile.farmLevel ?? 0}（农） {chat.profile.ranchLevel ?? 0}（牧） 金钱：{chat.profile.money ?? 0}</span>}
          </div>
          <div className="mac-table-wrap">
            <table className="mac-table">
              <thead>
                <tr>
                  <th>昵称</th>
                  <th>信息</th>
                  <th>农场好友邀请</th>
                </tr>
              </thead>
              <tbody>
                {chatPager.pageItems.map((row, i) => (
                  <tr
                    key={`${row.qq}-${chatPager.page * chatPager.pageSize + i}`}
                    style={{ cursor: 'pointer' }}
                    onDoubleClick={() => void inviteChatFriend(row.qq)}
                  >
                    <td>{row.nick} <span className="mono">{row.qq}</span></td>
                    <td style={{ whiteSpace: 'pre-wrap' }}>{row.farmLevel}（农）  {row.ranchLevel}（牧）  金钱：{row.money}</td>
                    <td><button type="button" className="mac-btn mac-btn--sm" onClick={() => void inviteChatFriend(row.qq)}
                      onDoubleClick={(event) => event.stopPropagation()}>加好友</button></td>
                  </tr>
                ))}
                {chatFiltered.length === 0 && (
                  <tr>
                    <td colSpan={3} className="mac-empty-cell">
                      <EmptyState
                        icon={<IconUsers size={18} />}
                        title="暂无互加好友消息"
                      />
                    </td>
                  </tr>
                )}
              </tbody>
            </table>
          </div>
          <TablePager pagination={chatPager} />
        </>
      ) : (
        <>
        {activeListKey === 'white' && <div className="mac-subbar">
          <SegmentedControl ariaLabel="白名单来源" value={whiteDomain} onChange={setWhiteDomain}
            options={[{ value: 'farm', label: '农场白名单' }, { value: 'ranch', label: '牧场白名单' }]} />
        </div>}
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
            <thead>
              <tr>
                <DesktopSortHeader column="position" label="编号" width="12%" sort={listTable.sort} onSort={listTable.toggle} />
                <DesktopSortHeader column="nick" label="昵称" width="26%" sort={listTable.sort} onSort={listTable.toggle} />
                <DesktopSortHeader column="level" label="等级" width="14%" sort={listTable.sort} onSort={listTable.toggle} />
                {ranchList && <th scope="col">好友类型</th>}
                <th style={{ width: '40%', textAlign: 'right' }}>快捷操作</th>
              </tr>
            </thead>
            <tbody>
              {listPager.pageItems.map((entry) => {
                const friend = friendById.get(entry);
                const qq = typeof entry === 'number' ? entry : friend?.qq;
                const remove = () => removeEntries([entry]);
                return (
                <tr key={`${typeof entry}:${entry}`} tabIndex={0} className={selectedEntries.includes(entry) ? 'is-selected' : ''}
                  onClick={event => selectEntry(entry, event.ctrlKey || event.metaKey, event.shiftKey)}
                  onKeyDown={event => {
                    if (event.target !== event.currentTarget) return;
                    if (event.key === 'Delete') {
                      event.preventDefault();
                      if (!event.repeat) removeEntries(selectedEntries);
                    } else if (event.key === ' ') {
                      event.preventDefault();
                      selectEntry(entry, event.ctrlKey || event.metaKey, event.shiftKey);
                    }
                  }}
                  onDoubleClick={remove} title="双击移出，或选中后按 Delete 移出">
                  <td className="mono" style={{ fontWeight: 500 }} title={activeListKey === 'bless' ? `QQ ${qq}` : typeof entry === 'string' ? `UID ${entry}` : `QQ ${entry}`}>
                    {positions.get(entry)}
                  </td>
                  <td style={{ whiteSpace: 'pre-wrap' }}>{friend?.[nickKey]}</td>
                  <td className="tabular">{friend?.[levelKey] ?? '—'}</td>
                  {ranchList && <td />}
                  <td style={{ textAlign: 'right' }} onClick={event => event.stopPropagation()} onDoubleClick={event => event.stopPropagation()}>
                    <div className="mac-table-actions">
                      {activeListKey !== 'white' && !!qq && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(entry, qq)}
                        >
                          加入白名单
                        </button>
                      )}
                      {activeListKey !== 'bless' && !!qq && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(entry, qq)}
                        >
                          加入祝福列表
                        </button>
                      )}
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm mac-btn--danger"
                        onClick={remove}
                      >
                        移出
                      </button>
                    </div>
                  </td>
                </tr>
                );
              })}
              {curFiltered.length === 0 && (
                <tr>
                  <td colSpan={ranchList ? 5 : 4} className="mac-empty-cell">
                    <EmptyState
                      icon={<IconUsers size={18} />}
                      title={`当前${LIST_TABS[activeListKey]}为空`}
                      desc={`可在「全部好友」里一键勾选加入，或在上方输入 QQ 号添加到${LIST_TABS[activeListKey]}。`}
                    />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
        <TablePager pagination={listPager} />
        </>
      )}
      <FriendInspectModal
        accountId={id}
        friend={inspectTarget}
        initialTab="farm"
        onClose={() => setInspectTarget(null)}
      />
      <ContextMenu menu={ctx} close={closeCtx} />
      {options && onSavedOptions && (
        <TabConfigModal
          id={id}
          options={options}
          spec={configSpec}
          onSaved={onSavedOptions}
          onClose={() => setConfigSpec(null)}
        />
      )}
    </div>
  );
}
