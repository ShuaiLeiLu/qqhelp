import React, { useEffect, useId, useRef, useState } from 'react';
import { NumericRule } from './NumericRule';
import { api, type LingbaoRule } from '../api';
import { ContextMenu, useContextMenu } from './MacControls';

const defaults: LingbaoRule = {
  setorder: 0, setindex: '', setindex_list: [], time_interval: 60,
  xzlb_cj: [], txlb_cj: [], xzlb_lingcui_choice: 1, tx_szlb_pool: 1,
  forbid_1star: false, forbid_1level: false, forbid_same_quality: false, forbid_locked: false,
};
const protections = {
  forbid_1star: '非1星灵宝', forbid_1level: '非1级灵宝',
  forbid_same_quality: '非同品质灵宝', forbid_locked: '锁定灵宝',
} as const;
const draws = ['免费一次', '神铸一次', '神铸十次', '领取累抽奖励'];
const guardOrders = [1,2,30,35,40,45,50];
function addIndices(rule: LingbaoRule): LingbaoRule {
  if (!rule.setindex?.trim()) return rule;
  const additions = rule.setindex.split(/[,，]/).map(s => s.trim()).filter(s => /^\d+$/.test(s)).map(Number);
  if (!additions.length) return { ...rule, setindex: '' };
  const existing = rule.setindex_list ?? [];
  const newIndices = [...new Set(additions)].filter(n => !existing.includes(n));
  return { ...rule, setindex: '', setindex_list: [...existing, ...newIndices] };
}

