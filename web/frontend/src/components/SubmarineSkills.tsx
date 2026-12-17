import { useEffect, useState } from 'react';
import type { NativeRow } from '../api';
import { MacModal } from './ConfirmDialog';

interface Props {
  rows: NativeRow[];
  ships: NativeRow[];
  busy: boolean;
  run: (action: string, label: string, data?: Record<string, unknown>) => Promise<void>;
}

function nextDirection(current: number) {
  return current === 0 ? 1 : current === 1 ? -1 : 0;
}

export function SubmarineSkills({ rows, ships, busy, run }: Props) {
  const [install, setInstall] = useState<{ skillindex: string | number; name: string; ship: string | number; slot: string } | null>(null);
  const [sort, setSort] = useState<{ key: 'index' | 'level'; direction: number }>();
  const [warning, setWarning] = useState('');
  const [fragSort, setFragSort] = useState(0);
  const skills = rows.filter(row => row.id.startsWith('skill-'));
  const fragments = rows.filter(row => row.id.startsWith('frag-'));
  const hasSkills=skills.length>0, hasFragments=fragments.length>0;
  useEffect(()=>{if(!hasSkills)setSort(undefined);},[hasSkills]);
  useEffect(()=>{if(!hasFragments)setFragSort(0);},[hasFragments]);
  const showInstall = install !== null;
  const shipIndexOf = (row: NativeRow) => row.voyage?.index ?? Number(row.id.slice(4));
  const selectedShip = install ? ships.find(row=>shipIndexOf(row)===install.ship) : undefined;
  function changeSort(key: 'index' | 'level') {
    setSort(prev => ({ key, direction: nextDirection(prev?.key === key ? prev.direction : 0) }));
  }
  if (sort?.direction) {
    const value = (r: NativeRow) => sort.key === 'index' ? r.action?.payload?.skillindex ?? Number(r.id.slice(6)) : r.action?.payload?.level;
    skills.sort((a, b) => {
      const left=value(a), right=value(b);
      if(typeof left==='string' && typeof right==='string')return left<right?-1:left>right?1:0;
      return Number(left)-Number(right);
    });
    if (sort.direction < 0) skills.reverse();
  }
  if (fragSort) {
    fragments.sort((a, b) => Number(a.col1) - Number(b.col1));
    if (fragSort < 0) fragments.reverse();
  }
  if (!skills.length && !fragments.length && !showInstall) return null;
  return <>
    {skills.length > 0 && <div className="mac-table-wrap"><table className="mac-table mac-table--compact">
      <caption className="mac-table-caption">技能列表</caption>
      <thead><tr><th><button type="button" className="mac-sort-btn" onClick={() => changeSort('index')}>序号</button></th>
        <th>名称</th><th><button type="button" className="mac-sort-btn" onClick={() => changeSort('level')}>等级</button></th><th>效果</th><th>位置</th><th>碎片/升级所需</th><th>操作</th></tr></thead>
      <tbody>{skills.map(row => <tr key={row.id}><td className="tabular">{row.id.slice(6)}</td><td>{String(row.action?.payload?.name ?? row.name)}</td>
        <td className="tabular">{String(row.action?.payload?.level ?? '')}</td><td>{row.col1}</td><td>{row.status}</td><td className="tabular">{row.col2.replace(/^碎片 /,'')}</td>
        <td><div style={{ display: 'inline-flex', gap: 6, flexWrap: 'wrap' }}><span title={row.action?.disabled ? (Number(row.action.payload?.level) >= 10 ? '已满级' :
          `碎片不足, 升级需要${Number(row.action.payload?.level) * 50}个`) : undefined}>
          <button type="button" className="mac-btn mac-btn--sm" disabled={busy || row.action?.disabled} onClick={() => void run('skill_levelup', '升级', row.action?.payload)}>升级</button></span>
          <button type="button" className="mac-btn mac-btn--sm" disabled={busy} onClick={() => {
            setWarning('');
            const index=row.action?.payload?.skillindex;
            setInstall({ skillindex: typeof index==='string' || typeof index==='number' ? index : Number(row.id.slice(6)),
              name: String(row.action?.payload?.name ?? '技能'), ship: '', slot: '' });
          }}>安装</button></div></td></tr>)}</tbody>
    </table></div>}
    {fragments.length > 0 && <div className="mac-table-wrap"><table className="mac-table mac-table--compact"><caption className="mac-table-caption">技能碎片</caption>
      <thead><tr><th>碎片名称</th><th><button type="button" className="mac-sort-btn" onClick={() => setFragSort(nextDirection)}>数量</button></th><th>操作</th></tr></thead>
      <tbody>{fragments.map(row => <tr key={row.id}><td>{row.name}</td><td className="tabular">{row.col1}</td><td>
        <button type="button" className="mac-btn mac-btn--sm" disabled={busy || row.action?.disabled} onClick={() => void run('skill_compose', '合成', row.action?.payload)}>合成</button>
      </td></tr>)}</tbody>
    </table></div>}
    <MacModal
      open={Boolean(install && showInstall)}
      title="安装技能"
      ariaLabel="安装技能"
      size="sm"
      onClose={() => setInstall(null)}
      footer={install && (
        <>
          <span />
          <div className="mac-modal-footer-actions">
            <button type="button" className="mac-btn" onClick={() => setInstall(null)}>取消</button>
            <button
              type="button"
              className="mac-btn mac-btn--primary"
              disabled={busy}
              onClick={() => {
                if (!install.ship || !install.slot) {
                  setWarning('请先选择潜艇和槽位!');
                  return;
                }
                const shipIndex = install.ship;
                const shipName = selectedShip?.shipName ?? '';
                setInstall(null);
                void run('skill_install', '安装', { skillindex: install.skillindex, name: install.name, shipIndex, shipName, bit: Number(install.slot) });
              }}
            >
              确定安装
            </button>
          </div>
        </>
      )}
    >
      {install && (
        <div style={{ display: 'flex', flexDirection: 'column', gap: 10 }}>
          <div style={{ fontSize: 13, fontWeight: 600, color: 'var(--text-primary)' }}>
            {install.name} (序号{install.skillindex})
          </div>
          <label className="mac-field-inline">
            潜艇
            <select
              className="mac-select"
              aria-label="潜艇"
              value={selectedShip?.id.slice(4) ?? (install.ship ? '__missing__' : '')}
              onChange={e => {
                const row=ships.find(r=>r.id.slice(4)===e.target.value);
                setInstall({ ...install, ship:row ? shipIndexOf(row) : '' });
              }}
            >
              <option value="">选择潜艇</option>
              {!!install.ship && !selectedShip && <option disabled value="__missing__">{install.ship}</option>}
              {ships.map(r => <option key={r.id} value={r.id.slice(4)}>{r.installLabel ?? `${r.name} · ${r.status} · ${r.col2}`}</option>)}
            </select>
          </label>
          <label className="mac-field-inline">
            槽位
            <select
              className="mac-select"
              aria-label="槽位"
              value={install.slot}
              onChange={e => setInstall({ ...install, slot: e.target.value })}
            >
              <option value="">选择槽位</option>
              {[1,2,3].map(bit => <option key={bit} value={bit}>槽{bit}</option>)}
            </select>
          </label>
          {warning && (!install.ship || !install.slot) && (
            <div className="mac-notice mac-notice--danger" role="alert">{warning}</div>
          )}
        </div>
      )}
    </MacModal>
  </>;
}
