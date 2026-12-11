import React, { useLayoutEffect, useMemo, useRef, useState } from 'react';
import { EmptyState, SearchField, TablePager, usePagination } from './MacControls';

export interface RanchBookRow {
  itemId: number;
  name: string;
  chapterName: string;
  lit: boolean;
  maxStar: boolean;
  harvest: number;
  inPasture: number;
  bagCount: number;
  costText: string;
}

export interface RanchBookSnapshotRow {
  id: string;
  name: string;
  col1: string;
  col2: string;
  status: string;
  action?: { label: string; actionId: string; payload?: Record<string, unknown> };
}

export interface RanchBookSnapshot {
  ok: boolean;
  updatedAt: number;
  message?: string;
  metrics: Array<{ label: string; value: string; tone?: string }>;
  rows: RanchBookSnapshotRow[];
}

export interface RanchBookActionResponse {
  result: {
    ok: boolean;
    action: string;
    actions: number;
    message: string;
    authExpired?: boolean;
  };
  snapshot?: RanchBookSnapshot | null;
}

export interface RanchBookPanelProps {
  id: number;
  authorizationRevision?: number;
  loggedIn?: boolean;
  initialRows?: RanchBookRow[];
  onInvokeAction?: (
    action: 'atlas_refresh' | 'atlas_exchange' | 'gold_card_mature',
    payload: Record<string, unknown>,
  ) => Promise<RanchBookActionResponse>;
  onLoadSnapshot?: () => Promise<RanchBookSnapshot | null>;
}

const GOLD_DIAMOND_ITEMS: Array<{ itemId: number; name: string; cost: string }> = [
  { itemId: 1, name: '招财猫', cost: '棚章节一 · 200点券' },
  { itemId: 4, name: '富贵竹', cost: '窝章节一 · 200点券' },
  { itemId: 2, name: '经验蝴蝶', cost: '棚章节二 · 300经验' },
  { itemId: 5, name: '经验蘑菇', cost: '窝章节二 · 300经验' },
  { itemId: 3, name: '金蟾', cost: '棚章节三 · 400金币' },
  { itemId: 6, name: '招财树', cost: '窝章节三 · 400金币' },
  { itemId: 7, name: '金钱龟', cost: '棚章节四 · 500金钻' },
  { itemId: 8, name: '金钻貔貅', cost: '窝章节四 · 500金钻' },
];

type PendingConfirm =
  | { kind: 'exchange'; items: Array<{ itemId: number; count: number }>; label: string }
  | { kind: 'mature'; label: string };

function parseBookRowsFromSnapshot(snapshot: RanchBookSnapshot | null | undefined): RanchBookRow[] {
  if (!snapshot || !Array.isArray(snapshot.rows)) return [];
  const parsed: RanchBookRow[] = [];
  for (const row of snapshot.rows) {
    if (!row.id.startsWith('atlas-')) continue;
    const itemId = Number(row.id.slice('atlas-'.length));
    if (!Number.isSafeInteger(itemId) || itemId <= 0) continue;
    const titleMatch = /^图鉴\s*·\s*(.+?)\s*\((.+)\)$/.exec(row.name);
    const name = titleMatch ? titleMatch[1] : row.name.replace(/^图鉴\s*·\s*/, '');
    const chapterName = titleMatch ? titleMatch[2] : '牧场图鉴';
    const statMatch = /收获\s*(\d+)\s*·\s*在养\s*(\d+)\s*·\s*背包\s*(\d+)/.exec(row.col2);
    parsed.push({
      itemId,
      name,
      chapterName,
      maxStar: row.col1.includes('满星'),
      lit: row.col1.includes('已点亮') || row.col1.includes('满星'),
      harvest: statMatch ? Number(statMatch[1]) : 0,
      inPasture: statMatch ? Number(statMatch[2]) : 0,
      bagCount: statMatch ? Number(statMatch[3]) : 0,
      costText: row.status || '—',
    });
  }
  return parsed;
}

async function defaultInvokeAction(
  id: number,
  action: 'atlas_refresh' | 'atlas_exchange' | 'gold_card_mature',
  payload: Record<string, unknown>,
): Promise<RanchBookActionResponse> {
  const res = await fetch(`/api/accounts/${id}/native/ranch_ext/action`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ action, payload }),
  });
  const data = await res.json();
  if (!res.ok) throw new Error(data?.message || `请求失败 ${res.status}`);
  return data as RanchBookActionResponse;
}

async function defaultLoadSnapshot(id: number): Promise<RanchBookSnapshot | null> {
  const res = await fetch(`/api/accounts/${id}/native/ranch_ext`);
  if (!res.ok) throw new Error(`读取牧场扩展失败 ${res.status}`);
  return (await res.json()) as RanchBookSnapshot;
}

/**
 * 纯原生牧场图鉴兑换与黄金动物卡秒熟操作面板：
 * - 图鉴同步（atlas_refresh）
 * - 章节幼崽 / 金钻 8 项单选与批量兑换（atlas_exchange，带显式二次确认）
 * - 黄金动物卡(249) 罐头贪心秒熟（gold_card_mature，带显式二次确认）
 */
