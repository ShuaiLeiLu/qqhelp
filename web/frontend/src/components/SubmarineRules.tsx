import { useEffect, useState } from 'react';
import { api } from '../api';
import { fields, help, logs } from '../data/submarineRules.json';

const plugin = '潜艇自动化_柠檬_1_0_8';

export function SubmarineRules({ id }: { id: number }) {
  const [rule, setRule] = useState<Record<string, unknown>>();
  const [enabled, setEnabled] = useState(false);
  const [notice, setNotice] = useState('');
  const [filters, setFilters] = useState<Record<string, string>>({});
  const [saving, setSaving] = useState(false);
  const [view, setView] = useState('设置');
  const [version, setVersion] = useState(logs[logs.length - 1]);
  useEffect(() => {
    let active = true;
    api.sharkRules(id).then(({ config }) => {
      if (active) { setRule(config[plugin].rule); setEnabled(config[plugin].enabled); }
    }).catch(error => { if (active) setNotice(String(error)); });
    return () => { active = false; };
  }, [id]);
  async function save() {
    if (!rule || saving) return;
    setSaving(true);
    try { await api.saveSharkRule(id, plugin, { enabled, rule }); setNotice('已保存潜艇插件规则'); }
    catch (error) { setNotice(String(error)); }
    finally { setSaving(false); }
  }
  return <details>
    <summary>潜艇自动化 · 柠檬 1.0.8</summary>
    {notice && <p role="status">{notice}</p>}
    <div role="group" aria-label="规则页签">
      {['设置','说明','更新日志'].map(name => <button key={name} type="button" aria-pressed={view === name}
        onClick={() => { if (view !== name) { setView(name); setFilters({}); } }}>{name}</button>)}
    </div>
    {view === '设置' && rule && <fieldset disabled={saving}>
      <legend>插件设置</legend>
      <label><input type="checkbox" checked={enabled} onChange={e => setEnabled(e.target.checked)} />启用账号插件</label>
      <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(210px, 1fr))', gap: 8 }}>
        {fields.map(field => {
          const value = rule[field.key];
          const set = (v: unknown) => setRule(prev => ({ ...prev, [field.key]: v }));
          if (field.type === 'muti-select') {
            const selected: unknown[] = Array.isArray(value) ? value : [];
            const remove = (index: number) => set(selected.filter((_, i) => i !== index));
            return <fieldset key={field.key} title={field.ph}><legend>{field.title}</legend>
              <input aria-label={`筛选${field.title}`} placeholder="筛选" value={filters[field.key] ?? ''}
                onChange={e => setFilters(prev => ({ ...prev, [field.key]: e.target.value }))} />
              <div style={{ maxHeight: 120, overflowY: 'auto' }}>
                {field.options?.filter(o => o.name.toLowerCase().includes((filters[field.key] ?? '').toLowerCase()))
                  .map(o => <label key={o.value} style={{ display: 'block' }}>
                    <input type="checkbox" checked={selected.includes(o.value)} onChange={e =>
                      e.target.checked ? set([...selected, o.value]) : remove(selected.indexOf(o.value))} />{o.name}
                  </label>)}
              </div>
              {selected.map((entry,index) => {
                const label = field.options?.find(o => o.value === entry)?.name ?? String(entry);
                return <button type="button" key={index} aria-label={'移除「'+label+'」'}
                  onClick={() => remove(index)}>{label} ×</button>;
              })}
              <button type="button" disabled={!selected.length} onClick={() => set([])}>清空{field.title}</button>
            </fieldset>;
          }
          const selectedOption = field.options?.find(option => option.value === value);
          return <label key={field.key} title={field.ph} style={{ display: 'grid' }}>
            {field.title}
            {field.type === 'text' ? <input value={String(value ?? '')} placeholder={field.ph} onChange={e => set(e.target.value)} /> :
              field.type === 'checkbox' ? <input type="checkbox" checked={value === true || value === 1} onChange={e => set(Number(e.target.checked))} /> :
              <select aria-label={field.title} value={selectedOption ? String(selectedOption.value) : ''}
                onChange={e => set(Number(e.target.value))}>
                {!selectedOption && <option value="" disabled>{value == null || value === '' ? field.ph : String(value)}</option>}
                {field.options?.map(o => <option key={o.value} value={o.value}>{o.name}</option>)}
              </select>}
          </label>;
        })}
      </div>
      <button type="button" onClick={() => void save()}>保存插件设置</button>
    </fieldset>}
    {view === '说明' && <section aria-label="说明">{help.map(h => <p key={h.title}><strong>{h.title}</strong>　{h.text}</p>)}</section>}
    {view === '更新日志' && <section aria-label="更新日志"><select aria-label="版本" value={version.version} onChange={e => setVersion(logs[e.target.selectedIndex])}>
      {logs.map(v => <option key={v.version} value={v.version}>{v.version} ({v.date})</option>)}
    </select><h4>{version.version} - {version.date}</h4><ul>{version.notes.map(note => <li key={note}>{note}</li>)}</ul></section>}
  </details>;
}
