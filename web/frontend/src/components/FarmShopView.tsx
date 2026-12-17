import React, { useEffect, useMemo, useRef, useState } from 'react';
import { api, type FarmShopDecorRow, type FarmShopFishRow, type FarmShopSeedRow } from '../api';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';
import { useDesktopRowOrder } from './DesktopList';
import { shopDecorExpiry, shopDecorRatio } from '../utils/shopDecorCells';

export type FarmShopKind = 'seed' | 'fish' | 'decor';
type Row = FarmShopSeedRow | FarmShopFishRow | FarmShopDecorRow;
const emptyRows: Row[] = [];
type StockPurchase = Exclude<Parameters<typeof api.buyFarmShop>[1], { kind: 'decor' }>;

const landChoices = [
  { value: '0', label: '普通种子' }, { value: '1', label: '红土种子' }, { value: '2', label: '黑土种子' },
  { value: '3', label: '金土种子' }, { value: '4', label: '紫晶种子' }, { value: '5', label: '蓝晶种子' }, { value: '6', label: '黑晶种子' },
];

const numberFormat = new Intl.NumberFormat('zh-CN');
const fishDecimal = (value: number | null) => value === null ? '—' : value.toFixed(4);
const requests = { seed: api.farmShopSeeds, fish: api.farmShopFish, decor: api.farmShopDecor };
const columns = {
  seed: [['ordinal', '编号'], ['name', '种子名称'], ['level', '等级'], ['price', '购价'], ['seasons', '季'], ['score', '评估分值'], ['order', '订'], ['work', '加'], ['pastureFood', '牧场'], ['bookLabel', '图鉴']],
  fish: [['ordinal', '编号'], ['name', '鱼苗名称'], ['level', '等级'], ['score', '评估分值'], ['price', '购价'], ['moneyPerHour', '金钱/小时'], ['expPerHour', '经验/小时'], ['capacity', '占用容量']],
  decor: [['selected', '选定'], ['name', '装饰名称'], ['price', '购价'], ['experience', '经验'], ['score', '评估分值'], ['pricePerExperience', '金币/经验'], ['validTime', '我的有效期']],
} as const;

function sortValue(row: Row, key: string): string | number | boolean | null {
  if (key === 'selected') return '';
  if (key === 'validTime' && isDecor(row)) return shopDecorExpiry(row);
  if (key === 'score' && isDecor(row)) return `${row.score}%`;
  if (key === 'pricePerExperience' && isDecor(row)) return shopDecorRatio(row.pricePerExperience);
  if (key === 'level' && 'poolLevel' in row && row.poolLevel > 0) return row.poolLevel;
  if ('poolLevel' in row && (key === 'moneyPerHour' || key === 'expPerHour')) return fishDecimal(row[key]);
  return (row as unknown as Record<string, string | number | boolean | null>)[key] ?? null;
}

