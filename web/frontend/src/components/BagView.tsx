import React, { useCallback, useEffect, useRef, useState } from 'react';
import { api } from '../api';
import { IconBag, IconLock, IconPaw, IconRefresh, IconSparkles } from './Icons';
import { EmptyState, SegmentedControl, TablePager, usePagination } from './MacControls';
import { ConfirmDialog } from './ConfirmDialog';
import { compareDesktopListValues } from '../utils/desktopListSort';
import { formatCnNumber, formatExactNumber } from '../utils/format';

type FarmBag = Awaited<ReturnType<typeof api.bag>>;
type BagRow = FarmBag['seeds'][number];
type FryRow = FarmBag['fry'][number] & { ordinal: number };

interface BagToolRow {
  id: number;
  name: string;
  num: number;
  desc: string;
}
type FarmToolRow = BagToolRow & { ordinal: number };

type CubData = Awaited<ReturnType<typeof api.mcBag>>['cubs'][number];
type McCubRow = CubData & { ordinal: number };

interface BagViewProps {
  id: number;
  domain: 'NC' | 'MC';
  embedded?: boolean;
  visible?: boolean;
}

type FarmBagTab = 'seeds' | 'fry' | 'tools' | 'fishtools';
type RanchBagTab = 'cubs' | 'mctools';
type CubSortKey = 'selected' | 'name' | 'house' | 'saleLocked' | 'raiseLocked' | 'bookLit' | 'level' | 'num' | 'price' | 'desc';
type FarmToolSortKey = Exclude<keyof FarmToolRow, 'id'>;
type SeedSortKey = 'selected' | 'name' | 'sale' | 'plant' | 'bookLit' | 'level' | 'score' | 'price' | 'num' | 'order' | 'work' | 'pasture';
type FrySortKey = Exclude<keyof FryRow, 'id'>;
const seedColumns: { key: SeedSortKey; label: string; width: string }[] = [
  { key: 'selected', label: '选定', width: '8%' },
  { key: 'name', label: '种子名称', width: '19%' },
  { key: 'sale', label: '不卖', width: '8%' },
  { key: 'plant', label: '不种', width: '8%' },
  { key: 'bookLit', label: '点亮', width: '8%' },
  { key: 'level', label: '等级', width: '7%' },
  { key: 'score', label: '评估分值', width: '10%' },
  { key: 'price', label: '售价', width: '9%' },
  { key: 'num', label: '数量', width: '7%' },
  { key: 'order', label: '订', width: '5%' },
  { key: 'work', label: '加', width: '5%' },
  { key: 'pasture', label: '牧场', width: '6%' },
];
const fryColumns: { key: FrySortKey; label: string; width: string }[] = [
  { key: 'ordinal', label: '编号', width: '12%' },
  { key: 'name', label: '鱼苗名称', width: '34%' },
  { key: 'level', label: '等级', width: '14%' },
  { key: 'score', label: '评估分值', width: '21%' },
  { key: 'num', label: '数量', width: '19%' },
];
const farmToolColumns: { key: FarmToolSortKey; label: string; width: string }[] = [
  { key: 'ordinal', label: '编号', width: '12%' },
  { key: 'name', label: '名称', width: '32%' },
  { key: 'num', label: '数量', width: '16%' },
  { key: 'desc', label: '备注', width: '40%' },
];
const cubColumns: { key: CubSortKey; label: string; width: string }[] = [
  { key: 'selected', label: '选定', width: '8%' }, { key: 'name', label: '动物名称', width: '17%' },
  { key: 'house', label: '窝/棚', width: '8%' }, { key: 'saleLocked', label: '不卖', width: '7%' },
  { key: 'raiseLocked', label: '不养', width: '7%' }, { key: 'bookLit', label: '点亮', width: '7%' },
  { key: 'level', label: '等级', width: '7%' }, { key: 'num', label: '数量', width: '7%' },
  { key: 'price', label: '卖价', width: '8%' }, { key: 'desc', label: '说明', width: '24%' },
];

