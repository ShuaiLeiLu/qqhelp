import React, { useEffect, useMemo, useRef, useState, useSyncExternalStore } from 'react';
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
import { StallShelfSettings } from './StallShelfSettings';
import { LandPlantingSettings } from './LandPlantingSettings';
import { WorkshopRecipeTable } from './WorkshopRecipeTable';
import { MacSwitch, SearchField, SegmentedControl } from './MacControls';
import { ConfirmDialog } from './ConfirmDialog';

const legacyFertilizer = new Map<unknown, string>([['normal', '1'], ['speed', '2'], ['high', '3'], ['super', '7']]);

// The desktop creates one farm settings form at startup. These list filters
// live on its controls and are independent of the current account.
let farmSaleFilters = { saleOnlyIHave: true, saleOnlyIHaveSeeds: true };
const filterListeners = new Set<() => void>();
function subscribeFarmSaleFilters(listener: () => void) {
  filterListeners.add(listener);
  return () => { filterListeners.delete(listener); };
}
const readFarmSaleFilters = () => farmSaleFilters;

function SaleReserveInput({ value, label, onChange }: {
  value: string; label: string; onChange: (value: number | string) => void;
}) {
  const [text, setText] = useState<string>();
  const step = (amount: number) => {
    onChange(Math.min(99999, Math.max(0, Number(value) + amount)));
    setText(undefined);
  };
  return <>
    <input type="text" inputMode="numeric" role="spinbutton" maxLength={5} className="mac-input mac-input--num"
      aria-label={label} aria-valuemin={0} aria-valuemax={99999} aria-valuenow={Number(value)}
      value={text ?? String(value)} onChange={event => {
        const next = event.target.value;
        if (!/^\d{0,5}$/.test(next)) return;
        setText(next);
        onChange(next.length > 1 && next.startsWith('0') ? next : Number(next));
      }} onBlur={() => setText(undefined)} onKeyDown={event => {
        if (event.key === 'ArrowUp' || event.key === 'ArrowDown') {
          event.preventDefault();
          step(event.key === 'ArrowUp' ? 100 : -100);
        }
      }} />
    <button type="button" className="mac-btn mac-btn--sm" aria-label={'减少' + label} disabled={Number(value) <= 0} onClick={() => step(-100)}>−</button>
    <button type="button" className="mac-btn mac-btn--sm" aria-label={'增加' + label} disabled={Number(value) >= 99999} onClick={() => step(100)}>+</button>
  </>;
}

interface OptionFormPanelProps {
  id: number;
  domain: 'farm' | 'ranch';
  scope?: '1.0' | '2.0' | 'all';
  options: Options;
  onSaved: (o: Options) => void;
  allowedTabIds?: string[];
  initialTab?: string;
  allowedSubTabIds?: string[];
  allowedGroupIds?: string[];
  initialSubTab?: string;
  compact?: boolean;
  inModal?: boolean;
}

