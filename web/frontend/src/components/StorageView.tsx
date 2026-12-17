import React, { useCallback, useEffect, useMemo, useState, useSyncExternalStore } from 'react';
import { api, type StorageItem } from '../api';
import { IconArchive, IconRefresh } from './Icons';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';
import { ConfirmDialog } from './ConfirmDialog';
import { compareDesktopListValues } from '../utils/desktopListSort';
import { formatExactNumber } from '../utils/format';

interface StorageViewProps {
  id: number;
  domain: StorageDomain;
  window: StorageWindow;
  embedded?: boolean;
  onOpenLockConfig?: () => void;
}

type StorageDomain = 'NC' | 'MC';
type StorageTab = 'crop' | 'fish' | 'made' | 'stone' | 'product';
type FruitUse = 'order' | 'work' | 'pasture';
type SortKey = 'selected' | 'level' | 'num' | 'price' | 'name' | 'state' | 'depth' | 'area' | FruitUse;
type StorageSort = { key?: SortKey; direction: 1 | -1 };

interface StoragePane {
  rows: StorageItem[];
  sort?: StorageSort;
  selected: ReadonlySet<string>;
  loading: boolean;
  busy: boolean;
  message: string;
}

const EMPTY_PANE: StoragePane = { rows: [], selected: new Set(), loading: false, busy: false, message: '' };
const STORAGE_TABS: Record<StorageDomain, readonly StorageTab[]> = {
  NC: ['crop', 'fish', 'made', 'stone'],
  MC: ['product'],
};

function createStorageWindow(tab: StorageTab) {
  let state: { tab: StorageTab; panes: Partial<Record<StorageTab, StoragePane>> } = { tab, panes: {} };
  let current = true;
  const listeners = new Set<() => void>();
  const notify = () => listeners.forEach((listener) => listener());
  return {
    snapshot: () => state,
    isCurrent: () => current,
    expire() {
      current = false;
      state = { tab, panes: {} };
    },
    subscribe(listener: () => void) {
      listeners.add(listener);
      return () => { listeners.delete(listener); };
    },
    select(next: StorageTab) {
      if (!current) return;
      state = { ...state, tab: next };
      notify();
    },
    update(target: StorageTab, updatePane: (pane: StoragePane) => StoragePane) {
      if (!current) return;
      state = { ...state, panes: { ...state.panes, [target]: updatePane(state.panes[target] ?? EMPTY_PANE) } };
      notify();
    },
  };
}

type StorageWindow = ReturnType<typeof createStorageWindow>;

export function createStorageWindows() {
  const accounts = new Map<number, { revision: number; windows: Record<StorageDomain, StorageWindow> }>();
  const discard = (id: number) => {
    const account = accounts.get(id);
    if (!account) return;
    for (const storageWindow of Object.values(account.windows)) storageWindow.expire();
    accounts.delete(id);
  };
  return {
    get(id: number, revision: number, domain: StorageDomain): StorageWindow {
      let account = accounts.get(id);
      if (!account || account.revision !== revision) {
        discard(id);
        account = { revision, windows: { NC: createStorageWindow('crop'), MC: createStorageWindow('product') } };
        accounts.set(id, account);
      }
      return account.windows[domain];
    },
    discard,
    retain(loggedInIds: ReadonlySet<number>) {
      for (const id of accounts.keys()) if (!loggedInIds.has(id)) discard(id);
    },
  };
}

export type StorageWindows = ReturnType<typeof createStorageWindows>;

const TABS: Record<StorageTab, string> = {
  crop: '农场作物',
  fish: '成鱼',
  made: '加工坊成品',
  stone: '深海探险矿石',
  product: '牧场副产品',
};

const storageRowKey = ({ id, buyway, ranchRow, occurrence }: Pick<StorageItem, 'id' | 'buyway' | 'ranchRow' | 'occurrence'>) =>
  (ranchRow ?? occurrence) === undefined ? `${buyway ?? 0}:${id}` : `${buyway ?? 0}:${id}:${ranchRow ?? occurrence}`;
