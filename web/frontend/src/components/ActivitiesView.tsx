import React, { useCallback, useEffect, useMemo, useRef, useState } from 'react';
import {
  api,
  type ActivitiesSnapshotView,
  type ActivityItemView,
  type Options,
  type Status,
} from '../api';
import {
  ACTIVITY_GROUP_LABELS,
  ACTIVITY_RETRY_OPTIONS,
  ACTIVITY_SPECIAL_SUBTABS,
  ACTIVITY_STATUS_META,
  formatActivityClock,
  normalizeIdList,
  PART_CONV_MODE_OPTIONS,
  PART_CONVERTER_FALLBACK,
  type ActivityConverterChoiceGroup,
} from '../data/activityCenterCatalog';
import { IconPaw, IconPlay, IconRefresh, IconSparkles, IconSprout } from './Icons';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';
import { GearConfigButton, TabConfigModal, type TabConfigSpec } from './TabConfigModal';

interface ActivitiesViewProps {
  id: number;
  options: Options;
  onSavedOptions: (o: Options) => void;
  onStatusUpdate?: (s: Status) => void;
}

type ExtendedActivityItemView = ActivityItemView & {
  configActive?: boolean | null;
  hasSpecialConfig?: boolean;
};

type ExtendedActivitiesSnapshotView = Omit<ActivitiesSnapshotView, 'items'> & {
  running?: boolean;
  eveningEnabled?: boolean;
  retryMinutes?: 5 | 60;
  nextRunAt?: number | null;
  retryAt?: number | null;
  warning?: string | null;
  converters?: ActivityConverterChoiceGroup[];
  items: ExtendedActivityItemView[];
};

const CONFIG_SORT_CYCLE: ReadonlyArray<{ field: string; label: string }> = [
  { field: 'start_time', label: '开始时间' },
  { field: 'expire_time', label: '结束时间' },
  { field: 'name', label: '活动名称' },
];

