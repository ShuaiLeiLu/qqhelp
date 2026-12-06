import React, { useCallback, useEffect, useMemo, useState } from 'react';
import { api } from '../api';
import { FriendInspectModal, type FriendTarget } from './FriendInspectModal';
import { IconPlus, IconRefresh, IconTrash, IconUsers } from './Icons';
import { EmptyState, MacSwitch, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';

interface FriendsViewProps {
  id: number;
}

type FriendsTab = 'all' | 'white' | 'bless' | 'gift' | 'chat';

interface RealFriend {
  qq: number;
  uid: number;
  nick: string;
  farmLevel: number;
  ranchLevel: number;
  fishLevel: number;
}

const LIST_TABS: Record<'white' | 'bless' | 'gift', string> = {
  white: '白名单',
  bless: '祝福名单',
  gift: '送礼名单',
};

export function FriendsView({ id }: FriendsViewProps) {
  const [tab, setTab] = useState<FriendsTab>('all');
  const [lists, setLists] = useState<{ white: number[]; bless: number[]; gift: number[] }>({
    white: [],
    bless: [],
    gift: [],
  });
  const [friends, setFriends] = useState<RealFriend[]>([]);
  const [chat, setChat] = useState<unknown[]>([]);
  const [newQq, setNewQq] = useState('');
  const [search, setSearch] = useState('');
  const [receiveChat, setReceiveChat] = useState(true);
  const [loading, setLoading] = useState(false);
  const [msg, setMsg] = useState('');
  const [inspectTarget, setInspectTarget] = useState<FriendTarget | null>(null);

  const load = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.friends(id);
      setLists(r.lists);
      setFriends(Array.isArray(r.friends) ? r.friends : []);
      setChat(r.chat ?? []);
    } catch (e) {
      setMsg(String(e));
    } finally {
      setLoading(false);
    }
  }, [id]);

  useEffect(() => {
    void load();
  }, [load]);

  const nickMap = useMemo(() => {
    const m = new Map<number, string>();
    for (const f of friends) if (f.qq) m.set(f.qq, f.nick);
    return m;
  }, [friends]);

  const save = async (next: typeof lists, label?: string) => {
    setLists(next);
    await api.saveFriends(id, next, label);
    if (label) setMsg(`已执行：${label}`);
  };

  const toggleMembership = (listKey: 'white' | 'bless' | 'gift', qq: number) => {
    const has = lists[listKey].includes(qq);
    const nextArr = has ? lists[listKey].filter((x) => x !== qq) : [...lists[listKey], qq];
    void save(
      { ...lists, [listKey]: nextArr },
      `${has ? '移出' : '加入'}${LIST_TABS[listKey]} (${qq})`,
    );
  };

  const activeListKey: 'white' | 'bless' | 'gift' =
    tab === 'white' || tab === 'bless' || tab === 'gift' ? tab : 'white';
  const cur = lists[activeListKey];
  const q = search.trim();
  const friendsFiltered = q
    ? friends.filter((f) => f.nick.includes(q) || String(f.qq).includes(q) || String(f.farmLevel).includes(q))
    : friends;
  const curFiltered = q
    ? cur.filter((x) => String(x).includes(q) || (nickMap.get(x) ?? '').includes(q))
    : cur;
  const chatFiltered = q ? chat.filter((c) => JSON.stringify(c).includes(q)) : chat;

  const friendsPager = usePagination(friendsFiltered, 20, `all|${q}|${id}`);
  const chatPager = usePagination(chatFiltered, 20, `chat|${q}|${id}`);
  const listPager = usePagination(curFiltered, 20, `${activeListKey}|${q}|${id}`);

  const addQq = () => {
    const n = parseInt(newQq, 10);
    if (!n) return;
    if (cur.includes(n)) {
      setMsg(`${n} 已在${LIST_TABS[activeListKey]}中`);
      return;
    }
    void save({ ...lists, [activeListKey]: [...cur, n] }, `加入${LIST_TABS[activeListKey]}`);
    setNewQq('');
  };

  const move = (
    from: 'white' | 'bless' | 'gift',
    to: 'white' | 'bless' | 'gift',
    qq: number,
    label: string,
  ) => {
    const next = {
      ...lists,
      [from]: lists[from].filter((x) => x !== qq),
      [to]: lists[to].includes(qq) ? lists[to] : [...lists[to], qq],
    };
    void save(next, label);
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
            { value: 'gift', label: '送礼名单', badge: lists.gift.length || undefined },
            { value: 'chat', label: '互加好友', badge: chat.length || undefined },
          ]}
        />

        <div className="mac-subbar-group">
          <SearchField
            value={search}
            onChange={setSearch}
            placeholder="搜索 QQ 号码或好友昵称…"
            style={{ width: 220 }}
          />
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => void load()} disabled={loading}>
            <IconRefresh size={12} />
            <span>{loading ? '同步中…' : '刷新'}</span>
          </button>
        </div>
      </div>

      {/* 手动添加 QQ 栏（白名单/祝福/送礼/互加页签显示） */}
      {tab !== 'all' && (
        <div className="mac-card" style={{ padding: '10px 14px' }}>
          <div className="mac-subbar">
            <div className="mac-subbar-group" style={{ flex: 1 }}>
              <input
                type="text"
                className="mac-input mono"
                placeholder="输入 QQ 号码…"
                value={newQq}
                onChange={(e) => setNewQq(e.target.value)}
                onKeyDown={(e) => {
                  if (e.key === 'Enter') addQq();
                }}
                style={{ width: 180 }}
              />
              <button type="button" className="mac-btn mac-btn--primary" onClick={addQq}>
                <IconPlus size={13} />
                <span>加入{LIST_TABS[activeListKey]}</span>
              </button>
            </div>

            {tab === 'chat' && (
              <div className="mac-subbar-group">
                <button
                  type="button"
                  className="mac-btn mac-btn--sm"
                  onClick={() => setMsg('发送(5秒一次)')}
                >
                  发送(5秒一次)
                </button>
                <div style={{ display: 'inline-flex', alignItems: 'center', gap: 6, fontSize: 12.5 }}>
                  <span>接收</span>
                  <MacSwitch checked={receiveChat} onChange={setReceiveChat} ariaLabel="接收互加好友消息" />
                </div>
                <button
                  type="button"
                  className="mac-btn mac-btn--sm mac-btn--ghost"
                  onClick={() => setChat([])}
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
        <div className="mac-notice">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>
            关闭
          </button>
        </div>
      )}

      {tab === 'all' ? (
        <>
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
            <thead>
              <tr>
                <th style={{ width: '16%' }}>QQ 号码</th>
                <th style={{ width: '24%' }}>好友昵称</th>
                <th style={{ width: '12%' }}>农场等级</th>
                <th style={{ width: '12%' }}>牧场等级</th>
                <th style={{ width: '10%' }}>鱼塘等级</th>
                <th style={{ width: '26%', textAlign: 'right' }}>快捷分组</th>
              </tr>
            </thead>
            <tbody>
              {friendsPager.pageItems.map((f) => {
                const inWhite = lists.white.includes(f.qq);
                const inBless = lists.bless.includes(f.qq);
                const inGift = lists.gift.includes(f.qq);
                return (
                  <tr
                    key={f.uid || f.qq}
                    onDoubleClick={() => setInspectTarget({ uid: f.uid, qq: f.qq, nick: f.nick })}
                    title="双击查看对方农场与牧场"
                    style={{ cursor: 'pointer' }}
                  >
                    <td className="mono">{f.qq}</td>
                    <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }}>
                      {f.nick || '—'}
                    </td>
                    <td className="tabular">Lv.{f.farmLevel}</td>
                    <td className="tabular">Lv.{f.ranchLevel}</td>
                    <td className="tabular">Lv.{f.fishLevel}</td>
                    <td style={{ textAlign: 'right' }}>
                      <div className="mac-table-actions">
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => setInspectTarget({ uid: f.uid, qq: f.qq, nick: f.nick })}
                        >
                          查看
                        </button>
                        <button
                          type="button"
                          className={`mac-btn mac-btn--sm ${inWhite ? 'mac-btn--primary' : ''}`}
                          onClick={() => toggleMembership('white', f.qq)}
                        >
                          {inWhite ? '已白名单' : '白名单'}
                        </button>
                        <button
                          type="button"
                          className={`mac-btn mac-btn--sm ${inBless ? 'mac-btn--primary' : ''}`}
                          onClick={() => toggleMembership('bless', f.qq)}
                        >
                          {inBless ? '已祝福' : '祝福'}
                        </button>
                        <button
                          type="button"
                          className={`mac-btn mac-btn--sm ${inGift ? 'mac-btn--primary' : ''}`}
                          onClick={() => toggleMembership('gift', f.qq)}
                        >
                          {inGift ? '已送礼' : '送礼'}
                        </button>
                      </div>
                    </td>
                  </tr>
                );
              })}
              {friendsFiltered.length === 0 && (
                <tr>
                  <td colSpan={6} className="mac-empty-cell">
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
          <div className="mac-notice mac-notice--warn" style={{ fontSize: 12 }}>
            说明你可能无法与互加好友平台连接，或者服务器正在维护；列表中双击好友可快速加入白名单。
          </div>
          <div className="mac-table-wrap">
            <table className="mac-table">
              <thead>
                <tr>
                  <th>好友（双击加入白名单）</th>
                </tr>
              </thead>
              <tbody>
                {chatPager.pageItems.map((c, i) => (
                  <tr
                    key={chatPager.page * chatPager.pageSize + i}
                    style={{ cursor: 'pointer' }}
                    onDoubleClick={() => {
                      const n = Number((c as Record<string, unknown>)?.qq ?? c);
                      if (n) {
                        void save(
                          { ...lists, white: lists.white.includes(n) ? lists.white : [...lists.white, n] },
                          '加入白名单',
                        );
                      }
                    }}
                  >
                    <td className="mono">{typeof c === 'string' ? c : JSON.stringify(c)}</td>
                  </tr>
                ))}
                {chatFiltered.length === 0 && (
                  <tr>
                    <td className="mac-empty-cell">
                      <EmptyState
                        icon={<IconUsers size={18} />}
                        title="暂无互加好友消息"
                        desc="互加平台有新消息时将实时展示在此列表中。"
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
        <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
            <thead>
              <tr>
                <th style={{ width: '20%' }}>QQ 号码</th>
                <th style={{ width: '30%' }}>昵称</th>
                <th style={{ width: '50%', textAlign: 'right' }}>快捷操作</th>
              </tr>
            </thead>
            <tbody>
              {listPager.pageItems.map((qq) => (
                <tr key={qq}>
                  <td className="mono" style={{ fontWeight: 500 }}>{qq}</td>
                  <td>{nickMap.get(qq) || '—'}</td>
                  <td style={{ textAlign: 'right' }}>
                    <div className="mac-table-actions">
                      {activeListKey !== 'white' && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(activeListKey, 'white', qq, '加入白名单')}
                        >
                          加入白名单
                        </button>
                      )}
                      {activeListKey !== 'bless' && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(activeListKey, 'bless', qq, '加入祝福列表')}
                        >
                          加入祝福列表
                        </button>
                      )}
                      {activeListKey !== 'gift' && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(activeListKey, 'gift', qq, '加入送礼列表')}
                        >
                          加入送礼列表
                        </button>
                      )}
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm mac-btn--danger"
                        onClick={() =>
                          void save(
                            { ...lists, [activeListKey]: cur.filter((x) => x !== qq) },
                            `移出${LIST_TABS[activeListKey]}`,
                          )
                        }
                      >
                        移出
                      </button>
                    </div>
                  </td>
                </tr>
              ))}
              {curFiltered.length === 0 && (
                <tr>
                  <td colSpan={3} className="mac-empty-cell">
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
    </div>
  );
}
