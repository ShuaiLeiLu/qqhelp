import React, { useEffect, useMemo, useRef, useState } from 'react';
import { api, type RanchShopAnimalRow, type RanchShopDecorRow } from '../api';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';

import { useDesktopRowOrder } from './DesktopList';
import { shopDecorExpiry } from '../utils/shopDecorCells';

type Category = 'wo' | 'pe' | 'decor';
type Row = RanchShopAnimalRow | RanchShopDecorRow;
type Purchase = Parameters<typeof api.buyRanchShop>[1];
type Quote = { input: Purchase; name: string; total: number };

const animals = [['id', '编号'], ['name', '动物名称'], ['level', '等级'], ['price', '购价'], ['sellPrice', '售价'], ['moneyPerHour', '金钱/小时'], ['expPerHour', '经验/小时'], ['bookLabel', '图鉴'], ['', '操作']] as const;
const decorations = [['selected', '选定'], ['name', '装饰名称'], ['price', '购价'], ['experience', '经验'], ['pricePerExperience', '性价比'], ['validTime', '我的有效期']] as const;
const numbers = new Intl.NumberFormat('zh-CN', { maximumFractionDigits: 4 });
const displayNumber = (value: number | null) => value === null ? '—' : numbers.format(value);
const hourlyText = (value: number | null) => value?.toFixed(4) ?? '';

function isDecor(row: Row): row is RanchShopDecorRow {
  return 'active' in row;
}

function rowKey(row: Row): string {
  return isDecor(row) ? `${row.id}/${row.occurrence ?? 0}` : String(row.id);
}

function decorRatioText({ price, experience }: RanchShopDecorRow): string {
  if (!experience) return '';
  // Both operands are signed dwords. The scaled numerator still fits exactly in a JS number.
  const numerator = Math.abs(price) * 10000;
  const denominator = Math.abs(experience);
  const remainder = numerator % denominator;
  const units = (numerator - remainder) / denominator + Number(2 * remainder >= denominator);
  const sign = units && (price < 0) !== (experience < 0) ? '-' : '';
  return `${sign}${Math.floor(units / 10000)}.${String(units % 10000).padStart(4, '0')}`;
}

function valueAt(row: Row, key: string): number | string | null {
  if ((key === 'moneyPerHour' || key === 'expPerHour') && !isDecor(row)) return hourlyText(row[key]);
  if (key === 'selected') return '';
  if (key === 'validTime' && isDecor(row)) return shopDecorExpiry(row);
  if (key === 'pricePerExperience' && isDecor(row)) return decorRatioText(row);
  return (row as unknown as Record<string, number | string | null>)[key] ?? null;
}


