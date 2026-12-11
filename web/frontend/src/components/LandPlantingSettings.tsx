import { useEffect, useId, useState } from 'react';
import { api, type Land } from '../api';
import { PLANT_FALLBACKS, PLANT_STRATEGIES } from '../data/settingsSchema';
import { ItemPickerModal } from './ItemPickerModal';
import { MacSwitch } from './MacControls';

interface LandPlantingRule {
  enabled?: boolean;
  inheritPrevious?: boolean;
  primary?: string;
  primarySeedId?: number;
  fallback?: string;
  fallbackSeedId?: number;
}

interface LandStrategyValue {
  refuseHarvestIds?: number[];
  refuseDigIds?: number[];
  gloveWeekdays?: number[];
  secondSeasonWeekdays?: number[];
}

interface Props {
  accountId: number;
  domain: 'farm' | 'time';
  value: unknown;
  defaults: Record<string, unknown>;
  onChange: (value: Record<string, LandPlantingRule>) => void;
  rangeRules?: string;
  onRangeRulesChange?: (value: string) => void;
  strategy?: LandStrategyValue;
  onStrategyChange?: (value: LandStrategyValue) => void;
}

const PICKED = '列表打钩种子';
const EMPTY_PLOTS = Array.from({ length: 30 }, (_, index) => String(index + 1));
const WEEKDAY_LABELS = ['周日', '周一', '周二', '周三', '周四', '周五', '周六'] as const;
const SEASONAL_PLACEHOLDERS = ['#1', '#2', '#3'] as const;

function parseIdText(raw: string): number[] {
  return raw
    .split(/[\s,，;；]+/)
    .map((s) => Number(s.trim()))
    .filter((n) => Number.isInteger(n) && n > 0);
}