function unlockCost(quote: NonNullable<FarmShopFishRow['unlock']>): string {
  const cost = [`${numberFormat.format(quote.coins)} 金币`];
  if (quote.crystals) cost.push(`水晶 ${quote.crystals.split('|').map((entry) => entry.split(',').map(Number)).map(([id, count]) => `#${id} ×${count}`).join('、')}`);
  return cost.join('，');
}

function isDecor(row: Row): row is FarmShopDecorRow {
  return 'active' in row;
}

function rowKey(row: Row): string {
  return isDecor(row) ? `${row.id}/${row.occurrence ?? 0}` : String(row.id);
}

export function FarmShopView({ visible, active, id, kind, navigation, countText, setCountText }: {
  visible: boolean; active: boolean; id: number; kind: FarmShopKind; navigation: React.ReactNode;
  countText: string; setCountText: (value: string) => void;
}) {
  const [land, setLand] = useState('0');
  const [query, setQuery] = useState('');
  const [quantityItem, setQuantityItem] = useState<FarmShopSeedRow | FarmShopFishRow>();
  const [lists, setLists] = useState<Record<string, Row[]>>({});
  const [loading, setLoading] = useState(true);
  const [buying, setBuying] = useState(false);
  const [request, setRequest] = useState({ onlyEmpty: false });
  const [selected, setSelected] = useState<string[]>([]);
  const [notice, setNotice] = useState<{ text: string; kind: 'warn' | 'danger' | 'success' }>();
  const [decorationOrder, setDecorationOrder] = useState<FarmShopDecorRow[]>();
  const [fishUnlock, setFishUnlock] = useState<StockPurchase>();
  const [selectedIds, setSelectedIds] = useState<Record<string, number>>({});

  useEffect(() => {
    let active = true;
    setFishUnlock(undefined);
    setQuantityItem(undefined);
    requests[kind](id)
      .then((result) => {
        if (!active) return;
        const groups: Record<string, Row[]> = {};
        for (const row of result.rows) {
          const key = 'land' in row ? String(row.land) : kind;
          (groups[key] ??= []).push(row);
        }
        setLists(previous => {
          if (!request.onlyEmpty) return groups;
          const next = { ...previous };
          for (const [key, items] of Object.entries(groups)) {
            if (!previous[key]?.length) next[key] = items;
          }
          return next;
        });
        if (result.error) setNotice({ text: result.error, kind: 'warn' });
      })
      .catch((error) => { if (active) setNotice({ text: String(error), kind: 'danger' }); })
      .finally(() => { if (active) setLoading(false); });
    return () => { active = false; };
  }, [id, kind, request]);

  const categoryRows = lists[kind === 'seed' ? land : kind] ?? emptyRows;
  const needsRefill = kind === 'seed' ? landChoices.some(({ value }) => !lists[value]?.length) : !categoryRows.length;
  useEffect(() => {
    if (visible && active) return;
    setDecorationOrder(undefined);
    setFishUnlock(undefined);
    setQuantityItem(undefined);
  }, [visible, active]);

  const wasVisible = useRef(visible);
  useEffect(() => {
    if (!wasVisible.current && visible && needsRefill && !loading) {
      setLoading(true);
      setRequest({ onlyEmpty: true });
    }
    wasVisible.current = visible;
  }, [visible, needsRefill, loading]);
  const { rows: ordered, sort, toggle } = useDesktopRowOrder(categoryRows, id, categoryRows, rowKey,
    (row, key: string) => {
      const value = sortValue(row, key);
      if (typeof value === 'boolean') return value ? '1' : '';
      return String(value ?? '');
    }, land);
  const displayed = useMemo(() => {
    const term = query.trim().toLowerCase();
    return ordered.filter(row => `${row.id} ${row.name}`.toLowerCase().includes(term));
  }, [ordered, query]);
  const pager = usePagination(displayed, 20, `${id}|${kind}|${land}|${query}|${sort?.column}|${sort?.direction}`);
  const decorations = ordered.filter(isDecor).filter((row) => row.active === false);
  const selectedDecorations = decorations.filter((row) => selected.includes(rowKey(row)));
  const count = Number(countText);
  const numericDraft = /^\d{0,5}$/.test(countText);
  const validCount = /^\d{1,5}$/.test(countText) && count >= 1 && count <= 10_000;
  function boundedCount(value: number) {
    return Math.max(1, Math.min(10_000, value));
  }
  function stepCount(delta: number) {
    if (numericDraft) setCountText(String(boundedCount(count + delta)));
  }
  const selectionKey = kind === 'seed' ? land : kind;
  const selectedStock = categoryRows.find((row): row is FarmShopFishRow | FarmShopSeedRow => !isDecor(row) && row.id === selectedIds[selectionKey]);
  const selectedFish = selectedStock && 'poolLevel' in selectedStock ? selectedStock : undefined;
  const fishPurchase = selectedFish?.replacement ?? selectedFish;
  const fishQuote = selectedFish?.currency === 'coins' ? fishPurchase?.unlock : undefined;
  const quantityTarget = quantityItem && 'poolLevel' in quantityItem ? quantityItem.replacement ?? quantityItem : quantityItem;
  const purchaseTarget = fishPurchase ?? selectedStock;

  function stockLabel(row: FarmShopSeedRow | FarmShopFishRow) {
    return <label>
      <input type="radio" name={`farm-shop-${selectionKey}-${id}`} aria-label={`选择${row.name}`}
        checked={selectedIds[selectionKey] === row.id} disabled={loading || buying}
        onChange={() => {
          setSelectedIds(previous => ({ ...previous, [selectionKey]: row.id }));
          if (quantityItem) setQuantityItem(row);
          setFishUnlock(undefined);
          setNotice(undefined);
        }} />
      {row.name}
    </label>;
  }

  function chooseQuantity(item: FarmShopSeedRow | FarmShopFishRow) {
    setQuantityItem(item);
    setFishUnlock(undefined);
    setNotice(undefined);
  }

  function refresh() {
    setSelected([]);
    setQuantityItem(undefined);
    setDecorationOrder(undefined);
    setLoading(true);
    setRequest({ onlyEmpty: false });
  }

  function buyDecorations(rows: FarmShopDecorRow[]) {
    if (!rows.length) {
      refresh();
      return;
    }
    void purchase({ kind: 'decor', ids: rows.map(row => row.id), occurrences: rows.map(row => row.occurrence ?? 0),
      maxPrice: rows.reduce((sum, row) => sum + row.price, 0) });
  }

  async function purchase(input: Parameters<typeof api.buyFarmShop>[1]) {
    setBuying(true);
    setNotice(undefined);
    setDecorationOrder(undefined);
    setFishUnlock(undefined);
    try {
      const result = await api.buyFarmShop(id, input);
      if (input.kind === 'fish' && result.fishUnlock) {
        setFishUnlock({ ...input, confirmedUnlock: result.fishUnlock });
      } else {
        setNotice({ text: result.message, kind: result.ok ? 'success' : 'danger' });
      }
    } catch (error) {
      setNotice({ text: `购买结果未确认。${String(error)}`, kind: 'danger' });
    } finally {
      setBuying(false);
      if (input.kind === 'decor') {
        setSelected([]);
        refresh();
      }
    }
  }

  if (!active) return null;
  return (
    <>
      <div className="mac-subbar">
        <div className="mac-subbar-group">{navigation}</div>
        <div className="mac-subbar-group">
          <button type="button" className="mac-btn" disabled={loading || buying} onClick={() => { setNotice(undefined); refresh(); }}>刷新商店</button>
        </div>
      </div>

      {kind === 'seed' && <div style={{ overflowX: 'auto' }}><SegmentedControl ariaLabel="种子土地分类" options={landChoices} value={land} onChange={value => { setQuantityItem(undefined); setLand(value); }} /></div>}

      <div className="mac-subbar">
        <div className="mac-subbar-group">
          <SearchField value={query} onChange={setQuery} placeholder="搜索编号或商品名称…" style={{ width: 210, maxWidth: '100%' }} />
        </div>
        {kind !== 'decor' && (
          <div className="mac-subbar-group">
            {selectedFish && fishPurchase && <span>
              {selectedFish.replacement ? `原版购买规则会购入 ${fishPurchase.name}` : fishPurchase.name}
              {fishQuote && ` · 锁定时解锁需 ${unlockCost(fishQuote)}`}
            </span>}
            <button type="button" className="mac-btn mac-btn--primary" aria-label={purchaseTarget ? `购买${purchaseTarget.name}` : kind === 'seed' ? '购买种子' : '购买鱼苗'}
              disabled={loading || buying || !purchaseTarget || purchaseTarget.price <= 0}
              onClick={() => selectedStock && chooseQuantity(selectedStock)}>购买</button>
          </div>
        )}
        {kind === 'decor' && (
          <div className="mac-subbar-group">
            <button type="button" className="mac-btn" disabled={loading || buying || !!decorationOrder} onClick={() => setDecorationOrder(decorations)}>购买未购装饰</button>
            <button type="button" className="mac-btn mac-btn--primary" disabled={loading || buying || !!decorationOrder} onClick={() => buyDecorations(selectedDecorations)}>购买选中装饰</button>
          </div>
        )}
      </div>

      {notice && <div className={`mac-notice mac-notice--${notice.kind}`} role={notice.kind === 'danger' ? 'alert' : 'status'}>{notice.text}</div>}
      {quantityItem && quantityTarget && (
        <form className="mac-notice" aria-label="确认购买数量" onSubmit={event => {
          event.preventDefault();
          if (!validCount || buying || quantityTarget.price <= 0) return;
          setQuantityItem(undefined);
          void purchase({ kind: 'poolLevel' in quantityItem ? 'fish' : 'seed', id: quantityItem.id, count,
            currency: quantityItem.currency, maxUnitPrice: quantityTarget.price, confirmedUnlock: fishQuote });
        }}>
          <label>{quantityTarget.name} · 购买数量{' '}
            <input className="mac-input mac-input--num" type="text" inputMode="numeric" maxLength={5} autoFocus
              role="spinbutton" aria-valuemin={1} aria-valuemax={10000} aria-valuenow={validCount ? count : undefined}
              aria-invalid={!validCount} value={countText} onChange={event => {
                if (/^\d{0,5}$/.test(event.target.value)) setCountText(event.target.value);
              }} onBlur={() => {
                if (numericDraft && !validCount) setCountText(String(boundedCount(count)));
              }}
              onKeyDown={event => {
                if (event.key === 'ArrowUp' || event.key === 'ArrowDown') {
                  event.preventDefault();
                  stepCount(event.key === 'ArrowUp' ? 1 : -1);
                }
              }} />
          </label>
          <button type="button" className="mac-btn" aria-label="减少购买数量" disabled={!validCount || count <= 1} onClick={() => stepCount(-1)}>−</button>
          <button type="button" className="mac-btn" aria-label="增加购买数量" disabled={!validCount || count >= 10000} onClick={() => stepCount(1)}>+</button>
          {validCount && <span>{numberFormat.format(quantityTarget.price * count)} {quantityItem.currency === 'coins' ? '金币' : '点券'}</span>}
          <button type="button" className="mac-btn" onClick={() => setQuantityItem(undefined)}>取消</button>
          <button type="submit" className="mac-btn mac-btn--primary" disabled={!validCount || buying || quantityTarget.price <= 0}>确定</button>
        </form>
      )}
      {fishUnlock?.confirmedUnlock && (
        <div className="mac-notice mac-notice--warn" role="group" aria-label="确认解锁鱼苗">
          <span>
            解锁 {fishPurchase?.name ?? `鱼苗 #${fishUnlock.id}`} 后购买 {fishUnlock.count} 个。
            目录解锁费用 {unlockCost(fishUnlock.confirmedUnlock)}。
          </span>
          <div className="mac-subbar-group">
            <button type="button" className="mac-btn mac-btn--ghost" onClick={() => setFishUnlock(undefined)}>取消</button>
            <button type="button" className="mac-btn mac-btn--primary" disabled={buying} onClick={() => void purchase(fishUnlock)}>解锁并购买</button>
          </div>
        </div>
      )}
      {decorationOrder && (
        <div className="mac-notice mac-notice--warn" role="group" aria-label="确认装饰购买">
          <span>确定要大量购买吗？</span>
          <div className="mac-subbar-group">
            <button type="button" className="mac-btn mac-btn--ghost" onClick={() => setDecorationOrder(undefined)}>取消</button>
            <button type="button" className="mac-btn mac-btn--primary" onClick={() => {
              setSelected(decorationOrder.map(rowKey));
              buyDecorations(decorationOrder);
            }}>确认购买</button>
          </div>
        </div>
      )}

      <div className="mac-table-wrap">
        <table className="mac-table">
          <thead>
            <tr>
              {columns[kind].map(([key, label]) => (
                <th key={label} aria-sort={key && sort?.column === key ? (sort.direction === -1 ? 'descending' : 'ascending') : undefined}>
                  {key ? <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" onClick={() => toggle(key)}>{label}</button> : label}
                </th>
              ))}
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((row) => (
              <tr key={rowKey(row)}>
                {isDecor(row) ? (
                  <>
                    <td><input type="checkbox" aria-label={`选择${row.name}`} checked={selected.includes(rowKey(row))} disabled={row.active !== false || loading || buying}
                      onChange={(event) => { setSelected(event.target.checked ? [...selected, rowKey(row)] : selected.filter(key => key !== rowKey(row))); setDecorationOrder(undefined); }} /></td>
                    <td>{row.name}</td><td>{numberFormat.format(row.price)} 金币</td><td>{row.experience}</td><td>{row.score}%</td><td>{shopDecorRatio(row.pricePerExperience)}</td>
                    <td>{row.active === null ? '未同步' : shopDecorExpiry(row)}</td>
                  </>
                ) : 'poolLevel' in row ? (
                  <>
                    <td className="mono" title={`鱼苗编号 ${row.id}`}>{row.ordinal}</td>
                    <td>{stockLabel(row)}</td>
                    <td>{row.poolLevel > 0 ? row.poolLevel : row.level}</td>
                    <td>{row.score}</td>
                    <td>{row.price}</td>
                    <td>{fishDecimal(row.moneyPerHour)}</td><td>{fishDecimal(row.expPerHour)}</td><td>{row.capacity}</td>
                  </>
                ) : (
                  <>
                    <td className="mono" title={`种子编号 ${row.id}`}>{row.ordinal}</td><td>{stockLabel(row)}</td>
                    <td>{row.level}</td><td>{row.price}</td>
                    <td>{row.seasons}</td><td>{row.score}</td><td>{row.order ? '√' : ''}</td><td>{row.work ? '√' : ''}</td><td>{row.pastureFood ? '√' : ''}</td><td>{row.bookLabel}</td>
                  </>
                )}
              </tr>
            ))}
            {!pager.pageItems.length && (
              <tr><td colSpan={columns[kind].length} className="mac-empty-cell"><EmptyState title={loading ? '正在加载商店…' : '当前没有可显示的商品'} /></td></tr>
            )}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
    </>
  );
}
