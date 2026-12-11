import React, { useId, useRef, useState } from 'react';
import { api, type SharkRuleState } from '../api';
import { STORAGE_LOCK_FIELDS } from '../data/settingsSchema';

const plugin = '农场仓库作物果实锁定_解锁_朝暮夕阳_5_0';
const help = '特殊情况是，节气，美食，运输机，小摊，加工坊，订单小屋（含成鱼），牧草';

function savedLabel(value: unknown, lastLabel?: string) {
  if (value == null || value === '' || Array.isArray(value)) return '无';
  // ElSelect's default object key is "value". Primitive options have no such key.
  if (typeof value === 'object') return 'value' in value ? '' : lastLabel ?? '';
  return String(value);
}

export function StorageLockRules({ id }: { id: number }) {
  const [state, setState] = useState<SharkRuleState>();
  const [changes, setChanges] = useState<Partial<SharkRuleState>>({});
  const [ready, setReady] = useState(false);
  const [busy, setBusy] = useState(false);
  const readVersion = useRef(0);
  const helpId = useId();
  const [message, setMessage] = useState('');

  async function reloadRule() {
    const version = ++readVersion.current;
    setReady(false);
    setMessage('');
    try {
      const { config } = await api.sharkRules(id);
      if (version !== readVersion.current) return;
      setState(config[plugin]);
      setReady(true);
    } catch (error) {
      if (version === readVersion.current) setMessage(String(error));
    }
  }

  function changeEnabled(enabled: boolean) {
    setChanges(previous => {
      const next = { ...previous };
      if (enabled === state?.enabled) delete next.enabled;
      else next.enabled = enabled;
      return next;
    });
  }

  function changeRule(key: string, value: number) {
    setChanges(previous => {
      const rule = { ...previous.rule };
      if (value === state?.rule[key]) delete rule[key];
      else rule[key] = value;
      const next = { ...previous };
      if (Object.keys(rule).length) next.rule = rule;
      else delete next.rule;
      return next;
    });
  }

  async function submit(run: boolean) {
    setBusy(true);
    setMessage('');
    try {
      if (run) {
        const { result } = await api.runSharkRule(id, plugin);
        setMessage(result.summary);
      } else {
        const saved = await api.saveSharkRule(id, plugin, changes);
        readVersion.current++;
        setState(saved.state);
        setChanges({});
        setReady(true);
        setMessage('规则已保存');
      }
    } catch (error) {
      setMessage(String(error));
    } finally {
      setBusy(false);
    }
  }

  const dirty = Object.keys(changes).length > 0;
  return <details onToggle={event => {
    if (event.currentTarget.open) void reloadRule();
    else {
      readVersion.current++;
      setReady(false);
    }
  }}>
    <summary>果实与成鱼分类锁定规则（朝暮夕阳 5.0）</summary>
    <fieldset disabled={!state || !ready || busy}>
      <label><input type="checkbox" checked={changes.enabled ?? state?.enabled ?? false}
        onChange={event => changeEnabled(event.target.checked)} />启用自动执行</label>
      {STORAGE_LOCK_FIELDS.map(field => {
        const value = changes.rule?.[field.ruleKey] ?? state?.rule[field.ruleKey];
        const option = field.options?.find(item => Number(item.value) === value);
        return <div key={field.ruleKey}>
        <label>{field.pluginLabel}{' '}
          <select className="mac-select" value={option?.value ?? ''}
            onChange={event => changeRule(field.ruleKey, Number(event.target.value))}>
            <option value="" disabled>{option ? '无' : savedLabel(value,field.options?.at(-1)?.label)}</option>
            {field.options?.map(option => <option key={option.value} value={option.value}>{option.label}</option>)}
          </select>
        </label>
        {field.ruleKey === 'isLock7' && <span className="storage-lock-help">
          <button type="button" className="mac-btn mac-btn--sm" aria-label="特殊情况说明" aria-describedby={helpId}>?</button>
          <span role="tooltip" id={helpId}>{help}</span>
        </span>}
      </div>;
      })}
      <button type="button" className="mac-btn mac-btn--sm" disabled={!dirty} onClick={() => void submit(false)}>保存规则</button>
      <button type="button" className="mac-btn mac-btn--sm" disabled={dirty} onClick={() => void submit(true)}>执行已保存规则</button>
    </fieldset>
    {message && <p role="status">{message}</p>}
  </details>;
}
