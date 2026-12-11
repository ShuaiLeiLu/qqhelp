import { useEffect, useState } from 'react';
import { api } from '../api';
import { NumericRule } from './NumericRule';

const plugin = '宝石合成_佚名_1_1_0';
const types = ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'];
const levels = Array.from({ length: 9 }, (_, index) => index + 1);
const versionLogs = [
  { version: '1.1.0', logs: [
    '卸载范围: 面板填守卫编号=只卸该守卫穿戴件, 留空=卸全部装备宝石',
    '新增: 高等级宝石耗尽时降级镶低级(默认关)',
    '镶嵌/卸载操作支持"系统繁忙"自动重试3次',
  ] },
  { version: '1.0.0', logs: ['初版发布: 宝石自动合成', '规则页: 选择宝石类型(多选) + 目标等级, 达到后停止'] },
];
function switchModel(raw: unknown) {
  return raw === true || raw === '' || raw === 'model-value' ? raw : false;
}
function limitGap(value: number | null) {
  return value === null ? null : Math.min(24, Math.max(1, value));
}
function readForm(saved: Record<string, unknown>, mounting = true) {
  const { gemTypes, gemTargetLv = '', embedLv = 7, ungemThreshold = 7,
    priorityHeroes = '', ignoreNames = '', embedOn = true } = saved;
  return {
    gemTypes: Array.isArray(gemTypes) ? [...gemTypes] as unknown[] : [],
    gemTargetLv, embedLv, ungemThreshold, priorityHeroes, ignoreNames,
    roundGap: !mounting && saved.roundGap === null ? null : limitGap(Number(saved.roundGap) || 12),
    embedOn: switchModel(embedOn), fallbackToLowLv: switchModel(saved.fallbackToLowLv),
  };
}

function LevelSelect({ value, allowEmpty, onChange }: {
  value: unknown; allowEmpty?: boolean; onChange: (value: number | '') => void;
}) {
  const known = (typeof value === 'number' && levels.includes(value)) || (allowEmpty && value === '');
  return <select value={known ? String(value) : 'saved'}
    onChange={e => onChange(e.target.value === '' ? '' : Number(e.target.value))}>
    {!known && <option disabled value="saved">{value == null || typeof value === 'object' ? '' : String(value)}</option>}
    {allowEmpty && <option value="" disabled>默认 8 级</option>}
    {levels.map(n => <option key={n} value={n}>{n} 级{allowEmpty && n === 1 ? '（跳过合成）' : ''}</option>)}
  </select>;
}

