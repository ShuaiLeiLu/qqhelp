import React, { useEffect, useMemo, useRef, useState } from 'react';
import { api, type SeedMixPurchase, type SeedMixRow } from '../api';
import { EmptyState, TablePager, usePagination } from './MacControls';

const numberFormat = new Intl.NumberFormat('zh-CN');

const columns = [
  { key: 'name', label: '杂交种子' },
  { key: 'level', label: '等级' },
  { key: 'quantity', label: '当前数量' },
  { key: 'series', label: '图鉴' },
] as const;

type Column = typeof columns[number]['key'];

export function SeedMixView({ visible, active, id, navigation }: { visible: boolean; active: boolean; id: number; navigation: React.ReactNode }) {
  const [rows, setRows] = useState<SeedMixRow[]>([]);
  const [selectedId, setSelectedId] = useState(0);
  const [countText, setCountText] = useState('1');
  const [useStock, setUseStock] = useState(false);
  const [refresh, setRefresh] = useState(0);
  const [loading, setLoading] = useState(true);
  const [busy, setBusy] = useState(false);
  const [catalogError, setCatalogError] = useState('');
  const [notice, setNotice] = useState<{ message: string; ok: boolean }>();
  const [purchase, setPurchase] = useState<SeedMixPurchase>();
  const [sort, setSort] = useState<{ key: Column; descending: boolean }>();

  useEffect(() => {
    let current = true;
    api.seedMixCatalog(id)
      .then(({ rows, error }) => {
        if (!current) return;
        setRows(rows);
        setSelectedId((selected) => rows.some((row) => row.id === selected) ? selected : 0);
        setCatalogError(error ?? '');
      })
      .catch((error) => { if (current) setCatalogError(String(error)); })
      .finally(() => { if (current) setLoading(false); });
    return () => { current = false; };
  }, [id, refresh]);

  useEffect(() => {
    if (visible && active) return;
    setPurchase(undefined);
  }, [visible, active]);

  const wasVisible = useRef(visible);
  useEffect(() => {
    if (!wasVisible.current && visible) {
      setLoading(true);
      setRefresh(value => value + 1);
    }
    wasVisible.current = visible;
  }, [visible]);
  const sorted = useMemo(() => {
    if (!sort) return rows;
    const { key, descending } = sort;
    return [...rows].sort((a, b) => {
      const av = a[key];
      const bv = b[key];
      if (av == null || bv == null) return Number(av == null) - Number(bv == null);
      const cmp = typeof av === 'number' && typeof bv === 'number' ? av - bv : String(av).localeCompare(String(bv), 'zh-CN');
      return descending ? -cmp : cmp;
    });
  }, [rows, sort]);
  const pager = usePagination(sorted, 20, `${id}|${sort?.key}|${sort?.descending}`);
  const selected = rows.find((row) => row.id === selectedId);
  const count = Number(countText);
  const canMix = !!selected?.sourceName && Number.isSafeInteger(count) && count >= 1 && count <= 10_000 && !loading && !busy;

  function choose(seedId: number) {
    setSelectedId(seedId);
    setPurchase(undefined);
  }

  function refreshInventory() {
    setPurchase(undefined);
    setLoading(true);
    setRefresh((value) => value + 1);
  }

  async function mix(purchaseLimit?: SeedMixPurchase) {
    if (!canMix) return;
    setBusy(true);
    setNotice(undefined);
    setPurchase(undefined);
    try {
      const result = await api.mixSeeds(id, { targetId: selectedId, count, useStock, purchaseLimit });
      if (result.purchase) {
        setPurchase(result.purchase);
      } else {
        setNotice({ message: result.message, ok: result.ok });
        refreshInventory();
      }
    } catch (error) {
      setNotice({ message: `合成结果未确认，请核对背包。${String(error)}`, ok: false });
      refreshInventory();
    } finally {
      setBusy(false);
    }
  }

  if (!active) return null;
  return (
    <>
      <div className="mac-subbar">
        <div className="mac-subbar-group">{navigation}</div>
        <div className="mac-subbar-group">
          <button type="button" className="mac-btn" disabled={loading || busy} onClick={refreshInventory}>
            {loading ? '正在刷新…' : '刷新背包'}
          </button>
        </div>
      </div>

      {catalogError && <div className="mac-notice mac-notice--warn" role="alert">{catalogError}</div>}

      <div className="mac-subbar">
        <div className="mac-subbar-group">
          <label>
            目标种子{' '}
            <select className="mac-select" value={selectedId} disabled={busy || loading} onChange={(event) => choose(Number(event.target.value))}>
              <option value={0}>选择要合成的种子</option>
              {rows.map((row) => <option key={row.id} value={row.id}>{row.name}</option>)}
            </select>
          </label>
          <label>
            数量{' '}
            <input className="mac-input mac-input--num" type="number" min={1} max={10_000} step={1} value={countText} disabled={busy}
              onChange={(event) => { setCountText(event.target.value); setPurchase(undefined); }} />
          </label>
          <label className="mac-field-inline">
            <input type="checkbox" className="mac-checkbox" checked={useStock} disabled={busy}
              onChange={(event) => { setUseStock(event.target.checked); setPurchase(undefined); }} />
            使用现有种子
          </label>
        </div>
        <div className="mac-subbar-group">
          <button type="button" className="mac-btn mac-btn--primary" disabled={!canMix || !!purchase} onClick={() => void mix()}>
            {busy ? '正在处理…' : '开始合成'}
          </button>
        </div>
      </div>

      {selected?.sourceName && (
        <div className="mac-notice">
          <span>每粒{selected.name}消耗 4 粒{selected.sourceName}。缺少的基础种子需确认购买后才会购入。</span>
        </div>
      )}

      {purchase && (
        <div className="mac-notice mac-notice--warn" role="group" aria-label="确认原料购买">
          <span role="status">
            购买最多 {numberFormat.format(purchase.count)} 粒{purchase.name}，预计最多花费 {numberFormat.format(purchase.count * purchase.unitPrice)} {purchase.currency === 'coupons' ? '点券' : '金币'}。
          </span>
          <div className="mac-subbar-group">
            <button type="button" className="mac-btn mac-btn--ghost" onClick={() => setPurchase(undefined)}>取消</button>
            <button type="button" className="mac-btn mac-btn--primary" disabled={!canMix} onClick={() => void mix(purchase)}>确认购买并合成</button>
          </div>
        </div>
      )}

      {notice && <div className={`mac-notice ${notice.ok ? 'mac-notice--success' : 'mac-notice--danger'}`} role={notice.ok ? 'status' : 'alert'}>{notice.message}</div>}

      <div className="mac-table-wrap">
        <table className="mac-table">
          <thead>
            <tr>
              {columns.map(({ key, label }) => (
                <th key={key} aria-sort={sort?.key === key ? (sort.descending ? 'descending' : 'ascending') : 'none'}>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" onClick={() => setSort({ key, descending: sort?.key === key && !sort.descending })}>
                    {label}{sort?.key === key && (sort.descending ? ' ↓' : ' ↑')}
                  </button>
                </th>
              ))}
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((row) => (
              <tr key={row.id} className={row.id === selectedId ? 'is-selected' : undefined}>
                <td><button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" aria-pressed={row.id === selectedId} disabled={busy || loading} onClick={() => choose(row.id)}>{row.name}</button></td>
                <td className="tabular">Lv.{row.level}</td>
                <td className="tabular">{row.quantity === null ? '—' : numberFormat.format(row.quantity)}</td>
                <td>{row.series && `${row.series} · `}{row.bookStars === null ? '进度未同步' : row.bookStars === 0 ? '未点亮' : `${row.bookStars} 星`}</td>
              </tr>
            ))}
            {!pager.pageItems.length && (
              <tr>
                <td colSpan={4} className="mac-empty-cell">
                  <EmptyState title={loading ? '正在加载杂交种子…' : '当前没有可合成的杂交种子'} />
                </td>
              </tr>
            )}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
    </>
  );
}