const SELECTION_LABELS = { crop: '果实', fish: '成鱼', made: '成品', product: '副产品' };
const SALE_PROMPTS = {
  crop: '您确定要出售仓库中的作物吗(锁定的无法卖出)？',
  fish: '您确定要出售仓库中的成鱼吗？',
  made: '您确定要出售仓库中的加工坊成品吗？',
  product: '您确定要出售仓库中的副产品吗？',
};
type StorageColumn = { key: SortKey; label: string; width: string; title?: string };
const SELECTED: StorageColumn = { key: 'selected', label: '选定', width: '8%' };
const LEVEL: StorageColumn = { key: 'level', label: '等级', width: '11%' };
const QUANTITY: StorageColumn = { key: 'num', label: '数量', width: '15%' };
const PRICE: StorageColumn = { key: 'price', label: '售价', width: '15%' };
const LOCK: StorageColumn = { key: 'state', label: '锁', width: '10%' };
const COLUMNS: Record<StorageTab, StorageColumn[]> = {
  crop: [SELECTED, { key: 'name', label: '果实名称', width: '23%' }, LOCK, LEVEL, PRICE, QUANTITY,
    { key: 'order', label: '订', width: '6%', title: '订单原料' },
    { key: 'work', label: '加', width: '6%', title: '加工原料' },
    { key: 'pasture', label: '牧场', width: '6%', title: '牧场饲料' }],
  product: [SELECTED, { key: 'name', label: '动物名称', width: '41%' }, LOCK, LEVEL, QUANTITY, PRICE],
  fish: [SELECTED, { key: 'name', label: '鱼苗名称', width: '41%' }, LEVEL, LOCK, PRICE, QUANTITY],
  made: [SELECTED, { key: 'name', label: '成品名称', width: '51%' }, LEVEL, QUANTITY, PRICE],
  stone: [{ key: 'name', label: '矿石名称', width: '32%' }, { ...QUANTITY, width: '18%' },
    { key: 'depth', label: '所需深度', width: '18%' }, { key: 'area', label: '产出海域', width: '32%' }],
};

