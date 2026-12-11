import React, { useEffect, useState } from 'react';
import { api, type Status } from '../api';
import { EmptyState, SegmentedControl, TablePager, usePagination } from './MacControls';

const VIEWS = [
  { value: 'teams', label: '操作面板' },
  { value: 'personal', label: '个人记录' },
  { value: 'members', label: '全员记录' },
  { value: 'family-ranking', label: '族内排行' },
  { value: 'player-ranking', label: '个人榜' },
  { value: 'families', label: '家族榜' },
] as const;
type View = typeof VIEWS[number]['value'];

export function ZxzPanel({ id, enabled, outfitEnabled, onStatusUpdate }: {
  id: number;
  enabled: boolean;
  outfitEnabled: boolean;
  onStatusUpdate?: (status: Status) => void;
}) {
  const [open, setOpen] = useState(false);
  const [view, setView] = useState<View>('teams');
  const [report, setReport] = useState<Awaited<ReturnType<typeof api.zxzPanel>>>();
  const [notice, setNotice] = useState('');
  const [actionNotice, setActionNotice] = useState('');
  const [revision, setRevision] = useState(0);
  const [working, setWorking] = useState(false);

  useEffect(() => {
    if (!open) return;
    let live = true;
    setReport(undefined);
    setNotice('正在读取诛仙阵数据');
    api.zxzPanel(id, view).then(result => {
      if (!live) return;
      setReport(result);
      setNotice(result.message ?? '');
    }).catch(error => {
      if (live) setNotice(String(error));
    });
    return () => { live = false; };
  }, [open, id, enabled, view, revision]);

  const outfit = async (team: number, action: 'zxz_dress_team' | 'zxz_undress_team') => {
    setWorking(true);
    setActionNotice('');
    try {
      const response = await api.nativeAction(id, 'mp_battles', action, { team });
      setActionNotice(response.result.message);
      onStatusUpdate?.(response.status);
      setRevision(value => value + 1);
    } catch (error) {
      setActionNotice(String(error));
    } finally {
      setWorking(false);
    }
  };
  const rows = report?.rows ?? [];
  const pager = usePagination(rows, 20, `${id}|${view}|${revision}`);

  return (
    <section aria-label="诛仙阵明细">
      <div className="mac-subbar" style={{ justifyContent: 'space-between' }}>
        <button type="button" className="mac-btn mac-btn--sm" aria-expanded={open} onClick={() => setOpen(value => !value)}>
          诛仙阵明细
        </button>
        {open && <button type="button" className="mac-btn mac-btn--sm" disabled={working}
          onClick={() => setRevision(value => value + 1)}>刷新诛仙阵</button>}
      </div>
      {open && <>
        <SegmentedControl<View> ariaLabel="诛仙阵明细页签" value={view} onChange={next => {
          setActionNotice('');
          setView(next);
        }} options={VIEWS.map(item => item)} />
        {(notice || actionNotice) && <p role="status" style={{ color: 'var(--text-secondary)' }}>{notice || actionNotice}</p>}
        {!!rows.length && <div className="mac-table-wrap">
          <table className="mac-table mac-table--compact" aria-label={VIEWS.find(item => item.value === view)?.label}>
            <thead><tr>{report?.columns.map(label => <th scope="col" key={label}>{label}</th>)}
              {view === 'teams' && <th scope="col">操作</th>}
            </tr></thead>
            <tbody>{pager.pageItems.map((row, index) => <tr key={row.team ?? index}>
              {row.cells.map((value, column) => <td key={column}>{value}</td>)}
              {row.team !== undefined && <td>
                <span className="mac-subbar-group">
                  <button type="button" className="mac-btn mac-btn--sm" disabled={working || !outfitEnabled}
                    aria-label={`第 ${row.team} 队换装`} onClick={() => void outfit(row.team!, 'zxz_dress_team')}>换装</button>
                  <button type="button" className="mac-btn mac-btn--sm" disabled={working || !outfitEnabled}
                    aria-label={`第 ${row.team} 队卸装`} onClick={() => void outfit(row.team!, 'zxz_undress_team')}>卸装</button>
                </span>
              </td>}
            </tr>)}</tbody>
          </table>
        </div>}
        {report?.ok && !rows.length && <EmptyState title="暂无记录" />}
        {!!rows.length && <TablePager pagination={pager} />}
      </>}
    </section>
  );
}
