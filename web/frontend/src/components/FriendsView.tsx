import React, { useCallback, useEffect, useState } from 'react';
import { api } from '../api';
import { IconPlus, IconTrash, IconUsers } from './Icons';
import { EmptyState, MacSwitch, SearchField, SegmentedControl } from './MacControls';

interface FriendsViewProps {
  id: number;
}

type FriendsTab = 'white' | 'bless' | 'gift' | 'chat';

const TABS: Record<FriendsTab, string> = {
  white: '白名单',
  bless: '祝福名单',
  gift: '送礼名单',
  chat: '互加好友',
};

export function FriendsView({ id }: FriendsViewProps) {
  const [tab, setTab] = useState<FriendsTab>('white');
  const [lists, setLists] = useState<{ white: number[]; bless: number[]; gift: number[] }>({
    white: [],
    bless: [],
    gift: [],
  });
  const [chat, setChat] = useState<unknown[]>([]);
  const [newQq, setNewQq] = useState('');
  const [search, setSearch] = useState('');
  const [receiveChat, setReceiveChat] = useState(true);
  const [msg, setMsg] = useState('');

  const load = useCallback(async () => {
    try {
      const r = await api.friends(id);
      setLists(r.lists);
      setChat(r.chat ?? []);
    } catch (e) {
      setMsg(String(e));
    }
  }, [id]);

  useEffect(() => {
    void load();
  }, [load]);

  const save = async (next: typeof lists, label?: string) => {
    setLists(next);
    await api.saveFriends(id, next, label);
    if (label) setMsg(`已执行：${label}`);
  };

  const activeListKey = tab === 'chat' ? 'white' : tab;
  const cur = lists[activeListKey];
  const curFiltered = search ? cur.filter((x) => String(x).includes(search)) : cur;
  const chatFiltered = search ? chat.filter((c) => JSON.stringify(c).includes(search)) : chat;

  const addQq = () => {
    const n = parseInt(newQq, 10);
    if (!n) return;
    if (cur.includes(n)) {
      setMsg(`${n} 已在${TABS[activeListKey]}中`);
      return;
    }
    void save({ ...lists, [activeListKey]: [...cur, n] }, `加入${TABS[activeListKey]}`);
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
            { value: 'white', label: '白名单', badge: lists.white.length },
            { value: 'bless', label: '祝福名单', badge: lists.bless.length },
            { value: 'gift', label: '送礼名单', badge: lists.gift.length },
            { value: 'chat', label: '互加好友', badge: chat.length || undefined },
          ]}
        />

        <SearchField
          value={search}
          onChange={setSearch}
          placeholder="搜索 QQ 号码或好友…"
          style={{ width: 210 }}
        />
      </div>

      {/* 添加 QQ 栏 */}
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
              <span>加入{TABS[activeListKey]}</span>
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

      {msg && (
        <div className="mac-notice">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>
            关闭
          </button>
        </div>
      )}

      {tab === 'chat' ? (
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
                {chatFiltered.map((c, i) => (
                  <tr
                    key={i}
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
                    <td className="mono">{typeof c === 'object' ? JSON.stringify(c) : String(c)}</td>
                  </tr>
                ))}
                {chatFiltered.length === 0 && (
                  <tr>
                    <td className="mac-empty-cell">
                      <EmptyState
                        icon={<IconUsers size={18} />}
                        title="暂无互加好友记录"
                        desc="登录后将由 CGI 自动填充互加好友列表。"
                      />
                    </td>
                  </tr>
                )}
              </tbody>
            </table>
          </div>
        </>
      ) : (
        <div className="mac-table-wrap">
          <table className="mac-table">
            <thead>
              <tr>
                <th style={{ width: 160 }}>QQ 号码</th>
                <th>快捷操作</th>
              </tr>
            </thead>
            <tbody>
              {curFiltered.map((qq) => (
                <tr key={qq}>
                  <td className="mono" style={{ fontWeight: 550 }}>
                    {qq}
                  </td>
                  <td>
                    <div className="mac-table-actions">
                      {tab !== 'white' && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(tab, 'white', qq, '加入白名单')}
                        >
                          加入白名单
                        </button>
                      )}
                      {tab !== 'bless' && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(tab, 'bless', qq, '加入祝福(加工次数)名单')}
                        >
                          加入祝福名单
                        </button>
                      )}
                      {tab !== 'gift' && (
                        <button
                          type="button"
                          className="mac-btn mac-btn--sm"
                          onClick={() => move(tab, 'gift', qq, '加入送礼名单')}
                        >
                          加入送礼名单
                        </button>
                      )}
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm"
                        onClick={() => move(tab, tab, qq, '给好友加满牧草')}
                      >
                        给好友加满牧草
                      </button>
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm mac-btn--danger"
                        onClick={() =>
                          void save(
                            { ...lists, [tab]: lists[tab].filter((x) => x !== qq) },
                            '从白名单去除',
                          )
                        }
                      >
                        去除
                      </button>
                    </div>
                  </td>
                </tr>
              ))}
              {curFiltered.length === 0 && (
                <tr>
                  <td colSpan={2} className="mac-empty-cell">
                    <EmptyState
                      icon={<IconUsers size={18} />}
                      title={`当前${TABS[tab]}为空`}
                      desc="在上方输入 QQ 号码即可添加到此名单。"
                    />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      )}
    </div>
  );
}