export function OptionFormPanel({
  id,
  domain,
  scope = '1.0',
  options,
  onSaved,
  allowedTabIds,
  initialTab,
  allowedSubTabIds,
  allowedGroupIds,
  initialSubTab,
  compact = false,
  inModal = false,
}: OptionFormPanelProps) {
  const allTabs = useMemo(() => {
    if (scope === 'all') {
      return domain === 'farm'
        ? [...FARM_20_SETTINGS_TABS, ...FARM_SETTINGS_TABS]
        : [...RANCH_20_SETTINGS_TABS, ...RANCH_SETTINGS_TABS];
    }
    if (scope === '2.0') {
      return domain === 'farm' ? FARM_20_SETTINGS_TABS : RANCH_20_SETTINGS_TABS;
    }
    return domain === 'farm' ? FARM_SETTINGS_TABS : RANCH_SETTINGS_TABS;
  }, [domain, scope]);

  const tabs = useMemo(() => {
    const base = (() => {
      if (!allowedTabIds?.length) return allTabs;
      const byId = new Map(allTabs.map((t) => [t.id, t]));
      const ordered = allowedTabIds
        .map((tid) => byId.get(tid))
        .filter((t): t is (typeof allTabs)[number] => Boolean(t));
      return ordered.length ? ordered : allTabs;
    })();
    const groupIds = allowedGroupIds?.length ? new Set(allowedGroupIds) : undefined;
    const subIds = allowedSubTabIds?.length ? new Set(allowedSubTabIds) : undefined;
    return base.map((t) => {
      if (!t.subTabs?.length) return groupIds ? { ...t, groups: t.groups?.filter((g) => groupIds.has(g.id)) } : t;
      const matchingSubs = subIds ? t.subTabs.filter((st) => subIds.has(st.id)) : t.subTabs;
      const subTabs = matchingSubs.length ? matchingSubs : t.subTabs;
      if (!groupIds) return subTabs === t.subTabs ? t : { ...t, subTabs };
      return { ...t, subTabs: subTabs.map((st) => ({ ...st, groups: st.groups.filter((g) => groupIds.has(g.id)) })) };
    });
  }, [allTabs, allowedTabIds, allowedSubTabIds, allowedGroupIds]);

  const firstTab = useMemo(
    () => (initialTab ? tabs.find((t) => t.id === initialTab) : undefined) ?? tabs[0],
    [tabs, initialTab],
  );
  const firstSubTabId = useMemo(() => {
    if (!firstTab.subTabs?.length) return '';
    if (initialSubTab && firstTab.subTabs.some((s) => s.id === initialSubTab)) return initialSubTab;
    return firstTab.subTabs[0].id;
  }, [firstTab, initialSubTab]);

  const [activeTab, setActiveTab] = useState(firstTab.id);
  const [activeSubTab, setActiveSubTab] = useState(firstSubTabId);
  const [search, setSearch] = useState('');
  const saved = domain === 'farm' ? options.farm : options.ranch;
  const [edits, setEdits] = useState<Record<string, unknown>>({});
  const showsTimer = tabs.some(tab => tab.id === 'System' && tab.groups?.some(group => group.id === 'sys'));
  const [confirmedTimer, setConfirmedTimer] = useState<boolean>();
  // Both native forms clear the timer checkbox on load for one-time schedules.
  const loadedTimer = saved.onlyOneTime ? confirmedTimer ?? false : saved.workUntil;
  // The farm spin edit constrains the displayed value as the settings form loads.
  const farmRestControl = domain === 'farm' && showsTimer && typeof saved.scanFriendRestHigh === 'number';
  const showsGrassThreshold = domain === 'ranch' && tabs.some(tab => tab.groups?.some(group => group.id === 'MyPasture'));
  const grassSetting = saved.autoBuyFoodLow;
  const grassInteger = typeof grassSetting === 'string' && /^-?\d{1,19}$/.test(grassSetting)
    ? BigInt(grassSetting) : typeof grassSetting === 'number' && Number.isFinite(grassSetting) ? BigInt(Math.trunc(grassSetting)) : undefined;
  const grassControl = showsGrassThreshold && grassInteger !== undefined
    ? Math.max(10, Math.min(6600, Number(BigInt.asIntN(32, grassInteger)))) : undefined;
  const saleFilters = useSyncExternalStore(subscribeFarmSaleFilters, readFarmSaleFilters);
  const ranchTimerEdits: Record<string, number> = {};
  if (domain === 'ranch' && showsTimer) {
    for (const key of ['workMinutes', 'restDelayMinutes', 'checkServerTimeMinutes']) {
      const raw = saved[key];
      if (typeof raw === 'number' && !Number.isInteger(raw)) ranchTimerEdits[key] = Math.trunc(Number(raw.toPrecision(15)));
    }
  }
  const draft: Record<string, unknown> = { ...saved, ...(domain === 'farm' && saleFilters), workUntil: loadedTimer,
    ...(grassControl !== undefined && { autoBuyFoodLow: grassControl }),
    ...ranchTimerEdits,
    ...(farmRestControl ? { scanFriendRestHigh: Math.max(25, Math.min(45, Number(saved.scanFriendRestHigh))) } : {}), ...edits };
  const dirty = Object.keys(edits).length > 0;
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');
  const [loadingZxz, setLoadingZxz] = useState(false);
  const accountRef = useRef(id);
  accountRef.current = id;
  const [picker, setPicker] = useState<{
    key: string; title: string; kind: 'crops' | 'animals' | 'fishes'; single?: boolean; essence?: boolean; stall?: boolean; ranchSale?: 'product' | 'cub'; farmSale?: 'fruit' | 'seed'; stockHouse?: 'wo' | 'pe';
  } | null>(null);
  const [researchLoad, setResearchLoad] = useState<{ id: number; options?: Awaited<ReturnType<typeof api.ranchResearchOptions>> }>();
  const includesResearch = domain === 'ranch' && tabs.some(tab => tab.id === 'Research');
  const researchOptions = includesResearch && researchLoad?.id === id ? researchLoad.options : undefined;

  useEffect(() => {
    if (!includesResearch) return;
    let active = true;
    setResearchLoad(undefined);
    api.ranchResearchOptions(id).then((result) => {
      if (active) setResearchLoad({ id, options: result });
    }).catch(() => {
      if (active) setResearchLoad({ id });
    });
    return () => { active = false; };
  }, [id, includesResearch, options.ranch]);

  useEffect(() => { setEdits({}); setConfirmedTimer(undefined); }, [id, domain]);

  useEffect(() => {
    setActiveTab(firstTab.id);
    setActiveSubTab(firstSubTabId);
    setSearch('');
  }, [domain, firstTab, firstSubTabId]);

  const setVal = (key: string, value: unknown) => {
    if (Object.is(draft[key], value)) return;
    if (domain === 'farm' && (key === 'saleOnlyIHave' || key === 'saleOnlyIHaveSeeds')) {
      farmSaleFilters = { ...farmSaleFilters, [key]: Boolean(value) };
      for (const listener of filterListeners) listener();
    } else {
      setEdits((prev) => ({ ...prev, [key]: value }));
    }
    setMsg('');
  };
  const loadZxzField = async (key: string, team: number, outfit: boolean) => {
    setLoadingZxz(true);
    try {
      const result = await api.zxzTeamConfig(id, team, outfit, Boolean(draft.mpZxzOnlyEquip));
      if (accountRef.current !== id) return;
      if (result.value) setVal(key, result.value);
      else if (outfit && !result.ok) setVal(key, '');
      setMsg(result.message);
    } catch (error) {
      if (accountRef.current === id) setMsg(String(error));
    } finally {
      setLoadingZxz(false);
    }
  };

  const toggleChip = (key: string, item: string) => {
    setEdits((prev) => {
      const value = prev[key] ?? saved[key];
      const cur = Array.isArray(value) ? value.map(String) : [];
      const next = cur.includes(item) ? cur.filter((x) => x !== item) : [...cur, item];
      return { ...prev, [key]: next };
    });
    setMsg('');
  };

  const applyPreset = (presetName: typeof ONE_KEY_PRESETS[number]) => {
    if (draft.oneKeyPreset === presetName) return;
    // Both desktop OnChanging handlers set only the delay checkbox.
    setEdits((prev) => ({ ...prev, oneKeyPreset: presetName, scroungeDelay: presetName !== '秒偷' }));
    setMsg(presetName === '安全'
      ? '安全档将在定期小手检查时处理好友状态，保存设置后生效'
      : `已选择「${presetName}」，保存设置后生效`);
  };

  const save = async () => {
    setSaving(true);
    try {
      const confirmsRanchSettings = scope !== '2.0' || tabs.some((tab) => tab.id === 'HighAinmalsTree' || tab.id === 'Research');
      const changes: Record<string, unknown> = { ...ranchTimerEdits, ...edits, ...(showsTimer && { workUntil: Boolean(draft.workUntil) }) };
      if (grassControl !== undefined) {
        const threshold = Math.max(10, Math.min(6600, Number(draft.autoBuyFoodLow)));
        if (threshold !== grassSetting || 'autoBuyFoodLow' in edits) changes.autoBuyFoodLow = threshold;
      }
      if (showFertilizerTools && displayedFertilizer && !legacyFertilizer.has(draft.fertilizeRule)
        && String(displayedFertilizer.id) !== storedFertilizer) {
        changes.firstToolPriority = String(displayedFertilizer.id);
      }
      if (researchOptions) {
        for (const house of ['wo', 'pe'] as const) {
          const key = house + 'ResearchTarget';
          const target = String(draft[key] ?? '');
          if (target !== '0' && target !== '不科研' && !researchOptions[house].candidates.some(row => String(row.id) === target)) {
            changes[key] = '0';
          }
        }
      }
      if (farmRestControl) {
        const restHigh = Math.max(25, Math.min(45, Number(draft.scanFriendRestHigh)));
        if (restHigh !== saved.scanFriendRestHigh || 'scanFriendRestHigh' in edits) changes.scanFriendRestHigh = restHigh;
      }
      const payload = domain === 'farm' ? (Object.keys(changes).length ? { farm: changes } : { applyFarmOptions: true as const }) : {
        ...(Object.keys(changes).length ? { ranch: changes } : { applyRanchOptions: true as const }),
        ...(confirmsRanchSettings ? { confirmRanchOptions: true as const } : {}),
      };
      const r = await api.saveOptions(id, payload);
      onSaved(r.options);
      if (showsTimer) setConfirmedTimer(Boolean(draft.workUntil));
      setEdits((current) => Object.fromEntries(Object.entries(current).filter(([key, value]) => !Object.is(edits[key], value))));
      setMsg(domain === 'farm' ? '农场设置已保存' : '牧场设置已保存');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  const [confirmReset, setConfirmReset] = useState(false);

  const executeReset = async () => {
    setSaving(true);
    try {
      const payload = domain === 'farm' ? { farm: {} } : { ranch: {} };
      const r = await api.saveOptions(id, payload);
      onSaved(r.options);
      setEdits({});
      setConfirmedTimer(undefined);
      setMsg('已还原原版默认设置');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  const reset = () => {
    setConfirmReset(true);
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
              (f.chipItems ?? []).some((c) => c.toLowerCase().includes(q)) ||
              (f.kind === 'chips' && f.options?.some((choice) => choice.label.toLowerCase().includes(q))),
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

  const showFertilizerTools = domain === 'farm' && visibleGroups.some(group => group.fields.some(field => field.key === 'firstToolPriority'));
  const [fertilizerTools, setFertilizerTools] = useState<{ account: number; rows: Array<{ id: number; name: string }> }>();
  const tools = fertilizerTools?.account === id ? fertilizerTools.rows : [];
  const storedFertilizer = legacyFertilizer.get(draft.fertilizeRule) ?? String(draft.firstToolPriority ?? '普通化肥');
  const displayedFertilizer = tools.find(tool => String(tool.id) === storedFertilizer || tool.name === storedFertilizer) ?? tools[0];
  useEffect(() => {
    if (!showFertilizerTools) return;
    let active = true;
    api.farmFertilizerChoices(id).then(({ rows }) => {
      if (active) setFertilizerTools({ account: id, rows });
    }).catch(() => {
      if (active) setFertilizerTools(undefined);
    });
    return () => { active = false; };
  }, [id, showFertilizerTools]);

  const showCouponExchange = visibleGroups.some(group => group.fields.some(field => field.key === 'autoExchangeDqTarget'));
  const [couponTiers, setCouponTiers] = useState<Awaited<ReturnType<typeof api.farmCouponExchangeTiers>>['tiers']>([]);
  useEffect(() => {
    if (!showCouponExchange) return;
    let active = true;
    api.farmCouponExchangeTiers().then(({ tiers }) => {
      if (active) setCouponTiers(tiers);
    }).catch(() => {
      if (active) setCouponTiers([]);
    });
    return () => { active = false; };
  }, [showCouponExchange]);

  const showSummonGifts = visibleGroups.some(group => group.fields.some(field => field.key === 'mpXhdjExchangeItems'));
  const [summonGifts, setSummonGifts] = useState<Awaited<ReturnType<typeof api.magicSummonGifts>>['gifts']>([]);
  useEffect(() => {
    if (!showSummonGifts) return;
    let active = true;
    api.magicSummonGifts().then(({ gifts }) => {
      if (active) setSummonGifts(gifts);
    }).catch(() => {
      if (active) setSummonGifts([]);
    });
    return () => { active = false; };
  }, [showSummonGifts]);

  const showGoldShops = visibleGroups.some(group => group.fields.some(field => field.key === 'mpGoldAuraItems' || field.key === 'mpGoldBullionItems'));
  const [goldShops, setGoldShops] = useState<Awaited<ReturnType<typeof api.magicGoldShops>>>();
  useEffect(() => {
    if (!showGoldShops) return;
    let active = true;
    api.magicGoldShops().then(result => {
      if (active) setGoldShops(result);
    }).catch(() => {
      if (active) setGoldShops(undefined);
    });
    return () => { active = false; };
  }, [showGoldShops]);

  const showXingjuShop = visibleGroups.some(group => group.fields.some(field => field.key === 'mpXingjuItems'));
  const [xingjuShop, setXingjuShop] = useState<Awaited<ReturnType<typeof api.magicXingjuShop>>['shop']>([]);
  useEffect(() => {
    if (!showXingjuShop) return;
    let active = true;
    api.magicXingjuShop().then(({ shop }) => {
      if (active) setXingjuShop(shop);
    }).catch(() => {
      if (active) setXingjuShop([]);
    });
    return () => { active = false; };
  }, [showXingjuShop]);

  const showBoardPrizes = visibleGroups.some(group => group.fields.some(field => field.key === 'mpFarmBoardReward'));
  const [board, setBoard] = useState<Awaited<ReturnType<typeof api.farmBoardPrizes>>>();
  useEffect(() => {
    if (!showBoardPrizes) return;
    let active = true;
    api.farmBoardPrizes().then(result => {
      if (active) setBoard(result);
    }).catch(() => {
      if (active) setBoard(undefined);
    });
    return () => { active = false; };
  }, [showBoardPrizes]);

  const renderField = (f: SettingField) => {
    if (f.kind === 'ranch_bird_rewards') {
      const rewards = f.chipItems ?? [];
      const value = draft[f.key];
      const selected = Array.isArray(value) ? value : [];
      return (
        <fieldset className="ranch-bird-rewards" key={f.key}>
          <legend className="mac-setting-title">{f.label}</legend>
          {rewards.map(reward => (
            <label key={reward}>
              <input type="checkbox" className="mac-checkbox" checked={selected.includes(reward)} onChange={event => {
                const checked = event.currentTarget.checked;
                setVal(f.key, rewards.filter(item => item === reward ? checked : selected.includes(item)));
              }} />
              {reward}
            </label>
          ))}
        </fieldset>
      );
    }
    if (f.kind === 'ranch_feed_currencies') {
      const mode = draft[f.key] ?? '金币购买饲料';
      const both = '金币优先，失败时用点券';
      const currencies = ['金币购买饲料', '点券购买饲料'] as const;
      return currencies.map((currency, index) => {
        const other = currencies[1 - index];
        const otherEnabled = mode === both || mode === other;
        return (
          <div key={currency} className="mac-setting-row">
            <div className="mac-setting-info"><span className="mac-setting-title">{currency}</span></div>
            <div className="mac-setting-ctrl">
              <MacSwitch checked={mode === both || mode === currency} ariaLabel={currency} variant="green"
                onChange={enabled => setVal(f.key, enabled ? (otherEnabled ? both : currency) : (otherEnabled ? other : '不购买'))} />
            </div>
          </div>
        );
      });
    }
    const zxzField = /^mpZxz(Team|Outfit)([123])$/.exec(f.key);
    if (f.key === 'mpFarmBoardReward') {
      return (
        <label key={f.key} className="mac-setting-row">
          <span className="mac-setting-title">{f.label}</span>
          <select className="mac-select" aria-label={f.label} value={String(draft[f.key] ?? '')}
            onChange={event => setVal(f.key, event.target.value)}>
            <option value="">不兑换</option>
            {(board?.prizes ?? []).map(({ id, name }) => <option key={id} value={id}>{name}</option>)}
          </select>
        </label>
      );
    }
    if (f.key === 'autoExchangeDqTarget') {
      const stored = String(draft[f.key] ?? '');
      const target = stored === '点券' || stored === '金币转点券' ? '1' : stored;
      const selected = couponTiers.find(({ id }) => String(id) === target);
      return (
        <label key={f.key} className="mac-setting-row">
          <span className="mac-setting-title">{f.label}</span>
          <select className="mac-select" aria-label={f.label} value={selected ? target : ''}
            disabled={!draft.autoExchangeDq || !couponTiers.length} onChange={event => setVal(f.key, event.target.value)}>
            {!selected && <option value="" disabled>{couponTiers.length ? '请选择档位' : '暂无兑换档位'}</option>}
            {couponTiers.map(({ id, description, money }) => (
              <option key={id} value={id}>{description}点券【{Math.trunc(money / 10_000)}W金币】</option>
            ))}
          </select>
        </label>
      );
    }
    if (f.key === 'firstToolPriority') {
      const previous = legacyFertilizer.get(draft.fertilizeRule);
      const stored = storedFertilizer;
      const selected = displayedFertilizer;
      return (
        <label key={f.key} className="mac-setting-row">
          <span className="mac-setting-title">{f.label}</span>
          <select className="mac-select" value={selected?.id ?? stored} onChange={(event) => {
            const firstToolPriority = event.target.value;
            setEdits((edits) => ({ ...edits, firstToolPriority, ...(previous ? { fertilizeRule: 'everyStage' } : {}) }));
            setMsg('');
          }}>
            {!selected && <option value={stored}>{/^\d+$/.test(stored) ? `化肥 #${stored}` : stored}</option>}
            {tools.map(tool => <option key={tool.id} value={tool.id}>{tool.name}</option>)}
          </select>
        </label>
      );
    }
    const stallPickerDisabled = f.stallCropPicker === 'friend' ? !draft.buyFromFri || draft.buyFriCropType !== '指定'
      : f.stallCropPicker === 'ad' && !draft.buyFromAd;
    if (f.kind === 'ranch_stock_animal' && draft[f.selectKey ?? ''] !== 'bag') return null;
    if (f.kind === 'recipe') {
      const value = draft[f.key];
      return <WorkshopRecipeTable key={f.key} accountId={id} selected={typeof value === 'string' || typeof value === 'number' ? value : 0} onSelect={(recipe) => setVal(f.key, recipe)} />;
    }
    const research = f.researchHouse ? researchOptions?.[f.researchHouse] : undefined;
    const selected = String(draft[f.selectKey ?? ''] ?? f.options?.[0]?.value ?? '');
    const selectValue = research && selected !== '不科研' && !research.candidates.some(({ id }) => String(id) === selected)
      ? '0' : selected;
    const researchChoices = f.researchHouse ? [
      { value: '0', label: '随机' },
      ...(selected === '不科研' ? [{ value: selected, label: selected }] : []),
      ...(research?.candidates ?? []).map(({ id, name, level }) => ({ value: String(id), label: `[${level}级]${name}` })),
    ] : undefined;
    if (f.kind === 'stall_shelves') {
      return <StallShelfSettings key={f.key} value={draft[f.key]} defaults={draft} onChange={(value) => setVal(f.key, value)} />;
    }
    if (f.kind === 'time_lands' || f.kind === 'farm_plots') {
      return <LandPlantingSettings key={f.key} accountId={id} domain={f.kind === 'time_lands' ? 'time' : 'farm'}
        value={draft[f.key]} defaults={draft} onChange={(value) => setVal(f.key, value)} />;
    }
    if (f.kind === 'chips') {
      const value = draft[f.key];
      const selected = Array.isArray(value) ? value.map(String) : [];
      const summon = f.key === 'mpXhdjExchangeItems';
      const gold = f.key === 'mpGoldAuraItems' ? goldShops?.aura ?? [] : f.key === 'mpGoldBullionItems' ? goldShops?.bullion ?? [] : undefined;
      const xingju = f.key === 'mpXingjuItems';
      const items = summon ? summonGifts.map(({ id, name }) => ({ value: `g${id}`, label: name }))
        : gold ? gold.map(({ id, name }) => ({ value: String(id), label: name }))
          : xingju ? xingjuShop.map(({ key, name, price }) => ({ value: key, label: `${name} · ${price} 积分` }))
            : f.options ?? (f.chipItems ?? []).map((item) => ({ value: item, label: item }));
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
                disabled={(summon || Boolean(gold) || xingju) && !items.length}
                onClick={() => setVal(f.key, items.map(({ value }) => value))}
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
            {items.map(({ value, label }) => {
              const on = selected.includes(value);
              return (
                <button
                  key={value}
                  type="button"
                  className={`mac-land-chip ${on ? 'is-on' : ''}`}
                  aria-pressed={on}
                  onClick={() => toggleChip(f.key, value)}
                >
                  <span>{(summon || gold || xingju) && on ? `${selected.indexOf(value) + 1}. ${label}` : label}</span>
                </button>
              );
            })}
          </div>
        </div>
      );
    }

    const boardCost = f.key === 'mpFarmBoardAuraBuy' && board?.auraCost ? `每次 ${board.auraCost} 气韵`
      : f.key === 'mpFarmBoardCrystalBuy' && board?.crystalCost ? `每枚 ${board.crystalCost} 晶钻` : undefined;
    return (
      <div key={`${f.key}-${f.numKey ?? f.selectKey ?? f.textKey ?? ''}`} className="mac-setting-row">
        <div className="mac-setting-info">
          <span className="mac-setting-title">{f.label}</span>
          {(boardCost ?? f.desc) && <span className="mac-setting-desc">{boardCost ?? f.desc}</span>}
        </div>
        <div className="mac-setting-ctrl">
          {f.kind === 'switch' && (
            <MacSwitch
              checked={f.inverted ? !draft[f.key] : !!draft[f.key]}
              disabled={(f.key === 'timeOnlyInRoom' && !draft.autoTimeFriend) ||
                ((f.key === 'lightAllAnimals' || f.key === 'mchBookAnimal') && !draft.mcBookAnimal)}
              onChange={(v) => setVal(f.key, f.inverted ? !v : v)}
              variant={f.accentGreen ? 'green' : undefined}
              ariaLabel={f.label}
            />
          )}

          {f.kind === 'number' && (
            <>
              <input
                type="number"
                aria-label={f.label}
                min={f.min ?? 0}
                max={f.max ?? 999999}
                step={f.step ?? 1}
                className="mac-input mac-input--num"
                value={Number(draft[f.key] ?? 0)}
                onChange={(e) => setVal(f.key, parseInt(e.target.value, 10) || 0)}
              />
              {f.unit && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{f.unit}</span>}
              {f.cropPicker && (
                <button type="button" className="mac-btn mac-btn--sm"
                  onClick={() => setPicker({ key: f.key, title: f.label, kind: 'crops', single: true })}>
                  选择种子
                </button>
              )}
            </>
          )}

          {f.kind === 'essence_seed' && (
            <>
              <span className="tabular">{Number(draft[f.key]) > 0 ? `#${draft[f.key]}` : '未选种子'}</span>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                disabled={!draft.autoFuse}
                onClick={() => setPicker({ key: f.key, title: f.label, kind: 'crops', single: true, essence: true })}
              >
                从背包选择
              </button>
            </>
          )}

          {f.kind === 'ranch_sale_products' && (
            <>
              <span className="tabular">已选 {String(draft[f.key] ?? '').split(/[\s/,，、|;]+/).filter(Boolean).length} 项</span>
              <button type="button" className="mac-btn mac-btn--sm"
                onClick={() => setPicker({ key: f.key, title: f.label, kind: 'animals', ranchSale: f.key === 'mcCubSaleIds' ? 'cub' : 'product' })}>
                {f.key === 'mcCubSaleIds' ? '选择售出幼崽' : '选择售出品种'}
              </button>
            </>
          )}

          {f.kind === 'farm_sale_products' && (
            <>
              <span className="tabular">已选 {String(draft[f.key] ?? '').split(/[,/\s]+/).filter(Boolean).length} 项</span>
              <button type="button" className="mac-btn mac-btn--sm"
                onClick={() => setPicker({ key: f.key, title: f.label, kind: 'crops', farmSale: f.key === 'autoSaleSeedIds' ? 'seed' : 'fruit' })}>
                {f.key === 'autoSaleSeedIds' ? '选择售出种子' : '选择售出果实'}
              </button>
            </>
          )}

          {f.kind === 'ranch_stock_animal' && (
            <>
              <span className="tabular">{Number(draft[f.key]) > 0 ? `#${draft[f.key]}` : '未选择'}</span>
              <button type="button" className="mac-btn mac-btn--sm"
                onClick={() => setPicker({ key: f.key, title: f.label, kind: 'animals', single: true, stockHouse: f.key === 'woAnimalId' ? 'wo' : 'pe' })}>
                {f.key === 'woAnimalId' ? '选择窝动物' : '选择棚动物'}
              </button>
            </>
          )}

          {f.kind === 'text' && (
            <>
              <input
                type="text"
                className="mac-input"
                style={{ width: 220, maxWidth: '100%' }}
                value={String(draft[f.key] ?? '')}
                aria-label={f.label}
                disabled={stallPickerDisabled}
                placeholder={f.prefix || ''}
                onChange={(e) => setVal(f.key, e.target.value)}
              />
              {(f.cropPicker || f.stallCropPicker) && (
                <button type="button" className="mac-btn mac-btn--sm"
                  disabled={stallPickerDisabled}
                  onClick={() => setPicker({ key: f.key, title: f.label, kind: 'crops', stall: Boolean(f.stallCropPicker) })}>
                  选择果实
                </button>
              )}
              {zxzField && (
                <button type="button" className="mac-btn mac-btn--sm" disabled={loadingZxz || !draft.mpZxzEnable}
                  aria-label={`加载第 ${zxzField[2]} 队${zxzField[1] === 'Outfit' ? '装备' : '守卫'}`}
                  onClick={() => void loadZxzField(f.key, Number(zxzField[2]), zxzField[1] === 'Outfit')}>加载</button>
              )}
              {zxzField?.[1] === 'Outfit' && zxzField[2] !== '1' && (
                <button type="button" className="mac-btn mac-btn--sm" disabled={!draft.mpZxzOutfit1 || loadingZxz}
                  aria-label={`复制一队装备到第 ${zxzField[2]} 队`}
                  onClick={() => setVal(f.key, draft.mpZxzOutfit1)}>复制一队</button>
              )}
            </>
          )}

          {f.kind === 'select' && (
            <select
              className="mac-select"
              aria-label={f.label}
              disabled={f.key === 'fuseMode' && !draft.autoFuse}
              value={(f.key === 'fishFoodRule' && (draft[f.key] === 'normal' || draft[f.key] === 'high'))
                || (f.key === 'fertilizeRule' && legacyFertilizer.has(draft[f.key]))
                ? 'everyStage' : String(draft[f.key] ?? f.options?.[0]?.value ?? '')}
              onChange={(e) => {
                const value = e.target.value;
                const priority = f.key === 'fertilizeRule' ? legacyFertilizer.get(draft[f.key]) : undefined;
                if (priority) setVal('firstToolPriority', priority);
                setVal(f.key, value);
              }}
            >
              {(f.options ?? []).map((o) => (
                <option key={o.value} value={o.value}>
                  {o.label}
                </option>
              ))}
            </select>
          )}

          {f.kind === 'fish' && (
            <>
              <span className="tabular">{Number(draft[f.key]) > 0 ? `编号 ${String(draft[f.key])}` : '未选择'}</span>
              <button type="button" className="mac-btn mac-btn--sm"
                onClick={() => setPicker({ key: f.key, title: f.label, kind: 'fishes', single: true })}>
                选择鱼苗
              </button>
            </>
          )}

          {f.kind === 'switch_num' && f.numKey && (
            <>
              {f.prefix && <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>{f.prefix}</span>}
              {((domain === 'farm' && (f.numKey === 'autoSaleCropsKeep' || f.numKey === 'autoSaleSeedsKeep'))
                || (domain === 'ranch' && (f.numKey === 'mcAutoSaleKeep' || f.numKey === 'mcAutoCubSaleKeep')))
                ? <SaleReserveInput key={id} value={String(draft[f.numKey] ?? 200)} label={f.label}
                    onChange={value => setVal(f.numKey!, value)} />
                : <input
                type="number"
                min={domain === 'farm' && f.numKey === 'scanFriendRestHigh' ? 25
                  : domain === 'farm' && f.numKey === 'scanFriendEvery' ? 0 : f.min ?? 0}
                max={f.max ?? 999999}
                step={f.step ?? 1}
                className="mac-input mac-input--num"
                aria-label={f.key === 'autoExchangeDq' ? '点券余额门槛（千万）' : f.label}
                disabled={(f.key === 'autoExchangeDq' || (domain === 'ranch' && f.key === 'checkServerTime')) && !draft[f.key]}
                value={Number(draft[f.numKey] ?? 0)}
                onChange={(e) => {
                  const value = e.target.value;
                  if (f.key === 'checkServerTime' && !/^\d{0,3}$/.test(value)) return;
                  if (domain === 'farm' && f.numKey === 'scanFriendEvery' && !/^\d{0,3}$/.test(value)) return;
                  if (f.key === 'workUntil' && !/^\d{0,4}$/.test(value)) return;
                  setVal(f.numKey!, parseInt(value, 10) || 0);
                }}
              />}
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
                onChange={(e) => {
                  if (f.key === 'restDelay' && !/^\d{0,3}$/.test(e.target.value)) return;
                  setVal(f.numKey!, parseInt(e.target.value, 10) || 0);
                }}
              />
              <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>~</span>
              <input
                type="number"
                min={f.min2 ?? f.min ?? 0}
                max={f.max2 ?? f.max ?? 999999}
                className="mac-input mac-input--num"
                value={Number(draft[f.numKey2] ?? 0)}
                onChange={(e) => {
                  if (f.key === 'restDelay' && !/^\d{0,3}$/.test(e.target.value)) return;
                  setVal(f.numKey2!, parseInt(e.target.value, 10) || 0);
                }}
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
                aria-label={f.researchHouse ? `${f.researchHouse === 'wo' ? '窝' : '棚'}科研动物` : undefined}
                disabled={Boolean(f.researchHouse && !research)}
                value={selectValue}
                onChange={(e) => setVal(f.selectKey!, e.target.value)}
              >
                {(researchChoices ?? f.options ?? []).map((o) => (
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

  const toolbarNode = (
    <>
      {/* 一级原版页签栏 + 一键设置 + 搜索 */}
      <div className="mac-subbar" style={{ gap: 10 }}>
        <div style={{ display: 'flex', flexWrap: 'wrap', gap: 6 }}>
          {tabs.length > 1 && tabs.map((t) => {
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
          {!compact && scope === '1.0' && (
            <>
              <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>一键设置：</span>
              {ONE_KEY_PRESETS.map((p) => (
                <button
                  key={p}
                  type="button"
                  aria-pressed={draft.oneKeyPreset === p}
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

      {/* 基本设置二级子页签（如 我的农场 / 好友农场 / 家族 / 好友增删 / 节气系统 / 时光农场） */}
      {!search.trim() && subTabs && subTabs.length > 1 && (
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
    </>
  );

  const groupsNode = (
    <>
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
    </>
  );

  const msgIsError = msg.startsWith('保存失败');
  const footerNode = (
    <div className={inModal ? 'mac-settings-bar mac-settings-bar--docked' : 'mac-settings-bar'}>
      <div
        role={msgIsError ? 'alert' : msg ? 'status' : undefined}
        style={{
          fontSize: 12.5,
          color: msgIsError ? 'var(--red)' : msg ? 'var(--green-text)' : 'var(--text-secondary)',
          fontWeight: msg ? 550 : 400,
        }}
      >
        {msg || (dirty ? '修改尚未保存，点击右侧「保存设置」立即生效。' : scope === '2.0' ? `当前为${domain === 'farm' ? '农场 2.0' : '牧场 2.0'}专属设置。` : `当前为原版 1:1 ${domain === 'farm' ? '农场设置（TNCOptionForm）' : '牧场设置（TMCOptionForm）'}。`)}
      </div>
      <div className="mac-subbar-group">
        <button type="button" className="mac-btn" disabled={saving} onClick={reset}>
          还原默认设置
        </button>
        <button
          type="button"
          className="mac-btn mac-btn--primary"
          disabled={saving || (includesResearch && researchLoad?.id !== id)}
          onClick={() => void save()}
        >
          {saving ? '保存中…' : '保存设置'}
        </button>
      </div>
    </div>
  );

  const pickerNode = (
    <ItemPickerModal
      key={picker?.ranchSale || picker?.farmSale ? `${id}|${picker.key}` : undefined}
      open={Boolean(picker)}
      kind={picker?.kind ?? (domain === 'ranch' ? 'animals' : 'crops')}
      title={picker?.title ?? '图鉴选择器'}
      single={picker?.single}
      essenceAccountId={picker?.essence ? id : undefined}
      fishStockAccountId={picker?.key === 'fishStockId' ? id : undefined}
      stallAccountId={picker?.stall ? id : undefined}
      ranchSaleAccountId={picker?.ranchSale ? id : undefined}
      ranchSaleKind={picker?.ranchSale}
      ranchSaleOnlyInStock={Boolean(draft[picker?.ranchSale === 'cub' ? 'mcCubOnlyIHave' : 'mcSaleOnlyIHave'])}
      farmSaleAccountId={picker?.farmSale ? id : undefined}
      farmSaleKind={picker?.farmSale}
      farmSaleOnlyInStock={Boolean(draft[picker?.farmSale === 'seed' ? 'saleOnlyIHaveSeeds' : 'saleOnlyIHave'])}
      stockHouse={picker?.stockHouse}
      currentValue={picker ? String(draft[picker.key] || '') : ''}
      onSelect={(val) => {
        if (picker) setVal(picker.key, picker.single ? Number(val) || 0 : val);
      }}
      onClose={() => setPicker(null)}
    />
  );

  const confirmResetNode = (
    <ConfirmDialog
      open={confirmReset}
      nested={inModal}
      tone="danger"
      title="还原默认设置"
      message={`确实要还原${domain === 'farm' ? '农场' : '牧场'}默认设置吗？`}
      detail="当前已修改的配置将被重置为原版默认值。"
      confirmLabel="确认还原"
      onCancel={() => setConfirmReset(false)}
      onConfirm={() => {
        setConfirmReset(false);
        void executeReset();
      }}
    />
  );

  if (inModal) {
    return (
      <div style={{ display: 'flex', flexDirection: 'column', flex: 1, minHeight: 0, background: 'var(--bg-canvas)' }}>
        <div
          style={{
            flexShrink: 0,
            padding: '12px 16px',
            borderBottom: '1px solid var(--border-hairline)',
            background: 'var(--bg-canvas)',
            display: 'flex',
            flexDirection: 'column',
            gap: 10,
          }}
        >
          {toolbarNode}
        </div>
        <div
          style={{
            flex: 1,
            minHeight: 0,
            overflowY: 'auto',
            padding: '14px 16px 16px',
            display: 'flex',
            flexDirection: 'column',
            gap: 12,
          }}
        >
          {groupsNode}
        </div>
        {footerNode}
        {pickerNode}
        {confirmResetNode}
      </div>
    );
  }

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
      {toolbarNode}
      {groupsNode}
      {footerNode}
      {pickerNode}
      {confirmResetNode}
    </div>
  );
}
