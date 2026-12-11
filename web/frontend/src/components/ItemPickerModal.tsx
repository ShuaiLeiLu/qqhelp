import React, { useEffect, useState } from 'react';
import { api, type EssenceSeedStockRow, type FishStockChoice, type StallPurchaseFruit } from '../api';
import { IconX } from './Icons';
import { SearchField, TablePager, usePagination } from './MacControls';

interface ItemPickerModalProps {
  open: boolean;
  kind: 'crops' | 'animals' | 'fishes';
  title: string;
  currentValue: string;
  onSelect: (pickedText: string) => void;
  onClose: () => void;
  single?: boolean;
  essenceAccountId?: number;
  fishStockAccountId?: number;
  stallAccountId?: number;
  ranchSaleAccountId?: number;
  ranchSaleKind?: 'product' | 'cub';
  ranchSaleOnlyInStock?: boolean;
  farmSaleAccountId?: number;
  farmSaleKind?: 'fruit' | 'seed';
  farmSaleOnlyInStock?: boolean;
  stockHouse?: 'wo' | 'pe';
}

type PickerItem = Pick<EssenceSeedStockRow, 'id' | 'name' | 'level'> & Partial<Omit<EssenceSeedStockRow, 'quantity'>>
  & Partial<Pick<StallPurchaseFruit, 'quantity' | 'order' | 'work'>> & Partial<FishStockChoice>
  & { extra?: string; bulkSaleBlocked?: boolean; rowKey?: string };

const stallColumns = [['selected', '选定'], ['id', '编号'], ['name', '果实名称'], ['level', '等级'],
  ['order', '订单'], ['work', '加工'], ['quantity', '库存']] as const;
const fishColumns = [['selected', '选定'], ['id', '编号'], ['name', '鱼苗名称'], ['source', '来源'], ['level', '等级'],
  ['maturitySeconds', '成熟（小时）'], ['price', '购价'], ['sellPrice', '卖价'], ['score', '评估分值'],
  ['moneyPerHour', '金钱/小时'], ['expPerHour', '经验/小时'], ['capacity', '占用容量']] as const;
type PickerSort = typeof stallColumns[number][0] | typeof fishColumns[number][0];

function pickerItemKey(item: PickerItem): string {
  if (item.source === 'bag' && item.bagIndex !== undefined) return `bag:${item.bagIndex}:${item.id}`;
  return item.source ? `${item.source}:${item.id}` : String(item.id);
}

