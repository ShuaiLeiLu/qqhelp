import { useEffect, useRef, useState } from 'react';
import { api, type RingActivityState } from '../api';
import { ActivityInviteMode } from './ActivityInviteMode';
import { ringControls, ringVersions, type RingControl } from '../data/ringActivityControls';

type Rule = RingActivityState['rule'];
const sections = ['状态', '预警', '矿山', '农场', '牧场', '浮生若梦', '鱼跃龙门', '舌尖美食', '更新日志', '赞赏'];
const prefixes: Record<string, string> = { 矿山: 'app_farm', 农场: 'farm', 牧场: 'pasture' };

function read(rule: Rule, path: string) {
  const [key, sub] = path.split('.');
  return sub ? (rule[key] as Rule | undefined)?.[sub] : rule[key];
}

function RingSettings({ id }: { id: number }) {
  const [state, setState] = useState<RingActivityState>();
  const [changes, setChanges] = useState<Rule>({});
  const [enabled, setEnabled] = useState<boolean>();
  const [section, setSection] = useState('状态');
  const [sort, setSort] = useState<{ key: 'name' | 'id' | 'status'; direction: number }>();
  const [version, setVersion] = useState(ringVersions.length - 1);
  const [notice, setNotice] = useState('');
  const [busy, setBusy] = useState(false);
  const [syncError, setSyncError] = useState('');
  const [readError, setReadError] = useState('');
  const syncTimer = useRef<ReturnType<typeof setTimeout>>();
  const generation = useRef(0);
  function receive(next: RingActivityState) {
    setReadError('');
    setState(previous => previous ? {...previous, panel:next.panel ?? previous.panel} : next);
    if (!next.panel) {
      clearTimeout(syncTimer.current);
      setSyncError('还未同步数据, 稍后再刷新试试!');
      syncTimer.current=setTimeout(()=>setSyncError(''),2000);
    }
  }
  const refresh = async () => {
    const current=generation.current;
    try {
      const result=await api.ringActivity(id);
      if(current===generation.current) receive(result);
    } catch(e) { if(current===generation.current)setReadError(String(e)); }
  };
  useEffect(() => {
    void refresh();
    return () => { generation.current++; clearTimeout(syncTimer.current); };
  }, [id]);
  if (!state) return <p>{readError || '正在读取戒版设置…'} <button onClick={refresh} disabled={busy}>刷新</button></p>;
  const rule = { ...state.rule, ...changes };
  const edit = (path: string, value: unknown) => {
    const [key, sub] = path.split('.');
    setChanges(prev => ({ ...prev, [key]: sub ? { ...(rule[key] as Rule), [sub]: value } : value }));
  };
  const bulk = (selected: boolean) => {
    const patch = Object.fromEntries(Object.entries(rule)
      .filter(([key, value]) => key.startsWith(prefixes[section]) && Boolean(value) !== selected)
      .map(([key]) => [key, selected]));
    setChanges(prev => ({ ...prev, ...patch }));
  };
  const save = async () => {
    setBusy(true);
    try {
      const saved=await api.saveRingActivity(id, { enabled, rule: changes });
      setState(previous=>previous && {...previous,
        enabled:saved.state?.enabled ?? enabled ?? previous.enabled,
        rule:saved.state?.rule ?? {...previous.rule,...changes}});
      setChanges({}); setEnabled(undefined); setNotice('已保存');
    } catch (e) { setNotice(String(e)); }
    finally { setBusy(false); }
  };
  const control = (c: RingControl) => {
    const value = read(rule, c.path);
    const disabled = Boolean(c.gate && !read(rule, c.gate));
    const label = [c.group, c.group !== c.label ? c.label : ''].filter(Boolean).join(' · ');
    if (c.kind === 'textarea') return <label key={c.path}>{c.group} <textarea aria-label={c.group} rows={10} placeholder={c.label}
      value={String(value ?? '')} disabled={disabled} onChange={e => edit(c.path, e.target.value)} /></label>;
    if (c.kind === 'input') return <label key={c.path}>{label} <input value={String(value ?? '')} placeholder={c.placeholder}
      disabled={disabled} onChange={e => edit(c.path, e.target.value)} /></label>;
    if (c.kind === 'select' && c.path.endsWith('agree_model')) return <ActivityInviteMode key={c.path}
      label={label} value={value} disabled={disabled} onChange={v=>edit(c.path,v)}/>;
    if (c.kind === 'select' || c.kind === 'checkbox-group') {
      const areas = c.kind === 'checkbox-group';
      const values = Array.isArray(value) ? value : [];
      const total = areas ? 7 : c.path.endsWith('Exchange') ? 4 : 6;
      const itemLabel = areas ? '' : c.path.endsWith('Exchange') ? '物品' : '道具';
      return <fieldset key={c.path}><legend>{label}</legend>{Array.from({ length: total }, (_, i) => {
        const option = areas ? i + 1 : String(i);
        return <label key={option}><input type="checkbox" disabled={disabled} checked={values.includes(option)}
          onChange={e => edit(c.path, e.target.checked ? [...values, option] : values.filter((v,j) => areas ? v!==option : j!==values.indexOf(option)))} />{itemLabel}{i + 1}</label>;
      })}{!areas && values.length > 0 && <>
        <ol aria-label="已选顺序">{values.map((v,i) => {
          const text=typeof v === 'string' && /^[0-9]$/.test(v) && Number(v) < total
            ? itemLabel + (Number(v) + 1) : String(v);
          return <li key={i}>{text} <button type="button" disabled={disabled} aria-label={'移除 '+text}
            onClick={()=>edit(c.path,values.filter((_,j)=>j!==i))}>移除</button></li>;
        })}</ol>
        <button type="button" onClick={() => edit(c.path, [])}>清空</button>
      </>}</fieldset>;
    }
    return <label key={c.path}><input type="checkbox" checked={Boolean(value)} disabled={disabled}
      onChange={e => edit(c.path, e.target.checked)} /> {label}</label>;
  };
  const rows = (state.panel?.activityDatas ?? []).map((row, index) => ({ row, index }));
  if (sort) rows.sort((a, b) => {
    const left = a.row[sort.key], right = b.row[sort.key];
    if (left !== undefined && right !== undefined) {
      if (left < right) return -sort.direction;
      if (left > right) return sort.direction;
    }
    return (a.index - b.index) * sort.direction;
  });
  return <fieldset disabled={busy} style={{ display: 'grid', gap: 8 }}>
    <div><label><input type="checkbox" checked={enabled ?? state.enabled} onChange={e => setEnabled(e.target.checked)} /> 启用戒版调度</label>
      {' '}<button onClick={save} disabled={enabled === undefined && !Object.keys(changes).length}>保存设置</button>
      {' '}<button onClick={refresh}>刷新状态</button> <span role="status">{notice}</span></div>
    {syncError && <p role="alert">{syncError}</p>}
    {readError && <p role="alert">{readError}</p>}
    {state.panel?.warning && <strong role="alert">戒版活动执行失败，等待重试</strong>}
    <select aria-label="戒版设置页" value={section} onChange={e => setSection(e.target.value)}>
      {sections.map(s => <option key={s}>{s}</option>)}</select>
    {prefixes[section] && <div><button onClick={() => bulk(true)}>一键全选</button> <button onClick={() => bulk(false)}>一键取消</button></div>}
    {(section === '浮生若梦' || section === '鱼跃龙门') && <p>原包面板提示每天 10 点后处理。同意所有会接受可用邀请。只限邀请会忽略名单外的申请，拒绝非邀会主动拒绝名单外的申请。</p>}
    {section === '舌尖美食' && <details><summary>食谱提交说明</summary>
      请先种植所需材料。原包提示活动最后一天 20 点后提交和刷新。体力足够时，可重复提交所选区域的食谱，每次消耗区域编号加一的体力。
    </details>}
    {section === '状态' && <table><thead><tr>{(['name', 'id', 'status'] as const).map((key, i) =>
      <th key={key} aria-sort={sort?.key === key ? (sort.direction === 1 ? 'ascending' : 'descending') : 'none'}>
        <button onClick={() => setSort(prev => prev?.key !== key ? { key, direction: 1 } :
          prev.direction === 1 ? { key, direction: -1 } : undefined)}>
          {['名称', 'ID', '状态'][i]}</button></th>)}</tr></thead><tbody>{rows.map(({ row, index }) =>
      <tr key={index}><td>{row.name}</td><td>{row.id}</td><td>{row.status}</td></tr>)}</tbody></table>}
    {ringControls.filter(c => c.section === section).map(control)}
    {section === '更新日志' && <><select aria-label="插件版本" value={version} onChange={e => setVersion(Number(e.target.value))}>
      {ringVersions.map((v, i) => <option value={i} key={i}>{v.version} ({v.date})</option>)}</select>
      <ul>{ringVersions[version].logs.map((line, i) => <li key={i}>{line}</li>)}</ul></>}
    {section === '赞赏' && <div><p>微信扫码赞赏原作者。如需激活码或定制服务，请在赞赏备注中留下联系 QQ。</p>
      <img src="/shark-ring-support.png" width={200} height={200} alt="原作者的微信赞赏码" /></div>}
  </fieldset>;
}

export function RingActivityPanel({ id }: { id: number }) {
  const [opened, setOpened] = useState(false);
  return <details onToggle={event => { if (event.currentTarget.open) setOpened(true); }}>
    <summary>活动[戒] 2.7.1</summary>{opened && <RingSettings id={id} />}
  </details>;
}