export function LandPlantingSettings({
  accountId, domain, value, defaults, onChange, rangeRules, onRangeRulesChange, strategy, onStrategyChange,
}: Props) {
  const prefix = useId();
  const time = domain === 'time';
  const title = time ? '时光土地' : '菜地';
  const [landId, setLandId] = useState<string>();
  const [activeLands, setActiveLands] = useState<Land[]>([]);
  const [seedTiers, setSeedTiers] = useState<Map<number, number>>();
  const [rejectedLand, setRejectedLand] = useState<string>();
  const [picker, setPicker] = useState<{ landId: string; field: 'primarySeedId' | 'fallbackSeedId' }>();
  const [rangeStart, setRangeStart] = useState('1');
  const [rangeEnd, setRangeEnd] = useState('6');
  const [rangeTarget, setRangeTarget] = useState('#1');
  const rules = value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, LandPlantingRule> : {};

  useEffect(() => {
    let active = true;
    setActiveLands([]);
    setLandId(undefined);
    setRejectedLand(undefined);
    setPicker(undefined);
    api.account(accountId).then(({ status }) => {
      if (active) setActiveLands((time ? status.farm.timeLands : status.farm.lands) ?? []);
    }).catch(() => {});
    return () => { active = false; };
  }, [accountId, time]);

  const defaultSeed = (field: 'primarySeedId' | 'fallbackSeedId') => time
    ? Number(defaults[field === 'primarySeedId' ? 'timeLandPrimarySeedId' : 'timeLandFallbackSeedId']) || 0 : 0;
  const hasPickedSeed = Boolean(defaultSeed('primarySeedId') || defaultSeed('fallbackSeedId'))
    || Object.values(rules).some((rule) => rule.primarySeedId || rule.fallbackSeedId);
  useEffect(() => {
    if (!hasPickedSeed || seedTiers) return;
    let active = true;
    api.gamedataList('crops', '', 5000).then(({ items }) => {
      if (active && items.length) setSeedTiers(new Map(items.map((item) => [
        item.id, (time ? item.timeSeedMinimumBitmap : item.farmSeedMinimumBitmap) ?? 0,
      ])));
    }).catch(() => {});
    return () => { active = false; };
  }, [time, hasPickedSeed, seedTiers]);

  const plotKey = (land: Land) => !time && land.vipSlot !== undefined ? `V${land.vipSlot}` : String(land.landId);
  const describe = (id: string) => id.startsWith('V') ? id : `${id} 号地`;
  const activeIds = activeLands.map(plotKey);
  const candidates = [...new Set([...(activeIds.length ? activeIds : EMPTY_PLOTS), ...Object.keys(rules)])];
  const id = landId !== undefined && candidates.includes(landId) ? landId : candidates[0];
  const ordering = activeIds.includes(id) ? activeIds : candidates;
  const index = ordering.indexOf(id);
  const ownRule = rules[id] ?? {};
  const primaryDefault = (key: string) => String((time ? defaults.timeLandPlantStrategy
    : key.startsWith('V') ? undefined : defaults.landPlantStrategy) ?? PLANT_STRATEGIES[0].value);
  const fallbackDefault = (key: string) => String((time ? defaults.timeLandPlantFallback
    : key.startsWith('V') ? undefined : defaults.landPlantFallback) ?? PLANT_FALLBACKS[0].value);
  const canInherit = (land: string, previous: string | undefined) => previous !== undefined
    && (time ? (Number(land) - 1) % 30 !== 0 : land.startsWith('V') === previous.startsWith('V'));
  const inheritDefault = (land: string) => Boolean(time ? defaults.timeLandSameToPre : !land.startsWith('V') && defaults.landSameToPre);
  let previousSource: string | undefined;
  for (const [i, land] of ordering.slice(0, index).entries()) {
    const inherit = canInherit(land, ordering[i - 1]) && (rules[land]?.inheritPrevious ?? inheritDefault(land));
    if (!inherit) previousSource = land;
  }
  const inheritAvailable = canInherit(id, ordering[index - 1]);
  const inheritRequested = inheritAvailable && (ownRule.inheritPrevious ?? inheritDefault(id));
  const previousRule = previousSource === undefined ? undefined : rules[previousSource];
  const previousPrimary = previousRule?.primary ?? primaryDefault(previousSource ?? id);
  const previousFallback = previousRule?.fallback ?? fallbackDefault(previousSource ?? id);
  const pickedField = previousPrimary === PICKED ? 'primarySeedId'
    : time && previousFallback === PICKED ? 'fallbackSeedId' : undefined;
  const picked = pickedField ? previousRule?.[pickedField] ?? defaultSeed(pickedField) : undefined;
  const land = activeLands.find((candidate) => plotKey(candidate) === id);
  const bitmap = time || id.startsWith('V') ? land?.bitmap : land?.bitmap2 ?? 0;
  const minimum = picked ? seedTiers?.get(picked) : undefined;
  // 0x67cedc and 0x668f1c clear only the selected row when its inherited seed fails validation.
  const incompatible = inheritRequested && land !== undefined && pickedField !== undefined
    && (!picked || (seedTiers !== undefined && (minimum === undefined || (bitmap !== undefined && minimum > bitmap))));
  useEffect(() => {
    if (!incompatible) return;
    setRejectedLand(id);
    onChange({ ...rules, [id]: { ...ownRule, inheritPrevious: false } });
  }, [id, incompatible, onChange, ownRule, rules]);

  const source = inheritRequested && !incompatible ? previousSource ?? id : id;
  const rule = rules[source] ?? {};
  const primarySeed = rule.primarySeedId ?? defaultSeed('primarySeedId');
  const fallbackSeed = rule.fallbackSeedId ?? defaultSeed('fallbackSeedId');
  const inherited = source !== id;
  const enabled = rule.enabled ?? Boolean(time ? defaults.autoPlantTimeSeed : !source.startsWith('V') && defaults.autoPlantSeed);
  const primary = rule.primary ?? primaryDefault(source);
  const currentFallback = rule.fallback ?? fallbackDefault(source);
  const fallback = primary === PICKED && currentFallback === PICKED ? PLANT_FALLBACKS[0].value : currentFallback;
  const changes = (patch: Partial<LandPlantingRule>) => onChange({ ...rules, [id]: { ...ownRule, ...patch } });
  const disabled = inherited || !enabled;
  const fallbackDisabled = disabled || (!time && ![PLANT_STRATEGIES[0].value, PICKED,
    '点亮图鉴', '急速点亮(收获一季挖掉)', '点亮3星图鉴'].includes(primary));
  const rowStyle = { display: 'flex', alignItems: 'center', flexWrap: 'wrap', gap: 8 } as const;

  return (
    <div style={{ display: 'grid', gap: 10, padding: '12px 14px' }}>
      <div style={rowStyle}>
        <label className="mac-setting-title" htmlFor={`${prefix}-land`}>{title}编号</label>
        <select className="mac-select" id={`${prefix}-land`} value={id} onChange={(event) => {
          setRejectedLand(undefined);
          setLandId(event.target.value);
        }}>
          {candidates.map((land) => <option key={land} value={land}>{describe(land)}</option>)}
        </select>
        <button type="button" className="mac-btn mac-btn--sm" disabled={!Object.hasOwn(rules, id)} onClick={() => {
          const next = { ...rules };
          delete next[id];
          onChange(next);
        }}>使用默认策略</button>
      </div>
      <div style={rowStyle}>
        <span>套用上一块地设置</span>
        <MacSwitch ariaLabel={`当前${title}套用上一块地设置`} checked={inheritRequested && !incompatible} disabled={!inheritAvailable}
          onChange={(inheritPrevious) => {
            setRejectedLand(undefined);
            changes({ inheritPrevious });
          }} />
        {inherited && <span style={{ color: 'var(--text-secondary)' }}>使用 {source.startsWith('V') ? `${source} 的设置` : `${describe(source)}的设置`}</span>}
        {rejectedLand === id && <span role="status" style={{ color: 'var(--text-secondary)' }}>上一块地的指定种子不适用，已取消套用</span>}
        <span>自动播种</span>
        <MacSwitch ariaLabel={`当前${title}自动播种`} checked={enabled} disabled={inherited} onChange={(enabled) => changes({ enabled })} />
      </div>
      <div style={rowStyle}>
        <label htmlFor={`${prefix}-primary`}>优先播种策略</label>
        <select className="mac-select" id={`${prefix}-primary`} value={primary} disabled={disabled}
          onChange={(event) => changes({ primary: event.target.value, ...(event.target.value === PICKED && fallback === PICKED ? { fallback: PLANT_FALLBACKS[0].value } : {}) })}>
          {PLANT_STRATEGIES.map(({ value, label }) => <option key={value} value={value}>{label}</option>)}
        </select>
        {primary === PICKED && <button type="button" className="mac-btn mac-btn--sm" disabled={disabled}
          onClick={() => setPicker({ landId: id, field: 'primarySeedId' })}>选择优先种子{primarySeed ? ` #${primarySeed}` : ''}</button>}
      </div>
      <div style={rowStyle}>
        <label htmlFor={`${prefix}-fallback`}>无符合时备选策略</label>
        <select className="mac-select" id={`${prefix}-fallback`} value={fallback} disabled={fallbackDisabled}
          onChange={(event) => changes({ fallback: event.target.value })}>
          {PLANT_FALLBACKS.map(({ value, label }) => <option key={value} value={value}>{label}</option>)}
          {primary !== PICKED && <option value={PICKED}>{PICKED}</option>}
        </select>
        {fallback === PICKED && <button type="button" className="mac-btn mac-btn--sm" disabled={fallbackDisabled}
          onClick={() => setPicker({ landId: id, field: 'fallbackSeedId' })}>选择备选种子{fallbackSeed ? ` #${fallbackSeed}` : ''}</button>}
      </div>
      {onRangeRulesChange && (
        <div style={{ display: 'grid', gap: 6, borderTop: '1px solid var(--border-subtle, #e5e7eb)', paddingTop: 8 }}>
          <div style={rowStyle}>
            <label htmlFor={`${prefix}-range-rules`}>范围规则（支持 #1/#2/#3 节气占位）</label>
            <input
              id={`${prefix}-range-rules`}
              className="mac-input"
              style={{ flex: '1 1 220px' }}
              value={rangeRules ?? ''}
              placeholder="例如 1-6=#1|7-10=6085"
              onChange={(e) => onRangeRulesChange(e.target.value)}
            />
          </div>
          <div style={rowStyle}>
            <span>快捷追加区间</span>
            <input aria-label="起始地块" className="mac-input" style={{ width: 52 }} value={rangeStart} onChange={(e) => setRangeStart(e.target.value)} />
            <span>-</span>
            <input aria-label="结束地块" className="mac-input" style={{ width: 52 }} value={rangeEnd} onChange={(e) => setRangeEnd(e.target.value)} />
            <span>=</span>
            <input aria-label="规则目标作物" className="mac-input" style={{ width: 72 }} value={rangeTarget} onChange={(e) => setRangeTarget(e.target.value)} />
            {SEASONAL_PLACEHOLDERS.map((tag) => (
              <button key={tag} type="button" className="mac-btn mac-btn--sm" onClick={() => setRangeTarget(tag)}>{tag}</button>
            ))}
            <button
              type="button"
              className="mac-btn mac-btn--sm"
              onClick={() => {
                const a = Math.max(1, Math.min(30, Number(rangeStart) || 1));
                const b = Math.max(1, Math.min(30, Number(rangeEnd) || a));
                const tgt = rangeTarget.trim();
                if (!/^#?\d+$/.test(tgt)) return;
                const entry = `${Math.min(a, b)}-${Math.max(a, b)}=${tgt}`;
                const next = [rangeRules?.trim(), entry].filter(Boolean).join('|');
                onRangeRulesChange(next);
              }}
            >追加规则</button>
          </div>
        </div>
      )}
      {!time && onStrategyChange && (
        <div style={{ display: 'grid', gap: 6, borderTop: '1px solid var(--border-subtle, #e5e7eb)', paddingTop: 8 }}>
          <div style={rowStyle}>
            <label htmlFor={`${prefix}-refuse-harvest`}>拒收作物 ID</label>
            <input
              id={`${prefix}-refuse-harvest`}
              className="mac-input"
              style={{ flex: '1 1 160px' }}
              value={(strategy?.refuseHarvestIds ?? []).join(',')}
              placeholder="逗号分隔，如 10001,10002"
              onChange={(e) => onStrategyChange({ ...strategy, refuseHarvestIds: parseIdText(e.target.value) })}
            />
            <label htmlFor={`${prefix}-refuse-dig`}>拒铲作物 ID</label>
            <input
              id={`${prefix}-refuse-dig`}
              className="mac-input"
              style={{ flex: '1 1 160px' }}
              value={(strategy?.refuseDigIds ?? []).join(',')}
              placeholder="逗号分隔"
              onChange={(e) => onStrategyChange({ ...strategy, refuseDigIds: parseIdText(e.target.value) })}
            />
          </div>
          <div style={rowStyle}>
            <span>手套激活星期（空为不限）</span>
            {WEEKDAY_LABELS.map((label, day) => {
              const list = strategy?.gloveWeekdays ?? [];
              const checked = list.includes(day);
              return (
                <button
                  key={`glove-${day}`}
                  type="button"
                  aria-pressed={checked}
                  className={`mac-btn mac-btn--sm${checked ? ' mac-btn--primary' : ''}`}
                  onClick={() => {
                    const next = checked ? list.filter((d) => d !== day) : [...list, day].sort((a, b) => a - b);
                    onStrategyChange({ ...strategy, gloveWeekdays: next });
                  }}
                >{label}</button>
              );
            })}
          </div>
          <div style={rowStyle}>
            <span>二季秒熟星期（空为不限）</span>
            {WEEKDAY_LABELS.map((label, day) => {
              const list = strategy?.secondSeasonWeekdays ?? [];
              const checked = list.includes(day);
              return (
                <button
                  key={`s2-${day}`}
                  type="button"
                  aria-pressed={checked}
                  className={`mac-btn mac-btn--sm${checked ? ' mac-btn--primary' : ''}`}
                  onClick={() => {
                    const next = checked ? list.filter((d) => d !== day) : [...list, day].sort((a, b) => a - b);
                    onStrategyChange({ ...strategy, secondSeasonWeekdays: next });
                  }}
                >{label}</button>
              );
            })}
          </div>
        </div>
      )}
      <ItemPickerModal open={picker !== undefined} kind="crops" single
        title={`选择${title}${picker?.field === 'primarySeedId' ? '优先' : '备选'}种子`}
        currentValue={picker ? String((rules[picker.landId]?.[picker.field] ?? defaultSeed(picker.field)) || '') : ''}
        onSelect={(selection) => {
          if (picker) onChange({ ...rules, [picker.landId]: { ...rules[picker.landId], [picker.field]: Number(selection) || 0 } });
        }}
        onClose={() => setPicker(undefined)} />
    </div>
  );
}
