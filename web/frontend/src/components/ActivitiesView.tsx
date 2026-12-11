import React, { useCallback, useEffect, useMemo, useState } from 'react';
import { RingActivityPanel } from './RingActivityPanel';
import {
  api,
  type ActivitiesSnapshotView,
  type ActivityItemView,
  type Options,
  type Status,
} from '../api';
import { IconPaw, IconPlay, IconRefresh, IconSparkles, IconSprout } from './Icons';
import { EmptyState, SearchField, SegmentedControl, TablePager, usePagination } from './MacControls';
import { GearConfigButton, TabConfigModal, type TabConfigSpec } from './TabConfigModal';

interface ActivitiesViewProps {
  id: number;
  options: Options;
  onSavedOptions: (o: Options) => void;
  onStatusUpdate?: (s: Status) => void;
}

const GROUP_LABEL: Record<ActivityItemView['group'], string> = {
  farm: '农场常驻/限时',
  mine_app: '矿山·应用端',
  vip_weekly: 'VIP·周常·补领',
  pasture: '牧场常驻/限时',
};

const STATUS_META: Record<ActivityItemView['status'], { text: string; color: string }> = {
  claimed: { text: '已领取', color: 'var(--green)' },
  online: { text: '在线/已巡检', color: 'var(--accent)' },
  inactive: { text: '本期未开', color: 'var(--text-tertiary)' },
  disabled: { text: '已关闭', color: 'var(--text-quaternary)' },
  error: { text: '需检查', color: 'var(--orange)' },
  idle: { text: '待自动巡检', color: 'var(--text-secondary)' },
};

const SPECIAL_CONFIG_SUBTAB: Record<string, string> = {
  Farm30XingJuBianLiang: 'ActFarmSpecial',
  FarmYanLingChouKa: 'ActFarmSpecial',
  FarmWuHuaMiXin: 'ActFarmSpecial',
  FarmMuGuang: 'ActFarmSpecial',
  Farm30ZhuanZhuanLe: 'ActFarmSpecial',
  Farm30XianHuangDianJiang: 'ActFarmSpecial',
  FarmFriend: 'ActFarmSpecial',
  Farm30Passport: 'ActFarmSpecial',
  AppFarm30Passport: 'ActMineSpecial',
  AppFarm30XinNianKuangGong: 'ActMineSpecial',
  AppFarmYueDuChongZhiFanLi: 'ActMineSpecial',
  MineActivitymineunearth: 'ActMineSpecial',
  FarmPartConversion: 'ActMineSpecial',
  MineBaoShiChouJiang: 'ActMineSpecial',
  PastureJingLingQiYu: 'ActRanchSpecial',
  PastureShouHuoShiGuang: 'ActRanchSpecial',
  ActivityFuShengRuoMeng: 'ActCollab',
  ActivityYuYueLongMen: 'ActCollab',
  ActivitySheJianMeiShi: 'ActCollab',
};

function fmtTime(ts: number): string {
  if (!ts) return '尚未执行';
  return new Date(ts).toLocaleTimeString('zh-CN', { hour12: false });
}