export function SharkLingbaoPanel({ id }: { id: number }) {
  const [tab, setTab] = useState('神铸灵宝');
  const [rule, setRule] = useState(defaults);
  const [enabled, setEnabled] = useState(false);
  const [loaded, setLoaded] = useState(false);
  const [dirty, setDirty] = useState(false);
  const [saving, setSaving] = useState(false);
  const [message, setMessage] = useState('');
  const [panelError, setPanelError] = useState('');
  const refreshPanel = useRef<(() => void) | undefined>(undefined);
  const [panelLoaded, setPanelLoaded] = useState(false);
  const [custom, setCustom] = useState(false);
  const groupId = useId();
  const [counts, setCounts] = useState<{ gold: number; purple: number; blue: number }>();
  const [menu, openMenu, closeMenu] = useContextMenu();
  const canOrganize = !!counts;
  const guardNumbers = rule.setindex_list ?? [];
  useEffect(() => { if (!canOrganize) closeMenu(); }, [canOrganize, closeMenu]);
  useEffect(() => {
    let active = true;
    api.lingbaoSettings(id).then(state => {
      if (!active) return;
      const initial = addIndices({ ...defaults, ...state.rule });
      setRule(initial);
      setDirty(Boolean(state.rule.setindex?.trim()));
      setEnabled(state.enabled);
      setCustom(![60, 360, 720, 1440].includes(initial.time_interval));
      setLoaded(true);
    }).catch(error => { if (active) setMessage(String(error)); });
    return () => { active = false; };
  }, [id]);
  useEffect(() => {
    let revision: number | undefined;
    let generation: number | undefined;
    let active = true, latestRead = 0;
    async function read() {
      const ticket = ++latestRead;
      try {
        const data = await api.lingbaoPanel(id);
        if (active && ticket === latestRead) {
          revision = data.revision;
          generation = data.generation;
          setCounts(data.counts);
          setPanelLoaded(true);
          setPanelError('');
        }
      } catch (error) { if (active && ticket === latestRead) setPanelError(String(error)); }
    }
    async function poll() {
      const ticket = latestRead;
      try {
        const check = await api.lingbaoPanelRevision(id);
        if (!active) {
          if (check.pending) void read();
          return;
        }
        if (ticket !== latestRead) {
          // A pending reply still requests a refresh after a read from the same instance.
          if (check.pending && check.generation === generation) void read();
          return;
        }
        const reloaded = generation !== undefined && generation !== check.generation;
        if (reloaded) {
          latestRead++;
          setCounts(undefined);
          setPanelError('');
          setPanelLoaded(true);
        }
        const changed = check.pending || (!reloaded && revision !== undefined && check.revision !== revision);
        generation = check.generation;
        revision = check.revision;
        if (changed) void read();
      } catch (error) {
        if (active) console.error('检查灵宝面板刷新状态失败', error);
      }
    }
    refreshPanel.current = read;
    void read();
    const timer = setInterval(poll, 5000);
    return () => { active = false; refreshPanel.current = undefined; clearInterval(timer); };
  }, [id]);
  function change<K extends keyof LingbaoRule>(key: K, value: LingbaoRule[K]) {
    setRule(previous => ({ ...previous, [key]: value }));
    setDirty(true);
  }
  async function submit(organize: boolean) {
    const refreshAfterOperation = refreshPanel.current;
    if (!organize) setSaving(true);
    try {
      if (organize) {
        setMessage((await api.organizeLingbao(id)).summary);
        refreshAfterOperation?.();
      } else {
        const submitted=addIndices(rule);
        await api.saveLingbao(id, enabled, submitted);
        setRule(submitted);
        setDirty(false);
        setMessage('规则已保存');
      }
    } catch (error) { setMessage(String(error)); }
    finally { if (!organize) setSaving(false); }
  }
  return <section>
    <h3>灵宝自动处理（王叔 1.6.1）</h3>
    {panelError && <p role="alert">{panelError}</p>}
    <p>{counts ? `未穿金色 ${counts.gold}　未穿紫色 ${counts.purple}　未穿蓝色 ${counts.blue}` : panelLoaded ? '暂无面板数据' : !panelError && '正在读取魔法池…'}</p>
    {counts && <button type="button" disabled={!canOrganize} aria-haspopup="menu" aria-expanded={!!menu}
      onClick={event => menu ? closeMenu() : openMenu(event, [{ label: '一键整理', onClick: () => void submit(true) }])}>操作</button>}
    <ContextMenu menu={canOrganize ? menu : null} close={closeMenu} />
    {dirty && counts && <p>规则尚未保存，一键整理使用已保存的规则。</p>}
    <fieldset disabled={!loaded || saving}>
      <legend>插件规则</legend>
      <label><input type="checkbox" checked={enabled} onChange={e => { setEnabled(e.target.checked); setDirty(true); }} />启用自动处理</label>
      <p>{['神铸灵宝', '自动穿戴', '使用说明'].map(name =>
        <button key={name} aria-pressed={name === tab} onClick={() => setTab(name)}>{name}</button>)}</p>
      {tab === '神铸灵宝' && <>
        {(['xzlb_cj', 'txlb_cj'] as const).map(key => <fieldset key={key}>
          <legend>{key === 'xzlb_cj' ? '常驻' : '特选'}灵宝抽奖</legend>
          {draws.map((name, i) => <label key={name}><input type="checkbox" checked={rule[key].includes(i + 1)}
            onChange={e => {
              const next = [...rule[key]];
              if (e.target.checked) next.push(i + 1);
              else next.splice(next.indexOf(i + 1), 1);
              change(key, next);
            }} />{name}</label>)}
          {rule[key].map((value,index) => <button key={index} type="button"
            aria-label={`移除第${index + 1}项${key === 'xzlb_cj' ? '常驻' : '特选'}抽奖方式`}
            onClick={() => change(key,rule[key].filter((_,position)=>position !== index))}>
            {typeof value === 'number' && draws[value - 1] || String(value)} ×
          </button>)}
        </fieldset>)}
        {([
          ['xzlb_lingcui_choice','灵粹用于',['常驻灵宝','特选灵宝']],
          ['tx_szlb_pool','特选位置',['玉、扇、剑','琴、氅、瓶']],
        ] as const).map(([key,title,choices]) => <fieldset key={key}><legend>{title}</legend>
          {choices.map((label,index) => <label key={label}>
            <input type="radio" name={groupId+key} checked={rule[key] === index+1}
              onChange={() => change(key,index+1)} />{label}
          </label>)}
        </fieldset>)}
      </>}
      {tab === '自动穿戴' && <>
        <label>替换逻辑 <select value={guardOrders.includes(rule.setorder) ? rule.setorder : 'saved'} onChange={e => change('setorder', Number(e.target.value))}>
          {!guardOrders.includes(rule.setorder) && <option value="saved" disabled>
            {rule.setorder==null || typeof rule.setorder==='object' || String(rule.setorder)==='' ? '请选择替换逻辑' : String(rule.setorder)}
          </option>}
          <option value={1}>关闭</option><option value={2}>指定守卫序号</option>
          {[30, 35, 40, 45, 50].map(n => <option value={n} key={n}>{n}级{n < 50 && '及以上'}</option>)}
        </select></label>
        {rule.setorder === 2 && <p><label>守卫序号 <input value={rule.setindex ?? ''} placeholder="以逗号分隔，回车确认"
          onChange={e => change('setindex', e.target.value)} onBlur={() => setRule(addIndices)}
          onKeyDown={e => { if (e.key === 'Enter') setRule(addIndices); }} /></label>
          {rule.setindex && <button type="button" onMouseDown={e => e.preventDefault()}
            onClick={() => change('setindex', '')}>清空输入</button>}
          {guardNumbers.map((n, i) => <button type="button" key={`${i}-${n}`} aria-label={`删除守卫 ${n}`} onClick={() => {
            setRule(previous=>({...previous,setindex_list:(previous.setindex_list ?? []).filter(x=>x!==n)}));
            setDirty(true);
          }}>{n} ×</button>)}
          {guardNumbers.length > 0 && <button onClick={() => change('setindex_list', [])}>清空全部</button>}</p>}
        <fieldset><legend>禁止替换</legend>{(Object.keys(protections) as (keyof typeof protections)[]).map(key =>
          <label key={key}><input type="checkbox" checked={rule[key]} onChange={e => change(key, e.target.checked)} />{protections[key]}</label>)}</fieldset>
      </>}
      {tab === '使用说明' && <section>
        <h4>神铸灵宝</h4>
        <p>特选池仅在活动期间开放。「灵粹用于」选择常驻时，特选池只使用免费次数。「特选位置」决定特选池包含哪三种装备。</p>
        <h4>自动穿戴</h4>
        <p>选择「指定守卫序号」后，用逗号分隔编号，按回车确认。整理按录入顺序逐人执行。可在「魔法池守卫信息」查看编号。选择等级门槛则处理达标守卫。</p>
        <p>替换时依次比较品质、战力和属性总和。四项保护分别检查已穿灵宝的星级、等级、与候选品质是否相同，以及游戏内的锁定状态。</p>
      </section>}
      <fieldset><legend>执行间隔</legend>
        {[1,6,12,24].map(hours => <label key={hours}>
          <input type="radio" name={groupId+'interval'} checked={!custom && rule.time_interval === hours*60}
            onChange={() => { setCustom(false); change('time_interval',hours*60); }} />{hours}小时
        </label>)}
        <label><input type="radio" name={groupId+'interval'} checked={custom} onChange={() => setCustom(true)} />自定义</label>
        {custom && <NumericRule label="分钟" raw={rule.time_interval || null} min={1} max={3600}
          onChange={value => change('time_interval', value ?? 0)} />}
      </fieldset>
      <button disabled={!dirty || !Number.isFinite(rule.time_interval) || rule.time_interval < 1 || rule.time_interval > 3600} onClick={() => void submit(false)}>保存规则</button>
    </fieldset>
    {message && <p role="status">{message}</p>}
  </section>;
}