export function RanchBookPanel({
  id,
  authorizationRevision,
  loggedIn = true,
  initialRows = [],
  onInvokeAction,
  onLoadSnapshot,
}: RanchBookPanelProps) {
  const sessionGeneration = useRef(0);
  const [rows, setRows] = useState<RanchBookRow[]>(initialRows);
  const [selectedIds, setSelectedIds] = useState<number[]>([]);
  const [countText, setCountText] = useState('1');
  const [query, setQuery] = useState('');
  const [busy, setBusy] = useState(false);
  const [confirm, setConfirm] = useState<PendingConfirm | null>(null);
  const [notice, setNotice] = useState<{ text: string; kind: 'success' | 'warn' | 'danger' } | null>(null);
  const [syncText, setSyncText] = useState('');

  useLayoutEffect(() => {
    sessionGeneration.current++;
    setSelectedIds([]);
    setConfirm(null);
    setNotice(null);
    setBusy(false);
    setRows(initialRows);
    setSyncText('');
  }, [id, authorizationRevision]);

  const count = Number(countText);
  const validCount = /^\d{1,2}$/.test(countText) && count >= 1 && count <= 10;

  const visibleRows = useMemo(() => {
    const term = query.trim().toLowerCase();
    if (!term) return rows;
    return rows.filter((row) =>
      `${row.itemId} ${row.name} ${row.chapterName}`.toLowerCase().includes(term),
    );
  }, [rows, query]);

  const pager = usePagination(visibleRows, 20, `${id}|${query}`);

  const invoke = (action: 'atlas_refresh' | 'atlas_exchange' | 'gold_card_mature', payload: Record<string, unknown>) =>
    onInvokeAction ? onInvokeAction(action, payload) : defaultInvokeAction(id, action, payload);

  const loadSnapshot = () => (onLoadSnapshot ? onLoadSnapshot() : defaultLoadSnapshot(id));

  async function refreshBook() {
    if (busy || !loggedIn) return;
    const generation = sessionGeneration.current;
    setBusy(true);
    setNotice(null);
    setConfirm(null);
    try {
      const response = await invoke('atlas_refresh', {});
      if (generation !== sessionGeneration.current) return;
      const snap = response.snapshot ?? (await loadSnapshot());
      if (generation !== sessionGeneration.current) return;
      const parsed = parseBookRowsFromSnapshot(snap);
      if (parsed.length > 0 || response.result.ok) {
        setRows(parsed);
        setSelectedIds([]);
        setSyncText(response.result.message || `已同步 ${parsed.length} 项图鉴`);
      }
      setNotice({
        text: response.result.message || '图鉴同步完成',
        kind: response.result.ok ? 'success' : 'danger',
      });
    } catch (error) {
      if (generation !== sessionGeneration.current) return;
      setNotice({ text: `图鉴同步失败：${String(error)}`, kind: 'danger' });
    } finally {
      if (generation === sessionGeneration.current) setBusy(false);
    }
  }

  async function executeConfirm(pending: PendingConfirm) {
    if (busy || !loggedIn) return;
    const generation = sessionGeneration.current;
    setConfirm(null);
    setBusy(true);
    setNotice(null);
    try {
      const response = pending.kind === 'exchange'
        ? await invoke('atlas_exchange', { items: pending.items, confirmed: true })
        : await invoke('gold_card_mature', { all: true, confirmed: true });
      if (generation !== sessionGeneration.current) return;
      if (response.snapshot) {
        const parsed = parseBookRowsFromSnapshot(response.snapshot);
        if (parsed.length > 0) setRows(parsed);
      }
      setNotice({
        text: response.result.message || (pending.kind === 'exchange' ? '图鉴兑换完成' : '秒熟任务完成'),
        kind: response.result.ok ? 'success' : 'danger',
      });
    } catch (error) {
      if (generation !== sessionGeneration.current) return;
      setNotice({ text: `操作失败：${String(error)}`, kind: 'danger' });
    } finally {
      if (generation === sessionGeneration.current) setBusy(false);
    }
  }

  function toggleRow(itemId: number, checked: boolean) {
    setSelectedIds((prev) => (checked ? (prev.includes(itemId) ? prev : [...prev, itemId]) : prev.filter((x) => x !== itemId)));
    setConfirm(null);
  }

  const allVisibleSelected = visibleRows.length > 0 && visibleRows.every((row) => selectedIds.includes(row.itemId));

  return (
    <section aria-label="牧场图鉴与黄金卡秒熟" data-testid="ranch-book-panel">
      <div className="mac-subbar">
        <div className="mac-subbar-group">
          <button
            type="button"
            className="mac-btn"
            disabled={!loggedIn || busy}
            onClick={() => void refreshBook()}
          >
            同步图鉴
          </button>
          <SearchField value={query} onChange={setQuery} placeholder="搜索图鉴编号或动物名称…" style={{ width: 200 }} />
          <label>
            每项数量{' '}
            <input
              className="mac-input mac-input--num"
              type="number"
              min={1}
              max={10}
              step={1}
              value={countText}
              disabled={busy}
              onChange={(e) => {
                setCountText(e.target.value);
                setConfirm(null);
              }}
            />
          </label>
        </div>
        <div className="mac-subbar-group">
          <button
            type="button"
            className="mac-btn mac-btn--primary"
            disabled={!loggedIn || busy || !validCount || selectedIds.length === 0}
            onClick={() => setConfirm({
              kind: 'exchange',
              items: selectedIds.map((itemId) => ({ itemId, count })),
              label: `兑换已选 ${selectedIds.length} 项图鉴（每项 ×${count}）`,
            })}
          >
            兑换选中 ×{validCount ? count : 1}
          </button>
          <button
            type="button"
            className="mac-btn"
            disabled={!loggedIn || busy}
            onClick={() => setConfirm({ kind: 'mature', label: '使用黄金动物卡 / 罐头贪心秒熟全部未成熟动物' })}
          >
            黄金卡秒熟全部
          </button>
        </div>
      </div>

      {syncText && <div className="mac-subbar"><span className="tabular">{syncText}</span></div>}
      {notice && (
        <div role="status" className={`mac-notice mac-notice--${notice.kind}`}>
          {notice.text}
        </div>
      )}

      {confirm && (
        <div role="group" aria-label={confirm.kind === 'exchange' ? '确认图鉴兑换' : '确认黄金卡秒熟'} className="mac-notice mac-notice--warn">
          <span>请确认：{confirm.label}（服务端将按实时余额与库存执行）。</span>
          <div className="mac-subbar-group">
            <button type="button" className="mac-btn mac-btn--ghost" onClick={() => setConfirm(null)}>
              取消
            </button>
            <button type="button" className="mac-btn mac-btn--primary" onClick={() => void executeConfirm(confirm)}>
              确认执行
            </button>
          </div>
        </div>
      )}

      <div className="mac-subbar" aria-label="金钻图鉴 8 项快捷兑换">
        <div className="mac-subbar-group" style={{ flexWrap: 'wrap', gap: 6 }}>
          <span>金钻 8 项快捷兑换：</span>
          {GOLD_DIAMOND_ITEMS.map((item) => (
            <button
              key={item.itemId}
              type="button"
              className="mac-btn mac-btn--sm"
              title={item.cost}
              disabled={!loggedIn || busy || !validCount}
              onClick={() => setConfirm({
                kind: 'exchange',
                items: [{ itemId: item.itemId, count }],
                label: `兑换 ${item.name} ×${count}（${item.cost}）`,
              })}
            >
              {item.name}
            </button>
          ))}
        </div>
      </div>

      <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact">
          <thead>
            <tr>
              <th>
                <input
                  type="checkbox"
                  aria-label="全选图鉴"
                  disabled={visibleRows.length === 0 || busy}
                  checked={allVisibleSelected}
                  onChange={(e) => {
                    if (e.target.checked) {
                      setSelectedIds(Array.from(new Set([...selectedIds, ...visibleRows.map((r) => r.itemId)])));
                    } else {
                      const visibleSet = new Set(visibleRows.map((r) => r.itemId));
                      setSelectedIds((prev) => prev.filter((idVal) => !visibleSet.has(idVal)));
                    }
                    setConfirm(null);
                  }}
                />
              </th>
              <th>编号</th>
              <th>图鉴章节</th>
              <th>动物名称</th>
              <th>点亮/满星</th>
              <th>收获</th>
              <th>在养</th>
              <th>背包</th>
              <th>材料</th>
              <th>操作</th>
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((row) => (
              <tr key={row.itemId}>
                <td>
                  <input
                    type="checkbox"
                    aria-label={`选择${row.name}`}
                    checked={selectedIds.includes(row.itemId)}
                    disabled={busy}
                    onChange={(e) => toggleRow(row.itemId, e.target.checked)}
                  />
                </td>
                <td className="mono">{row.itemId}</td>
                <td>{row.chapterName}</td>
                <td>{row.name}</td>
                <td>{row.maxStar ? '满星' : row.lit ? '已点亮' : '未点亮'}</td>
                <td className="tabular">{row.harvest}</td>
                <td className="tabular">{row.inPasture}</td>
                <td className="tabular">{row.bagCount}</td>
                <td className="tabular">{row.costText}</td>
                <td>
                  <button
                    type="button"
                    className="mac-btn mac-btn--primary mac-btn--sm"
                    disabled={!loggedIn || busy}
                    onClick={() => setConfirm({
                      kind: 'exchange',
                      items: [{ itemId: row.itemId, count: 1 }],
                      label: `兑换 ${row.name} ×1`,
                    })}
                  >
                    兑 1 只
                  </button>
                </td>
              </tr>
            ))}
            {pager.pageItems.length === 0 && (
              <tr>
                <td colSpan={10} className="mac-empty-cell">
                  <EmptyState
                    title={busy ? '正在同步牧场图鉴…' : '暂无牧场图鉴数据'}
                    desc="点击上方「同步图鉴」拉取最新图鉴点亮与材料余额。"
                  />
                </td>
              </tr>
            )}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
    </section>
  );
}
