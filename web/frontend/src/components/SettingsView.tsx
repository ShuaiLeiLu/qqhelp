import React, { useEffect, useState } from 'react';
import { api, type Options } from '../api';
import { IconPaw, IconSettings, IconSprout } from './Icons';
import { MacSwitch, SegmentedControl } from './MacControls';

interface SettingsViewProps {
  id: number;
  options: Options;
  onSaved: (o: Options) => void;
}

type SettingsTab = 'farm' | 'ranch' | 'global' | 'all';

const LAND_TYPES: Array<{ key: string; label: string; color: string }> = [
  { key: 'openLand', label: '普通土地', color: '#b45309' },
  { key: 'openRedLand', label: '红土地', color: '#ef4444' },
  { key: 'openBlackLand', label: '黑土地', color: '#6b7280' },
  { key: 'openGlodLand', label: '金土地', color: '#eab308' },
  { key: 'openPurpleLand', label: '紫晶土地', color: '#a855f7' },
  { key: 'openBlueLand', label: '蓝晶土地', color: '#3b82f6' },
  { key: 'openBlackGoldLand', label: '黑晶土地', color: '#475569' },
  { key: 'openViPLand', label: 'VIP土地', color: '#f59e0b' },
];

function SettingRow({
  title,
  desc,
  children,
}: {
  title: string;
  desc?: string;
  children: React.ReactNode;
}) {
  return (
    <div className="mac-setting-row">
      <div className="mac-setting-info">
        <span className="mac-setting-title">{title}</span>
        {desc && <span className="mac-setting-desc">{desc}</span>}
      </div>
      <div className="mac-setting-ctrl">{children}</div>
    </div>
  );
}

