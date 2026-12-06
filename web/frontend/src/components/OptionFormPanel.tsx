import React, { useEffect, useMemo, useState } from 'react';
import { api, type Options } from '../api';
import {
  FARM_20_SETTINGS_TABS,
  FARM_SETTINGS_TABS,
  ONE_KEY_PRESETS,
  RANCH_20_SETTINGS_TABS,
  RANCH_SETTINGS_TABS,
  type SettingField,
  type SettingGroup,
} from '../data/settingsSchema';
import { ItemPickerModal } from './ItemPickerModal';
import { MacSwitch, SearchField, SegmentedControl } from './MacControls';

interface OptionFormPanelProps {
  id: number;
  domain: 'farm' | 'ranch';
  scope?: '1.0' | '2.0';
  options: Options;
  onSaved: (o: Options) => void;
  allowedTabIds?: string[];
  initialTab?: string;
}

export function OptionFormPanel({
  id,
  domain,
  scope = '1.0',
  options,
  onSaved,
  allowedTabIds,
  initialTab,
}: OptionFormPanelProps) {
  const allTabs =
    scope === '2.0'
      ? domain === 'farm'
        ? FARM_20_SETTINGS_TABS
        : RANCH_20_SETTINGS_TABS
      : domain === 'farm'
        ? FARM_SETTINGS_TABS
        : RANCH_SETTINGS_TABS;
  const tabs = useMemo(() => {
    if (!allowedTabIds?.length) return allTabs;
    const set = new Set(allowedTabIds);
    const filtered = allTabs.filter((t) => set.has(t.id));
    return filtered.length ? filtered : allTabs;
  }, [allTabs, allowedTabIds]);
  const firstTab = useMemo(
    () => (initialTab ? tabs.find((t) => t.id === initialTab) : undefined) ?? tabs[0],
    [tabs, initialTab],
  );
  const [activeTab, setActiveTab] = useState(firstTab.id);
  const [activeSubTab, setActiveSubTab] = useState(firstTab.subTabs?.[0]?.id ?? '');
  const [search, setSearch] = useState('');
  const [draft, setDraft] = useState<Record<string, unknown>>(
    domain === 'farm' ? options.farm : options.ranch,
  );
  const [dirty, setDirty] = useState(false);
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');
  const [picker, setPicker] = useState<{ key: string; title: string; kind: 'crops' | 'animals' } | null>(null);

  useEffect(() => {
    setDraft(domain === 'farm' ? options.farm : options.ranch);
    setDirty(false);
  }, [domain, options]);

  useEffect(() => {
    setActiveTab(firstTab.id);
    setActiveSubTab(firstTab.subTabs?.[0]?.id ?? '');
    setSearch('');
  }, [domain, firstTab]);

  const setVal = (key: string, value: unknown) => {
    setDraft((prev) => ({ ...prev, [key]: value }));
    setDirty(true);
    setMsg('');
  };

  const toggleChip = (key: string, item: string) => {
    setDraft((prev) => {
      const cur = Array.isArray(prev[key]) ? (prev[key] as string[]) : [];
      const next = cur.includes(item) ? cur.filter((x) => x !== item) : [...cur, item];
      return { ...prev, [key]: next };
    });
    setDirty(true);
    setMsg('');
  };

  const applyPreset = (presetName: '默认' | '秒偷' | '安全') => {
    const patch = ONE_KEY_PRESETS[presetName];
    setDraft((prev) => ({ ...prev, ...patch }));
    setDirty(true);
    setMsg(`已套用一键设置「${presetName}」，点击「保存设置」生效`);
  };

  const save = async () => {
    setSaving(true);
    try {
      const payload = domain === 'farm' ? { farm: draft } : { ranch: draft };
      const r = await api.saveOptions(id, payload);
      onSaved(r.options);
      setDirty(false);
      setMsg(domain === 'farm' ? '农场设置已保存' : '牧场设置已保存');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  const reset = async () => {
    if (!window.confirm(`确实要还原${domain === 'farm' ? '农场' : '牧场'}默认设置吗？`)) return;
    setSaving(true);
    try {
      const payload = domain === 'farm' ? { farm: {} } : { ranch: {} };
      const r = await api.saveOptions(id, payload);
      setDraft(domain === 'farm' ? r.options.farm : r.options.ranch);
      onSaved(r.options);
      setDirty(false);
      setMsg('已还原原版默认设置');
    } finally {
      setSaving(false);
    }
  };

  const currentTabObj = tabs.find((t) => t.id === activeTab) ?? tabs[0];
  const subTabs = currentTabObj.subTabs;

  const visibleGroups: SettingGroup[] = useMemo(() => {
    const q = search.trim().toLowerCase();
    if (q) {
      const matched: SettingGroup[] = [];
      for (const t of tabs) {
        const allGroups = t.subTabs
          ? t.subTabs.flatMap((st) =>
              st.groups.map((g) => ({ ...g, title: `${t.label} · ${st.label} · ${g.title}` })),
            )
          : (t.groups ?? []).map((g) => ({ ...g, title: `${t.label} · ${g.title}` }));
        for (const g of allGroups) {
          const fields = g.fields.filter(
            (f) =>
              f.label.toLowerCase().includes(q) ||
              (f.desc ?? '').toLowerCase().includes(q) ||
              (f.chipItems ?? []).some((c) => c.toLowerCase().includes(q)),
          );
          if (fields.length) matched.push({ ...g, fields });
        }
      }
      return matched;
    }
    if (subTabs && subTabs.length) {
      const sub = subTabs.find((s) => s.id === activeSubTab) ?? subTabs[0];
      return sub.groups;
    }
    return currentTabObj.groups ?? [];
  }, [search, tabs, currentTabObj, subTabs, activeSubTab]);

  const renderField = (f: SettingField) => {
    if (f.kind === 'chips') {
      const selected = Array.isArray(draft[f.key]) ? (draft[f.key] as string[]) : [];
      const items = f.chipItems ?? [];
      return (
        <div key={f.key} style={{ padding: '12px 14px' }}>
          <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: 10, gap: 8 }}>
            <span className="mac-setting-title">
              {f.label}（已选 {selected.length} / {items.length}）
            </span>
            <div className="mac-subbar-group">
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={() => setVal(f.key, [...items])}
              >
                全选
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={() => setVal(f.key, [])}
              >
                清空
              </button>
            </div>
          </div>
          <div className="mac-land-chips" style={{ padding: 0 }}>
            {items.map((item) => {
              const on = selected.includes(item);
              return (
                <button
                  key={item}
                  type="button"
                  className={`mac-land-chip ${on ? 'is-on' : ''}`}
                  aria-pressed={on}
                  onClick={() => toggleChip(f.key, item)}
                >
                  <span>{item}</span>
                </button>
              );
            })}
          </div>
        </div>
      );
    }

    return (
      <div key={`${f.key}-${f.numKey ?? f.selectKey ?? f.textKey ?? ''}`} className="mac-setting-row">
        <div className="mac-setting-info">
          <span className="mac-setting-title">{f.label}</span>
          {f.desc && <span className="mac-setting-desc">{f.desc}</span>}
        </div>
        <div className="mac-setting-ctrl">
          {f.kind === 'switch' && (
            <MacSwitch
              checked={!!draft[f.key]}
              onChange={(v) => setVal(f.key, v)}
              variant={f.accentGreen ? 'green' : undefined}
              ariaLabel={f.label}
            />
          )}

          {f.kind === 'number' && (
            <>
              <input
                type="number"
                min={f.min ?? 0}
                max={f.max ?? 999999}
                step={f.step ?? 1}
                className="mac-input mac-input--num"
                value={Number(draft[f.key] ?? 0)}
                onChange={(e) => setVal(f.key, parseInt(e.target.value, 10) || 0)}
              />
              {f.unit && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{f.unit}</span>}
            </>
          )}

          {f.kind === 'text' && (
            <input
              type="text"
              className="mac-input"
              style={{ width: 220 }}
              value={String(draft[f.key] ?? '')}
              placeholder={f.prefix || ''}
              onChange={(e) => setVal(f.key, e.target.value)}
            />
          )}

          {f.kind === 'select' && (
            <select
              className="mac-select"
              value={String(draft[f.key] ?? f.options?.[0]?.value ?? '')}
              onChange={(e) => setVal(f.key, e.target.value)}
            >
              {(f.options ?? []).map((o) => (
                <option key={o.value} value={o.value}>
                  {o.label}
                </option>
              ))}
            </select>
          )}

          {f.kind === 'switch_num' && f.numKey && (
            <>
              {f.prefix && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{f.prefix}</span>}
              <input
                type="number"
                min={f.min ?? 0}
                max={f.max ?? 999999}
                step={f.step ?? 1}
                className="mac-input mac-input--num"
                value={Number(draft[f.numKey] ?? 0)}
                onChange={(e) => setVal(f.numKey!, parseInt(e.target.value, 10) || 0)}
              />
              {f.unit && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{f.unit}</span>}
              <MacSwitch
                checked={!!draft[f.key]}
                onChange={(v) => setVal(f.key, v)}
                variant={f.accentGreen ? 'green' : undefined}
                ariaLabel={f.label}
              />
            </>
          )}

          {f.kind === 'switch_range' && f.numKey && f.numKey2 && (
            <>
              <input
                type="number"
                min={f.min ?? 0}
                max={f.max ?? 999999}
                className="mac-input mac-input--num"
                value={Number(draft[f.numKey] ?? 0)}
                onChange={(e) => setVal(f.numKey!, parseInt(e.target.value, 10) || 0)}
              />
              <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>~</span>
              <input
                type="number"
                min={f.min ?? 0}
                max={f.max ?? 999999}
                className="mac-input mac-input--num"
                value={Number(draft[f.numKey2] ?? 0)}
                onChange={(e) => setVal(f.numKey2!, parseInt(e.target.value, 10) || 0)}
              />
              {f.unit && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{f.unit}</span>}
              <MacSwitch
                checked={!!draft[f.key]}
                onChange={(v) => setVal(f.key, v)}
                variant={f.accentGreen ? 'green' : undefined}
                ariaLabel={f.label}
              />
            </>
          )}

          {f.kind === 'switch_select' && f.selectKey && (
            <>
              <select
                className="mac-select"
                value={String(draft[f.selectKey] ?? f.options?.[0]?.value ?? '')}
                onChange={(e) => setVal(f.selectKey!, e.target.value)}
              >
                {(f.options ?? []).map((o) => (
                  <option key={o.value} value={o.value}>
                    {o.label}
                  </option>
                ))}
              </select>
              <MacSwitch
                checked={!!draft[f.key]}
                onChange={(v) => setVal(f.key, v)}
                variant={f.accentGreen ? 'green' : undefined}
                ariaLabel={f.label}
              />
            </>
          )}

          {f.kind === 'switch_text' && f.textKey && (
            <>
              <input
                type="text"
                className="mac-input"
                style={{ width: 160 }}
                value={String(draft[f.textKey] ?? '')}
                onChange={(e) => setVal(f.textKey!, e.target.value)}
                placeholder="输入编号或 QQ…"
              />
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                title="从全量作物/动物图鉴可视化勾选"
                onClick={() =>
                  setPicker({
                    key: f.textKey!,
                    title: `${f.label} · 可视化图鉴选择`,
                    kind: domain === 'ranch' ? 'animals' : 'crops',
                  })
                }
              >
                图鉴选单
              </button>
              <MacSwitch
                checked={!!draft[f.key]}
                onChange={(v) => setVal(f.key, v)}
                variant={f.accentGreen ? 'green' : undefined}
                ariaLabel={f.label}
              />
            </>
          )}
        </div>
      </div>
    );
  };

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
      {/* 一级原版页签栏 + 一键设置 + 搜索 */}
      <div className="mac-subbar" style={{ gap: 10 }}>
        <div style={{ display: 'flex', flexWrap: 'wrap', gap: 6 }}>
          {tabs.map((t) => {
            const active = !search.trim() && t.id === currentTabObj.id;
            return (
              <button
                key={t.id}
                type="button"
                className={`mac-btn mac-btn--sm ${active ? 'mac-btn--primary' : ''}`}
                onClick={() => {
                  setSearch('');
                  setActiveTab(t.id);
                  if (t.subTabs?.length) setActiveSubTab(t.subTabs[0].id);
                }}
              >
                {t.label}
              </button>
            );
          })}
        </div>

        <div className="mac-subbar-group">
          <SearchField
            value={search}
            onChange={setSearch}
            placeholder={`搜索${domain === 'farm' ? '农场' : '牧场'}${scope === '2.0' ? ' 2.0 ' : ''}设置项…`}
            style={{ width: 190 }}
          />
          {scope !== '2.0' && (
            <>
              <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>一键设置：</span>
              {(['默认', '秒偷', '安全'] as const).map((p) => (
                <button
                  key={p}
                  type="button"
                  className={`mac-btn mac-btn--sm ${draft.oneKeyPreset === p ? 'mac-btn--primary' : ''}`}
                  onClick={() => applyPreset(p)}
                >
                  {p}
                </button>
              ))}
            </>
          )}
        </div>
      </div>

      {/* 基本设置二级子页签（如 我的农场 / 好友农场 / 家族 / 深海探险 / 好友增删 / 节气系统 / 时光农场） */}
      {!search.trim() && subTabs && subTabs.length > 0 && (
        <div className="mac-subbar">
          <SegmentedControl
            ariaLabel="设置子分组"
            value={activeSubTab || subTabs[0].id}
            onChange={setActiveSubTab}
            options={subTabs.map((st) => ({ value: st.id, label: st.label }))}
          />
          {dirty && <span className="mac-pill mac-pill--resting">有未保存更改</span>}
        </div>
      )}

      {/* 设置分组卡片 */}
      {visibleGroups.map((g) => (
        <section key={g.id} className="mac-settings-group">
          <h2 className="mac-settings-group-title">{g.title}</h2>
          <div className="mac-settings-card">{g.fields.map(renderField)}</div>
        </section>
      ))}

      {visibleGroups.length === 0 && (
        <div className="mac-settings-card" style={{ padding: 24, textAlign: 'center', color: 'var(--text-tertiary)' }}>
          未找到包含「{search}」的设置项
        </div>
      )}

      {/* 底部保存栏 */}
      <div className="mac-settings-bar">
        <div
          style={{
            fontSize: 12.5,
            color: msg ? 'var(--green-text)' : 'var(--text-secondary)',
            fontWeight: msg ? 550 : 400,
          }}
        >
          {msg || (dirty ? '修改尚未保存，点击右侧「保存设置」立即生效。' : scope === '2.0' ? `当前为${domain === 'farm' ? '农场 2.0' : '牧场 2.0'}专属设置。` : `当前为原版 1:1 ${domain === 'farm' ? '农场设置（TNCOptionForm）' : '牧场设置（TMCOptionForm）'}。`)}
        </div>
        <div className="mac-subbar-group">
          <button type="button" className="mac-btn" disabled={saving} onClick={() => void reset()}>
            还原默认设置
          </button>
          <button
            type="button"
            className="mac-btn mac-btn--primary"
            disabled={saving}
            onClick={() => void save()}
          >
            {saving ? '保存中…' : '保存设置'}
          </button>
        </div>
      </div>
      <ItemPickerModal
        open={Boolean(picker)}
        kind={picker?.kind ?? (domain === 'ranch' ? 'animals' : 'crops')}
        title={picker?.title ?? '图鉴选择器'}
        currentValue={picker ? String(draft[picker.key] ?? '') : ''}
        onSelect={(val) => {
          if (picker) setVal(picker.key, val);
        }}
        onClose={() => setPicker(null)}
      />
    </div>
  );
}
