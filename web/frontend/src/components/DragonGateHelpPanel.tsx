import React, { useEffect, useState } from 'react';
import { api } from '../api';

const clock = new Intl.DateTimeFormat('zh-CN', {
  timeZone: 'Asia/Shanghai', month: '2-digit', day: '2-digit', hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false,
});

export function DragonGateHelpPanel({ id, enabled, qqList }: { id: number; enabled: boolean; qqList: string }) {
  const [open, setOpen] = useState(false);
  const [revision, setRevision] = useState(0);
  const [report, setReport] = useState<Awaited<ReturnType<typeof api.dragonGateHelp>>>();
  const [message, setMessage] = useState('');

  useEffect(() => {
    if (!open) return;
    let live = true;
    setReport(undefined);
    setMessage('正在读取互助信息');
    api.dragonGateHelp(id).then(result => {
      if (!live) return;
      setReport(result);
      setMessage(result.message ?? '');
    }).catch(error => {
      if (live) setMessage(String(error));
    });
    return () => { live = false; };
  }, [id, open, revision, enabled, qqList]);

  const rows = report?.rows ?? [];
  return (
    <section aria-label="鱼跃龙门互助">
      <div className="mac-subbar" style={{ justifyContent: 'space-between' }}>
        <button type="button" className="mac-btn mac-btn--sm" aria-expanded={open} onClick={() => setOpen(value => !value)}>
          鱼跃龙门互助
        </button>
        {open && <span className="mac-subbar-group">
          {Boolean(report?.updatedAt) && report && <span className="tabular">巡检更新 {clock.format(report.updatedAt * 1000)}</span>}
          <button type="button" className="mac-btn mac-btn--sm" onClick={() => setRevision(value => value + 1)}>刷新互助信息</button>
        </span>}
      </div>
      {open && message && <p role="status" style={{ color: 'var(--text-secondary)' }}>{message}</p>}
      {open && rows.length > 0 && <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact" aria-label="鱼跃龙门好友互助信息">
          <thead><tr><th scope="col">序号</th><th scope="col">好友信息</th><th scope="col">状态</th></tr></thead>
          <tbody>{rows.map(row => <tr key={row.qq}>
            <td className="tabular">{row.order}</td>
            <td>{row.nickname ? `${row.nickname} [${row.qq}]` : row.qq}</td>
            <td>{row.status.length ? row.status.join(' · ') : '待同步'}</td>
          </tr>)}</tbody>
        </table>
      </div>}
    </section>
  );
}
