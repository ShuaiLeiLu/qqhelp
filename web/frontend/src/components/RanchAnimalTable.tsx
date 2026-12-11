import React, { useLayoutEffect, useRef, useState } from 'react';
import { api, type Status } from '../api';
import { friendListTime, ranchCountdown, ranchDateText, useFriendListClock } from '../utils/friendListTime';
import { DesktopSortHeader, useDesktopRowOrder } from './DesktopList';
import { ContextMenu, EmptyState, TablePager, useContextMenu, usePagination } from './MacControls';
import { IconPaw } from './Icons';

const columns = { position: '编号', name: '动物名称', level: '等级', production: '生产次数', time: '赶产计时' } as const;
type Column = keyof typeof columns;
type Row = Status['ranch']['animals'][number] & { position: number };

export function lastAnimalStageLabel(rows: readonly Status['ranch']['animals'][number][]): string {
  let label = '';
  for (const row of rows) {
    // The native loop copies from the list item's record. An empty slot has no record.
    if ((row.cId ?? 0) <= 0 || row.missingSpecies) break;
    if (row.nextStageLabel !== undefined) label = row.nextStageLabel;
  }
  return label;
}

export function RanchAnimalTable({ id, status, absolute, setAbsolute, onStatusUpdate, onStageLabel }: {
  id: number; status: Status; absolute: boolean; setAbsolute: (value: boolean) => void; onStatusUpdate?: (status: Status) => void;
  onStageLabel?: (value: string) => void;
}) {
  const [menu, open, close] = useContextMenu();
  const sessionGeneration = useRef(0);
  useLayoutEffect(() => () => { sessionGeneration.current++; }, [id, status.authorizationRevision]);
  const [action, setAction] = useState({ donate: false, train: false, message: '' });
  const ranch = status.ranch;
  const now = useFriendListClock(ranch.serverTime ?? status.serverTime, !absolute);
  // 0x760394 writes the row number before dereferencing its species at 0x7603a9.
  const missing = ranch.animals.findIndex(row => row.missingSpecies);
  const visibleAnimals = missing < 0 ? ranch.animals : ranch.animals.slice(0, missing + 1);
  const rows = visibleAnimals.map((animal, i) => ({ ...animal, position: i + 1 }));
  const empty = (row: Row) => row.missingSpecies || (ranch.animalRosterRevision !== undefined && (row.cId ?? 0) <= 0);
  const lastTick = useRef<{ account: number; auth?: number; revision?: number; times: Map<number, string> } | null>(null);
  const prior = lastTick.current;
  const times = new Map(prior && prior.account === id && prior.auth === status.authorizationRevision
    && prior.revision === ranch.animalRosterRevision ? prior.times : undefined);
  const cell = (row: Row, column: Column) => {
    if (column === 'position') return String(row.position);
    if (empty(row)) return column === 'name' && !row.missingSpecies ? '空位' : '';
    if (column === 'name') return row.name;
    if (column === 'level') return row.level < 0 ? '未知' : String(row.level);
    if (column === 'production') return row.production ?? '';
    return times.get(row.position) ?? '';
  };
  const timerText = (row: Row) => {
    if (!row.timing) return row.state ?? '';
    const at = row.timing.at;
    if (at == null) return '';
    if (absolute) return ranchDateText(at * 1000, row.stageDay);
    if (row.stageDay !== undefined) {
      const countdown = ranchCountdown(row.stageDay, now);
      if (countdown !== undefined) return countdown + (row.timing.suffix ?? '');
      return row.stageDay > 0 ? row.timing.whenDue : times.get(row.position) ?? '';
    }
    if (now >= at * 1000 && at <= -2209190400) return times.get(row.position) ?? '';
    return friendListTime(row.timing, now).text;
  };
  const table = useDesktopRowOrder(rows, id, ranch.animalRosterRevision, row => row.position, cell);
  for (const row of table.rows) {
    // 0x75b6c3 copies the row record. A null record exits this table's timer block.
    if (empty(row)) break;
    times.set(row.position, timerText(row));
  }
  useLayoutEffect(() => {
    lastTick.current = { account: id, auth: status.authorizationRevision, revision: ranch.animalRosterRevision, times };
  });
  const stageLabel = lastAnimalStageLabel(table.rows);
  useLayoutEffect(() => { onStageLabel?.(stageLabel); }, [onStageLabel, stageLabel]);
  const pager = usePagination(table.rows, 20, `${id}|${table.sort?.column}|${table.sort?.direction}`);
  function openMenu(event: React.MouseEvent, row: Row) {
    if (empty(row)) { close(); return; }
    open(event, (['donate', 'train'] as const).map(kind => {
      const label = kind === 'train' ? '捐赠刷经验' : '捐赠';
      return {
        label, disabled: !status.loggedIn || action.donate || ranch.animalMenuBusy || (kind === 'train' && (action.train || ranch.trainingBusy)),
        onClick: async () => {
          const generation = sessionGeneration.current;
          setAction(current => ({ ...current, [kind]: true, message: `${row.name}正在${label}…` }));
          try {
            const result = await api.action(id, label, 'ranch', {
              targetId: row.sId, cId: row.cId, buyTime: row.buyTime, menu: 'PastureMenu',
            });
            if (generation !== sessionGeneration.current) return;
            setAction(current => ({ ...current, [kind]: false, message: result.message ?? label }));
            if (result.status?.accountId === id) onStatusUpdate?.(result.status);
          } catch (error) {
            if (generation !== sessionGeneration.current) return;
            setAction(current => ({ ...current, [kind]: false, message: `${label}失败，${String(error)}` }));
          }
        },
      };
    }));
  }
  return <>
    <label><input type="checkbox" checked={absolute} onChange={e => setAbsolute(e.target.checked)} />显示成熟时间</label>
    {action.message && <div className="mac-notice" role="status">{action.message}</div>}
    <div className="mac-table-wrap"><table className="mac-table mac-table--compact">
      <thead><tr>{(Object.keys(columns) as Column[]).map(column =>
        <DesktopSortHeader key={column} column={column} label={columns[column]} sort={table.sort} onSort={table.toggle} />
      )}</tr></thead>
      <tbody>{pager.pageItems.map(row => <tr key={row.position} onContextMenu={e => openMenu(e, row)}>
        <td className="mono">{row.position}</td>
        <td>{empty(row) ? cell(row, 'name') : <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm"
          title={row.listHouse && (row.listHouse === 'wo' ? '窝养动物' : '棚养动物')}
          style={row.listHouse && { background: row.listHouse === 'wo' ? 'var(--indigo-soft)' : 'var(--green-soft)' }}
          aria-label={`${row.name}操作菜单`} onClick={e => openMenu(e, row)}>{row.name}</button>}</td>
        <td>{cell(row, 'level')}</td><td>{cell(row, 'production')}</td><td className="tabular">{cell(row, 'time')}</td>
      </tr>)}
      {!rows.length && <tr><td colSpan={5} className="mac-empty-cell"><EmptyState icon={<IconPaw size={18} />}
        title="当前牧场暂无动物" desc="点击上方「刷新数据」同步我的牧场动物状态。" /></td></tr>}</tbody>
    </table></div>
    <TablePager pagination={pager} /><ContextMenu menu={menu} close={close} />
  </>;
}
