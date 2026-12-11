import { useEffect, useState } from 'react';
import { api, type FamilyField, type SharkRuleState } from '../api';

const pluginId = '牧场家族任务与商店_朝暮夕阳_6_5';

export function RanchFamilyRules({ id }: { id: number }) {
  const [fields, setFields] = useState<FamilyField[]>([]);
  const [settings, setSettings] = useState<SharkRuleState>();
  const [message, setMessage] = useState('');
  const [saving, setSaving] = useState(false);
  useEffect(() => {
    let current = true;
    Promise.all([api.familyFields(), api.sharkRules(id)]).then(([fields, settings]) => {
      if (current) { setFields(fields); setSettings(settings.config[pluginId]); }
    }).catch(error => { if (current) setMessage(String(error)); });
    return () => { current = false; };
  }, [id]);

  function change(key: string, value: unknown) {
    setSettings(prev => prev && { ...prev, rule: { ...prev.rule, [key]: value } });
    setMessage('');
  }
  async function save() {
    if (!settings) return;
    setSaving(true);
    try {
      const { state } = await api.saveSharkRule(id, pluginId, settings);
      setSettings(state);
      setMessage('已保存');
    }
    catch (error) { setMessage(String(error)); }
    finally { setSaving(false); }
  }
  return <details>
    <summary>牧场家族任务与商店 6.5 · 插件规则</summary>
    {settings && <fieldset disabled={saving}>
      <label><input type="checkbox" checked={settings.enabled}
        onChange={e => { setSettings({ ...settings, enabled: e.target.checked }); setMessage(''); }} />启用插件</label>
      {fields.map(field => {
        const value = settings.rule[field.key];
        const chosen = Array.isArray(value) ? value : [];
        return <div key={field.key} style={{ marginBlock: 8 }}>
          {field.kind === 'multi' ? <details>
            <summary>{field.label}</summary>
            <fieldset><legend>{field.label}</legend>
              {field.options?.map(option => <label key={option.value}>
                <input type="checkbox" checked={chosen.includes(option.value)} onChange={e => {
                  const index = chosen.indexOf(option.value);
                  change(field.key, e.target.checked ? [...chosen, option.value] : chosen.filter((_, i) => i !== index));
                }} />{option.label}
              </label>)}
            </fieldset>
          </details> : <label>{field.label}{' '}{field.kind === 'text'
            ? <input value={String(value ?? '')} placeholder={field.placeholder} onChange={e => change(field.key, e.target.value)} />
            : <select aria-label={field.label} value={String(value ?? '')}
                onChange={e => change(field.key, Number(e.target.value))}>
                {value == null && <option value="" disabled>{field.placeholder}</option>}
                {field.options?.map(o => <option key={o.value} value={o.value}>{o.label}</option>)}
              </select>}
        </label>}
        {field.kind === 'text' && String(value ?? '') !== '' && <button type="button"
          aria-label={'清空' + field.label} onClick={() => change(field.key, '')}>清空</button>}
        {field.kind === 'multi' && (chosen.length ? <ol aria-label={field.label + '已选顺序'}>
          {chosen.map((item, index) => {
            const name = field.options?.find(option => option.value === item)?.label ?? String(item);
            return <li key={index}>{name} <button type="button" aria-label={'移除' + name}
              onClick={() => change(field.key, chosen.filter((_, i) => i !== index))}>移除</button></li>;
          })}
        </ol> : <span>{field.placeholder}</span>)}
        {field.help && <details><summary aria-label={field.label + '说明'}>?</summary>{field.help}</details>}</div>;
      })}
      <label><input type="checkbox" checked={settings.rule.jlqy_paid_gift === true}
        onChange={e => change('jlqy_paid_gift', e.target.checked)} />允许精灵奇遇购买返利礼包二（配置价格 500）</label>
      <p><button type="button" onClick={save}>保存插件规则</button></p>
    </fieldset>}
    {message && <p role="status">{message}</p>}
  </details>;
}
