import React, { useState } from 'react';
import { compareDesktopListValues } from '../utils/desktopListSort';

type DesktopSort<Column extends string> = { column: Column; direction: 1 | -1 };

export function matchesDesktopFriend(query: string, nickname: string, qq: string | number) {
  const foldAscii = (value: string) => value.replace(/[A-Z]/g, letter => letter.toLowerCase());
  return foldAscii(nickname).includes(foldAscii(query)) || String(qq).includes(query);
}

export function useDesktopRowOrder<Row, Column extends string, Key extends string | number>(rows: readonly Row[], account: number,
  revision: unknown, idOf: (row: Row) => Key, valueOf: (row: Row, column: Column) => string, listKey = '') {
  type AppliedSort = DesktopSort<Column> & { account: number; revision: unknown; keys: Key[] };
  const [sorts, setSorts] = useState<Partial<Record<string, AppliedSort>>>({});
  const last = sorts[listKey];
  const displayedRows = (sort?: AppliedSort): readonly Row[] => {
    if (sort?.account !== account || sort.revision !== revision) return rows;
    const positions = new Map(sort.keys.map((key, position) => [key, position]));
    const positionOf = (row: Row) => positions.get(idOf(row)) ?? sort.keys.length;
    return [...rows].sort((first, second) => positionOf(first) - positionOf(second));
  };
  const toggle = (column: Column) => setSorts((previous) => {
    const current = previous[listKey];
    // 0x764104 flips direction on every click. A new roster replaces visible order but keeps that direction.
    const direction = current?.account === account && current.direction === -1 ? 1 : -1;
    const entries = displayedRows(current).map((row) => ({ key: idOf(row), value: valueOf(row, column) }));
    entries.sort((first, second) => direction * compareDesktopListValues(first.value, second.value));
    return { ...previous, [listKey]: { column, direction, account, revision, keys: entries.map(({ key }) => key) } };
  });
  const sort = last?.account === account && last.revision === revision ? last : undefined;
  return { rows: displayedRows(sort), sort, toggle };
}

export function DesktopSortHeader<Column extends string>({ column, label, width, sort, onSort }: {
  column: Column; label: string; width?: string | number; sort?: DesktopSort<Column>; onSort: (column: Column) => void;
}) {
  const direction = sort?.column === column ? sort.direction : undefined;
  return (
    <th scope="col" style={{ width }} aria-sort={direction === undefined ? undefined : direction === 1 ? 'ascending' : 'descending'}>
      <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" style={{ padding: 0 }} onClick={() => onSort(column)}>
        {label}{direction !== undefined && <span aria-hidden="true"> {direction === 1 ? '↑' : '↓'}</span>}
      </button>
    </th>
  );
}

export function DesktopFriendId({ position, name, inWhiteList, onChange }: {
  position?: number; name: string; inWhiteList: boolean; onChange: (allowSteal: boolean) => void;
}) {
  return (
    <td className="tabular" onDoubleClick={(event) => event.stopPropagation()}>
      {position === undefined ? '—' : <label className="mac-friend-id">
        <input type="checkbox" checked={!inWhiteList} aria-label={`允许偷取 ${name}`} onChange={(event) => onChange(event.currentTarget.checked)} />
        {position}
      </label>}
    </td>
  );
}
