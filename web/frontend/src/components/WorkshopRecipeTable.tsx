import React, { useEffect, useState } from 'react';
import { api, type WorkshopRecipeRow } from '../api';
import { TablePager, usePagination } from './MacControls';

const columns = [
  ['selected', '选定'], ['name', '秘方名称'], ['level', '等级'], ['stock', '库存'], ['ready', '材料足够'],
  ['learned', '我的秘方'], ['buyCoupon', '秘方购价'], ['sellPrice', '成品售价'], ['minutes', '冷却时间（分钟）'],
  ['couponPerMinute', '点券/分钟'], ['materials', '材料'],
] as const;

type SortColumn = typeof columns[number][0];

export function WorkshopRecipeTable({ accountId, selected, onSelect }: {
  accountId: number;
  selected: number | string;
  onSelect: (id: number) => void;
}) {
  const [rows, setRows] = useState<WorkshopRecipeRow[]>([]);
  const [message, setMessage] = useState('正在读取加工坊…');
  const [refreshCount, setRefreshCount] = useState(0);
  const [loading, setLoading] = useState(true);
  const [sort, setSort] = useState<{ key: SortColumn; direction: 1 | -1 }>();

  useEffect(() => {
    let active = true;
    setLoading(true);
    setRows([]);
    setMessage('正在读取加工坊…');
    api.workshopRecipes(accountId, refreshCount > 0).then((reply) => {
      if (!active) return;
      setRows(reply.rows);
      setMessage(reply.error ?? (reply.rows.length ? '' : '当前加工坊等级暂无秘方'));
    }).catch(() => {
      if (active) setMessage('读取加工坊秘方失败');
    }).finally(() => {
      if (active) setLoading(false);
    });
    return () => { active = false; };
  }, [accountId, refreshCount]);

  const selectedRow = rows.find(row => String(row.id) === String(selected));
  const displayed = sort ? [...rows].sort((left, right) => {
    const a = sort.key === 'selected' ? left === selectedRow : left[sort.key];
    const b = sort.key === 'selected' ? right === selectedRow : right[sort.key];
    if (a === null || b === null) return Number(a === null) - Number(b === null);
    const order = typeof a === 'string' && typeof b === 'string' ? a.localeCompare(b, 'zh-CN') : Number(a) - Number(b);
    return order * sort.direction;
  }) : rows;
  const pager = usePagination(displayed, 10, `${accountId}:${sort?.key ?? ''}:${sort?.direction ?? ''}`);
  const marker = (value: boolean | null) => value === null ? '未知' : value ? '是' : '否';

  return (
    <div style={{ padding: '12px 16px', minWidth: 0 }}>
      <div className="mac-subbar" style={{ marginBottom: 8 }}>
        <strong>选定秘方</strong>
        <button type="button" className="mac-btn mac-btn--sm" disabled={loading} onClick={() => setRefreshCount((count) => count + 1)}>
          刷新秘方库存
        </button>
      </div>
      {message && <div role="status" style={{ paddingBottom: 8 }}>{message}</div>}
      {!loading && String(selected) !== '0' && !selectedRow && (
        <div className="mac-subbar" style={{ marginBottom: 8 }}>
          <span>已保存秘方 #{selected}</span>
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => onSelect(0)}>取消选定</button>
        </div>
      )}
      {rows.length > 0 && <>
        <div className="mac-table-wrap" style={{ overflowX: 'auto' }}>
          <table aria-label="加工坊秘方" className="mac-table mac-table--compact" style={{ minWidth: 960 }}>
            <thead>
              <tr>{columns.map(([key, label]) => (
                <th key={key} scope="col" aria-sort={sort?.key === key ? sort.direction === 1 ? 'ascending' : 'descending' : undefined}>
                  <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" style={{ whiteSpace: 'nowrap' }}
                    onClick={() => setSort((current) => ({ key, direction: current?.key === key && current.direction === 1 ? -1 : 1 }))}>
                    {label}{sort?.key === key && <span aria-hidden="true"> {sort.direction === 1 ? '↑' : '↓'}</span>}
                  </button>
                </th>
              ))}</tr>
            </thead>
            <tbody>{pager.pageItems.map((row) => (
              <tr
                key={row.id}
                tabIndex={0}
                onClick={() => onSelect(selectedRow === row ? 0 : row.id)}
                onKeyDown={(event) => {
                  if (event.key === 'Enter' || event.key === ' ') {
                    event.preventDefault();
                    onSelect(selectedRow === row ? 0 : row.id);
                  }
                }}
                style={{ cursor: 'pointer' }}
              >
                <td><input type="checkbox" className="mac-checkbox" aria-label={`选定${row.name}`} checked={selectedRow === row}
                  onClick={(event) => event.stopPropagation()}
                  onChange={() => onSelect(selectedRow === row ? 0 : row.id)} /></td>
                <td>{row.name}</td>
                <td>{row.level}</td>
                <td>{row.stock ?? '—'}</td>
                <td>{marker(row.ready)}</td>
                <td>{marker(row.learned)}</td>
                <td>{row.buyCoupon ?? '—'}</td>
                <td>{row.sellPrice}</td>
                <td>{row.minutes ?? '—'}</td>
                <td>{row.couponPerMinute?.toFixed(4) ?? '—'}</td>
                <td>{row.materials || '—'}</td>
              </tr>
            ))}</tbody>
          </table>
        </div>
        <TablePager pagination={pager} compact />
      </>}
    </div>
  );
}