function useRanchCatalog(id: number, visible: boolean, kind: 'animal' | 'decor') {
  const [lists, setLists] = useState<Partial<Record<Category, Row[]>>>({});
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');
  const [request, setRequest] = useState({ replace: true });
  const wasVisible = useRef(visible);
  const missing = kind === 'decor' ? !lists.decor?.length : !lists.wo?.length || !lists.pe?.length;

  useEffect(() => {
    if (visible && !wasVisible.current && missing && !loading) {
      setLoading(true);
      setRequest({ replace: false });
    }
    wasVisible.current = visible;
  }, [visible, missing, loading]);

  useEffect(() => {
    let current = true;
    const catalog: Promise<{ groups: Partial<Record<Category, Row[]>>; error?: string }> = kind === 'decor'
      ? api.ranchShopDecor(id).then(({ items, error }) => ({ groups: { decor: items }, error }))
      : api.ranchShopAnimals(id).then(({ rows, error }) => ({
        groups: { wo: rows.filter(row => row.house === 'wo'), pe: rows.filter(row => row.house === 'pe') }, error,
      }));
    catalog.then(({ groups, error }) => {
      if (!current) return;
      setError(error ?? '');
      setLists(previous => {
        const next = { ...previous };
        for (const category of Object.keys(groups) as Category[]) {
          if (request.replace || !previous[category]?.length) next[category] = groups[category];
        }
        return next;
      });
    }).catch(reason => { if (current) setError(String(reason)); })
      .finally(() => { if (current) setLoading(false); });
    return () => { current = false; };
  }, [id, kind, request]);

  function reload() {
    setLoading(true);
    setRequest({ replace: true });
  }
  return { lists, loading, error, reload };
}
export function RanchShopView({ visible, id }: { visible: boolean; id: number }) {
  const [category, setCategory] = useState<Category>('wo');
  const [query, setQuery] = useState('');
  const [countText, setCountText] = useState('1');
  const animalCatalog = useRanchCatalog(id, visible, 'animal');
  const [buying, setBuying] = useState(false);
  const decorCatalog = useRanchCatalog(id, visible, 'decor');
  const [selection, setSelection] = useState<string[]>([]);
  const [quote, setQuote] = useState<Quote>();
  const [notice, setNotice] = useState<{ text: string; kind: 'warn' | 'danger' | 'success' }>();
  const decor = category === 'decor';
  const count = Number(countText);
  const validCount = /^\d{1,2}$/.test(countText) && count >= 1 && count <= 99;

  const catalog = decor ? decorCatalog : animalCatalog;
  const { loading } = catalog;
  const categoryRows = catalog.lists[category] ?? [];
  useEffect(() => { if (!visible) setQuote(undefined); }, [visible]);
  const { rows: ordered, sort, toggle } = useDesktopRowOrder(categoryRows, id, categoryRows, rowKey,
    (row, key: string) => String(valueAt(row, key) ?? ''), category);
  const visibleRows = useMemo(() => {
    const term = query.trim().toLowerCase();
    return ordered.filter(row => `${row.id} ${row.name}`.toLowerCase().includes(term));
  }, [ordered, query]);
  const pager = usePagination(visibleRows, 20, `${id}|${category}|${query}|${sort?.column}|${sort?.direction}`);
  const eligibleDecor = ordered.filter(isDecor).filter((row) => row.active === false && row.price > 0);
  const selectedDecor = eligibleDecor.filter((row) => selection.includes(rowKey(row)));
  const columns = decor ? decorations : animals;

  function refresh() {
    catalog.reload();
    setQuote(undefined);
    if (decor) setSelection([]);
  }

  function switchCategory(next: Category) {
    if (next === category || buying) return;
    setNotice(undefined);
    setCategory(next);
    setQuote(undefined);
  }

  function quoteDecor(items: RanchShopDecorRow[]) {
    const total = items.reduce((sum, row) => sum + row.price, 0);
    setQuote({ name: `${items.length} 件牧场装饰`, total, input: { kind: 'decor', ids: items.map(row => row.id),
      occurrences: items.map(row => row.occurrence ?? 0), maxPrice: total } });
  }

  async function purchase(order: Quote) {
    setQuote(undefined);
    setNotice(undefined);
    setBuying(true);
    try {
      const result = await api.buyRanchShop(id, order.input);
      setNotice({ text: result.message, kind: result.ok ? 'success' : 'danger' });
    } catch (error) {
      setNotice({ text: `购买结果未确认。${String(error)}`, kind: 'danger' });
    } finally {
      setBuying(false);
      if (order.input.kind === 'decor') refresh();
    }
  }

  return (
    <>
      <div className="mac-subbar">
        <div className="mac-subbar-group">
          <SegmentedControl ariaLabel="牧场商店分类" value={category} onChange={switchCategory} options={[
            { value: 'wo', label: '窝养动物' }, { value: 'pe', label: '棚养动物' }, { value: 'decor', label: '装饰' },
          ]} />
        </div>
        <div className="mac-subbar-group">
          <button type="button" className="mac-btn" disabled={loading || buying} onClick={() => { setNotice(undefined); refresh(); }}>刷新商店</button>
        </div>
      </div>
      <div className="mac-subbar">
        <div className="mac-subbar-group">
          <SearchField value={query} onChange={setQuery} placeholder="搜索编号或商品名称…" style={{ width: 210, maxWidth: '100%' }} />
          {!decor && <label>购买数量{' '}
            <input className="mac-input mac-input--num" type="number" min={1} max={99} step={1} value={countText} disabled={buying}
              onChange={(event) => { setCountText(event.target.value); setQuote(undefined); }} />
          </label>}
        </div>
        {decor && <div className="mac-subbar-group">
          <button type="button" className="mac-btn" disabled={loading || buying || !eligibleDecor.length} onClick={() => quoteDecor(eligibleDecor)}>购买未购装饰</button>
          <button type="button" className="mac-btn mac-btn--primary" disabled={loading || buying || !selectedDecor.length} onClick={() => quoteDecor(selectedDecor)}>购买选中装饰</button>
        </div>}
      </div>

      {catalog.error && <div role="alert" className="mac-notice mac-notice--warn">{catalog.error}</div>}
      {notice && <div role={notice.kind === 'danger' ? 'alert' : 'status'} className={`mac-notice mac-notice--${notice.kind}`}>{notice.text}</div>}
      {quote && <div role="group" aria-label="确认牧场购买" className="mac-notice mac-notice--warn">
        <span>购买 {quote.name}，最多花费 {displayNumber(quote.total)} 金币。</span>
        <div className="mac-subbar-group">
          <button type="button" className="mac-btn mac-btn--ghost" onClick={() => setQuote(undefined)}>取消</button>
          <button type="button" className="mac-btn mac-btn--primary" onClick={() => void purchase(quote)}>确认购买</button>
        </div>
      </div>}

      <div className="mac-table-wrap">
        <table className="mac-table">
          <thead><tr>{columns.map(([key, label]) => (
            <th key={label} aria-sort={key && sort?.column === key ? (sort.direction === -1 ? 'descending' : 'ascending') : undefined}>
              {key ? <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => toggle(key)}>{label}</button> : label}
            </th>
          ))}</tr></thead>
          <tbody>
            {pager.pageItems.map((row) => <tr key={rowKey(row)}>{isDecor(row) ? <>
              <td><input type="checkbox" className="mac-checkbox" aria-label={`选择${row.name.trim() ? row.name : `装饰 ${row.id} 第 ${(row.occurrence ?? 0) + 1} 行`}`} checked={selection.includes(rowKey(row))} disabled={row.active !== false || row.price <= 0 || loading || buying}
                onChange={(event) => {
                  setSelection(event.target.checked ? [...selection, rowKey(row)] : selection.filter(value => value !== rowKey(row)));
                  setQuote(undefined);
                }} /></td>
              <td style={{ whiteSpace: 'pre-wrap' }}>{row.name}</td><td>{displayNumber(row.price)} 金币</td><td>{displayNumber(row.experience)}</td>
              <td>{decorRatioText(row)}</td><td>{row.active === null ? '未同步' : shopDecorExpiry(row)}</td>
            </> : <>
              <td className="mono">{row.id}</td><td>{row.yellow && '黄钻 · '}{row.name}</td><td>Lv.{row.level}</td>
              <td>{displayNumber(row.price)} 金币</td><td>{displayNumber(row.sellPrice)}</td>
              <td>{hourlyText(row.moneyPerHour) || '—'}</td><td>{hourlyText(row.expPerHour) || '—'}</td>
              <td>{row.bookLabel}</td>
              <td><button type="button" aria-label={`购买${row.name}`} className="mac-btn mac-btn--primary mac-btn--sm" disabled={!validCount || loading || buying}
                onClick={() => setQuote({ name: `${row.name} × ${count}`, total: row.price * count, input: { kind: 'animal', id: row.id, count, maxUnitPrice: row.price } })}>购买</button></td>
            </>}</tr>)}
            {!pager.pageItems.length && <tr><td colSpan={columns.length} className="mac-empty-cell"><EmptyState title={loading ? '正在加载商店…' : '当前没有可显示的商品'} /></td></tr>}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
    </>
  );
}