function compareBagCells(left: string | number | boolean | null, right: string | number | boolean | null): number {
  if (typeof left === 'string' && typeof right === 'string') {
    return compareDesktopListValues(left, right);
  }
  return Number(left ?? -1) - Number(right ?? -1);
}

type BagCell = Parameters<typeof compareBagCells>[0];

function useBagTable<Row, Key extends string>(cell: (row: Row, key: Key) => BagCell) {
  const [table, setTable] = useState<{ rows: Row[]; key?: Key; direction: 1 | -1 }>({ rows: [], direction: 1 });
  const replace = useCallback((rows: Row[]) => setTable(current => ({ rows, direction: current.direction })), []);
  const toggle = (key: Key) => setTable(current => {
    const direction = current.direction === 1 ? -1 : 1;
    const rows = [...current.rows].sort((a, b) => direction * compareBagCells(cell(a, key), cell(b, key)));
    return { rows, key, direction };
  });
  const updateRows = (update: (row: Row) => Row) => setTable(current => ({ ...current, rows: current.rows.map(update) }));
  return { ...table, replace, toggle, updateRows };
}

function seedCell(row: BagRow, key: SeedSortKey): BagCell {
  if (key === 'selected') return '';
  if (key === 'sale') return row.lockSell || row.serverSaleLocked;
  if (key === 'plant') return row.lockPlant || row.serverPlantLocked;
  return row[key];
}

function cubHouseLabel(row: McCubRow) {
  return row.houseLabel ?? (row.house === 'pe' ? '棚' : '窝');
}

function cubCell(row: McCubRow, key: CubSortKey): BagCell {
  if (key === 'selected') return '';
  if (key === 'house') return cubHouseLabel(row);
  if (key === 'saleLocked' || key === 'raiseLocked') return row[key] ? '√' : '';
  if (key === 'bookLit') return row.bookLit === null ? '—' : row.bookLit ? '√' : '';
  return row[key];
}

