import React, { useEffect, useState } from 'react';
import { api, type Options } from '../api';
import { IconPaw, IconSettings, IconSparkles, IconSprout } from './Icons';
import { MacSwitch, SegmentedControl } from './MacControls';
import { OptionFormPanel } from './OptionFormPanel';

interface SettingsViewProps {
  id: number;
  options: Options;
  onSaved: (o: Options) => void;
}

type SettingsTab = 'farm' | 'farm20' | 'ranch' | 'ranch20' | 'global';

export function SettingsView({ id, options, onSaved }: SettingsViewProps) {
  const [tab, setTab] = useState<SettingsTab>('farm');
  const [glob, setGlob] = useState<Record<string, unknown>>(options.global);
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');

  useEffect(() => {
    setGlob(options.global);
  }, [options]);

  const setG = (k: string, v: unknown) => {
    setGlob((s) => ({ ...s, [k]: v }));
    setMsg('');
  };

  const saveGlobal = async () => {
    setSaving(true);
    try {
      const r = await api.saveOptions(id, { global: glob });
      onSaved(r.options);
      setMsg('全局系统设置已保存');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  return (
    <div className="mac-stage-scroll">
      <div className="mac-subbar">
        <SegmentedControl
          ariaLabel="偏好设置分类"
          size="lg"
          value={tab}
          onChange={setTab}
          options={[
            { value: 'farm', label: '农场设置', icon: <IconSprout size={14} /> },
            { value: 'farm20', label: '农场 2.0 设置', icon: <IconSparkles size={14} /> },
            { value: 'ranch', label: '牧场设置', icon: <IconPaw size={14} /> },
            { value: 'ranch20', label: '牧场 2.0 设置', icon: <IconSparkles size={14} /> },
            { value: 'global', label: '全局系统', icon: <IconSettings size={14} /> },
          ]}
        />
      </div>

      {tab === 'farm' && (
        <OptionFormPanel id={id} domain="farm" scope="1.0" options={options} onSaved={onSaved} />
      )}

      {tab === 'farm20' && (
        <OptionFormPanel id={id} domain="farm" scope="2.0" options={options} onSaved={onSaved} />
      )}

      {tab === 'ranch' && (
        <OptionFormPanel id={id} domain="ranch" scope="1.0" options={options} onSaved={onSaved} />
      )}

      {tab === 'ranch20' && (
        <OptionFormPanel id={id} domain="ranch" scope="2.0" options={options} onSaved={onSaved} />
      )}

      {tab === 'global' && (
        <div style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
          <section className="mac-settings-group">
            <h2 className="mac-settings-group-title">系统 · 安全与全局控制</h2>
            <div className="mac-settings-card">
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">登录后自动工作</span>
                  <span className="mac-setting-desc">账号授权成功后自动启动农牧挂机循环</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={!!glob.autoWorkAfterLogin} onChange={(v) => setG('autoWorkAfterLogin', v)} variant="green" ariaLabel="登录后自动工作" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">安全模式</span>
                  <span className="mac-setting-desc">不监控成熟倒计时，降低高频请求被检测的风险</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={!!glob.safeMode} onChange={(v) => setG('safeMode', v)} ariaLabel="安全模式" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">自动校验服务器时间</span>
                  <span className="mac-setting-desc">定期对齐 QQ 服务器时钟以确保成熟计时准确</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={!!glob.serverTimeSync} onChange={(v) => setG('serverTimeSync', v)} variant="green" ariaLabel="自动校验服务器时间" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">操作频率保护（防降级）</span>
                  <span className="mac-setting-desc">检测到高频操作时自动警告并在必要时退出农场循环</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={!!glob.antiFreqGuard} onChange={(v) => setG('antiFreqGuard', v)} variant="green" ariaLabel="操作频率保护" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">1:1 发包防封节拍（0x6ebda4）</span>
                  <span className="mac-setting-desc">同动作间隔 1000ms、不同动作随机 1000~2000ms，3 连频率警告自动冷却 180 秒</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={glob.enablePacing !== false} onChange={(v) => setG('enablePacing', v)} variant="green" ariaLabel="发包防封节拍" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">老板键快捷键（THotKeyForm）</span>
                  <span className="mac-setting-desc">快速隐藏/恢复主窗口的组合热键（默认 Ctrl+Alt+H）</span>
                </div>
                <div className="mac-setting-ctrl">
                  <input
                    className="mac-input"
                    style={{ width: 130 }}
                    value={String(glob.bossKey ?? 'Ctrl+Alt+H')}
                    onChange={(e) => setG('bossKey', e.target.value)}
                    aria-label="老板键快捷键"
                  />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">自动关机/退出倒计时（TCloseTipsFrm）</span>
                  <span className="mac-setting-desc">触发定时退出/关机前的缓冲倒计时秒数（默认 60 秒）</span>
                </div>
                <div className="mac-setting-ctrl">
                  <input
                    type="number"
                    min={5}
                    max={3600}
                    className="mac-input"
                    style={{ width: 90 }}
                    value={Number(glob.autoShutdownSeconds ?? 60)}
                    onChange={(e) => setG('autoShutdownSeconds', Math.max(5, Number(e.target.value) || 60))}
                    aria-label="自动关机倒计时秒数"
                  />
                </div>
              </div>
            </div>
          </section>
          <div className="mac-settings-bar">
            <div style={{ fontSize: 12.5, color: msg ? 'var(--green-text)' : 'var(--text-secondary)' }}>
              {msg || '全局系统设置应用于当前账号。'}
            </div>
            <button type="button" className="mac-btn mac-btn--primary" disabled={saving} onClick={() => void saveGlobal()}>
              {saving ? '保存中…' : '保存全局设置'}
            </button>
          </div>
        </div>
      )}
    </div>
  );
}
