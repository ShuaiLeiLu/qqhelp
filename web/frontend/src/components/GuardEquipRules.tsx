import { api } from '../api';
import { useEffect, useState } from 'react';

const pluginId = '守卫装备管理_佚名_1_0_0';
const labels = ['普通', '精良', '史诗'];

export function GuardEquipRules({ id }: { id: number }) {
  const [open, setOpen] = useState(false);
  const [ready, setReady] = useState(false);
  const [saving, setSaving] = useState(false);
  const [enabled, setEnabled] = useState(false);
  const [rawQualities, setRawQualities] = useState<unknown>();
  const qualities = (Array.isArray(rawQualities) ? rawQualities : String(rawQualities ?? '').split(/[,，\s]+/))
    .map(Number).filter(q => q >= 1 && q <= 3);
  function toggleQuality(value: number) {
    const next = [...qualities];
    const index = next.indexOf(value);
    if (index < 0) next.push(value);
    else next.splice(index, 1);
    setRawQualities(next);
  }
  function removeQuality(index: number) {
    setRawQualities(qualities.filter((_, position) => position !== index));
  }
  const [message, setMessage] = useState('');
  useEffect(() => {
    if (!open || ready) return;
    let current = true;
    api.sharkRules(id).then(({ config }) => {
      if (!current) return;
      const saved = config[pluginId];
      setRawQualities(saved?.rule?.excludeQualities);
      setEnabled(saved?.enabled ?? false);
      setReady(true);
    }).catch(e => { if (current) setMessage(String(e)); });
    return () => { current = false; };
  }, [id, open, ready]);
  async function save() {
    setSaving(true);
    try {
      await api.saveSharkRule(id, pluginId, { enabled, rule: { excludeQualities: rawQualities } });
      setMessage('规则已保存');
    } catch (e) { setMessage(String(e)); }
    finally { setSaving(false); }
  }
  return <>
    <details onToggle={e => setOpen(e.currentTarget.open)}><summary>守卫装备规则</summary>
      <fieldset disabled={!ready || saving}><legend>插件规则</legend>
        <label><input type="checkbox" checked={enabled} onChange={e => setEnabled(e.target.checked)} />启用守卫装备插件</label>
        <p>勾选的品质会显示在插件启动日志中。启用插件后仍可手动穿戴这些品质。停用时，原生面板按魔法池的品质设置执行。</p>
        {labels.map((label, i) => <label key={label}><input type="checkbox" checked={qualities.includes(i + 1)}
          onChange={() => toggleQuality(i + 1)} />{label}</label>)}
        {qualities.length > 0 && <div className="mac-subbar" aria-label="已选排除品质">
          {qualities.map((q, index) => <button type="button" className="mac-btn mac-btn--sm" key={index}
            aria-label={`移除第${index + 1}项排除品质`} onClick={() => removeQuality(index)}>{labels[q - 1] ?? q} ×</button>)}
        </div>}
        <button className="mac-btn" onClick={() => void save()}>保存规则</button>
      </fieldset>{message && <p role="status">{message}</p>}
    </details>
    <details><summary>更新日志 · 1.0.0</summary>
      <label>版本 <select defaultValue="1.0.0"><option>1.0.0</option></select></label>
      <ul><li>初版发布：守卫装备管理</li><li>按装备heroIndex归属分组显示守卫穿戴</li>
        <li>面板支持 品质/部位筛选、三种排序、守卫搜索、单件卸下、一键卸下、背包装备穿戴</li>
        <li>新增：一键卸下所有守卫的全部装备</li></ul>
    </details>
  </>;
}
