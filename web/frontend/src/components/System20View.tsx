import React, { useMemo, useState } from 'react';
import { api, type Options, type Status } from '../api';
import {
  IconMore,
  IconPaw,
  IconRefresh,
  IconSettings,
  IconSparkles,
  IconSprout,
} from './Icons';
import { ContextMenu, EmptyState, SegmentedControl, TablePager, useContextMenu, usePagination } from './MacControls';
import { getLandStyle, LandBadge, magicLandColorByLevel } from './LandBadge';
import { NativeModulePanel } from './NativeModulePanel';
import { OptionFormPanel } from './OptionFormPanel';

interface System20ViewProps {
  id: number;
  status: Status;
  options: Options;
  onSavedOptions: (o: Options) => void;
  onStatusUpdate?: (s: Status) => void;
}

type Farm20Page =
  | 'Normal'
  | 'Hive'
  | 'Order'
  | 'Fuse'
  | 'OnSale'
  | 'MagicPool'
  | 'DeepSea'
  | 'Mine'
  | 'LingBao'
  | 'Family'
  | 'Activities'
  | 'Settings';
type Ranch20Page = 'Research' | 'HighAnimal' | 'Tree' | 'Sprite' | 'RanchFamily' | 'Dreamland' | 'Settings';

export function System20View({
  id,
  status,
  options,
  onSavedOptions,
  onStatusUpdate,
}: System20ViewProps) {
  const [domain, setDomain] = useState<'NC' | 'MC'>('NC');
  const [farmPage, setFarmPage] = useState<Farm20Page>('Normal');
  const [ranchPage, setRanchPage] = useState<Ranch20Page>('Research');
  const [farmSettingTab, setFarmSettingTab] = useState<string>('WishTree');
  const [ranchSettingTab, setRanchSettingTab] = useState<string>('Research');
  const [busy, setBusy] = useState(false);
  const [notice, setNotice] = useState('');
  const [ctx, openCtx, closeCtx] = useContextMenu();

  const f = status.farm;
  const r = status.ranch;

  const runAction = async (
    label: string,
    channel: 'farm' | 'ranch',
    extra?: Record<string, unknown>,
  ) => {
    setBusy(true);
    setNotice('');
    try {
      const res = await api.action(id, label, channel, extra);
      if (res.status) onStatusUpdate?.(res.status);
      if (res.message) setNotice(res.message);
    } catch (e) {
      setNotice(`操作失败：${String(e)}`);
    } finally {
      setBusy(false);
    }
  };

  const act = (label: string, channel: 'farm' | 'ranch', extra?: Record<string, unknown>) => () => {
    void runAction(label, channel, extra);
  };

  const essenceCount = (f.essence?.boxes?.length ?? 0) + (f.essence?.compose?.length ?? 0);

  const normalRows = useMemo(
    () => [
      {
        key: 'wish',
        name: '许愿树',
        progress: `Lv.${f.wish?.level ?? 0}`,
        detail: `成长 ${(f.wish?.grow ?? 0).toLocaleString()} · 幸运星 ${f.wish?.costStar ?? 0}`,
        actionLabel: '配置',
        onAction: () => { setFarmSettingTab('WishTree'); setFarmPage('Settings'); },
      },
      {
        key: 'hive',
        name: '蜂巢',
        progress: `Lv.${f.hive?.level ?? 0} · ${f.hive?.bees?.length ?? 0} 蜂箱`,
        detail: `蜂蜜 ${(f.hive?.honey ?? 0).toLocaleString()} · 蜂王浆 ${(f.hive?.fwj ?? 0).toLocaleString()} · ${f.hive?.status || '正常'}`,
        actionLabel: '查看',
        onAction: () => setFarmPage('Hive'),
      },
      {
        key: 'work',
        name: '加工坊',
        progress: `Lv.${f.work?.level ?? 0}`,
        detail: `已解锁配方 ${f.work?.recipeCount ?? 0} · 冷却剂 ${f.work?.cdTool ?? 0} · 免费加速 ${f.work?.freeCd ?? 0}`,
        actionLabel: '配置',
        onAction: () => { setFarmSettingTab('Work'); setFarmPage('Settings'); },
      },
      {
        key: 'order',
        name: '运输机订单',
        progress: `${f.orders?.length ?? 0} 条订单`,
        detail: '支持自动提交、刷新与使用刷新卡',
        actionLabel: '查看',
        onAction: () => setFarmPage('Order'),
      },
      {
        key: 'essence',
        name: '种子精华',
        progress: `存量 ${(f.essence?.num ?? 0).toLocaleString()}`,
        detail: `提取槽 ${f.essence?.boxes?.length ?? 0} · 可合成 ${f.essence?.compose?.length ?? 0} 种`,
        actionLabel: '查看',
        onAction: () => setFarmPage('Fuse'),
      },
      {
        key: 'xiaotan',
        name: '路边小摊',
        progress: `Lv.${f.xiaotan?.level ?? 0}`,
        detail: `货架 ${f.xiaotan?.shelves?.length ?? 0} 格 · 老伯/小妞 Lv.${f.xiaotan?.npcLevel ?? 0}`,
        actionLabel: '查看',
        onAction: () => setFarmPage('OnSale'),
      },
      {
        key: 'magic',
        name: '魔法池 & 通天塔',
        progress: `祭坛 Lv.${f.magicPool?.altarLevel ?? 0}`,
        detail: `通天塔第 ${f.magicPool?.towerLayer ?? 0} / 最高 ${f.magicPool?.maxTowerLayer ?? 0} 层 · 魔法土地 ${f.magicPool?.lands?.length ?? 0} 块`,
        actionLabel: '查看',
        onAction: () => setFarmPage('MagicPool'),
      },
      {
        key: 'deepsea',
        name: '深海探险',
        progress: `Lv.${f.deepSea?.level ?? 0}`,
        detail: `深海金币 ${(f.deepSea?.coin ?? 0).toLocaleString()} · 燃油 ${f.deepSea?.oil ?? 0} · 潜艇 ${f.deepSea?.submarines?.length ?? 0} 艘`,
        actionLabel: '查看',
        onAction: () => setFarmPage('DeepSea'),
      },
      {
        key: 'mine',
        name: '矿山 & 矿工装备',
        progress: options.farm.mineAutoEnable ? '自动托管中' : '手动模式',
        detail: '经典矿山、梦幻矿山、合作社、青铜熔炉、化石蛋与矿工装备组套',
        actionLabel: '进入',
        onAction: () => setFarmPage('Mine'),
      },
      {
        key: 'lingbao',
        name: '灵宝系统',
        progress: options.farm.lingbaoAutoEnable ? '自动托管中' : '手动模式',
        detail: '灵宝背包同步、常驻/特选抽奖、低星分解灵粹与守卫装配',
        actionLabel: '进入',
        onAction: () => setFarmPage('LingBao'),
      },
      {
        key: 'family',
        name: '家族科技 & 神兽供奉',
        progress: options.farm.familyTechAutoUpgrade || options.farm.familyBeastAutoDonate ? '自动托管中' : '手动模式',
        detail: '家族签到、任务领奖、22 项家族科技升级与神兽材料供奉',
        actionLabel: '进入',
        onAction: () => setFarmPage('Family'),
      },
      {
        key: 'activities',
        name: '限时活动中心',
        progress: options.farm.activityAutoEnable ? '自动巡检中' : '手动模式',
        detail: '农场/牧场限时活动、手农星爵VIP、补领商店与矿山常驻活动',
        actionLabel: '进入',
        onAction: () => setFarmPage('Activities'),
      },
    ],
    [f, options.farm],
  );

  const essenceRows = useMemo(
    () => [
      ...(f.essence?.boxes ?? []).map((b) => ({ kind: 'box' as const, box: b })),
      ...(f.essence?.compose ?? []).map((c) => ({ kind: 'compose' as const, compose: c })),
    ],
    [f.essence?.boxes, f.essence?.compose],
  );

  const normalPager = usePagination(normalRows, 20, `normal|${id}`);
  const hivePager = usePagination(f.hive?.bees ?? [], 20, `hive|${id}`);
  const ordersPager = usePagination(f.orders ?? [], 20, `orders|${id}`);
  const essencePager = usePagination(essenceRows, 20, `essence|${id}`);
  const shelvesPager = usePagination(f.xiaotan?.shelves ?? [], 20, `shelves|${id}`);
  const magicLandsPager = usePagination(f.magicPool?.lands ?? [], 20, `magicLands|${id}`);
  const subsPager = usePagination(f.deepSea?.submarines ?? [], 20, `subs|${id}`);
  const dsOrdersPager = usePagination(f.deepSea?.orders ?? [], 20, `dsOrders|${id}`);
  const researchPager = usePagination(r.research ?? [], 20, `research|${id}`);
  const highAnimalsPager = usePagination(r.highAnimals ?? [], 20, `highAnimals|${id}`);
  const birdsPager = usePagination(r.birds ?? [], 20, `birds|${id}`);
  const spritesPager = usePagination(r.sprites ?? [], 20, `sprites|${id}`);

  return (
    <div className="mac-stage-scroll">
      {/* 农场 2.0 / 牧场 2.0 切换栏 */}
      <div className="mac-subbar" style={{ marginBottom: 10 }}>
        <SegmentedControl
          ariaLabel="2.0系统域切换"
          value={domain}
          onChange={setDomain}
          options={[
            { value: 'NC', label: '农场 2.0', icon: <IconSprout size={14} /> },
            { value: 'MC', label: '牧场 2.0', icon: <IconPaw size={14} /> },
          ]}
        />
        <div className="mac-subbar-group">
          {notice && <span className="mac-pill">{notice}</span>}
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={busy}
            onClick={act('刷新数据', domain === 'NC' ? 'farm' : 'ranch')}
          >
            <IconRefresh size={12} />
            <span>{busy ? '同步中…' : '刷新数据'}</span>
          </button>
        </div>
      </div>

      {domain === 'NC' ? (
        <>
          {/* 农场 2.0 概览指标带 */}
          <div className="mac-metric-ribbon" aria-label="农场 2.0 状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">许愿树</span>
              <span className="mac-metric-value">
                Lv.{f.wish?.level ?? 0} · 成长 {(f.wish?.grow ?? 0).toLocaleString()}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">蜂巢 / 蜂蜜</span>
              <span className="mac-metric-value mac-metric-value--orange">
                Lv.{f.hive?.level ?? 0} · {(f.hive?.honey ?? 0).toLocaleString()}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">加工坊</span>
              <span className="mac-metric-value">
                Lv.{f.work?.level ?? 0} · 配方 {f.work?.recipeCount ?? 0}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">种子精华</span>
              <span className="mac-metric-value mac-metric-value--accent">
                {(f.essence?.num ?? 0).toLocaleString()}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">魔法池 / 通天塔</span>
              <span className="mac-metric-value">
                Lv.{f.magicPool?.altarLevel ?? 0} · {f.magicPool?.towerLayer ?? 0}/{f.magicPool?.maxTowerLayer ?? 0}层
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">深海探险</span>
              <span className="mac-metric-value mac-metric-value--green">
                Lv.{f.deepSea?.level ?? 0} · 油 {f.deepSea?.oil ?? 0}
              </span>
            </div>
          </div>

          {/* 农场 2.0 子页切换 */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场 2.0 子页面"
              value={farmPage}
              onChange={setFarmPage}
              options={[
                { value: 'Normal', label: '常规' },
                { value: 'Hive', label: '蜂巢', badge: f.hive?.bees?.length || undefined },
                { value: 'Order', label: '订单', badge: f.orders?.length || undefined },
                { value: 'Fuse', label: '精华', badge: essenceCount || undefined },
                { value: 'OnSale', label: '小摊', badge: f.xiaotan?.shelves?.length || undefined },
                { value: 'MagicPool', label: '魔法池', badge: f.magicPool?.lands?.length || undefined },
                { value: 'DeepSea', label: '深海探险', badge: f.deepSea?.submarines?.length || undefined },
                { value: 'Mine', label: '矿山' },
                { value: 'LingBao', label: '灵宝' },
                { value: 'Family', label: '家族' },
                { value: 'Activities', label: '限时活动' },
                { value: 'Settings', label: '2.0设置', icon: <IconSettings size={13} /> },
              ]}
            />
            <div className="mac-subbar-group">
              <button
                type="button"
                className={`mac-btn mac-btn--sm ${farmPage === 'Settings' ? 'mac-btn--primary' : ''}`}
                onClick={() => setFarmPage(farmPage === 'Settings' ? 'Normal' : 'Settings')}
              >
                <IconSettings size={12} />
                <span>{farmPage === 'Settings' ? '返回概览' : '农场 2.0 设置'}</span>
              </button>
            </div>
          </div>

          {farmPage === 'Normal' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">许愿树成长 / 幸运星消耗</span>
                  <span className="mac-metric-value">
                    {(f.wish?.grow ?? 0).toLocaleString()} · 幸运星 {f.wish?.costStar ?? 0}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">蜂王浆 / 免费加速</span>
                  <span className="mac-metric-value">
                    {(f.hive?.fwj ?? 0).toLocaleString()} · 免费 {f.hive?.freeCD ?? 0}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">加工坊冷却剂 / 免费加速</span>
                  <span className="mac-metric-value">
                    {f.work?.cdTool ?? 0} · {f.work?.freeCd ?? 0}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">路边小摊 / NPC 等级</span>
                  <span className="mac-metric-value">
                    Lv.{f.xiaotan?.level ?? 0} · NPC Lv.{f.xiaotan?.npcLevel ?? 0}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">深海金币 / 潜艇 / 订单</span>
                  <span className="mac-metric-value mac-metric-value--orange">
                    {(f.deepSea?.coin ?? 0).toLocaleString()} · {f.deepSea?.submarines?.length ?? 0}艘 · {f.deepSea?.orders?.length ?? 0}单
                  </span>
                </div>
              </div>

              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '24%' }}>农场 2.0 模块</th>
                      <th style={{ width: '26%' }}>当前等级 / 进度</th>
                      <th style={{ width: '36%' }}>核心资源与状态</th>
                      <th style={{ width: '14%', textAlign: 'right' }}>详情</th>
                    </tr>
                  </thead>
                  <tbody>
                    {normalPager.pageItems.map((row) => (
                      <tr key={row.key}>
                        <td style={{ fontWeight: 500 }}>{row.name}</td>
                        <td className="tabular">{row.progress}</td>
                        <td>{row.detail}</td>
                        <td style={{ textAlign: 'right' }}>
                          <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={row.onAction}>
                            {row.actionLabel}
                          </button>
                        </td>
                      </tr>
                    ))}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={normalPager} />
            </>
          )}

          {farmPage === 'Hive' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">蜂巢等级</span>
                  <span className="mac-metric-value">Lv.{f.hive?.level ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">蜂蜜存量</span>
                  <span className="mac-metric-value mac-metric-value--orange">{(f.hive?.honey ?? 0).toLocaleString()}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">蜂王浆</span>
                  <span className="mac-metric-value mac-metric-value--accent">{(f.hive?.fwj ?? 0).toLocaleString()}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">免费加速</span>
                  <span className="mac-metric-value">{f.hive?.freeCD ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">蜂巢状态</span>
                  <span className="mac-metric-value" style={{ fontSize: 13.5 }}>{f.hive?.status || '—'}</span>
                </div>
              </div>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '24%' }}>蜂箱编号</th>
                      <th style={{ width: '38%' }}>蜜蜂等级</th>
                      <th style={{ width: '38%' }}>状态</th>
                    </tr>
                  </thead>
                  <tbody>
                    {hivePager.pageItems.map((b) => (
                      <tr key={b.id}>
                        <td className="mono">#{b.id} 号蜂箱</td>
                        <td className="tabular">Lv.{b.lv}</td>
                        <td>{f.hive?.status || '正常'}</td>
                      </tr>
                    ))}
                    {!(f.hive?.bees?.length) && (
                      <tr>
                        <td colSpan={3} className="mac-empty-cell">
                          <EmptyState icon={<IconSparkles size={18} />} title="暂无蜂箱数据" desc="点击「刷新数据」同步蜂巢与蜜蜂等级。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={hivePager} />
            </>
          )}

          {farmPage === 'Order' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '8%' }}>序号</th>
                    <th style={{ width: '10%' }}>等级</th>
                    <th style={{ width: '36%' }}>所需货物</th>
                    <th style={{ width: '22%' }}>订单奖励</th>
                    <th style={{ width: '14%' }}>状态</th>
                    <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {ordersPager.pageItems.map((o) => {
                    const items = [
                      { label: '提交订单', onClick: act('提交订单', 'farm', { targetId: o.idx, menu: 'OrderMenu' }) },
                      { label: '刷新订单', onClick: act('刷新订单', 'farm', { targetId: o.idx, menu: 'OrderMenu' }) },
                      { label: '使用刷新卡', onClick: act('使用刷新卡', 'farm', { targetId: o.idx, menu: 'OrderMenu' }) },
                    ];
                    return (
                      <tr key={o.idx} onContextMenu={(e) => openCtx(e, items)}>
                        <td className="mono">{o.idx}</td>
                        <td className="tabular">Lv.{o.level}</td>
                        <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }}>{o.needs}</td>
                        <td>{o.reward}</td>
                        <td><span className="mac-pill mac-pill--working">{o.status}</span></td>
                        <td style={{ textAlign: 'right' }}>
                          <button
                            type="button"
                            className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                            aria-label="订单操作菜单"
                            onClick={(e) => openCtx(e, items)}
                          >
                            <IconMore size={14} />
                          </button>
                        </td>
                      </tr>
                    );
                  })}
                  {!(f.orders?.length) && (
                    <tr>
                      <td colSpan={6} className="mac-empty-cell">
                        <EmptyState icon={<IconSprout size={18} />} title="暂无运输机订单数据" desc="点击「刷新数据」同步订单列表，右键单行可提交/刷新/使用刷新卡。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={ordersPager} />
            </>
          )}

          {farmPage === 'Fuse' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">种子精华存量</span>
                  <span className="mac-metric-value mac-metric-value--accent">{(f.essence?.num ?? 0).toLocaleString()}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">当前提取槽</span>
                  <span className="mac-metric-value">{f.essence?.boxes?.length ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">可合成种子</span>
                  <span className="mac-metric-value">{f.essence?.compose?.length ?? 0} 种</span>
                </div>
                <div className="mac-metric-cell" style={{ justifyContent: 'center' }}>
                  <button
                    type="button"
                    className="mac-btn mac-btn--sm"
                    disabled={busy}
                    onClick={act('刷新合成列表', 'farm', { menu: 'FuseMenu' })}
                  >
                    <IconRefresh size={12} />
                    <span>刷新合成列表</span>
                  </button>
                </div>
              </div>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '16%' }}>提取槽 / 编号</th>
                      <th style={{ width: '40%' }}>种子名称</th>
                      <th style={{ width: '32%' }}>状态 / 所需精华</th>
                      <th style={{ width: '12%', textAlign: 'right' }}>操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {essencePager.pageItems.map((entry) => {
                      if (entry.kind === 'box') {
                        const b = entry.box;
                        return (
                          <tr key={`box-${b.box}`}>
                            <td className="mono">槽位 #{b.box}</td>
                            <td style={{ fontWeight: 500 }}>{b.name}</td>
                            <td>{b.state}</td>
                            <td style={{ textAlign: 'right', color: 'var(--text-tertiary)' }}>提取中</td>
                          </tr>
                        );
                      }
                      const c = entry.compose;
                      const items = [
                        { label: '合成', onClick: act('合成', 'farm', { targetId: c.cid, menu: 'FuseMenu' }) },
                        { label: '刷新合成列表', onClick: act('刷新合成列表', 'farm', { menu: 'FuseMenu' }) },
                      ];
                      return (
                        <tr key={`comp-${c.cid}`} onContextMenu={(e) => openCtx(e, items)}>
                          <td className="mono">合成 #{c.cid}</td>
                          <td style={{ fontWeight: 500 }}>{c.name}</td>
                          <td className="tabular">需精华 {c.price}</td>
                          <td style={{ textAlign: 'right' }}>
                            <button
                              type="button"
                              className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                              aria-label="精华合成操作菜单"
                              onClick={(e) => openCtx(e, items)}
                            >
                              <IconMore size={14} />
                            </button>
                          </td>
                        </tr>
                      );
                    })}
                    {essenceCount === 0 && (
                      <tr>
                        <td colSpan={4} className="mac-empty-cell">
                          <EmptyState icon={<IconSparkles size={18} />} title="暂无种子精华提取或合成项" desc="点击「刷新数据」同步精华提取槽与合成列表。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={essencePager} />
            </>
          )}

          {farmPage === 'OnSale' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">路边小摊等级</span>
                  <span className="mac-metric-value">Lv.{f.xiaotan?.level ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">老伯 / 小妞等级</span>
                  <span className="mac-metric-value">Lv.{f.xiaotan?.npcLevel ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">货架数</span>
                  <span className="mac-metric-value">{f.xiaotan?.shelves?.length ?? 0}</span>
                </div>
              </div>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '12%' }}>货架</th>
                      <th style={{ width: '32%' }}>商品</th>
                      <th style={{ width: '14%' }}>数量</th>
                      <th style={{ width: '16%' }}>价格</th>
                      <th style={{ width: '16%' }}>状态</th>
                      <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {shelvesPager.pageItems.map((s) => {
                      const items = [
                        { label: '打广告', onClick: act('打广告', 'farm', { targetId: s.idx, menu: 'XTMenu' }) },
                        { label: '下架', onClick: act('下架', 'farm', { targetId: s.idx, menu: 'XTMenu' }) },
                      ];
                      return (
                        <tr key={s.idx} onContextMenu={(e) => openCtx(e, items)}>
                          <td className="mono">#{s.idx}</td>
                          <td style={{ fontWeight: 500 }}>{s.name}</td>
                          <td className="tabular">{s.num}</td>
                          <td className="tabular">{s.price}</td>
                          <td>{s.status}</td>
                          <td style={{ textAlign: 'right' }}>
                            <button
                              type="button"
                              className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                              aria-label="小摊操作菜单"
                              onClick={(e) => openCtx(e, items)}
                            >
                              <IconMore size={14} />
                            </button>
                          </td>
                        </tr>
                      );
                    })}
                    {!(f.xiaotan?.shelves?.length) && (
                      <tr>
                        <td colSpan={6} className="mac-empty-cell">
                          <EmptyState icon={<IconSprout size={18} />} title="当前货架空闲" desc="小摊上架商品后将在此实时显示，支持右键打广告与下架。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={shelvesPager} />
            </>
          )}

          {farmPage === 'MagicPool' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">魔法祭坛等级</span>
                  <span className="mac-metric-value">Lv.{f.magicPool?.altarLevel ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">通天塔当前层</span>
                  <span className="mac-metric-value mac-metric-value--accent">第 {f.magicPool?.towerLayer ?? 0} 层</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">通天塔最高层</span>
                  <span className="mac-metric-value mac-metric-value--green">第 {f.magicPool?.maxTowerLayer ?? 0} 层</span>
                </div>
              </div>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '12%' }}>土地</th>
                      <th style={{ width: '16%' }}>土地等级</th>
                      <th style={{ width: '34%' }}>魔法作物</th>
                      <th style={{ width: '28%' }}>生长状态</th>
                      <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {magicLandsPager.pageItems.map((ml) => {
                      const items = [
                        { label: '洗练到任意一项为0', onClick: act('洗练到任意一项为0', 'farm', { targetId: ml.landId, menu: 'MagicPoolMenu' }) },
                        { label: '把所有项都洗到0', onClick: act('把所有项都洗到0', 'farm', { targetId: ml.landId, menu: 'MagicPoolMenu' }) },
                      ];
                      const color = magicLandColorByLevel(ml.level);
                      const ls = getLandStyle(color);
                      return (
                        <tr key={ml.landId} onContextMenu={(e) => openCtx(e, items)}>
                          <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>#{ml.landId}</td>
                          <td><LandBadge color={color} label={`Lv.${ml.level} 魔法地`} /></td>
                          <td style={{ fontWeight: 500 }}>{ml.cropName}</td>
                          <td>{ml.state}</td>
                          <td style={{ textAlign: 'right' }}>
                            <button
                              type="button"
                              className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                              aria-label="魔法池洗练操作菜单"
                              onClick={(e) => openCtx(e, items)}
                            >
                              <IconMore size={14} />
                            </button>
                          </td>
                        </tr>
                      );
                    })}
                    {!(f.magicPool?.lands?.length) && (
                      <tr>
                        <td colSpan={5} className="mac-empty-cell">
                          <EmptyState icon={<IconSparkles size={18} />} title="暂无魔法池土地数据" desc="点击「刷新数据」同步魔法祭坛、通天塔与魔法土地状态。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={magicLandsPager} />
              <NativeModulePanel
                id={id}
                module="magic_ext"
                title="魔法池进阶 · 宝石 / 守卫装备 / 言灵 / 梦幻竞技场 / 牧野争霸"
                subtitle="已原生融合宝石合成、守卫装备整备、言灵升星培养、梦幻竞技场与牧野争霸官方接口"
                compactHeader
                quickActions={[
                  { label: '宝石合成', actionId: 'gem_synth' },
                  { label: '逐孔镶嵌宝石', actionId: 'gem_embed_all' },
                  { label: '卸载全部宝石', actionId: 'gem_ungem_all' },
                  { label: '同步守卫装备', actionId: 'guard_equip' },
                  { label: '一键卸下守卫装备', actionId: 'guard_unequip_all' },
                  { label: '言灵升星培养', actionId: 'yanling_up' },
                  { label: '牧野争霸领奖', actionId: 'pasture_battle' },
                  { label: '领取玄元奖', actionId: 'xuanyuan_claim' },
                  { label: '执行全部', actionId: 'run', primary: true },
                ]}
                onOpenSettings={() => { setFarmSettingTab('MagicPool'); setFarmPage('Settings'); }}
                onStatusUpdate={onStatusUpdate}
              />
            </>
          )}

          {farmPage === 'DeepSea' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">深海探险等级</span>
                  <span className="mac-metric-value">Lv.{f.deepSea?.level ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">深海金币</span>
                  <span className="mac-metric-value mac-metric-value--orange">{(f.deepSea?.coin ?? 0).toLocaleString()}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">剩余燃油</span>
                  <span className="mac-metric-value mac-metric-value--green">{f.deepSea?.oil ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">潜艇 / 矿石订单</span>
                  <span className="mac-metric-value">{f.deepSea?.submarines?.length ?? 0} 艘 · {f.deepSea?.orders?.length ?? 0} 单</span>
                </div>
              </div>

              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '18%' }}>潜艇编号</th>
                      <th style={{ width: '22%' }}>等级</th>
                      <th style={{ width: '28%' }}>最大下潜深度</th>
                      <th style={{ width: '32%' }}>状态</th>
                    </tr>
                  </thead>
                  <tbody>
                    {subsPager.pageItems.map((sb) => (
                      <tr key={sb.index}>
                        <td className="mono">#{sb.index} 号潜艇</td>
                        <td className="tabular">Lv.{sb.level}</td>
                        <td className="tabular">{sb.high} 米</td>
                        <td>{sb.status}</td>
                      </tr>
                    ))}
                    {!(f.deepSea?.submarines?.length) && (
                      <tr>
                        <td colSpan={4} className="mac-empty-cell">
                          <EmptyState icon={<IconSparkles size={18} />} title="暂无深海潜艇数据" desc="点击「刷新数据」同步深海探险潜艇状态。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={subsPager} />

              {(f.deepSea?.orders?.length ?? 0) > 0 && (
                <>
                <div className="mac-table-wrap" style={{ marginTop: 12 }}>
                  <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                    <thead>
                      <tr>
                        <th style={{ width: '14%' }}>深海订单</th>
                        <th style={{ width: '24%' }}>金币奖励</th>
                        <th style={{ width: '24%' }}>经验奖励</th>
                        <th style={{ width: '26%' }}>状态</th>
                        <th style={{ width: '12%', textAlign: 'right' }}>操作</th>
                      </tr>
                    </thead>
                    <tbody>
                      {dsOrdersPager.pageItems.map((od) => {
                        const items = [
                          { label: '刷新订单', onClick: act('刷新订单', 'farm', { targetId: od.idx, menu: 'QTOrderMenu' }) },
                        ];
                        return (
                          <tr key={od.idx} onContextMenu={(e) => openCtx(e, items)}>
                            <td className="mono">#{od.idx}</td>
                            <td className="tabular">{od.coin.toLocaleString()}</td>
                            <td className="tabular">{od.exp.toLocaleString()}</td>
                            <td>{od.status}</td>
                            <td style={{ textAlign: 'right' }}>
                              <button
                                type="button"
                                className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                aria-label="深海订单操作菜单"
                                onClick={(e) => openCtx(e, items)}
                              >
                                <IconMore size={14} />
                              </button>
                            </td>
                          </tr>
                        );
                      })}
                    </tbody>
                  </table>
                </div>
                <TablePager pagination={dsOrdersPager} />
                </>
              )}
            </>
          )}

          {farmPage === 'Mine' && (
            <NativeModulePanel
              id={id}
              module="mine"
              title="矿山 & 矿工装备组套"
              subtitle="经典矿山、梦幻矿山、矿山合作社、化石蛋、青铜熔炉与矿工装备自动组套"
              quickActions={[
                { label: '砸化石蛋', actionId: 'egg' },
                { label: '开青铜熔炉', actionId: 'furnace' },
                { label: '装备组套同步', actionId: 'equip_suit' },
                { label: '合作社同步', actionId: 'cooperation' },
                { label: '一键巡检', actionId: 'run', primary: true },
              ]}
              onOpenSettings={() => { setFarmSettingTab('Mine'); setFarmPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {farmPage === 'LingBao' && (
            <NativeModulePanel
              id={id}
              module="lingbao"
              title="灵宝系统"
              subtitle="常驻/特选灵宝抽奖、低星未锁定灵宝分解灵粹与守卫灵宝装配"
              quickActions={[
                { label: '灵宝免费抽奖', actionId: 'lottery' },
                { label: '检查低星分解', actionId: 'decompose' },
                { label: '守卫灵宝检查', actionId: 'equip' },
                { label: '一键处理', actionId: 'run', primary: true },
              ]}
              onOpenSettings={() => { setFarmSettingTab('LingBao'); setFarmPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {farmPage === 'Family' && (
            <NativeModulePanel
              id={id}
              module="family"
              title="农场家族 · 科技升级 & 神兽材料供奉"
              subtitle="家族签到与任务奖励、22 项家族科技按科技点升级及神兽材料供奉"
              quickActions={[
                { label: '签到与任务', actionId: 'sign_task' },
                { label: '科技升级', actionId: 'tech_up' },
                { label: '神兽供奉', actionId: 'beast_donate' },
                { label: '一键巡检', actionId: 'run', primary: true },
              ]}
              onOpenSettings={() => { setFarmSettingTab('Family'); setFarmPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {farmPage === 'Activities' && (
            <NativeModulePanel
              id={id}
              module="activities"
              title="限时活动中心"
              subtitle="农场/牧场限时活动、手农星爵 VIP、牧场 VIP 积分、补领与每周特惠及矿山常驻活动"
              quickActions={[
                { label: '扫描农场活动', actionId: 'claim_nc' },
                { label: '扫描牧场活动', actionId: 'claim_mc' },
                { label: '星爵/VIP礼包', actionId: 'claim_vip' },
                { label: '矿山常驻活动', actionId: 'claim_mine_act' },
                { label: '全量扫描领取', actionId: 'run', primary: true },
              ]}
              onOpenSettings={() => { setFarmSettingTab('Activities'); setFarmPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {farmPage === 'Settings' && (
            <OptionFormPanel
              id={id}
              domain="farm"
              scope="2.0"
              options={options}
              onSaved={onSavedOptions}
              initialTab={farmSettingTab}
            />
          )}
        </>
      ) : (
        <>
          {/* 牧场 2.0 概览指标带 */}
          <div className="mac-metric-ribbon" aria-label="牧场 2.0 状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场等级</span>
              <span className="mac-metric-value">Lv.{r.level}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">科研槽位</span>
              <span className="mac-metric-value">{r.research?.length ?? 0} 个</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">饲养大厅</span>
              <span className="mac-metric-value mac-metric-value--orange">{r.highAnimals?.length ?? 0} 只</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">栖息大树</span>
              <span className="mac-metric-value mac-metric-value--green">{r.birds?.length ?? 0} 只飞鸟</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">精灵花园</span>
              <span className="mac-metric-value mac-metric-value--accent">{r.sprites?.length ?? 0} 只精灵</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">金钻 / 猎人</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {r.wage.toLocaleString()} · {r.hunter || '—'}
              </span>
            </div>
          </div>

          {/* 牧场 2.0 子页切换 */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="牧场 2.0 子页面"
              value={ranchPage}
              onChange={setRanchPage}
              options={[
                { value: 'Research', label: '科研', badge: r.research?.length || undefined },
                { value: 'HighAnimal', label: '饲养大厅', badge: r.highAnimals?.length || undefined },
                { value: 'Tree', label: '栖息大树', badge: r.birds?.length || undefined },
                { value: 'Sprite', label: '精灵花园', badge: r.sprites?.length || undefined },
                { value: 'RanchFamily', label: '牧场家族' },
                { value: 'Dreamland', label: '老农梦境' },
                { value: 'Settings', label: '2.0设置', icon: <IconSettings size={13} /> },
              ]}
            />
            <div className="mac-subbar-group">
              <button
                type="button"
                className={`mac-btn mac-btn--sm ${ranchPage === 'Settings' ? 'mac-btn--primary' : ''}`}
                onClick={() => setRanchPage(ranchPage === 'Settings' ? 'Research' : 'Settings')}
              >
                <IconSettings size={12} />
                <span>{ranchPage === 'Settings' ? '返回科研' : '牧场 2.0 设置'}</span>
              </button>
            </div>
          </div>

          {ranchPage === 'Research' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '24%' }}>科研槽位</th>
                    <th style={{ width: '16%' }}>窝 / 棚</th>
                    <th style={{ width: '30%' }}>科研动物</th>
                    <th style={{ width: '30%' }}>状态</th>
                  </tr>
                </thead>
                <tbody>
                  {researchPager.pageItems.map((item) => (
                    <tr key={item.slot}>
                      <td className="mono">{item.slot}</td>
                      <td>
                        <span className="mac-pill">{item.house === 'pe' ? '棚' : '窝'}</span>
                      </td>
                      <td style={{ fontWeight: 500 }}>{item.animalName}</td>
                      <td>{item.state}</td>
                    </tr>
                  ))}
                  {!(r.research?.length) && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无科研数据" desc="点击「刷新数据」同步窝/棚科研槽状态。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={researchPager} />
            </>
          )}

          {ranchPage === 'HighAnimal' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '14%' }}>编号</th>
                    <th style={{ width: '34%' }}>高级动物</th>
                    <th style={{ width: '20%' }}>星级</th>
                    <th style={{ width: '32%' }}>饲养状态</th>
                  </tr>
                </thead>
                <tbody>
                  {highAnimalsPager.pageItems.map((ha) => (
                    <tr key={ha.aid}>
                      <td className="mono">{ha.aid}</td>
                      <td style={{ fontWeight: 500 }}>{ha.name}</td>
                      <td className="tabular">{'★'.repeat(Math.max(0, Math.min(5, ha.stars)))} ({ha.stars}星)</td>
                      <td>{ha.status}</td>
                    </tr>
                  ))}
                  {!(r.highAnimals?.length) && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无饲养大厅数据" desc="点击「刷新数据」同步高级动物列表。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={highAnimalsPager} />
            </>
          )}

          {ranchPage === 'Tree' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '10%' }}>编号</th>
                    <th style={{ width: '28%' }}>飞鸟名称</th>
                    <th style={{ width: '16%' }}>等级</th>
                    <th style={{ width: '14%' }}>品阶</th>
                    <th style={{ width: '22%' }}>状态</th>
                    <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {birdsPager.pageItems.map((b) => {
                    const items = [
                      { label: '升级飞鸟', onClick: act('升级飞鸟', 'ranch', { targetId: b.id, menu: 'BirdMenu' }) },
                    ];
                    return (
                      <tr key={b.id} onContextMenu={(e) => openCtx(e, items)}>
                        <td className="mono">{b.id}</td>
                        <td style={{ fontWeight: 500 }}>{b.name}</td>
                        <td className="tabular">Lv.{b.lv}</td>
                        <td className="tabular">{b.rank} 阶</td>
                        <td>{b.status}</td>
                        <td style={{ textAlign: 'right' }}>
                          <button
                            type="button"
                            className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                            aria-label="飞鸟操作菜单"
                            onClick={(e) => openCtx(e, items)}
                          >
                            <IconMore size={14} />
                          </button>
                        </td>
                      </tr>
                    );
                  })}
                  {!(r.birds?.length) && (
                    <tr>
                      <td colSpan={6} className="mac-empty-cell">
                        <EmptyState icon={<IconPaw size={18} />} title="暂无栖息大树飞鸟数据" desc="点击「刷新数据」同步栖息大树飞鸟列表，右键单行可升级飞鸟。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={birdsPager} />
            </>
          )}

          {ranchPage === 'Sprite' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '9%' }}>编号</th>
                    <th style={{ width: '22%' }}>精灵名称</th>
                    <th style={{ width: '12%' }}>等级</th>
                    <th style={{ width: '12%' }}>星级</th>
                    <th style={{ width: '12%' }}>心情</th>
                    <th style={{ width: '12%' }}>亲密</th>
                    <th style={{ width: '11%' }}>玩耍次数</th>
                    <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {spritesPager.pageItems.map((sp) => {
                    const items = [
                      { label: '使用精灵药水×10', onClick: act('使用精灵药水×10', 'ranch', { targetId: sp.id, menu: 'SpriteMenu' }) },
                      { label: '使用精灵药水×100', onClick: act('使用精灵药水×100', 'ranch', { targetId: sp.id, menu: 'SpriteMenu' }) },
                      { label: '使用精灵药水×500', onClick: act('使用精灵药水×500', 'ranch', { targetId: sp.id, menu: 'SpriteMenu' }) },
                    ];
                    return (
                      <tr key={sp.id} onContextMenu={(e) => openCtx(e, items)}>
                        <td className="mono">{sp.id}</td>
                        <td style={{ fontWeight: 500 }}>{sp.name}</td>
                        <td className="tabular">Lv.{sp.lv}</td>
                        <td className="tabular">{sp.star} 星</td>
                        <td className="tabular">{sp.mood}</td>
                        <td className="tabular">{sp.close}</td>
                        <td className="tabular">{sp.playTime}</td>
                        <td style={{ textAlign: 'right' }}>
                          <button
                            type="button"
                            className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                            aria-label="精灵操作菜单"
                            onClick={(e) => openCtx(e, items)}
                          >
                            <IconMore size={14} />
                          </button>
                        </td>
                      </tr>
                    );
                  })}
                  {!(r.sprites?.length) && (
                    <tr>
                      <td colSpan={8} className="mac-empty-cell">
                        <EmptyState icon={<IconSparkles size={18} />} title="暂无精灵花园数据" desc="点击「刷新数据」同步精灵列表，右键单行可使用精灵药水。" />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={spritesPager} />
            <NativeModulePanel
              id={id}
              module="sprite_ext"
              title="精灵花园扩展 · 金钻树 / 表演场派遣与PK / 神秘礼盒"
              subtitle="已原生融合精灵花园金钻树、领主每日礼包、表演场留家/外派派遣、自动PK与神秘礼盒"
              compactHeader
              quickActions={[
                { label: '金钻树', actionId: 'gold_tree' },
                { label: '领主礼包', actionId: 'lord_gift' },
                { label: '表演场派遣', actionId: 'perform_home' },
                { label: '表演场PK', actionId: 'perform_pk' },
                { label: '开神秘礼盒', actionId: 'secret_box', primary: true },
              ]}
              onOpenSettings={() => { setRanchSettingTab('HighAinmalsTree'); setRanchPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
            </>
          )}

          {ranchPage === 'RanchFamily' && (
            <NativeModulePanel
              id={id}
              module="ranch_family"
              title="牧场家族 · 签到 / 任务 / 商店 / 福袋"
              subtitle="牧场家族每日签到、家族任务领奖、家族商店按需兑换与牧场福袋开启"
              quickActions={[
                { label: '家族签到', actionId: 'sign' },
                { label: '领任务奖励', actionId: 'task_claim' },
                { label: '开牧场福袋', actionId: 'open_fudai' },
                { label: '一键执行', actionId: 'run', primary: true },
              ]}
              onOpenSettings={() => { setRanchSettingTab('RanchFamily'); setRanchPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {ranchPage === 'Dreamland' && (
            <NativeModulePanel
              id={id}
              module="dreamland"
              title="老农梦境"
              subtitle="梦境大殿/军营建筑升级、兵法与课程研习、装备锻造补兵、梦境竞技场与每日礼包"
              quickActions={[
                { label: '领梦境礼包', actionId: 'gift' },
                { label: '大殿/军营检查', actionId: 'upgrade' },
                { label: '兵法课程', actionId: 'study' },
                { label: '梦境竞技场', actionId: 'arena' },
                { label: '一键巡检', actionId: 'run', primary: true },
              ]}
              onOpenSettings={() => { setRanchSettingTab('Dreamland'); setRanchPage('Settings'); }}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {ranchPage === 'Settings' && (
            <OptionFormPanel
              id={id}
              domain="ranch"
              scope="2.0"
              options={options}
              onSaved={onSavedOptions}
              initialTab={ranchSettingTab}
            />
          )}
        </>
      )}

      <ContextMenu menu={ctx} close={closeCtx} />
    </div>
  );
}
