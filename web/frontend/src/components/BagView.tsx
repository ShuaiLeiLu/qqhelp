import React, { useCallback, useEffect, useState } from 'react';
import { api } from '../api';
import { IconBag, IconLock, IconRefresh, IconSparkles } from './Icons';
import { EmptyState, SegmentedControl } from './MacControls';

interface BagRow {
  id: number;
  name: string;
  num: number;
  lockPlant: boolean;
  lockSell: boolean;
}

interface BagViewProps {
  id: number;
}

type BagTab = 'seeds' | 'tools' | 'fishtools';

const BAG_TABS: Record<BagTab, string> = {
  seeds: '我的种子',
  tools: '我的工具',
  fishtools: '我的鱼食',
};

export function BagView({ id }: BagViewProps) {
  const [rows, setRows] = useState<BagRow[]>([]);
  const [sel, setSel] = useState<Set<number>>(new Set());
  const [msg, setMsg] = useState('');
  const [tab, setTab] = useState<BagTab>('seeds');

  const load = useCallback(async () => {
    try {
      const r = await api.bag(id);
      const s = r.seeds;
      let arr: BagRow[] = [];
      if (Array.isArray(s)) {
        arr = s.map((x, i) => {
          const rec = (x ?? {}) as Record<string, unknown>;
          return {
            id: Number(rec.id ?? rec.seedId ?? i + 1),
            name: String(rec.name ?? rec.seedName ?? ''),
            num: Number(rec.num ?? rec.count ?? 0),
            lockPlant: Boolean(rec.lockPlant),
            lockSell: Boolean(rec.lockSell),
          };
        });
      }
      setRows(arr);
      setSel(new Set());
    } catch (e) {
      setMsg(String(e));
    }
  }, [id]);

  useEffect(() => {
    void load();
  }, [load]);

  const total = rows.filter((r) => sel.has(r.id)).reduce((a, r) => a + r.num, 0);
  const toggleAll = () => setSel(new Set(rows.map((r) => r.id)));
  const invert = () => setSel(new Set(rows.filter((r) => !sel.has(r.id)).map((r) => r.id)));

  const sellSelected = async () => {
    const res = await api.sell(
      id,
      [...sel].map((i) => ({ id: i, num: 1 })),
    );
    setMsg(res.message);
  };

  const lockSelected = async (kind: 'plant' | 'sell') => {
    const res = await api.lock(id, kind, [...sel]);
    setMsg(res.message);
  };

  return (
    <div className="mac-stage-scroll">
      <div className="mac-subbar">
        <SegmentedControl
          value={tab}
          onChange={setTab}
          options={[
            { value: 'seeds', label: '我的种子', badge: rows.length || undefined },
            { value: 'tools', label: '我的工具' },
            { value: 'fishtools', label: '我的鱼食' },
          ]}
        />

        <div className="mac-subbar-group">
          {tab === 'seeds' && (
            <>
              <span className="mac-pill mac-pill--accent tabular">
                选中的种子总价：{total}
              </span>
              <button type="button" className="mac-btn mac-btn--sm" onClick={toggleAll}>
                全选
              </button>
              <button type="button" className="mac-btn mac-btn--sm" onClick={invert}>
                反选
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={() => void lockSelected('plant')}
              >
                <IconLock size={12} />
                <span>锁（种植）</span>
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={() => void lockSelected('sell')}
              >
                <IconLock size={12} />
                <span>锁（出售）</span>
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm mac-btn--danger"
                onClick={() => void sellSelected()}
              >
                卖出
              </button>
            </>
          )}
          {tab === 'tools' && (
            <button
              type="button"
              className="mac-btn mac-btn--sm mac-btn--primary"
              onClick={() => setMsg('年费黄钻|VIP领满化肥')}
            >
              <IconSparkles size={12} />
              <span>年费黄钻|VIP领满化肥</span>
            </button>
          )}
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => void load()}>
            <IconRefresh size={12} />
            <span>刷新</span>
          </button>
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

      {tab === 'seeds' ? (
        <div className="mac-table-wrap">
          <table className="mac-table">
            <thead>
              <tr>
                <th style={{ width: 42 }}>
                  <input
                    type="checkbox"
                    aria-label="全选所有种子"
                    checked={rows.length > 0 && sel.size === rows.length}
                    onChange={(e) => (e.target.checked ? toggleAll() : setSel(new Set()))}
                    style={{ accentColor: 'var(--accent)' }}
                  />
                </th>
                <th style={{ width: 90 }}>编号</th>
                <th>名称</th>
                <th style={{ width: 100 }}>数量</th>
                <th style={{ width: 100 }}>锁种植</th>
                <th style={{ width: 100 }}>锁出售</th>
              </tr>
            </thead>
            <tbody>
              {rows.map((r) => {
                const isSel = sel.has(r.id);
                return (
                  <tr key={r.id} className={isSel ? 'is-selected' : ''}>
                    <td>
                      <input
                        type="checkbox"
                        checked={isSel}
                        aria-label={`选择 ${r.name || r.id}`}
                        style={{ accentColor: 'var(--accent)' }}
                        onChange={(e) => {
                          const next = new Set(sel);
                          if (e.target.checked) next.add(r.id);
                          else next.delete(r.id);
                          setSel(next);
                        }}
                      />
                    </td>
                    <td className="mono">{r.id}</td>
                    <td style={{ fontWeight: 500 }}>{r.name || '—'}</td>
                    <td className="tabular">{r.num}</td>
                    <td>
                      {r.lockPlant ? (
                        <span className="mac-pill mac-pill--resting">
                          <IconLock size={11} />
                          <span>已锁</span>
                        </span>
                      ) : (
                        <span style={{ color: 'var(--text-quaternary)' }}>—</span>
                      )}
                    </td>
                    <td>
                      {r.lockSell ? (
                        <span className="mac-pill mac-pill--resting">
                          <IconLock size={11} />
                          <span>已锁</span>
                        </span>
                      ) : (
                        <span style={{ color: 'var(--text-quaternary)' }}>—</span>
                      )}
                    </td>
                  </tr>
                );
              })}
              {rows.length === 0 && (
                <tr>
                  <td colSpan={6} className="mac-empty-cell">
                    <EmptyState
                      icon={<IconBag size={18} />}
                      title="暂无背包种子数据"
                      desc="登录 QQ 后将自动同步您的背包种子列表。"
                    />
                  </td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      ) : (
        <div className="mac-table-wrap">
          <table className="mac-table">
            <thead>
              <tr>
                <th>名称</th>
                <th style={{ width: 110 }}>数量</th>
                <th>备注</th>
              </tr>
            </thead>
            <tbody>
              <tr>
                <td colSpan={3} className="mac-empty-cell">
                  <EmptyState
                    icon={<IconBag size={18} />}
                    title={`登录 QQ 后显示${BAG_TABS[tab]}`}
                    desc="点击右上角「刷新」可重新同步背包数据。"
                  />
                </td>
              </tr>
            </tbody>
          </table>
        </div>
      )}
    </div>
  );
}