export function BagView({ id, domain, embedded = false, visible = true }: BagViewProps) {
  const seedSort = useBagTable(seedCell);
  const seedInventory = useRef<BagRow[]>([]);
  const cubSort = useBagTable<McCubRow, CubSortKey>(cubCell);
  const frySort = useBagTable<FryRow, FrySortKey>((row, key) => row[key]);
  const toolsTable = useBagTable<FarmToolRow, FarmToolSortKey>((row, key) => row[key]);
  const fishToolsTable = useBagTable<FarmToolRow, FarmToolSortKey>((row, key) => row[key]);
  const ranchToolSort = useBagTable<FarmToolRow, FarmToolSortKey>((row, key) => row[key]);
  const { rows, replace: setRows } = seedSort;
  const { rows: cubs, replace: setCubs } = cubSort;
  const { rows: fry, replace: setFry } = frySort;
  const { replace: setTools } = toolsTable;
  const { replace: setFishtools } = fishToolsTable;
  const { rows: mcTools, replace: setMcTools } = ranchToolSort;
  const [sel, setSel] = useState<Set<number>>(new Set());
  const [cubSel, setCubSel] = useState<Set<number>>(new Set());
  const replaceCubRows = useCallback((rows: CubData[]) => {
    setCubs(rows.map((row, ordinal) => ({ ...row, ordinal })));
    setCubSel(new Set());
  }, [setCubs]);
  const [msg, setMsg] = useState('');
  const [msgError, setMsgError] = useState(false);
  const [loading, setLoading] = useState(false);
  const [seedBusy, setSeedBusy] = useState(false);
  const [cubBusy, setCubBusy] = useState(false);
  const [confirmState, setConfirmState] = useState<{
    title: string;
    message: string;
    detail?: string;
    tone: 'danger' | 'primary';
    confirmLabel: string;
    onConfirm: () => void;
  } | null>(null);
  const [farmTab, setFarmTab] = useState<FarmBagTab>('seeds');
  const [ranchTab, setRanchTab] = useState<RanchBagTab>('cubs');
  const ranchReads = useRef(new Set<RanchBagTab>());
  const ranchVisible = useRef(false);

  const loadFarm = useCallback(async (notice = '') => {
    setLoading(true);
    try {
      const r = await api.bag(id);
      if (r.error) {
        setMsgError(true);
        setMsg([notice, r.error].filter(Boolean).join('。'));
        return;
      }
      seedInventory.current = Array.isArray(r.seeds) ? r.seeds : [];
      setRows(seedInventory.current);
      setFry(Array.isArray(r.fry) ? r.fry.map((row, index) => ({ ...row, ordinal: index + 1 })) : []);
      setTools(Array.isArray(r.tools) ? r.tools.map((row, index) => ({ ...row, ordinal: index + 1 })) : []);
      setFishtools(Array.isArray(r.fishtools) ? r.fishtools.map((row, index) => ({ ...row, ordinal: index + 1 })) : []);
      setSel(new Set());
      setMsgError(false);
      setMsg(notice);
    } catch (e) {
      setMsgError(true);
      setMsg(String(e));
    } finally {
      setLoading(false);
    }
  }, [id, setRows, setFry, setTools, setFishtools]);

  const loadRanch = useCallback(async (tab: RanchBagTab | 'both', notice = '', opening = false) => {
    const pending = ranchReads.current;
    if (tab !== 'mctools') pending.add('cubs');
    if (tab !== 'cubs') pending.add('mctools');
    setLoading(true);
    try {
      const r = await api.mcBag(id, tab, opening);
      if (r.error) {
        setMsgError(true);
        setMsg([notice, r.error].filter(Boolean).join('。'));
        return;
      }
      if (tab !== 'mctools') {
        replaceCubRows(Array.isArray(r.cubs) ? r.cubs : []);
      }
      if (tab !== 'cubs') {
        setMcTools(Array.isArray(r.tools) ? r.tools.map((row, index) => ({ ...row, ordinal: index + 1 })) : []);
      }
      setMsgError(false);
      setMsg(notice);
    } catch (e) {
      setMsgError(true);
      setMsg(String(e));
    } finally {
      if (tab !== 'mctools') pending.delete('cubs');
      if (tab !== 'cubs') pending.delete('mctools');
      setLoading(pending.size > 0);
    }
  }, [id, replaceCubRows, setMcTools]);

  useEffect(() => {
    if (domain === 'NC') {
      setMsg('');
      void loadFarm();
    }
  }, [domain, loadFarm]);

  useEffect(() => {
    if (domain !== 'MC') return;
    const opening = visible && !ranchVisible.current;
    ranchVisible.current = visible;
    if (!opening) return;
    const fillCubs = !cubs.length && !ranchReads.current.has('cubs');
    const fillTools = !mcTools.length && !ranchReads.current.has('mctools');
    if (fillCubs || fillTools) void loadRanch(fillCubs && fillTools ? 'both' : fillCubs ? 'cubs' : 'mctools', '', true);
  }, [domain, visible, cubs.length, mcTools.length, loadRanch]);

  // 农场种子操作
  const selectedSeeds = rows.filter((row) => sel.has(row.id));
  const seedValue = selectedSeeds.every(({ price, num }) => price != null || num === 0)
    ? selectedSeeds.reduce((total, { price, num }) => total + BigInt(Math.imul(price ?? 0, num)), 0n)
    : null;
  const toggleAllSeeds = () => setSel(new Set(rows.map((r) => r.id)));
  const invertSeeds = () => setSel(new Set(rows.filter((r) => !sel.has(r.id)).map((r) => r.id)));

  const executeSellSelectedSeeds = async () => {
    const items = rows.filter((row) => sel.has(row.id) && row.num > 0 && !row.lockSell && !row.serverSaleLocked);
    if (!items.length) {
      await loadFarm();
      return;
    }
    setSeedBusy(true);
    try {
      const res = await api.sell(id, items.map(({ id, num }) => ({ id, num })));
      await loadFarm(res.message);
    } catch (error) {
      setMsgError(true);
      setMsg(String(error));
    } finally {
      setSeedBusy(false);
    }
  };

  const sellSelectedSeeds = () => {
    setConfirmState({
      title: '出售背包种子',
      message: '您确定要出售背包中选中的种子吗？',
      detail: '卖出种子后只能花金币重新购买种子，且操作不可撤回。',
      tone: 'danger',
      confirmLabel: '确认卖出',
      onConfirm: () => {
        setConfirmState(null);
        void executeSellSelectedSeeds();
      },
    });
  };

  const executeLockSelectedSeeds = async (kind: 'plant' | 'sell') => {
    if (!sel.size) {
      setRows(seedInventory.current);
      return;
    }
    setSeedBusy(true);
    try {
      const res = await api.lock(id, kind, rows.filter((row) => sel.has(row.id)).map(({ id }) => id));
      await loadFarm(res.message);
    } catch (error) {
      setMsgError(true);
      setMsg(String(error));
    } finally {
      setSeedBusy(false);
    }
  };

  const lockSelectedSeeds = (kind: 'plant' | 'sell') => {
    if (kind === 'plant') {
      setConfirmState({
        title: '锁定种子种植',
        message: '种子若上锁，则无法用于播种，是否继续？',
        tone: 'primary',
        confirmLabel: '确认锁定',
        onConfirm: () => {
          setConfirmState(null);
          void executeLockSelectedSeeds('plant');
        },
      });
      return;
    }
    void executeLockSelectedSeeds(kind);
  };

  // 牧场幼崽操作
  const selectedCubs = cubs.filter((cub) => cubSel.has(cub.ordinal));
  // 0x693193 keeps the signed low 32 bits of each product before adding it to the 64-bit total.
  const totalCubs = selectedCubs.reduce((total, cub) => total + BigInt(Math.imul(cub.price, cub.num)), 0n);
  const toggleAllCubs = () => setCubSel(new Set(cubs.map((c) => c.ordinal)));
  const invertCubs = () => setCubSel(new Set(cubs.filter((c) => !cubSel.has(c.ordinal)).map((c) => c.ordinal)));

  const executeSellSelectedCubs = async (saleAll = false) => {
    if (loading || cubBusy) return;
    setCubBusy(true);
    try {
      const items = saleAll ? [] : selectedCubs.map(({ id, num }) => ({ id, num }));
      const result = await api.mcSellCub(id, items, saleAll);
      if (result.cubs) replaceCubRows(result.cubs);
      setMsgError(false);
      setMsg(result.message);
    } catch (e) {
      setMsgError(true);
      setMsg(String(e));
    } finally {
      setCubBusy(false);
    }
  };

  const sellSelectedCubs = (saleAll = false) => {
    if (loading || cubBusy) return;
    setConfirmState({
      title: saleAll ? '半价回收全部幼崽' : '出售背包幼崽',
      message: saleAll ? '您确定要半价回收仓库中的全部幼崽吗？' : '您确定要出售背包中的幼崽吗？',
      detail: '出售后不可撤销。',
      tone: 'danger',
      confirmLabel: '确认卖出',
      onConfirm: () => {
        setConfirmState(null);
        void executeSellSelectedCubs(saleAll);
      },
    });
  };

  const lockSelectedCubs = async (kind: 'raise' | 'sell') => {
    if (loading || cubBusy || !selectedCubs.length) return;
    setCubBusy(true);
    try {
      const field = kind === 'raise' ? 'raiseLocked' : 'saleLocked';
      const result = await api.mcLockCubs(id, kind, selectedCubs.map(cub => cub.id), selectedCubs.map(cub => cub[field]));
      // The response contains the processed prefix of the selection, in the order sent.
      const locks = new Map(result.changes.map(({ locked }, index) => [selectedCubs[index].ordinal, locked]));
      cubSort.updateRows(cub => locks.has(cub.ordinal) ? { ...cub, [field]: locks.get(cub.ordinal)! } : cub);
      setMsgError(false);
      setMsg(result.message);
    } catch (error) {
      setMsgError(true);
      setMsg(String(error));
    } finally {
      setCubBusy(false);
    }
  };

  const toolTab = farmTab === 'tools' ? 'tools' : 'fishtools';
  const toolSort = toolTab === 'tools' ? toolsTable : fishToolsTable;
  const seedsPager = usePagination(rows, 20, `seeds|${id}|${seedSort?.key ?? ''}|${seedSort?.direction ?? ''}`);
  const fryPager = usePagination(fry, 20, `fry|${id}|${frySort?.key ?? ''}|${frySort?.direction ?? ''}`);
  const farmToolsPager = usePagination(toolSort.rows, 20, `farmTools|${toolTab}|${id}|${toolSort?.key ?? ''}|${toolSort?.direction ?? ''}`);
  const cubsPager = usePagination(cubs, 20, `cubs|${id}|${cubSort?.key ?? ''}|${cubSort?.direction ?? ''}`);
  const mcToolsPager = usePagination(mcTools, 20, `mcTools|${id}|${ranchToolSort?.key ?? ''}|${ranchToolSort?.direction ?? ''}`);

  if (!visible) return null;
  return (
    <div className={embedded ? 'mac-embedded-stack' : 'mac-stage-scroll'}>
      {domain === 'NC' ? (
        <>
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场背包分类"
              value={farmTab}
              onChange={setFarmTab}
              options={[
                { value: 'seeds', label: '我的种子', badge: rows.length || undefined },
                { value: 'fry', label: '我的鱼苗', badge: fry.length || undefined },
                { value: 'tools', label: '我的化肥', badge: toolsTable.rows.length || undefined },
                { value: 'fishtools', label: '我的鱼食', badge: fishToolsTable.rows.length || undefined },
              ]}
            />
            <div className="mac-subbar-group">
              {farmTab === 'seeds' && (
                <>
                  <span className="mac-pill mac-pill--accent tabular">
                    选中的种子总价：{seedValue === null ? '售价未同步' : seedValue.toString()}
                  </span>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={toggleAllSeeds}>全选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={invertSeeds}>反选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={() => void lockSelectedSeeds('plant')} disabled={loading || seedBusy}>
                    <IconLock size={12} /><span>锁（种植）</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={() => void lockSelectedSeeds('sell')} disabled={loading || seedBusy}>
                    <IconLock size={12} /><span>锁（出售）</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" onClick={() => void sellSelectedSeeds()} disabled={loading || seedBusy}>
                    卖出
                  </button>
                </>
              )}
              {farmTab === 'tools' && (
                <button
                  type="button"
                  className="mac-btn mac-btn--sm mac-btn--primary"
                  onClick={async () => {
                    const r = await api.action(id, '年费黄钻|VIP领满化肥', 'farm');
                    await loadFarm(r.message || '已执行年费黄钻|VIP领满化肥');
                  }}
                >
                  <IconSparkles size={12} />
                  <span>年费黄钻|VIP领满化肥</span>
                </button>
              )}
              <button type="button" className="mac-btn mac-btn--sm" onClick={() => void loadFarm()} disabled={loading || seedBusy}>
                <IconRefresh size={12} />
                <span>{loading ? '同步中…' : '刷新'}</span>
              </button>
            </div>
          </div>

          {msg && (
            <div className={msgError ? 'mac-notice mac-notice--danger' : 'mac-notice'} role={msgError ? 'alert' : 'status'}>
              <span>{msg}</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>关闭</button>
            </div>
          )}

          {farmTab === 'seeds' ? (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed', minWidth: 780 }}>
                <thead>
                  <tr>
                    {seedColumns.map(({ key, label, width }) => (
                      <th key={key} style={{ width }} aria-sort={seedSort?.key === key ? seedSort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                        {key === 'selected' && (
                          <input type="checkbox" className="mac-checkbox" aria-label="全选所有种子"
                            checked={rows.length > 0 && sel.size === rows.length}
                            onChange={(e) => (e.target.checked ? toggleAllSeeds() : setSel(new Set()))}
                            style={{ marginInlineEnd: 3 }} />
                        )}
                        <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ padding: 0 }}
                          onClick={() => seedSort.toggle(key)}>
                          {label}{seedSort?.key === key && <span aria-hidden="true"> {seedSort.direction === 1 ? '↑' : '↓'}</span>}
                        </button>
                      </th>
                    ))}
                  </tr>
                </thead>
                <tbody>
                  {seedsPager.pageItems.map((r) => {
                    const isSel = sel.has(r.id);
                    return (
                      <tr key={r.id} className={isSel ? 'is-selected' : ''}>
                        <td>
                          <input
                            type="checkbox"
                            className="mac-checkbox"
                            checked={isSel}
                            aria-label={`选择 ${r.name || r.id}`}
                            onChange={(e) => {
                              const next = new Set(sel);
                              if (e.target.checked) next.add(r.id);
                              else next.delete(r.id);
                              setSel(next);
                            }}
                          />
                        </td>
                        <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }} title={`${r.name} · #${r.id}`}>{r.name || '—'}</td>
                        <td>
                          {(r.lockSell || r.serverSaleLocked) && (
                            <span className="mac-pill mac-pill--resting"><IconLock size={11} /><span>{r.lockSell ? '已锁' : '背包锁'}</span></span>
                          )}
                        </td>
                        <td>
                          {(r.lockPlant || r.serverPlantLocked) && (
                            <span className="mac-pill mac-pill--resting"><IconLock size={11} /><span>{r.lockPlant ? '已锁' : '背包锁'}</span></span>
                          )}
                        </td>
                        <td title={r.bookLit === null ? '图鉴未同步' : r.bookLit ? '已点亮' : '未点亮'}>
                          {r.bookLit === null ? '—' : r.bookLit ? '√' : ''}
                        </td>
                        <td className="tabular">{r.level}</td>
                        <td className="tabular">{r.score ?? '—'}</td>
                        <td className="tabular">{r.price == null ? '—' : formatExactNumber(r.price)}</td>
                        <td className="tabular">{formatExactNumber(r.num)}</td>
                        <td>{r.order ? '√' : ''}</td>
                        <td>{r.work ? '√' : ''}</td>
                        <td>{r.pasture ? '√' : ''}</td>
                      </tr>
                    );
                  })}
                  {rows.length === 0 && (
                    <tr>
                      <td colSpan={seedColumns.length} className="mac-empty-cell">
                        <EmptyState icon={<IconBag size={18} />} title="暂无背包种子数据" desc="点击右上角「刷新」同步农场背包种子列表。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={seedsPager} />
            </>
          ) : farmTab === 'fry' ? (
            <>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      {fryColumns.map(({ key, label, width }) => (
                        <th key={key} style={{ width }} aria-sort={frySort?.key === key ? frySort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                          <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ padding: 0 }}
                            onClick={() => frySort.toggle(key)}>
                            {label}{frySort?.key === key && <span aria-hidden="true"> {frySort.direction === 1 ? '↑' : '↓'}</span>}
                          </button>
                        </th>
                      ))}
                    </tr>
                  </thead>
                  <tbody>
                    {fryPager.pageItems.map((row) => (
                      <tr key={row.ordinal}>
                        <td className="mono">{row.ordinal}</td>
                        <td>{row.name}</td>
                        <td className="tabular">{row.level ?? '—'}</td>
                        <td className="tabular">{row.score ?? '—'}</td>
                        <td className="tabular">{formatExactNumber(row.num)}</td>
                      </tr>
                    ))}
                    {fry.length === 0 && (
                      <tr>
                        <td colSpan={fryColumns.length} className="mac-empty-cell">
                          <EmptyState icon={<IconBag size={18} />} title="暂无鱼苗库存" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={fryPager} />
            </>
          ) : (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    {farmToolColumns.map(({ key, label, width }) => (
                      <th key={key} style={{ width }} aria-sort={toolSort?.key === key ? toolSort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                        <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ padding: 0 }}
                          onClick={() => toolSort.toggle(key)}>
                          {label}{toolSort?.key === key && <span aria-hidden="true"> {toolSort.direction === 1 ? '↑' : '↓'}</span>}
                        </button>
                      </th>
                    ))}
                  </tr>
                </thead>
                <tbody>
                  {farmToolsPager.pageItems.map((t) => (
                    <tr key={t.ordinal}>
                      <td className="mono">{t.ordinal}</td>
                      <td style={{ fontWeight: 500 }}>{t.name}</td>
                      <td className="tabular" title={formatExactNumber(t.num)}>{formatCnNumber(t.num)}</td>
                      <td style={{ color: 'var(--text-secondary)', overflow: 'hidden', textOverflow: 'ellipsis' }}>{t.desc || '—'}</td>
                    </tr>
                  ))}
                  {toolSort.rows.length === 0 && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState icon={<IconBag size={18} />} title={farmTab === 'tools' ? '暂无化肥库存' : '暂无鱼食库存'} desc="点击右上角「刷新」同步背包库存。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={farmToolsPager} />
            </>
          )}
        </>
      ) : (
        <>
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="牧场背包分类"
              value={ranchTab}
              onChange={setRanchTab}
              options={[
                { value: 'cubs', label: '我的幼崽', badge: cubs.length || undefined },
                { value: 'mctools', label: '我的罐头', badge: mcTools.length || undefined },
              ]}
            />
            <div className="mac-subbar-group">
              {ranchTab === 'cubs' && (
                <>
                  <span className="mac-pill mac-pill--accent tabular">当前选定动物总价：{totalCubs.toString()}</span>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={toggleAllCubs}>全选</button>
                  <button type="button" className="mac-btn mac-btn--sm" onClick={invertCubs}>反选</button>
                  <button type="button" className="mac-btn mac-btn--sm" disabled={loading || cubBusy} onClick={() => void lockSelectedCubs('raise')}>
                    <IconLock size={12} /><span>锁（放养）</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm" disabled={loading || cubBusy} onClick={() => void lockSelectedCubs('sell')}>
                    <IconLock size={12} /><span>锁（出售）</span>
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" disabled={loading || cubBusy} onClick={() => void sellSelectedCubs(false)}>
                    卖出
                  </button>
                  <button type="button" className="mac-btn mac-btn--sm mac-btn--danger" disabled={loading || cubBusy} onClick={() => void sellSelectedCubs(true)}>
                    全部卖出
                  </button>
                </>
              )}
              <button type="button" className="mac-btn mac-btn--sm" onClick={() => void loadRanch(ranchTab)} disabled={loading || cubBusy}>
                <IconRefresh size={12} />
                <span>{loading ? '同步中…' : '刷新'}</span>
              </button>
            </div>
          </div>

          {msg && (
            <div className={msgError ? 'mac-notice mac-notice--danger' : 'mac-notice'} role={msgError ? 'alert' : 'status'}>
              <span>{msg}</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setMsg('')}>关闭</button>
            </div>
          )}

          {ranchTab === 'cubs' ? (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed', minWidth: 780 }}>
                <thead>
                  <tr>
                    {cubColumns.map(({ key, label, width }) => (
                      <th key={key} style={{ width }} aria-sort={cubSort?.key === key ? cubSort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                        {key === 'selected' && <input type="checkbox" className="mac-checkbox" aria-label="全选幼崽"
                          checked={cubs.length > 0 && cubSel.size === cubs.length}
                          onChange={(e) => (e.target.checked ? toggleAllCubs() : setCubSel(new Set()))}
                          style={{ marginInlineEnd: 3 }} />}
                        <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ padding: 0, whiteSpace: 'nowrap' }}
                          onClick={() => cubSort.toggle(key)}>
                          {label}{cubSort?.key === key && <span aria-hidden="true"> {cubSort.direction === 1 ? '↑' : '↓'}</span>}
                        </button>
                      </th>
                    ))}
                  </tr>
                </thead>
                <tbody>
                  {cubsPager.pageItems.map((c) => {
                    const isSel = cubSel.has(c.ordinal);
                    return (
                      <tr key={c.ordinal} className={isSel ? 'is-selected' : ''} title={c.desc || undefined}>
                        <td>
                          <input
                            type="checkbox"
                            className="mac-checkbox"
                            checked={isSel}
                            disabled={loading || cubBusy}
                            aria-label={`选择 ${c.name}`}
                            onChange={(e) => {
                              const next = new Set(cubSel);
                              if (e.target.checked) next.add(c.ordinal);
                              else next.delete(c.ordinal);
                              setCubSel(next);
                            }}
                          />
                        </td>
                        <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }} title={`${c.name} · #${c.id}`}>{c.name}</td>
                        <td><span className="mac-pill"><IconPaw size={11} /><span>{cubHouseLabel(c)}</span></span></td>
                        <td>{c.saleLocked && <span title="已锁定出售">√</span>}</td>
                        <td>{c.raiseLocked && <span title="已锁定放养">√</span>}</td>
                        <td title={c.bookLit === null ? '图鉴未同步' : c.bookLit ? '已点亮' : '未点亮'}>
                          {c.bookLit === null ? '—' : c.bookLit ? '√' : ''}
                        </td>
                        <td className="tabular">{c.level}</td>
                        <td className="tabular">{c.num}</td>
                        <td className="tabular">{c.price}</td>
                        <td style={{ overflow: 'hidden', textOverflow: 'ellipsis', whiteSpace: 'nowrap' }}>{c.desc}</td>

                      </tr>
                    );
                  })}
                  {cubs.length === 0 && (
                    <tr>
                      <td colSpan={cubColumns.length} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无牧场幼崽库存" desc="可在「牧场商店」购买幼崽，或点击「刷新」同步背包。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={cubsPager} />
            </>
          ) : (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    {farmToolColumns.map(({ key, label, width }) => (
                      <th key={key} style={{ width }} aria-sort={ranchToolSort?.key === key ? ranchToolSort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                        <button type="button" className="mac-btn mac-btn--sm mac-btn--ghost" style={{ padding: 0 }}
                          onClick={() => ranchToolSort.toggle(key)}>
                          {key === 'name' ? '罐头名称' : label}
                          {ranchToolSort?.key === key && <span aria-hidden="true"> {ranchToolSort.direction === 1 ? '↑' : '↓'}</span>}
                        </button>
                      </th>
                    ))}
                  </tr>
                </thead>
                <tbody>
                  {mcToolsPager.pageItems.map((t) => (
                    <tr key={t.ordinal}>
                      <td className="mono">{t.ordinal}</td>
                      <td style={{ fontWeight: 500 }}>{t.name}</td>
                      <td className="tabular">{t.num}</td>
                      <td style={{ color: 'var(--text-secondary)', overflow: 'hidden', textOverflow: 'ellipsis' }}>{t.desc}</td>
                    </tr>
                  ))}
                  {mcTools.length === 0 && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无牧场道具/罐头" desc="点击右上角「刷新」同步牧场背包道具。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={mcToolsPager} />
            </>
          )}
        </>
      )}
      <ConfirmDialog
        open={Boolean(confirmState)}
        title={confirmState?.title ?? ''}
        message={confirmState?.message ?? ''}
        detail={confirmState?.detail}
        tone={confirmState?.tone ?? 'danger'}
        confirmLabel={confirmState?.confirmLabel}
        onCancel={() => setConfirmState(null)}
        onConfirm={() => confirmState?.onConfirm()}
      />
    </div>
  );
}