export function SettingsView({ id, options, onSaved }: SettingsViewProps) {
  const [tab, setTab] = useState<SettingsTab>('farm');
  const [farm, setFarm] = useState<Record<string, unknown>>(options.farm);
  const [ranch, setRanch] = useState<Record<string, unknown>>(options.ranch);
  const [glob, setGlob] = useState<Record<string, unknown>>(options.global);
  const [dirty, setDirty] = useState(false);
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');

  useEffect(() => {
    setFarm(options.farm);
    setRanch(options.ranch);
    setGlob(options.global);
    setDirty(false);
  }, [options]);

  const setF = (k: string, v: unknown) => {
    setFarm((s) => ({ ...s, [k]: v }));
    setDirty(true);
    setMsg('');
  };
  const setR = (k: string, v: unknown) => {
    setRanch((s) => ({ ...s, [k]: v }));
    setDirty(true);
    setMsg('');
  };
  const setG = (k: string, v: unknown) => {
    setGlob((s) => ({ ...s, [k]: v }));
    setDirty(true);
    setMsg('');
  };

  const save = async () => {
    setSaving(true);
    try {
      const r = await api.saveOptions(id, { farm, ranch, global: glob });
      onSaved(r.options);
      setDirty(false);
      setMsg('偏好设置已保存');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  const reset = async () => {
    if (!window.confirm('确实要还原默认设置吗？')) return;
    setSaving(true);
    try {
      const r = await api.saveOptions(id, { farm: {}, ranch: {}, global: {} });
      setFarm(r.options.farm);
      setRanch(r.options.ranch);
      setGlob(r.options.global);
      onSaved(r.options);
      setDirty(false);
      setMsg('已还原默认设置');
    } finally {
      setSaving(false);
    }
  };

  const showFarm = tab === 'farm' || tab === 'all';
  const showRanch = tab === 'ranch' || tab === 'all';
  const showGlobal = tab === 'global' || tab === 'all';

  return (
    <div className="mac-stage-scroll">
      <div className="mac-settings-shell">
        <div className="mac-subbar">
          <SegmentedControl
            ariaLabel="偏好设置分类"
            size="lg"
            value={tab}
            onChange={setTab}
            options={[
              { value: 'farm', label: '农场设置', icon: <IconSprout size={14} /> },
              { value: 'ranch', label: '牧场设置', icon: <IconPaw size={14} /> },
              { value: 'global', label: '全局系统', icon: <IconSettings size={14} /> },
              { value: 'all', label: '全部展开' },
            ]}
          />
          {dirty && <span className="mac-pill mac-pill--resting">有未保存更改</span>}
        </div>

        {/* ============ 农场设置（TNCOptionForm） ============ */}
        {showFarm && (
          <>
            <section className="mac-settings-group">
              <h2 className="mac-settings-group-title">农场 · 普通农地</h2>
              <div className="mac-settings-card">
                <SettingRow
                  title="定时刷新我的农场（防掉线）"
                  desc="按设定间隔自动刷新农场状态，防止会话超时"
                >
                  <input
                    type="number"
                    min={1}
                    max={120}
                    className="mac-input mac-input--num"
                    value={Number(farm.refreshMyFarmMinutes ?? 30)}
                    onChange={(e) => setF('refreshMyFarmMinutes', parseInt(e.target.value, 10) || 1)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>分钟</span>
                  <MacSwitch
                    checked={!!farm.refreshMyFarm}
                    onChange={(v) => setF('refreshMyFarm', v)}
                    variant="green"
                    ariaLabel="定时刷新我的农场"
                  />
                </SettingRow>

                <SettingRow
                  title="施肥策略"
                  desc="播种与成长阶段自动使用的化肥等级"
                >
                  <select
                    className="mac-select"
                    value={String(farm.fertilizeRule ?? 'none')}
                    onChange={(e) => setF('fertilizeRule', e.target.value)}
                  >
                    <option value="none">不施肥</option>
                    <option value="normal">普通化肥</option>
                    <option value="high">高级化肥</option>
                    <option value="speed">高速化肥</option>
                    <option value="super">飞速化肥</option>
                  </select>
                </SettingRow>

                <SettingRow
                  title="鱼食规则"
                  desc="鱼塘阶段自动喂食策略"
                >
                  <select
                    className="mac-select"
                    value={String(farm.fishFoodRule ?? 'none')}
                    onChange={(e) => setF('fishFoodRule', e.target.value)}
                  >
                    <option value="none">不喂食</option>
                    <option value="normal">普通鱼食</option>
                    <option value="high">高级鱼食</option>
                  </select>
                </SettingRow>

                <SettingRow
                  title="挖地后刷经验"
                  desc="刷完经验后自动按设置继续播种"
                >
                  <MacSwitch
                    checked={!!farm.autoFreshExpOnly}
                    onChange={(v) => setF('autoFreshExpOnly', v)}
                    variant="green"
                    ariaLabel="挖地后刷经验"
                  />
                </SettingRow>

                <SettingRow
                  title="每天自动刷经验"
                  desc="最后一块地只种牧草用于每日经验循环"
                >
                  <MacSwitch
                    checked={!!farm.autoFreshExp}
                    onChange={(v) => setF('autoFreshExp', v)}
                    variant="green"
                    ariaLabel="每天自动刷经验"
                  />
                </SettingRow>

                <SettingRow
                  title="延迟收获（适合小号）"
                  desc="作物成熟后等待指定分钟再执行收获"
                >
                  <input
                    type="number"
                    min={1}
                    max={2880}
                    className="mac-input mac-input--num"
                    value={Number(farm.noHarvestMinutes ?? 30)}
                    onChange={(e) => setF('noHarvestMinutes', parseInt(e.target.value, 10) || 1)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>分钟</span>
                  <MacSwitch
                    checked={!!farm.noHarvest}
                    onChange={(v) => setF('noHarvest', v)}
                    variant="green"
                    ariaLabel="延迟收获"
                  />
                </SettingRow>
              </div>
            </section>

            <section className="mac-settings-group">
              <h2 className="mac-settings-group-title">农场 · 自动开地与升级土地</h2>
              <div className="mac-settings-card">
                <div className="mac-land-chips">
                  {LAND_TYPES.map((lt) => {
                    const active = !!farm[lt.key];
                    return (
                      <button
                        key={lt.key}
                        type="button"
                        className={`mac-land-chip ${active ? 'is-on' : ''}`}
                        aria-pressed={active}
                        onClick={() => setF(lt.key, !active)}
                      >
                        <span className="mac-land-swatch" style={{ background: lt.color }} />
                        <span>{lt.label}</span>
                      </button>
                    );
                  })}
                </div>
              </div>
            </section>

            <section className="mac-settings-group">
              <h2 className="mac-settings-group-title">农场 · 许愿树与蜂巢</h2>
              <div className="mac-settings-card">
                <SettingRow title="不许愿" desc="跳过许愿树自动许愿流程">
                  <MacSwitch
                    checked={!!farm.noMakeWish}
                    onChange={(v) => setF('noMakeWish', v)}
                    ariaLabel="不许愿"
                  />
                </SettingRow>
                <SettingRow title="不给自己许愿" desc="仅跳过自身许愿，不影响其他流程">
                  <MacSwitch
                    checked={!!farm.noToSelfWish}
                    onChange={(v) => setF('noToSelfWish', v)}
                    ariaLabel="不给自己许愿"
                  />
                </SettingRow>
                <SettingRow title="不摘星" desc="不自动摘取许愿树星星">
                  <MacSwitch
                    checked={!!farm.noAllStars}
                    onChange={(v) => setF('noAllStars', v)}
                    ariaLabel="不摘星"
                  />
                </SettingRow>
                <SettingRow title="自动升级蜂巢" desc="达到目标等级后自动停止升级">
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>目标</span>
                  <input
                    type="number"
                    min={1}
                    max={25}
                    className="mac-input mac-input--num"
                    value={Number(farm.autoHiveUpgradeLevel ?? 2)}
                    onChange={(e) => setF('autoHiveUpgradeLevel', parseInt(e.target.value, 10) || 1)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>级</span>
                  <MacSwitch
                    checked={!!farm.autoHiveUpgrade}
                    onChange={(v) => setF('autoHiveUpgrade', v)}
                    variant="green"
                    ariaLabel="自动升级蜂巢"
                  />
                </SettingRow>
                <SettingRow title="自动喂蜂巢（花粉）" desc="定期给蜂巢投喂花粉">
                  <MacSwitch
                    checked={!!farm.autoFeedHive}
                    onChange={(v) => setF('autoFeedHive', v)}
                    variant="green"
                    ariaLabel="自动喂蜂巢"
                  />
                </SettingRow>
                <SettingRow title="只喂免费的" desc="仅使用免费花粉，避免额外消耗">
                  <MacSwitch
                    checked={!!farm.noPayFeedButFree}
                    onChange={(v) => setF('noPayFeedButFree', v)}
                    ariaLabel="只喂免费的"
                  />
                </SettingRow>
              </div>
            </section>
          </>
        )}

        {/* ============ 牧场设置（TMCOptionForm） ============ */}
        {showRanch && (
          <>
            <section className="mac-settings-group">
              <h2 className="mac-settings-group-title">牧场 · 我的牧场</h2>
              <div className="mac-settings-card">
                <SettingRow
                  title="定时刷新我的牧场（防掉线）"
                  desc="按设定周期刷新牧场保持在线"
                >
                  <input
                    type="number"
                    min={1}
                    max={120}
                    className="mac-input mac-input--num"
                    value={Number(ranch.refreshMyPastureMinutes ?? 30)}
                    onChange={(e) => setR('refreshMyPastureMinutes', parseInt(e.target.value, 10) || 1)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>分钟</span>
                  <MacSwitch
                    checked={!!ranch.refreshMyPasture}
                    onChange={(v) => setR('refreshMyPasture', v)}
                    variant="green"
                    ariaLabel="定时刷新我的牧场"
                  />
                </SettingRow>

                <SettingRow title="自动打蚊子和收集便便" desc="保持自己牧场环境整洁">
                  <MacSwitch checked={!!ranch.myHelp} onChange={(v) => setR('myHelp', v)} variant="green" ariaLabel="我的牧场自动打蚊子收集便便" />
                </SettingRow>

                <SettingRow title="自动升级窝" desc="条件满足时自动扩建动物窝">
                  <MacSwitch checked={!!ranch.upWo} onChange={(v) => setR('upWo', v)} variant="green" ariaLabel="自动升级窝" />
                </SettingRow>

                <SettingRow title="自动升级棚" desc="条件满足时自动扩建动物棚">
                  <MacSwitch checked={!!ranch.upPe} onChange={(v) => setR('upPe', v)} variant="green" ariaLabel="自动升级棚" />
                </SettingRow>

                <SettingRow title="赶动物生产" desc="自动驱动已就绪动物进行生产">
                  <MacSwitch checked={!!ranch.myPost} onChange={(v) => setR('myPost', v)} variant="green" ariaLabel="赶动物生产" />
                </SettingRow>

                <SettingRow
                  title="自动加满牧草"
                  desc="当牧草数量低于设定阈值时自动补满"
                >
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>小于</span>
                  <input
                    type="number"
                    min={10}
                    max={6600}
                    step={10}
                    className="mac-input mac-input--num"
                    value={Number(ranch.autoBuyFoodLow ?? 100)}
                    onChange={(e) => setR('autoBuyFoodLow', parseInt(e.target.value, 10) || 10)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>棵</span>
                  <MacSwitch checked={!!ranch.autoBuyFood} onChange={(v) => setR('autoBuyFood', v)} variant="green" ariaLabel="自动加满牧草" />
                </SettingRow>

                <SettingRow title="牧草不足花钱购买" desc="仓库无余草时自动花费金币购买">
                  <MacSwitch checked={!!ranch.autoBuy} onChange={(v) => setR('autoBuy', v)} ariaLabel="牧草不足花钱购买" />
                </SettingRow>

                <SettingRow title="智能喂罐头赶产收获" desc="可赶产前智能喂罐头立即赶产收获">
                  <MacSwitch checked={!!ranch.useTool} onChange={(v) => setR('useTool', v)} variant="green" ariaLabel="智能喂罐头赶产收获" />
                </SettingRow>

                <SettingRow title="窝 / 棚动物放养策略" desc="空位补放幼崽时的优先选择方式">
                  <select
                    className="mac-select"
                    value={String(ranch.woSelect ?? 'bagFirst')}
                    onChange={(e) => setR('woSelect', e.target.value)}
                    aria-label="窝动物策略"
                  >
                    <option value="bagFirst">窝：背包优先</option>
                    <option value="topLevel">窝：最高等级</option>
                    <option value="topMoney">窝：最高金币</option>
                    <option value="topExp">窝：最高经验</option>
                    <option value="bag">窝：仅背包</option>
                  </select>
                  <select
                    className="mac-select"
                    value={String(ranch.peSelect ?? 'topLevel')}
                    onChange={(e) => setR('peSelect', e.target.value)}
                    aria-label="棚动物策略"
                  >
                    <option value="topLevel">棚：最高等级</option>
                    <option value="topMoney">棚：最高金币</option>
                    <option value="topExp">棚：最高经验</option>
                    <option value="bag">棚：仅背包</option>
                  </select>
                </SettingRow>

                <SettingRow title="关闭自动签到" desc="勾选后不再自动执行牧场每日签到">
                  <MacSwitch checked={!!ranch.closeLoginSign} onChange={(v) => setR('closeLoginSign', v)} ariaLabel="关闭自动签到" />
                </SettingRow>

                <SettingRow title="不开福袋" desc="保留福袋不自动开启">
                  <MacSwitch checked={!!ranch.noMcFullBag} onChange={(v) => setR('noMcFullBag', v)} ariaLabel="不开福袋" />
                </SettingRow>

                <SettingRow title="自动寻宝" desc="自动参与牧场日常寻宝活动">
                  <MacSwitch checked={!!ranch.autoXunBao} onChange={(v) => setR('autoXunBao', v)} variant="green" ariaLabel="自动寻宝" />
                </SettingRow>
              </div>
            </section>

            <section className="mac-settings-group">
              <h2 className="mac-settings-group-title">牧场 · 好友牧场</h2>
              <div className="mac-settings-card">
                <SettingRow
                  title="刷新可偷 / 可打蚊子列表（小手）"
                  desc="好友可操作列表的扫描周期"
                >
                  <input
                    type="number"
                    min={1}
                    className="mac-input mac-input--num"
                    value={Number(ranch.helpScanMinutes ?? 30)}
                    onChange={(e) => setR('helpScanMinutes', parseInt(e.target.value, 10) || 1)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>分钟</span>
                </SettingRow>

                <SettingRow title="自动打蚊子和收集便便（好友）" desc="访问好友牧场时顺手帮忙清理">
                  <MacSwitch checked={!!ranch.friendHelp} onChange={(v) => setR('friendHelp', v)} variant="green" ariaLabel="好友牧场自动打蚊子收集便便" />
                </SettingRow>

                <SettingRow title="忽略低等级好友" desc="不扫描等级低于指定数值的好友">
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>低于</span>
                  <input
                    type="number"
                    min={0}
                    className="mac-input mac-input--num"
                    value={Number(ranch.lowLevelValue ?? 0)}
                    onChange={(e) => setR('lowLevelValue', parseInt(e.target.value, 10) || 0)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>级</span>
                  <MacSwitch checked={!!ranch.lowLevel} onChange={(v) => setR('lowLevel', v)} ariaLabel="不扫描低等级好友" />
                </SettingRow>

                <SettingRow title="偷取随机延时" desc="在区间内随机等待以降低频率风险">
                  <input
                    type="number"
                    min={0}
                    className="mac-input mac-input--num"
                    value={Number(ranch.scroungeDelayLow ?? 100)}
                    onChange={(e) => setR('scroungeDelayLow', parseInt(e.target.value, 10) || 0)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>至</span>
                  <input
                    type="number"
                    min={0}
                    className="mac-input mac-input--num"
                    value={Number(ranch.scroungeDelayHigh ?? 300)}
                    onChange={(e) => setR('scroungeDelayHigh', parseInt(e.target.value, 10) || 0)}
                  />
                  <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>毫秒</span>
                  <MacSwitch checked={!!ranch.scroungeDelay} onChange={(v) => setR('scroungeDelay', v)} ariaLabel="偷取延时" />
                </SettingRow>
              </div>
            </section>
          </>
        )}

        {/* ============ 全局与系统设置 ============ */}
        {showGlobal && (
          <section className="mac-settings-group">
            <h2 className="mac-settings-group-title">系统 · 安全与全局控制</h2>
            <div className="mac-settings-card">
              <SettingRow
                title="安全模式"
                desc="不监控成熟倒计时，降低高频请求被检测的风险"
              >
                <MacSwitch checked={!!glob.safeMode} onChange={(v) => setG('safeMode', v)} ariaLabel="安全模式" />
              </SettingRow>

              <SettingRow
                title="自动校验服务器时间"
                desc="定期对齐 QQ 服务器时钟以确保成熟计时准确"
              >
                <MacSwitch checked={!!glob.serverTimeSync} onChange={(v) => setG('serverTimeSync', v)} variant="green" ariaLabel="自动校验服务器时间" />
              </SettingRow>

              <SettingRow
                title="操作频率保护（防降级）"
                desc="检测到高频操作时自动警告并在必要时退出农场循环"
              >
                <MacSwitch checked={!!glob.antiFreqGuard} onChange={(v) => setG('antiFreqGuard', v)} variant="green" ariaLabel="操作频率保护" />
              </SettingRow>

              <SettingRow
                title="老板键快捷键"
                desc="按下组合键立即隐藏/恢复主窗口内容，例如 Ctrl+Alt+Q"
              >
                <input
                  type="text"
                  className="mac-input mono"
                  style={{ width: 148 }}
                  value={String(glob.bossKey ?? '')}
                  placeholder="Ctrl+Alt+Q"
                  onChange={(e) => setG('bossKey', e.target.value || null)}
                />
              </SettingRow>

              <SettingRow
                title="自动关机倒计时"
                desc="设为 0 表示关闭；大于 0 时开始工作后按秒倒计时"
              >
                <input
                  type="number"
                  min={0}
                  className="mac-input mac-input--num"
                  value={Number(glob.autoShutdownSeconds ?? 0)}
                  onChange={(e) => setG('autoShutdownSeconds', parseInt(e.target.value, 10) || 0)}
                />
                <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>秒</span>
              </SettingRow>
            </div>
          </section>
        )}

        {/* 底部吸顶保存栏 */}
        <div className="mac-settings-bar">
          <div style={{ fontSize: 12.5, color: msg ? 'var(--green-text)' : 'var(--text-secondary)', fontWeight: msg ? 550 : 400 }}>
            {msg || (dirty ? '修改尚未保存，点击右侧「保存设置」立即生效。' : '所有设置均为当前账号已保存配置。')}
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
      </div>
    </div>
  );
}