export function GemRules({ id }: { id: number }) {
  const [open, setOpen] = useState(false);
  const [ready, setReady] = useState(false);
  const [saving, setSaving] = useState(false);
  const [enabled, setEnabled] = useState(false);
  const [rule, setRule] = useState(() => readForm({}));
  const [message, setMessage] = useState('');
  const [version, setVersion] = useState(versionLogs[0]);
  const [tab,setTab] = useState<'rules'|'history'>('rules');
  const [saved,setSaved] = useState<{enabled:boolean;rule:Record<string,unknown>}>();
  useEffect(() => {
    if (!open || ready) return;
    let active = true;
    api.sharkRules(id).then(({ config }) => {
      if (!active) return;
      const entry = config[plugin];
      setSaved(entry ?? {enabled:false,rule:{}});
      setRule(readForm(entry?.rule ?? { roundGap: 6 }));
      setEnabled(Boolean(entry?.enabled));
      setReady(true);
    }).catch(error => { if (active) setMessage(String(error)); });
    return () => { active = false; };
  }, [id, open, ready]);
  const change = <K extends keyof typeof rule,>(key: K, value: typeof rule[K]) =>
    setRule(prev => ({ ...prev, [key]: value }));
  function removeType(index: number) {
    change('gemTypes', rule.gemTypes.filter((_, i) => i !== index));
  }
  async function save() {
    const roundGap = limitGap(rule.roundGap);
    change('roundGap', roundGap);
    setSaving(true);
    try {
      const values = { ...rule, roundGap };
      const changed = Object.fromEntries(Object.entries(values).filter(([key,value])=>
        JSON.stringify(value)!==JSON.stringify(saved?.rule[key])));
      const result = await api.saveSharkRule(id, plugin, { enabled:enabled===saved?.enabled ? undefined : enabled, rule:changed });
      const stored = {enabled:result.state.enabled ?? enabled,rule:{...saved?.rule,...changed,...result.state.rule}};
      setSaved(stored);
      setEnabled(stored.enabled);
      setRule(readForm(stored.rule,false));
      setMessage('宝石插件规则已保存');
    } catch (error) { setMessage(String(error)); }
    finally { setSaving(false); }
  }
  return <details onToggle={e => setOpen(e.currentTarget.open)}>
    <summary>宝石合成插件规则</summary>
    <nav aria-label="宝石插件设置页">
      <button type="button" aria-pressed={tab==='rules'} onClick={()=>setTab('rules')}>规则</button>
      <button type="button" aria-pressed={tab==='history'} onClick={()=>setTab('history')}>更新日志</button>
    </nav>
    <form hidden={tab!=='rules'} noValidate onSubmit={e => { e.preventDefault(); void save(); }}>
      <fieldset disabled={!ready || saving}><legend>后台轮询</legend>
        <label><input type="checkbox" checked={enabled} onChange={e => setEnabled(e.target.checked)} />启用宝石插件</label>
        <p>勾选后台合成的类型。留空时跳过该轮，面板可手动合成。</p>
        {types.map(t => <label key={t}><input type="checkbox" checked={rule.gemTypes.includes(t)}
          onChange={e => e.target.checked ? change('gemTypes', [...rule.gemTypes, t]) : removeType(rule.gemTypes.indexOf(t))} />{t}</label>)}
        {rule.gemTypes.length > 0 && <span className="mac-subbar">
          <button type="button" className="mac-btn" aria-label={`移除「${String(rule.gemTypes[0])}」`}
            onClick={() => removeType(0)}>{String(rule.gemTypes[0])} ×</button>
          {rule.gemTypes.length > 1 && <span aria-label="其余已选宝石类型">+{rule.gemTypes.length - 1}</span>}
        </span>}
        <button type="button" className="mac-btn" disabled={!rule.gemTypes.length} onClick={() => change('gemTypes', [])}>清空类型</button>
        <label>目标等级 <LevelSelect allowEmpty value={rule.gemTargetLv} onChange={v => change('gemTargetLv', v)} /></label>
        <NumericRule label="两轮间隔（小时）" raw={rule.roundGap} min={1} max={24} onChange={value => change('roundGap', value)} />
        <label><input type="checkbox" checked={rule.embedOn !== false} onChange={e => change('embedOn', e.target.checked)} />合成后逐孔镶嵌</label>
        <p>{(['embedLv', 'ungemThreshold'] as const).map((k, i) => <label key={k}>{i ? '自动卸载保护等级' : '镶嵌最低等级'}{' '}
          <LevelSelect value={rule[k]} onChange={v => change(k, v)} />{' '}</label>)}</p>
        <label>优先守卫（英文逗号分隔） <input placeholder="如 17,88" value={String(rule.priorityHeroes ?? '')} onChange={e => change('priorityHeroes', e.target.value)} /></label>
        <p><label>忽略装备关键词（英文逗号分隔） <input placeholder="如 史诗狂战" value={String(rule.ignoreNames ?? '')} onChange={e => change('ignoreNames', e.target.value)} /></label></p>
        <label><input type="checkbox" checked={rule.fallbackToLowLv !== false} onChange={e => change('fallbackToLowLv', e.target.checked)} />高级耗尽时镶入低级宝石</label>
        <p>每次合成消耗 3 颗同级宝石。后台按守卫编号的顺序处理，只填空孔。达到等级下限的宝石用尽时，默认保留空孔。</p>
        <p>镶嵌时依次优先处理史诗、精良、普通装备。同品质按狂战、战士、刺客、游侠排序，再比较星级和等级。武器使用红玛瑙，盔甲使用蓝水晶，戒指使用绿翡翠，饰品使用虎眼石。</p>
        <p>卸载保护等级用于自动流程。面板手动卸载会移除所选装备上所有等级的宝石。</p>
        <p><button className="mac-btn" type="submit">保存宝石规则</button></p>
      </fieldset>
    </form>
    {message && <p role="status">{message}</p>}
    {tab==='history' && <section><label>更新日志 <select value={version.version} onChange={e => setVersion(versionLogs[e.target.selectedIndex])}>
      {versionLogs.map(entry => <option key={entry.version}>{entry.version}</option>)}
    </select></label>
    <h4>{version.version}</h4>
    <ul>{version.logs.map(line => <li key={line}>{line}</li>)}</ul></section>}
  </details>;
}