export function ActivitiesView({ id, options, onSavedOptions, onStatusUpdate }: ActivitiesViewProps) {
  const [domain, setDomain] = useState<'farm' | 'ranch'>('farm');
  const [subGroup, setSubGroup] = useState<string>('all');
  const [search, setSearch] = useState('');
  const [snap, setSnap] = useState<ActivitiesSnapshotView | null>(null);
  const [loading, setLoading] = useState(false);
  const [saving, setSaving] = useState(false);
  const [runningKey, setRunningKey] = useState<string | null>(null);
  const [notice, setNotice] = useState('');
  const [configSpec, setConfigSpec] = useState<TabConfigSpec | null>(null);

  const load = useCallback(async () => {
    setLoading(true);
    try {
      const r = await api.activities(id);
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

  const patchFarmOptions = async (patch: Record<string, unknown>, tip?: string) => {
    setSaving(true);
    try {
      const saved = await api.saveOptions(id, { farm: patch });
      onSavedOptions(saved.options);
      await load();
      if (tip) setNotice(tip);
    } catch (e) {
      setNotice(`保存配置失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  const disabledSet = useMemo(
    () => new Set<string>(Array.isArray(options.farm.activityDisabledIds) ? (options.farm.activityDisabledIds as string[]) : []),
    [options.farm.activityDisabledIds],
  );

  const toggleSingle = async (item: ActivityItemView) => {
    const next = new Set(disabledSet);
    if (item.enabled) next.add(item.id);
    else next.delete(item.id);
    await patchFarmOptions(
      { activityDisabledIds: Array.from(next), ...(item.id === 'AppFarmJingDing' && { actMineJingding: !item.enabled }) },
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
      { activityDisabledIds: Array.from(next), ...(filteredItems.some(it => it.id === 'AppFarmJingDing') && { actMineJingding: enable }) },
      `已${enable ? '全部启用' : '全部关闭'}当前列表 ${filteredItems.length} 项活动`,
    );
  };

  const runBatch = async (targetDomain: 'farm' | 'ranch' | 'all', activityId?: string, label?: string) => {
    const key = activityId ?? targetDomain;
    setRunningKey(key);
    setNotice('');
    try {
      const r = await api.runActivities(id, targetDomain, activityId);
      if (r.snapshot) setSnap(r.snapshot);
      if (r.status) onStatusUpdate?.(r.status);
      setNotice(`${label ?? '执行完成'}：${r.result.summary}`);
    } catch (e) {
      setNotice(`执行失败：${String(e)}`);
    } finally {
      setRunningKey(null);
    }
  };

  const domainItems = useMemo(
    () => (snap?.items ?? []).filter((it) => it.domain === domain),
    [snap, domain],
  );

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

  // 顶部栏不再放容易误触关掉的“开启/关闭”大按钮；账号工作中自动运行，仅展示清晰运行状态与可选刷新/立即巡检
  const autoRunning = true;

  return (
    <div className="mac-stage-scroll" style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
      <TomatoActivityPanel key={'tomato' + id} id={id} />
      <RingActivityPanel key={id} id={id} />
      {/* 顶部总览指标带 */}
      <div className="mac-metric-ribbon" aria-label="互动活动状态概览">
        <div className="mac-metric-cell">
          <span className="mac-metric-label">农场活动托管</span>
          <span className="mac-metric-value mac-metric-value--green">
            {autoRunning ? '自动托管中' : '已暂停'}
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">农场活动清单</span>
          <span className="mac-metric-value">
            {snap?.farmEnabled ?? '—'} / {snap?.farmTotal ?? '—'} 项（已领 {snap?.farmClaimed ?? '—'}）
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">牧场活动托管</span>
          <span className="mac-metric-value mac-metric-value--green">
            {autoRunning ? '自动托管中' : '已暂停'}
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">牧场活动清单</span>
          <span className="mac-metric-value">
            {snap?.ranchEnabled ?? '—'} / {snap?.ranchTotal ?? '—'} 项（已领 {snap?.ranchClaimed ?? '—'}）
          </span>
        </div>
        <div className="mac-metric-cell">
          <span className="mac-metric-label">上次自动巡检</span>
          <span className="mac-metric-value" style={{ fontSize: 13 }}>
            农 {fmtTime(snap?.lastFarmRunAt ?? 0)} · 牧 {fmtTime(snap?.lastRanchRunAt ?? 0)}
          </span>
        </div>
      </div>

      {/* 农场活动 vs 牧场活动 两大独立插件切换栏 */}
      <div className="mac-subbar" style={{ flexWrap: 'wrap', gap: 8 }}>
        <SegmentedControl
          ariaLabel="互动活动领域切换"
          value={domain}
          onChange={(v) => {
            setDomain(v as 'farm' | 'ranch');
            setSubGroup('all');
          }}
          options={[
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
          <span
            className="mac-pill"
            style={{
              background: 'rgba(52, 199, 89, 0.14)',
              color: 'var(--green)',
              fontWeight: 600,
              padding: '4px 10px',
            }}
          >
            ● 随账号工作全自动执行（勾选即生效，无需手动开启）
          </span>

          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={runningKey !== null}
            title="后台已自动定时运行；如需不等下次周期可点此立刻加跑一轮"
            onClick={() =>
              void runBatch(
                domain,
                undefined,
                domain === 'farm' ? '加跑一轮农场活动' : '加跑一轮牧场活动',
              )
            }
          >
            <IconPlay size={12} />
            <span>
              {runningKey === domain
                ? '巡检中…'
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

          <GearConfigButton
            title="配置互动活动全部策略与专项规则"
            onClick={() =>
              setConfigSpec({
                title: '互动活动 · 全部专项配置',
                subtitle: '通用策略 / 农场专项 / 矿山专项（含工具转换器与开开乐） / 牧场专项 / 联机活动（浮生若梦·鱼跃龙门·舌尖美食）',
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

      {/* 策略开关条（抽奖 / 兑换 / 末日兑换） + 子分类与搜索 */}
      <div className="mac-subbar" style={{ flexWrap: 'wrap', gap: 8 }}>
        <div className="mac-subbar-group" style={{ flexWrap: 'wrap' }}>
          <SegmentedControl
            ariaLabel="活动子分类"
            value={subGroup}
            onChange={setSubGroup}
            options={
              domain === 'farm'
                ? [
                    { value: 'all', label: '全部农场活动' },
                    { value: 'farm', label: '农场限时/常驻' },
                    { value: 'mine_app', label: '矿山·应用端' },
                    { value: 'vip_weekly', label: 'VIP·周常·补领' },
                  ]
                : [
                    { value: 'all', label: '全部牧场活动' },
                    { value: 'pasture', label: '牧场限时/常驻' },
                    { value: 'vip_weekly', label: '牧场VIP·月卡·积分' },
                  ]
            }
          />
          <SearchField
            value={search}
            onChange={setSearch}
            placeholder="搜索活动名或协议…"
            style={{ width: 190 }}
          />
        </div>

        <div className="mac-subbar-group" style={{ flexWrap: 'wrap', gap: 10 }}>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(options.farm.activityAutoLottery)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityAutoLottery: e.target.checked })}
            />
            <span>自动免费抽奖</span>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(options.farm.activityAutoExchange)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityAutoExchange: e.target.checked })}
            />
            <span>自动积分兑换</span>
          </label>
          <label style={{ display: 'inline-flex', alignItems: 'center', gap: 5, fontSize: 12.5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={Boolean(options.farm.activityLastDayOnly)}
              disabled={saving}
              onChange={(e) => void patchFarmOptions({ activityLastDayOnly: e.target.checked })}
            />
            <span>仅末日兑换</span>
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

      {notice && (
        <div className="mac-notice mac-notice--info" role="status">
          <span>{notice}</span>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setNotice('')}>
            关闭
          </button>
        </div>
      )}

      {/* 活动明细列表 */}
      <div className="mac-table-wrap">
        <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
          <thead>
            <tr>
              <th style={{ width: '6%' }}>启用</th>
              <th style={{ width: '22%' }}>活动名称</th>
              <th style={{ width: '14%' }}>分类</th>
              <th style={{ width: '20%' }}>官方协议</th>
              <th style={{ width: '12%' }}>状态</th>
              <th style={{ width: '16%' }}>上次执行 / 结果</th>
              <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
            </tr>
          </thead>
          <tbody>
            {pager.pageItems.map((it) => {
              const sm = STATUS_META[it.status];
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
                      <span className="mac-pill" style={{ marginLeft: 6, fontSize: 10.5 }}>抽奖</span>
                    )}
                    {it.requiresExchange && (
                      <span className="mac-pill" style={{ marginLeft: 6, fontSize: 10.5 }}>兑换</span>
                    )}
                  </td>
                  <td>
                    <span className="mac-pill">{GROUP_LABEL[it.group]}</span>
                  </td>
                  <td className="mono" style={{ fontSize: 11.5, color: 'var(--text-tertiary)' }}>
                    {it.protocol}
                  </td>
                  <td>
                    <span style={{ fontSize: 12, fontWeight: 500, color: sm.color }}>{sm.text}</span>
                  </td>
                  <td style={{ fontSize: 12, color: 'var(--text-secondary)' }} title={it.detail}>
                    {it.lastRunAt ? `${fmtTime(it.lastRunAt)} · ` : ''}
                    {it.detail}
                  </td>
                  <td style={{ textAlign: 'right' }}>
                    <div className="mac-table-actions">
                      {SPECIAL_CONFIG_SUBTAB[it.id] && (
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
                              initialSubTab: SPECIAL_CONFIG_SUBTAB[it.id],
                            })
                          }
                        />
                      )}
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm"
                        disabled={runningKey !== null}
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
                <td colSpan={7} className="mac-empty-cell">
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
import { TomatoActivityPanel } from './TomatoActivityPanel';