export function ItemPickerModal({
  open,
  kind,
  title,
  currentValue,
  onSelect,
  onClose,
  single = false,
  essenceAccountId,
  fishStockAccountId,
  stallAccountId,
  ranchSaleAccountId,
  ranchSaleKind,
  ranchSaleOnlyInStock = false,
  farmSaleAccountId,
  farmSaleKind = 'fruit',
  farmSaleOnlyInStock = false,
  stockHouse,
}: ItemPickerModalProps) {
  const [q, setQ] = useState('');
  const [items, setItems] = useState<PickerItem[]>([]);
  const [total, setTotal] = useState(0);
  const [selected, setSelected] = useState<Set<string>>(new Set());
  const [message, setMessage] = useState('');
  const [sort, setSort] = useState<{ key: PickerSort; direction: 1 | -1 }>();
  const fromBag = essenceAccountId !== undefined;
  const fromFish = fishStockAccountId !== undefined;
  const fromStall = stallAccountId !== undefined;
  const fromRanchSale = ranchSaleAccountId !== undefined;
  const fromFarmSale = farmSaleAccountId !== undefined;
  const fromSale = fromFarmSale || fromRanchSale;
  const accountList = fromBag || fromStall || fromSale || fromFish;
  const query = accountList ? '' : q;

  useEffect(() => {
    if (!open) return;
    const init = new Set(
      String(currentValue || '')
        .split(/[/,，、;\s|]+/)
        .map((s) => s.trim())
        .filter(Boolean),
    );
    setSelected(init);
    setQ('');
    setSort(undefined);
  }, [open, currentValue, fishStockAccountId]);

  useEffect(() => {
    if (!open) return;
    let alive = true;
    if (accountList) {
      setItems([]);
      setTotal(0);
    }
    const source = fromFish ? '放养鱼苗' : fromBag ? '种子背包' : fromStall ? '小摊买入候选'
      : fromFarmSale ? (farmSaleKind === 'seed' ? '三星种子' : '农场售出候选')
        : ranchSaleKind === 'cub' ? '三星幼崽' : '牧场售出候选';
    setMessage(accountList ? `正在读取${source}…` : '');
    const t = window.setTimeout(() => {
      const request = essenceAccountId !== undefined ? api.seedEssenceInventory(essenceAccountId)
        : fishStockAccountId !== undefined ? api.fishStockChoices(fishStockAccountId)
          : stallAccountId !== undefined ? api.stallPurchaseFruits(stallAccountId)
            : farmSaleAccountId !== undefined ? api.farmSaleOptions(farmSaleAccountId, farmSaleKind, farmSaleOnlyInStock)
              : ranchSaleAccountId !== undefined ? (ranchSaleKind === 'cub' ? api.mcCubSaleOptions : api.ranchSaleOptions)(ranchSaleAccountId, ranchSaleOnlyInStock) : undefined;
      if (request) {
        void request.then((result) => {
          if (!alive) return;
          setItems(result.rows);
          setTotal(result.rows.length);
          setMessage(result.error ?? (result.rows.length ? '' : `暂无可选的${source}`));
          if (fromFish) setSelected((previous) => {
            const row = result.rows.find((item) => previous.has(String(item.id)));
            return row ? new Set([pickerItemKey(row)]) : previous;
          });
        }).catch(() => { if (alive) setMessage(`读取${source}失败`); });
        return;
      }
      void api.gamedataList(kind, query, 5000, stockHouse).then((r) => {
        if (!alive) return;
        setItems(r.items);
        setTotal(r.total);
      }).catch(() => { /* ignore */ });
    }, 150);
    return () => {
      alive = false;
      window.clearTimeout(t);
    };
  }, [open, kind, query, accountList, fromBag, fromFish, fromStall, fromFarmSale, essenceAccountId, fishStockAccountId, stallAccountId, ranchSaleAccountId, ranchSaleKind, ranchSaleOnlyInStock, farmSaleAccountId, farmSaleKind, farmSaleOnlyInStock, stockHouse]);

  const matchNames = !fromFish && !fromFarmSale;
  const isSelected = (item: PickerItem, selection = selected) => selection.has(pickerItemKey(item))
    || (matchNames && selection.has(item.name));
  const selectedText = [...selected].map((token) => fromFish ? token.split(':').at(-1) : token).join('/');
  const sortableColumns = fromFish ? fishColumns : fromStall ? stallColumns : undefined;
  const filter = q.trim().toLowerCase();
  const visibleItems = accountList && filter ? items.filter(({ name, id }) => name.toLowerCase().includes(filter) || String(id).includes(filter)) : items;
  const sortedItems = sortableColumns && sort ? [...visibleItems].sort((left, right) => {
    const a = sort.key === 'selected' ? isSelected(left) : left[sort.key];
    const b = sort.key === 'selected' ? isSelected(right) : right[sort.key];
    if (a == null || b == null) return Number(a == null) - Number(b == null);
    const comparison = typeof a === 'string' && typeof b === 'string' ? a.localeCompare(b, 'zh-CN') : Number(a) - Number(b);
    return comparison * sort.direction;
  }) : visibleItems;
  const pager = usePagination(sortedItems, 20, `${kind}|${q}|${open ? 1 : 0}|${sort?.key ?? ''}|${sort?.direction ?? ''}`);

  if (!open) return null;

  const toggle = (item: PickerItem) => {
    if (fromFarmSale && item.bulkSaleBlocked && !isSelected(item)) return;
    const token = pickerItemKey(item);
    setSelected((prev) => {
      const next = new Set(prev);
      if (isSelected(item, prev)) {
        next.delete(token);
        if (matchNames) next.delete(item.name);
      } else if (single) return new Set([token]);
      else next.add(token);
      return next;
    });
  };

  const selectAvailable = (mode: 'all' | 'invert' | 'none') => {
    setSelected((prev) => {
      const next = new Set(prev);
      const candidates = fromFarmSale && mode === 'all' ? [...items].reverse() : items;
      for (const item of candidates) {
        if (fromFarmSale && mode === 'all' && (item.bulkSaleBlocked || isSelected(item, prev))) continue;
        const id = String(item.id);
        if (matchNames) next.delete(item.name);
        if (mode === 'none' || (mode === 'invert' && isSelected(item, prev))) next.delete(id);
        else next.add(id);
      }
      return next;
    });
  };

  return (
    <div
      role="dialog"
      aria-modal="true"
      aria-label={title}
      onClick={onClose}
      style={{
        position: 'fixed',
        inset: 0,
        zIndex: 85,
        background: 'rgba(15, 23, 42, 0.45)',
        backdropFilter: 'blur(4px)',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        padding: 20,
      }}
    >
      <div
        className="mac-card"
        onClick={(e) => e.stopPropagation()}
        style={{
          width: fromFish ? 'min(1060px, 94vw)' : fromBag ? 'min(960px, 94vw)' : 'min(680px, 94vw)',
          maxHeight: '82vh',
          display: 'flex',
          flexDirection: 'column',
          overflow: 'hidden',
          padding: 0,
        }}
      >
        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            padding: '12px 16px',
            borderBottom: '1px solid var(--border-hairline)',
          }}
        >
          <div>
            <div style={{ fontWeight: 600, fontSize: 14.5 }}>{title}</div>
            <div style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>
              {fromFish ? '放养候选' : fromBag ? '背包候选' : fromStall ? '小摊买入候选' : fromSale ? '售出候选' : '全量图鉴'} {total} 项 · 已勾选 {selected.size} 项
            </div>
          </div>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--icon" onClick={onClose} aria-label="关闭">
            <IconX size={14} />
          </button>
        </div>

        <div style={{ padding: '10px 16px', borderBottom: '1px solid var(--border-hairline)', display: 'flex', gap: 8, flexWrap: 'wrap' }}>
          <SearchField value={q} onChange={setQ}
            placeholder={kind === 'crops' ? '搜索作物名称或编号…' : kind === 'fishes' ? '搜索鱼苗名称或编号…' : '搜索动物名称或编号…'}
            style={{ flex: 1 }} />
          {(fromStall || fromSale) && <>
            <button type="button" className="mac-btn mac-btn--sm" disabled={fromSale ? !items.some(item => !isSelected(item)) : !items.length} onClick={() => selectAvailable('all')}>{fromSale ? '全部售出' : '全选'}</button>
            {fromStall && <button type="button" className="mac-btn mac-btn--sm" disabled={!items.length} onClick={() => selectAvailable('invert')}>反选</button>}
            {fromSale && <button type="button" className="mac-btn mac-btn--sm" disabled={!items.some(item => isSelected(item))} onClick={() => selectAvailable('none')}>全部保留</button>}
          </>}
          {!fromFarmSale && <button type="button" className="mac-btn mac-btn--sm" onClick={() => setSelected(new Set())}>
            清空已选
          </button>}
        </div>

        <div style={{ overflow: 'auto', flex: 1, padding: '8px 16px' }}>
          {message && <p role="status">{message}</p>}
          <table className="mac-table mac-table--compact" style={{ tableLayout: sortableColumns ? 'auto' : 'fixed', minWidth: fromFish ? 880 : fromBag ? 700 : fromStall ? 480 : undefined }}>
            <thead>
              <tr>{sortableColumns ? sortableColumns.map(([key, label]) => (
                <th key={key} scope="col" aria-sort={sort?.key === key ? sort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ whiteSpace: 'nowrap' }}
                    onClick={() => setSort((prev) => ({ key, direction: prev?.key === key && prev.direction === 1 ? -1 : 1 }))}>
                    {label}{sort?.key === key && <span aria-hidden="true"> {sort.direction === 1 ? '↑' : '↓'}</span>}
                  </button>
                </th>
              )) : <>
                <th style={{ width: fromBag ? '7%' : '12%' }}>选择</th>
                <th style={{ width: fromBag ? '9%' : '16%' }}>编号</th>
                <th style={{ width: fromBag ? '20%' : '38%' }}>名称</th>
                <th style={{ width: fromBag ? '8%' : '14%' }}>等级</th>
                {fromBag ? <>
                  <th>数量</th><th>种植锁</th><th>卖出锁</th><th>季数</th><th>总成熟（小时）</th><th>图鉴</th>
                </> : <th style={{ width: '20%' }}>属性</th>}
              </>}</tr>
            </thead>
            <tbody>
              {pager.pageItems.map((it) => {
                const checked = isSelected(it);
                const cannotAdd = fromFarmSale && it.bulkSaleBlocked && !checked;
                const source = it.source === 'bag' ? '背包' : '商店';
                return (
                  <tr key={it.rowKey ?? pickerItemKey(it)} onClick={() => toggle(it)} style={{ cursor: cannotAdd ? 'default' : 'pointer' }}>
                    <td>
                      <input type="checkbox" aria-label={`选定${it.name}${fromFish ? `（${source}）` : ''}`} checked={checked} disabled={cannotAdd} onChange={() => toggle(it)} onClick={(e) => e.stopPropagation()} />
                    </td>
                    <td className="mono">{it.id}</td>
                    <td style={{ fontWeight: 500 }}>{it.name}</td>
                    {fromFish ? <>
                      <td>{it.source === 'bag' ? `${source} ×${it.quantity}` : source}</td>
                      <td className="tabular">{it.requiresPool ? '鱼池' : '农场'} Lv.{it.level}</td>
                      <td>{it.maturitySeconds == null ? '—' : (it.maturitySeconds / 3600).toFixed(2)}</td>
                      <td>{it.price} {it.currency === 'coupons' ? '点券' : '金币'}</td>
                      <td>{it.sellPrice}</td><td>{it.score}</td>
                      <td>{it.moneyPerHour?.toFixed(4) ?? '—'}</td><td>{it.expPerHour?.toFixed(4) ?? '—'}</td><td>{it.capacity}</td>
                    </> : <td className="tabular">Lv.{it.level}</td>}
                    {!fromFish && (fromBag ? <>
                      <td>{it.quantity}</td><td>{it.plantLocked ? '已锁' : '—'}</td><td>{it.saleLocked ? '已锁' : '—'}</td>
                      <td>{it.seasons ?? '—'}</td><td>{it.growSeconds == null ? '—' : (it.growSeconds / 3600).toFixed(1)}</td>
                      <td>{it.bookStars == null ? '—' : it.bookStars === 0 ? '已点亮' : `${it.bookStars} 星`}</td>
                    </> : fromStall ? <>
                      <td>{it.order ? '是' : '—'}</td><td>{it.work ? '是' : '—'}</td><td>{it.quantity ?? '未知'}</td>
                    </> : <td style={{ color: 'var(--text-tertiary)' }}>{it.extra}</td>)}
                  </tr>
                );
              })}
            </tbody>
          </table>
          <TablePager pagination={pager} compact />
        </div>

        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            padding: '10px 16px',
            borderTop: '1px solid var(--border-hairline)',
          }}
        >
          <span style={{ fontSize: 12, color: 'var(--text-tertiary)', overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'nowrap', maxWidth: '65%' }}>
            预览：{selectedText || '未选择'}
          </span>
          <div style={{ display: 'flex', gap: 8 }}>
            <button type="button" className="mac-btn mac-btn--sm" onClick={onClose}>取消</button>
            <button
              type="button"
              className="mac-btn mac-btn--primary mac-btn--sm"
              onClick={() => {
                onSelect(selectedText);
                onClose();
              }}
            >
              确认写入
            </button>
          </div>
        </div>
      </div>
    </div>
  );
}