export function StorageView({ id, domain, window: storageWindow, embedded, onOpenLockConfig }: StorageViewProps) {
  const { tab, panes } = useSyncExternalStore(storageWindow.subscribe, storageWindow.snapshot);
  const { rows, sort, selected, loading, busy: selectionBusy, message: msg } = panes[tab] ?? EMPTY_PANE;
  const [search, setSearch] = useState('');
  const [confirmState, setConfirmState] = useState<{
    title: string;
    message: string;
    detail?: string;
    onConfirm: () => void;
  } | null>(null);
  const selectionTab = tab === 'stone' ? undefined : tab;
  const columns = COLUMNS[tab];

  const load = useCallback(async (target: StorageTab, refresh = false, notice = '') => {
    if (!storageWindow.isCurrent() || storageWindow.snapshot().panes[target]?.loading) return;
    storageWindow.update(target, (pane) => ({ ...pane, loading: true }));
    try {
      const result = await api.storage(id, target, refresh);
      storageWindow.update(target, (pane) => ({
        ...pane,
        rows: result.items,
        selected: EMPTY_PANE.selected,
        sort: pane.sort && { direction: pane.sort.direction },
        loading: false,
        message: [notice, result.error].filter(Boolean).join('。'),
      }));
    } catch (e) {
      storageWindow.update(target, (pane) => ({ ...pane, loading: false, message: [notice, String(e)].filter(Boolean).join('。') }));
    }
  }, [id, storageWindow]);

  useEffect(() => {
    for (const target of STORAGE_TABS[domain]) {
      const pane = storageWindow.snapshot().panes[target];
      if (!pane?.rows.length && !pane?.busy) void load(target);
    }
  }, [domain, load, storageWindow]);

  const toggleSort = (key: SortKey) => {
    storageWindow.update(tab, (pane) => {
      const direction = pane.sort?.direction === -1 ? 1 : -1;
      // The first column compares the list item's empty caption. Its checkbox is a separate state.
      if (key === 'selected') return { ...pane, sort: { key, direction } };
      const sorted = [...pane.rows].sort((a, b) => {
        if (key === 'name' || key === 'area') return direction * compareDesktopListValues(a[key] ?? '', b[key] ?? '');
        if (key === 'state') return (Number(a.state === '已锁定') - Number(b.state === '已锁定')) * direction;
        return (Number(a[key] ?? 0) - Number(b[key] ?? 0)) * direction;
      });
      return { ...pane, rows: sorted, sort: { key, direction } };
    });
  };

  const filtered = useMemo(() => {
    const q = search.trim();
    return q
      ? rows.filter(
          (r) =>
            r.name.includes(q) ||
            String(r.id).includes(q) ||
            String(r.level ?? '').includes(q) ||
            r.depth?.includes(q) || r.area?.includes(q) ||
            (r.desc ?? '').includes(q),
        )
      : rows;
  }, [rows, search]);

  const selectedRows = selectionTab ? rows.filter((row) => selected.has(storageRowKey(row))) : [];
  // Each warehouse sign-extends the low 32 bits of each price × quantity before summing.
  const selectionTotal = selectedRows.reduce((total, row) => total + BigInt(Math.imul(row.price, row.num)), 0n).toString();
  const rowLabel = (row: StorageItem) => `${row.name}${row.buyway ? '（购入）' : ''}`;

  const setSelected = (selection: (current: ReadonlySet<string>) => ReadonlySet<string>) => {
    storageWindow.update(tab, (pane) => ({ ...pane, selected: selection(pane.selected) }));
  };
  const chooseRow = (key: string, checked: boolean) => setSelected((current) => {
    const next = new Set(current);
    if (checked) next.add(key);
    else next.delete(key);
    return next;
  });
  const renderCell = (item: StorageItem, { key, title }: StorageColumn) => {
    switch (key) {
      case 'selected': return <input type="checkbox" className="mac-checkbox" aria-label={`选择 ${rowLabel(item)}`}
        disabled={loading || selectionBusy} checked={selected.has(storageRowKey(item))}
        onChange={(event) => chooseRow(storageRowKey(item), event.target.checked)} />;
      case 'name': return <span style={{ fontWeight: 500 }} title={`${rowLabel(item)} · #${item.id}${item.desc ? ` · ${item.desc}` : ''}`}>
        {rowLabel(item)}
      </span>;
      case 'level': return <span className="tabular">{item.level ?? 0}</span>;
      case 'num':
      case 'price': return <span className="tabular">{tab === 'product' ? item[key] : formatExactNumber(item[key])}</span>;
      case 'state': return <><span aria-hidden="true">{item.state === '已锁定' ? '√' : ''}</span><span className="sr-only">{item.state}</span></>;
      case 'depth': return <span className="tabular">{item.depth}</span>;
      case 'area': return <span className="tabular" style={{ whiteSpace: 'pre' }}>{item.area}</span>;
      default: return item[key] && <span aria-label={title}>✓</span>;
    }
  };
  const canSellSelection = !!selectionTab && (selectionTab !== 'product' || selectedRows.length > 0);
  const executeSelectionAction = async (
    action: 'lock' | 'sell' | 'all',
    targetTab: Exclude<StorageTab, 'stone'>,
    fullRanchSelection: boolean,
  ) => {
    storageWindow.update(targetTab, (pane) => ({ ...pane, busy: true }));
    try {
      const items = action === 'all' ? undefined : selectedRows.map(({ id, num, buyway, ranchRow, occurrence, state }) => ({
        id, num, buyway, ranchRow, occurrence,
        ...(action === 'lock' && targetTab === 'product' && { displayLocked: state === '已锁定' }),
      }));
      if (action === 'lock' && targetTab !== 'made') {
        const result = await api.toggleStorageSelection(id, targetTab, items ?? []);
        const changes = new Map(result.changes?.map((row) => [storageRowKey(row), row.locked]));
        storageWindow.update(targetTab, (pane) => ({
          ...pane,
          rows: pane.rows.map((row) => {
            const locked = changes.get(storageRowKey(row));
            return locked === undefined ? row : { ...row, state: locked ? '已锁定' : '可出售' };
          }),
          message: result.message,
        }));
      } else {
        const result = await api.sellStorage(id, targetTab, items, fullRanchSelection);
        storageWindow.update(targetTab, (pane) => ({
          ...pane,
          rows: result.items ?? pane.rows,
          selected: result.items || targetTab === 'made' ? EMPTY_PANE.selected : pane.selected,
          sort: result.items && pane.sort ? { direction: pane.sort.direction } : pane.sort,
          message: result.message,
        }));
      }
    } catch (e) {
      storageWindow.update(targetTab, (pane) => ({ ...pane, message: String(e) }));
    } finally {
      storageWindow.update(targetTab, (pane) => ({ ...pane, busy: false }));
    }
  };

  const runSelectionAction = (action: 'lock' | 'sell' | 'all') => {
    if (!storageWindow.isCurrent() || !selectionTab || selectionBusy || loading) return;
    if ((action === 'sell' && !canSellSelection) || (action === 'lock' && !selectedRows.length)) return;
    if (action === 'lock' && selectionTab === 'made') return;
    const fullRanchSelection = action === 'sell' && selectionTab === 'product' && selectedRows.length > 1 && selectedRows.length === rows.length;
    if (action === 'all' || fullRanchSelection) {
      setConfirmState({
        title: '出售全部牧场副产品',
        message: '您确定要出售仓库中的全部副产品吗？',
        detail: '出售后不可撤销，请确认需要清空全部未锁定副产品。',
        onConfirm: () => {
          setConfirmState(null);
          void executeSelectionAction(action, selectionTab, fullRanchSelection);
        },
      });
      return;
    }
    if (action === 'sell') {
      setConfirmState({
        title: '出售仓库物品',
        message: SALE_PROMPTS[selectionTab],
        detail: '出售后不可撤销。',
        onConfirm: () => {
          setConfirmState(null);
          void executeSelectionAction(action, selectionTab, false);
        },
      });
      return;
    }
    void executeSelectionAction(action, selectionTab, false);
  };

  const pager = usePagination(filtered, 20, `${id}|${domain}|${tab}|${search}|${sort?.key}|${sort?.direction}`);

  const tabOptions = STORAGE_TABS[domain]
    .map((value) => ({ value, label: TABS[value], badge: value === tab && rows.length ? rows.length : undefined }));

  return (
    <div className={embedded ? 'mac-embedded-stack' : 'mac-stage-scroll'}>
      <div className="mac-subbar">
        <SegmentedControl
          value={tab}
          onChange={storageWindow.select}
          options={tabOptions}
        />

        <div className="mac-subbar-group">
          <SearchField
            value={search}
            onChange={setSearch}
            placeholder={`搜索${TABS[tab]}名称、等级或编号…`}
            style={{ width: 210, maxWidth: '100%' }}
          />
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            onClick={() => void load(tab, true)}
            disabled={loading || selectionBusy}
          >
            <IconRefresh size={12} />
            <span>{loading ? '同步中…' : '刷新'}</span>
          </button>
          {(tab === 'crop' || tab === 'fish') && (
            <>
              {onOpenLockConfig && (
                <button
                  type="button"
                  className="mac-btn mac-btn--sm"
                  disabled={loading || selectionBusy}
                  onClick={onOpenLockConfig}
                >
                  分类锁定设置
                </button>
              )}
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                disabled={loading || selectionBusy}
                onClick={async () => {
                  if (!storageWindow.isCurrent()) return;
                  storageWindow.update(tab, (pane) => ({ ...pane, busy: true }));
                  try {
                    const res = await api.nativeAction(id, 'storage_lock', 'run');
                    await load(tab, true, `分类锁定：${res.result.message}`);
                  } catch (e) {
                    storageWindow.update(tab, (pane) => ({ ...pane, message: `分类锁定失败：${String(e)}` }));
                  } finally {
                    storageWindow.update(tab, (pane) => ({ ...pane, busy: false }));
                  }
                }}
              >
                立即执行分类锁定
              </button>
            </>
          )}
        </div>
      </div>

      {selectionTab && (
        <div className="mac-subbar">
          <span className="tabular" title={`已选 ${selectedRows.length} 项`}>选中的{SELECTION_LABELS[selectionTab]}总价：{selectionTotal}</span>
          <div className="mac-subbar-group">
            <button type="button" className="mac-btn mac-btn--sm" disabled={loading || selectionBusy || !rows.length}
              onClick={() => setSelected(() => new Set(rows.map(storageRowKey)))}>全选</button>
            <button type="button" className="mac-btn mac-btn--sm" disabled={loading || selectionBusy || !rows.length}
              onClick={() => setSelected((current) => new Set(rows.map(storageRowKey).filter((key) => !current.has(key))))}>反选</button>
            {selectionTab !== 'made' && <button type="button" className="mac-btn mac-btn--sm" disabled={loading || selectionBusy || !selectedRows.length}
              onClick={() => void runSelectionAction('lock')}>锁定/解锁</button>}
            <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" disabled={loading || selectionBusy || !canSellSelection}
              onClick={() => void runSelectionAction('sell')}>卖出</button>
            {selectionTab === 'product' && <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" disabled={loading || selectionBusy}
              onClick={() => void runSelectionAction('all')}>全部卖出</button>}
          </div>
        </div>
      )}

      {msg && (
        <div className="mac-notice mac-notice--warn" role="alert">
          <span>{msg}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm"
            onClick={() => storageWindow.update(tab, (pane) => ({ ...pane, message: '' }))}>
            知道了
          </button>
        </div>
      )}

      <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed', minWidth: tab === 'crop' ? 640 : 480 }}>
          <thead>
            <tr>
              {columns.map(({ key, label, title, width }) => (
                <th key={key} style={{ width }} title={title}
                  aria-sort={sort?.key === key ? (sort.direction === 1 ? 'ascending' : 'descending') : undefined}>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ padding: 0 }} onClick={() => toggleSort(key)}>
                    {label}{sort?.key === key && <span aria-hidden="true"> {sort.direction === 1 ? '↑' : '↓'}</span>}
                  </button>
                </th>
              ))}
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((item) => (
              <tr key={`${tab}-${storageRowKey(item)}`} title={item.desc || undefined}>
                {columns.map((column) => <td key={column.key} style={column.key === 'name'
                  ? { overflow: 'hidden', textOverflow: 'ellipsis' } : undefined}>{renderCell(item, column)}</td>)}
              </tr>
            ))}
            {filtered.length === 0 && (
              <tr>
                <td colSpan={columns.length} className="mac-empty-cell">
                  <EmptyState
                    icon={<IconArchive size={18} />}
                    title={loading ? `正在同步${TABS[tab]}库存…` : `暂无${TABS[tab]}库存`}
                    desc={loading ? undefined : '点击刷新可重新读取仓库库存。'}
                  />
                </td>
              </tr>
            )}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
      <ConfirmDialog
        open={Boolean(confirmState)}
        title={confirmState?.title ?? ''}
        message={confirmState?.message ?? ''}
        detail={confirmState?.detail}
        tone="danger"
        confirmLabel="确认卖出"
        onCancel={() => setConfirmState(null)}
        onConfirm={() => confirmState?.onConfirm()}
      />
    </div>
  );
}