export function ActivitiesView({ id, options, onSavedOptions, onStatusUpdate }: ActivitiesViewProps) {
  const [domain, setDomain] = useState<'all' | 'farm' | 'ranch'>('all');
  const [subGroup, setSubGroup] = useState<string>('all');
  const [search, setSearch] = useState('');
  const [snap, setSnap] = useState<ExtendedActivitiesSnapshotView | null>(null);
  const [loading, setLoading] = useState(false);
  const [saving, setSaving] = useState(false);
  const [pendingFarmPatch, setPendingFarmPatch] = useState<Record<string, unknown> | null>(null);
  const [runningKey, setRunningKey] = useState<string | null>(null);
  const [notice, setNotice] = useState('');
  const [configSpec, setConfigSpec] = useState<TabConfigSpec | null>(null);

  // 碎片兑换（矿山工具转换器）双列表本地编辑态
  const [showConverterPanel, setShowConverterPanel] = useState(false);
  const [convEnable, setConvEnable] = useState(Boolean(options.farm.actPartConvEnable));
  const [convMode, setConvMode] = useState<'preset' | 'selected'>(
    options.farm.actPartConvMode === 'selected' ? 'selected' : 'preset',
  );
  const [convExTime, setConvExTime] = useState(String(options.farm.actPartConvExTime || '21:30'));
  const [convPrizeIds, setConvPrizeIds] = useState<number[]>(() =>
    normalizeIdList(options.farm.actPartConvPrizeIds),
  );
  const [convMaterialIds, setConvMaterialIds] = useState<number[]>(() =>
    normalizeIdList(options.farm.actPartConvMaterialIds),
  );

  // 活动配置库抽屉状态
  const [showConfigDrawer, setShowConfigDrawer] = useState(false);
  const [cfgSource, setCfgSource] = useState<'all' | 'farm' | 'ranch'>('all');
  const [cfgOnlyActive, setCfgOnlyActive] = useState(false);
  const [cfgSearch, setCfgSearch] = useState('');
  const [cfgSortIdx, setCfgSortIdx] = useState(0);
  const [cfgPage, setCfgPage] = useState(1);
  const [cfgTotal, setCfgTotal] = useState(0);
  const [cfgRows, setCfgRows] = useState<Record<string, unknown>[]>([]);
  const [cfgLoading, setCfgLoading] = useState(false);
  const [cfgError, setCfgError] = useState('');
  const [cfgDetail, setCfgDetail] = useState<Record<string, unknown> | null>(null);
  const cfgDebounceRef = useRef<number | null>(null);

  useEffect(() => {
    setConvEnable(Boolean(options.farm.actPartConvEnable));
    setConvMode(options.farm.actPartConvMode === 'selected' ? 'selected' : 'preset');
    setConvExTime(String(options.farm.actPartConvExTime || '21:30'));
    setConvPrizeIds(normalizeIdList(options.farm.actPartConvPrizeIds));
    setConvMaterialIds(normalizeIdList(options.farm.actPartConvMaterialIds));
  }, [
    options.farm.actPartConvEnable,
    options.farm.actPartConvMode,
    options.farm.actPartConvExTime,
    options.farm.actPartConvPrizeIds,
    options.farm.actPartConvMaterialIds,
  ]);

  const load = useCallback(async () => {
    setLoading(true);
    try {
      const r = (await api.activities(id)) as ExtendedActivitiesSnapshotView;
      setSnap(r);
    } catch (e) {
      setNotice(`读取互动活动状态失败：${String(e)}`);
    } finally {
      setLoading(false);
    }
  }, [id]);

  useEffect(() => {
    void load();
    const timer = window.setInterval(() => {
      void load();
    }, 15_000);
    return () => window.clearInterval(timer);
  }, [load]);

  const loadActivityConfigs = useCallback(
    async (opts?: {
      refresh?: boolean;
      source?: 'all' | 'farm' | 'ranch';
      onlyActive?: boolean;
      search?: string;
      sortField?: string;
      page?: number;
    }) => {
      const source = opts?.source ?? cfgSource;
      const onlyActive = opts?.onlyActive ?? cfgOnlyActive;
      const q = opts?.search ?? cfgSearch;
      const sortField = opts?.sortField ?? CONFIG_SORT_CYCLE[cfgSortIdx].field;
      const page = opts?.page ?? cfgPage;
      const params = new URLSearchParams({
        refresh: String(Boolean(opts?.refresh)),
        sortField,
        sortAsc: 'false',
        onlyActive: String(onlyActive),
        page: String(page),
        pageSize: '20',
      });
      if (source !== 'all') params.set('source', source);
      if (q.trim()) params.set('search', q.trim());

      setCfgLoading(true);
      setCfgError('');
      try {
        const res = await api.activityConfigs(params);
        if (!res.isok) {
          setCfgError(res.msg || '活动配置库暂不可读');
          setCfgRows([]);
          setCfgTotal(0);
        } else {
          setCfgRows(Array.isArray(res.rows) ? res.rows : []);
          setCfgTotal(Number(res.total) || 0);
        }
      } catch (e) {
        setCfgError(`读取活动配置库失败：${String(e)}`);
      } finally {
        setCfgLoading(false);
      }
    },
    [cfgSource, cfgOnlyActive, cfgSearch, cfgSortIdx, cfgPage],
  );

  useEffect(() => {
    if (showConfigDrawer) {
      void loadActivityConfigs({ refresh: false });
    }
  }, [showConfigDrawer, loadActivityConfigs]);

  useEffect(() => {
    return () => {
      if (cfgDebounceRef.current !== null) window.clearTimeout(cfgDebounceRef.current);
    };
  }, []);

  const patchFarmOptions = async (patch: Record<string, unknown>, tip?: string) => {
    setSaving(true);
    setPendingFarmPatch(patch);
    try {
      const saved = await api.saveOptions(id, { farm: patch });
      onSavedOptions(saved.options);
      await load();
      if (tip) setNotice(tip);
    } catch (e) {
      setNotice(`保存配置失败：${String(e)}`);
    } finally {
      setPendingFarmPatch(null);
      setSaving(false);
    }
  };

  const effectiveFarm = useMemo(
    () => (pendingFarmPatch ? { ...options.farm, ...pendingFarmPatch } : options.farm),
    [options.farm, pendingFarmPatch],
  );

  const disabledSet = useMemo(
    () =>
      new Set<string>(
        Array.isArray(effectiveFarm.activityDisabledIds) ? (effectiveFarm.activityDisabledIds as string[]) : [],
      ),
    [effectiveFarm.activityDisabledIds],
  );

  const toggleSingle = async (item: ExtendedActivityItemView) => {
    const next = new Set(disabledSet);
    if (item.enabled) next.add(item.id);
    else next.delete(item.id);
    await patchFarmOptions(
      {
        activityDisabledIds: Array.from(next),
        ...(item.id === 'AppFarmJingDing' ? { actMineJingding: !item.enabled } : {}),
      },
      `${item.name}：已${next.has(item.id) ? '关闭' : '加入自动托管'}`,
    );
  };

  const batchToggleFiltered = async (enable: boolean) => {
    const next = new Set(disabledSet);
    for (const it of filteredItems) {
      if (enable) next.delete(it.id);
      else next.add(it.id);
    }
    await patchFarmOptions(
      {
        activityDisabledIds: Array.from(next),
        ...(filteredItems.some((it) => it.id === 'AppFarmJingDing') ? { actMineJingding: enable } : {}),
      },
      `已${enable ? '全部启用' : '全部关闭'}当前列表 ${filteredItems.length} 项活动`,
    );
  };

  const runBatch = async (targetDomain: 'farm' | 'ranch' | 'all', activityId?: string, label?: string) => {
    const key = activityId ?? targetDomain;
    setRunningKey(key);
    setNotice('');
    try {
      const r = await api.runActivities(id, targetDomain, activityId);
      if (r.snapshot) setSnap(r.snapshot as ExtendedActivitiesSnapshotView);
      if (r.status) onStatusUpdate?.(r.status);
      setNotice(`${label ?? '执行完成'}：${r.result.summary}`);
    } catch (e) {
      setNotice(`执行失败：${String(e)}`);
    } finally {
      setRunningKey(null);
    }
  };

  const toggleIdInList = (list: number[], targetId: number): number[] =>
    list.includes(targetId) ? list.filter((x) => x !== targetId) : [...list, targetId];

  const savePartConverter = async () => {
    await patchFarmOptions(
      {
        actPartConvEnable: convEnable,
        actPartConvMode: convMode,
        actPartConvExTime: convExTime.trim() || '21:30',
        actPartConvPrizeIds: convPrizeIds,
        actPartConvMaterialIds: convMaterialIds,
      },
      '碎片兑换（工具转换器）原生配置已保存',
    );
  };

  const domainItems = useMemo(() => {
    const items = snap?.items ?? [];
    if (domain === 'all') return items;
    return items.filter((it) => it.domain === domain);
  }, [snap, domain]);

  const filteredItems = useMemo(() => {
    const q = search.trim().toLowerCase();
    return domainItems.filter((it) => {
      if (subGroup !== 'all' && it.group !== subGroup) return false;
      if (!q) return true;
      return (
        it.name.toLowerCase().includes(q) ||
        it.id.toLowerCase().includes(q) ||
        it.protocol.toLowerCase().includes(q) ||
        it.detail.toLowerCase().includes(q)
      );
    });
  }, [domainItems, subGroup, search]);

  const pager = usePagination(filteredItems, 20, `act|${id}|${domain}|${subGroup}|${search}`);

  const totalCount = (snap?.farmTotal ?? 0) + (snap?.ranchTotal ?? 0);
  const eveningEnabled = Boolean(effectiveFarm.activityEveningEnabled ?? snap?.eveningEnabled ?? false);
  const retryMinutes: 5 | 60 = Number(effectiveFarm.activityRetryMinutes ?? snap?.retryMinutes) === 5 ? 5 : 60;
  const activeConverter: ActivityConverterChoiceGroup =
    snap?.converters && snap.converters.length > 0 ? snap.converters[0] : PART_CONVERTER_FALLBACK;
  const cfgTotalPages = Math.max(1, Math.ceil(cfgTotal / 20));

  return (
    <div className="mac-stage-scroll" style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
      {/* 顶部总览指标带 */}
      <div className="mac-metric-ribbon" aria-label="互动活动状态概览">
        <div className="mac-metric-cell">
          <span className="mac-metric-label">互动活动中心</span>
          <span className="mac-metric-value mac-metric-value--green">
            {snap?.running ? '巡检执行中' : snap?.autoEnable === false ? '自动已暂停' : '原生自动托管中'}
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">农场活动清单</span>
          <span className="mac-metric-value">
            {snap?.farmEnabled ?? '—'} / {snap?.farmTotal ?? '—'} 项（已领 {snap?.farmClaimed ?? '—'}）
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">牧场活动清单</span>
          <span className="mac-metric-value">
            {snap?.ranchEnabled ?? '—'} / {snap?.ranchTotal ?? '—'} 项（已领 {snap?.ranchClaimed ?? '—'}）
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">场次与重试</span>
          <span className="mac-metric-value" style={{ fontSize: 12.5 }}>
            {snap?.scheduleHours || String(options.farm.activityScheduleHours || '6,16')}点
            {eveningEnabled ? ' + 20点' : ''} · 重试 {retryMinutes} 分
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">上次巡检 / 下次唤醒</span>
          <span className="mac-metric-value" style={{ fontSize: 12.5 }}>
            农 {formatActivityClock(snap?.lastFarmRunAt)} · 牧 {formatActivityClock(snap?.lastRanchRunAt)}
            {snap?.retryAt ? ` · 重试 ${formatActivityClock(snap.retryAt, 'sec')}` : ''}
          </span>
        </div>
      </div>

      {snap?.warning && (
        <div className="mac-notice mac-notice--warn" role="alert">
          <span>异常预警：{snap.warning}</span>
        </div>
      )}

      {/* 唯一原生领域切换栏与主操作 */}
      <div className="mac-subbar" style={{ flexWrap: 'wrap', gap: 8 }}>
        <SegmentedControl
          ariaLabel="互动活动领域切换"
          value={domain}
          onChange={(v) => {
            setDomain(v as 'all' | 'farm' | 'ranch');
            setSubGroup('all');
          }}
          options={[
            {
              value: 'all',
              label: '全部活动',
              badge: totalCount || undefined,
              icon: <IconSparkles size={14} />,
            },
            {
              value: 'farm',
              label: '农场活动',
              badge: snap?.farmTotal,
              icon: <IconSprout size={14} />,
            },
            {
              value: 'ranch',
              label: '牧场活动',
              badge: snap?.ranchTotal,
              icon: <IconPaw size={14} />,
            },
          ]}
        />

        <div className="mac-subbar-group" style={{ flexWrap: 'wrap' }}>
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={runningKey !== null || Boolean(snap?.running)}
            onClick={() =>
              void runBatch(
                domain,
                undefined,
                domain === 'all' ? '立即巡检全部活动' : domain === 'farm' ? '加跑一轮农场活动' : '加跑一轮牧场活动',
              )
            }
          >
            <IconPlay size={12} />
            <span>
              {runningKey === domain
                ? '巡检中…'
                : domain === 'all'
                  ? '立即巡检全部'
                  : domain === 'farm'
                    ? '加跑一轮农场'
                    : '加跑一轮牧场'}
            </span>
          </button>

          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={loading || runningKey !== null}
            onClick={() => void load()}
          >
            <IconRefresh size={12} />
            <span>{loading ? '同步中…' : '刷新状态'}</span>
          </button>

          <button
            type="button"
            className="mac-btn mac-btn--sm"
            onClick={() => setShowConverterPanel((v) => !v)}
          >
            {showConverterPanel ? '收起碎片兑换配置' : '碎片兑换双列表'}
          </button>

          <button
            type="button"
            className="mac-btn mac-btn--sm"
            onClick={() => setShowConfigDrawer((v) => !v)}
          >
            {showConfigDrawer ? '收起活动配置库' : '活动配置库'}
          </button>

          <GearConfigButton
            title="配置互动活动全部策略与专项规则"
            onClick={() =>
              setConfigSpec({
                title: '互动活动 · 全部专项配置',
                subtitle: '通用策略 / 农场专项 / 矿山专项 / 牧场专项 / 联机活动（浮生若梦·鱼跃龙门·舌尖美食）',
                domain: 'farm',
                scope: '2.0',
                allowedTabIds: ['Activities'],
                initialTab: 'Activities',
                initialSubTab: domain === 'ranch' ? 'ActRanchSpecial' : 'ActGeneral',
              })
            }
          />
        </div>
      </div>

      {/* 原生调度与策略控制条（20点场次 / 重试间隔 5或60分钟 / 抽奖 / 兑换 / 末日 / 预警 / 搜索） */}
      <div className="mac-subbar" style={{ flexWrap: 'wrap', gap: 8 }}>
        <div className="mac-subbar-group" style={{ flexWrap: 'wrap' }}>
          <SegmentedControl
            ariaLabel="活动子分类"
            value={subGroup}
            onChange={setSubGroup}
            options={
              domain === 'farm'
                ? [
                    { value: 'all', label: '全部农场' },
                    { value: 'farm', label: '农场限时/常驻' },
                    { value: 'mine_app', label: '矿山·应用端' },
                    { value: 'vip_weekly', label: 'VIP·周常·补领' },
                  ]
                : domain === 'ranch'
                  ? [
                      { value: 'all', label: '全部牧场' },
                      { value: 'pasture', label: '牧场限时/常驻' },
                      { value: 'vip_weekly', label: '牧场VIP·月卡·积分' },
                    ]
                  : [
                      { value: 'all', label: '全部分类' },
                      { value: 'farm', label: '农场' },
                      { value: 'mine_app', label: '矿山·应用' },
                      { value: 'vip_weekly', label: 'VIP·周常' },
                      { value: 'pasture', label: '牧场' },
                    ]
            }
          />
          <SearchField
            value={search}
            onChange={setSearch}
            placeholder="搜索活动名、ID 或协议…"
            style={{ width: 200 }}
          />
        </div>

        <div className="mac-subbar-group" style={{ flexWrap: 'wrap', gap: 10 }}>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={eveningEnabled}
              disabled={saving}
              onChange={(e) =>
                void patchFarmOptions(
                  { activityEveningEnabled: e.target.checked },
                  `20点场次：已${e.target.checked ? '开启' : '关闭'}`,
                )
              }
            />
            <span>20点场次</span>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5 }}>
            <span>失败重试</span>
            <select
              aria-label="失败重试间隔"
              value={retryMinutes}
              disabled={saving}
              onChange={(e) => {
                const mins = Number(e.target.value) === 5 ? 5 : 60;
                void patchFarmOptions({ activityRetryMinutes: mins }, `失败重试间隔已设为 ${mins} 分钟`);
              }}
              style={{ fontSize: 12, padding: '2px 6px' }}
            >
              {ACTIVITY_RETRY_OPTIONS.map((opt) => (
                <option key={opt.value} value={opt.value}>
                  {opt.label}
                </option>
              ))}
            </select>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(effectiveFarm.activityAutoLottery)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityAutoLottery: e.target.checked })}
            />
            <span>自动免费抽奖</span>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(effectiveFarm.activityAutoExchange)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityAutoExchange: e.target.checked })}
            />
            <span>自动积分兑换</span>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(effectiveFarm.activityLastDayOnly)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityLastDayOnly: e.target.checked })}
            />
            <span>仅末日兑换</span>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(effectiveFarm.activityEarlyWarning)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityEarlyWarning: e.target.checked })}
            />
            <span>异常预警</span>
          </label>
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={saving}
            onClick={() => void batchToggleFiltered(true)}
          >
            全选
          </button>
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={saving}
            onClick={() => void batchToggleFiltered(false)}
          >
            全关
          </button>
        </div>
      </div>

      {/* 碎片兑换（矿山工具转换器）原生双列表配置面板 */}
      {showConverterPanel && (
        <section
          aria-label="碎片兑换双列表配置"
          style={{
            border: '1px solid var(--border-subtle)',
            borderRadius: 10,
            padding: 12,
            display: 'flex',
            flexDirection: 'column',
            gap: 10,
            background: 'var(--bg-elevated)',
          }}
        >
          <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 12, justifyContent: 'space-between' }}>
            <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 12 }}>
              <strong style={{ fontSize: 13 }}>碎片兑换（矿山工具转换器）原生配置</strong>
              <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
                <input
                  type="checkbox"
                  checked={convEnable}
                  onChange={(e) => setConvEnable(e.target.checked)}
                />
                <span>启用工具转换器兑换</span>
              </label>
              <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5 }}>
                <span>兑换模式</span>
                <select
                  aria-label="碎片兑换模式"
                  value={convMode}
                  onChange={(e) => setConvMode(e.target.value === 'selected' ? 'selected' : 'preset')}
                  style={{ fontSize: 12, padding: '2px 6px' }}
                >
                  {PART_CONV_MODE_OPTIONS.map((m) => (
                    <option key={m.value} value={m.value}>
                      {m.label}
                    </option>
                  ))}
                </select>
              </label>
              <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5 }}>
                <span>末日兑换时间</span>
                <input
                  type="text"
                  aria-label="末日兑换时间"
                  value={convExTime}
                  onChange={(e) => setConvExTime(e.target.value)}
                  placeholder="21:30"
                  style={{ width: 72, fontSize: 12, padding: '2px 6px' }}
                />
              </label>
            </div>
            <button
              type="button"
              className="mac-btn mac-btn--primary mac-btn--sm"
              disabled={saving}
              onClick={() => void savePartConverter()}
            >
              保存转换器配置
            </button>
          </div>

          {convMode === 'selected' && (
            <div style={{ display: 'grid', gridTemplateColumns: 'repeat(auto-fit, minmax(240px, 1fr))', gap: 12 }}>
              <div>
                <div style={{ fontSize: 12, fontWeight: 600, marginBottom: 6 }}>
                  兑换奖励清单（按勾选顺序执行，已选 {convPrizeIds.length} 项）
                </div>
                <div style={{ display: 'flex', flexWrap: 'wrap', gap: 6 }}>
                  {activeConverter.prizes.map((choice) => {
                    const selected = convPrizeIds.includes(choice.id);
                    const order = selected ? convPrizeIds.indexOf(choice.id) + 1 : 0;
                    return (
                      <button
                        key={choice.id}
                        type="button"
                        aria-pressed={selected}
                        className={`mac-btn mac-btn--sm${selected ? ' mac-btn--primary' : ''}`}
                        onClick={() => setConvPrizeIds((prev) => toggleIdInList(prev, choice.id))}
                      >
                        {order ? `${order}. ` : ''}
                        {choice.name}
                      </button>
                    );
                  })}
                </div>
              </div>
              <div>
                <div style={{ fontSize: 12, fontWeight: 600, marginBottom: 6 }}>
                  转换材料清单（允许消耗的材料，已选 {convMaterialIds.length} 项）
                </div>
                <div style={{ display: 'flex', flexWrap: 'wrap', gap: 6 }}>
                  {activeConverter.materials.map((choice) => {
                    const selected = convMaterialIds.includes(choice.id);
                    return (
                      <button
                        key={choice.id}
                        type="button"
                        aria-pressed={selected}
                        className={`mac-btn mac-btn--sm${selected ? ' mac-btn--primary' : ''}`}
                        onClick={() => setConvMaterialIds((prev) => toggleIdInList(prev, choice.id))}
                      >
                        {selected ? '✓ ' : ''}
                        {choice.name}
                      </button>
                    );
                  })}
                </div>
              </div>
            </div>
          )}
        </section>
      )}

      {/* 活动配置库折叠检索面板 */}
      {showConfigDrawer && (
        <section
          aria-label="活动配置库"
          style={{
            border: '1px solid var(--border-subtle)',
            borderRadius: 10,
            padding: 12,
            display: 'flex',
            flexDirection: 'column',
            gap: 10,
            background: 'var(--bg-elevated)',
          }}
        >
          <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8, justifyContent: 'space-between' }}>
            <div style={{ display: 'flex', flexWrap: 'wrap', alignItems: 'center', gap: 8 }}>
              <strong style={{ fontSize: 13 }}>官方活动配置库（共 {cfgTotal} 条）</strong>
              <select
                aria-label="配置来源"
                value={cfgSource}
                onChange={(e) => {
                  const next = e.target.value as 'all' | 'farm' | 'ranch';
                  setCfgSource(next);
                  setCfgPage(1);
                  void loadActivityConfigs({ source: next, page: 1, refresh: false });
                }}
                style={{ fontSize: 12, padding: '2px 6px' }}
              >
                <option value="all">全部来源</option>
                <option value="farm">农场配置</option>
                <option value="ranch">牧场配置</option>
              </select>
              <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12, cursor: 'pointer' }}>
                <input
                  type="checkbox"
                  checked={cfgOnlyActive}
                  onChange={(e) => {
                    const next = e.target.checked;
                    setCfgOnlyActive(next);
                    setCfgPage(1);
                    void loadActivityConfigs({ onlyActive: next, page: 1, refresh: true });
                  }}
                />
                <span>只看进行中</span>
              </label>
              <input
                type="search"
                aria-label="搜索配置任意字段"
                value={cfgSearch}
                onChange={(e) => {
                  const val = e.target.value;
                  setCfgSearch(val);
                  setCfgPage(1);
                  if (cfgDebounceRef.current !== null) window.clearTimeout(cfgDebounceRef.current);
                  cfgDebounceRef.current = window.setTimeout(() => {
                    void loadActivityConfigs({ search: val, page: 1, refresh: false });
                  }, 300);
                }}
                placeholder="搜索配置名称/模块…"
                style={{ fontSize: 12, padding: '3px 8px', width: 180 }}
              />
            </div>
            <div style={{ display: 'flex', alignItems: 'center', gap: 6 }}>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={() => {
                  const nextIdx = (cfgSortIdx + 1) % CONFIG_SORT_CYCLE.length;
                  setCfgSortIdx(nextIdx);
                  setCfgPage(1);
                  void loadActivityConfigs({ sortField: CONFIG_SORT_CYCLE[nextIdx].field, page: 1, refresh: false });
                }}
              >
                {CONFIG_SORT_CYCLE[cfgSortIdx].label} ↓
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                disabled={cfgLoading}
                onClick={() => {
                  setCfgPage(1);
                  void loadActivityConfigs({ page: 1, refresh: true });
                }}
              >
                {cfgLoading ? '读取中…' : '刷新配置'}
              </button>
            </div>
          </div>

          {cfgError && (
            <div className="mac-notice mac-notice--warn" role="alert">
              <span>{cfgError}</span>
            </div>
          )}

          <div className="mac-table-wrap">
            <table className="mac-table mac-table--compact">
              <thead>
                <tr>
                  <th>来源</th>
                  <th>活动名称</th>
                  <th>模块 ID</th>
                  <th>开始时间</th>
                  <th>结束时间</th>
                  <th style={{ textAlign: 'right' }}>详情</th>
                </tr>
              </thead>
              <tbody>
                {cfgRows.map((row, idx) => (
                  <tr key={`${String(row.module || row.name || idx)}-${idx}`}>
                    <td>{String(row.source || '—')}</td>
                    <td>{String(row.name || '—')}</td>
                    <td className="mono" style={{ fontSize: 11.5 }}>{String(row.module || '—')}</td>
                    <td style={{ fontSize: 11.5 }}>{String(row.start_time || '—')}</td>
                    <td style={{ fontSize: 11.5 }}>{String(row.expire_time || '—')}</td>
                    <td style={{ textAlign: 'right' }}>
                      <button type="button" className="mac-btn mac-btn--sm" onClick={() => setCfgDetail(row)}>
                        详情
                      </button>
                    </td>
                  </tr>
                ))}
                {!cfgLoading && cfgRows.length === 0 && (
                  <tr>
                    <td colSpan={6} style={{ textAlign: 'center', color: 'var(--text-tertiary)', padding: 12 }}>
                      暂无匹配的活动配置记录
                    </td>
                  </tr>
                )}
              </tbody>
            </table>
          </div>

          <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', fontSize: 12 }}>
            <span>
              第 {cfgPage} / {cfgTotalPages} 页
            </span>
            <div style={{ display: 'flex', gap: 6 }}>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                disabled={cfgPage <= 1 || cfgLoading}
                onClick={() => {
                  const next = Math.max(1, cfgPage - 1);
                  setCfgPage(next);
                  void loadActivityConfigs({ page: next, refresh: false });
                }}
              >
                上一页
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                disabled={cfgPage >= cfgTotalPages || cfgLoading}
                onClick={() => {
                  const next = Math.min(cfgTotalPages, cfgPage + 1);
                  setCfgPage(next);
                  void loadActivityConfigs({ page: next, refresh: false });
                }}
              >
                下一页
              </button>
            </div>
          </div>

          {cfgDetail && (
            <div
              role="dialog"
              aria-label="活动配置详情"
              style={{
                border: '1px solid var(--border-subtle)',
                borderRadius: 8,
                padding: 10,
                background: 'var(--bg-canvas)',
              }}
            >
              <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: 6 }}>
                <h4 style={{ margin: 0, fontSize: 13 }}>{String(cfgDetail.name || '活动配置')} - 详情</h4>
                <button type="button" className="mac-btn mac-btn--sm" onClick={() => setCfgDetail(null)}>
                  关闭详情
                </button>
              </div>
              <pre style={{ margin: 0, maxHeight: 220, overflow: 'auto', fontSize: 11.5 }}>
                {JSON.stringify(cfgDetail, null, 2)}
              </pre>
            </div>
          )}
        </section>
      )}

      {notice && (
        <div className="mac-notice mac-notice--info" role="status">
          <span>{notice}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setNotice('')}>
            关闭
          </button>
        </div>
      )}

      {/* 112 项活动明细列表 */}
      <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
          <thead>
            <tr>
              <th style={{ width: '5%' }}>启用</th>
              <th style={{ width: '21%' }}>活动名称</th>
              <th style={{ width: '13%' }}>分类</th>
              <th style={{ width: '19%' }}>官方协议</th>
              <th style={{ width: '8%' }}>期次</th>
              <th style={{ width: '10%' }}>状态</th>
              <th style={{ width: '14%' }}>上次执行 / 结果</th>
              <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((it) => {
              const sm = ACTIVITY_STATUS_META[it.status];
              const specialSubtab = ACTIVITY_SPECIAL_SUBTABS[it.id];
              const showSpecial = Boolean(it.hasSpecialConfig || specialSubtab);
              return (
                <tr key={it.id} style={!it.enabled ? { opacity: 0.55 } : undefined}>
                  <td>
                    <input
                      type="checkbox"
                      aria-label={`启用${it.name}`}
                      checked={it.enabled}
                      disabled={saving}
                      onChange={() => void toggleSingle(it)}
                    />
                  </td>
                  <td style={{ fontWeight: 500 }}>
                    <span>{it.name}</span>
                    {it.requiresLottery && (
                      <span className="mac-pill" style={{ marginLeft: 6, fontSize: 10.5 }}>
                        抽奖
                      </span>
                    )}
                    {it.requiresExchange && (
                      <span className="mac-pill" style={{ marginLeft: 6, fontSize: 10.5 }}>
                        兑换
                      </span>
                    )}
                  </td>
                  <td>
                    <span className="mac-pill">{ACTIVITY_GROUP_LABELS[it.group]}</span>
                  </td>
                  <td className="mono" style={{ fontSize: 11.5, color: 'var(--text-tertiary)' }}>
                    {it.protocol}
                  </td>
                  <td style={{ fontSize: 11.5 }}>
                    {it.configActive === true ? (
                      <span style={{ color: 'var(--green)', fontWeight: 500 }}>进行中</span>
                    ) : it.configActive === false ? (
                      <span style={{ color: 'var(--text-tertiary)' }}>未开放</span>
                    ) : (
                      <span style={{ color: 'var(--text-quaternary)' }}>—</span>
                    )}
                  </td>
                  <td>
                    <span style={{ fontSize: 12, fontWeight: 500, color: sm.color }}>{sm.text}</span>
                  </td>
                  <td style={{ fontSize: 12, color: 'var(--text-secondary)' }} title={it.detail}>
                    {it.lastRunAt ? `${formatActivityClock(it.lastRunAt)} · ` : ''}
                    {it.detail}
                  </td>
                  <td style={{ textAlign: 'right' }}>
                    <div className="mac-table-actions">
                      {showSpecial && specialSubtab && (
                        <GearConfigButton
                          title={`配置「${it.name}」专项参数`}
                          size={12}
                          onClick={() =>
                            setConfigSpec({
                              title: `${it.name} · 专项配置`,
                              domain: 'farm',
                              scope: '2.0',
                              allowedTabIds: ['Activities'],
                              initialTab: 'Activities',
                              initialSubTab: specialSubtab,
                            })
                          }
                        />
                      )}
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm"
                        disabled={runningKey !== null || Boolean(snap?.running)}
                        onClick={() => void runBatch(it.domain, it.id, it.name)}
                      >
                        {runningKey === it.id ? '执行中…' : '立即跑'}
                      </button>
                    </div>
                  </td>
                </tr>
              );
            })}
            {filteredItems.length === 0 && (
              <tr>
                <td colSpan={8} className="mac-empty-cell">
                  <EmptyState
                    icon={<IconSparkles size={18} />}
                    title="没有匹配的活动"
                    desc="请调整搜索关键词或切换活动分类。"
                  />
                </td>
              </tr>
            )}
          </tbody>
        </table>
      </div>
      <TablePager pagination={pager} />
      <TabConfigModal
        id={id}
        options={options}
        spec={configSpec}
        onSaved={onSavedOptions}
        onClose={() => setConfigSpec(null)}
      />
    </div>
  );
}
