import React, { useEffect, useState } from 'react';
import { api, type Options } from '../api';
import { DEFAULT_BOSS_KEY } from '../bossKey';
import { IconPaw, IconSettings, IconSparkles, IconSprout, IconX } from './Icons';
import { MacSwitch, SegmentedControl } from './MacControls';
import { OptionFormPanel } from './OptionFormPanel';

interface SettingsViewProps {
  id: number;
  options: Options;
  onSaved: (o: Options) => void;
}

type SettingsTab = 'farm' | 'farm20' | 'ranch' | 'ranch20' | 'global';

function SharkHostClockField({ value, onChange }: { value: string; onChange: (v: string) => void }) {
  return <label className="mac-setting-row">
    <span className="mac-setting-info">
      <span className="mac-setting-title">鲨鱼宿主时间校准（毫秒）</span>
      <span className="mac-setting-desc">所有账号共用。下次装载插件时生效，可填 −5000 至 5000 的整数。</span>
    </span>
    <span className="mac-setting-ctrl">
      <input type="number" className="mac-input" style={{ width: 96 }} min={-5000} max={5000} step={1}
        aria-label="鲨鱼宿主时间校准（毫秒）" value={value} onChange={e => onChange(e.target.value)} />
    </span>
  </label>;
}

function globalChanges(options: Options, glob: Options['global'], draft?: string): Partial<Options> {
  const changes: Partial<Options> = {};
  if (draft !== undefined) {
    const value = Number(draft);
    if (!draft.trim() || !Number.isInteger(value) || Math.abs(value) > 5000) {
      throw new Error('鲨鱼时间校准必须是 −5000 至 5000 毫秒的整数');
    }
    changes.sharkHost = { time_delta: value };
  }
  if (glob !== options.global || draft === undefined) changes.global = glob;
  return changes;
}

export function SettingsView({ id, options, onSaved }: SettingsViewProps) {
  const [tab, setTab] = useState<SettingsTab>('farm');
  const [glob, setGlob] = useState<Record<string, unknown>>(options.global);
  const [deltaDraft, setDeltaDraft] = useState<string>();
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');

  useEffect(() => {
    setGlob(options.global);
    setDeltaDraft(undefined);
  }, [options]);

  const setG = (k: string, v: unknown) => {
    setGlob((s) => ({ ...s, [k]: v }));
    setMsg('');
  };

  const saveGlobal = async () => {
    setSaving(true);
    try {
      const r = await api.saveOptions(id, globalChanges(options, glob, deltaDraft));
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
                  <span className="mac-setting-desc">暂停后台好友巡检、休息后的自动小手检查和跨日赠送加工次数</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={!!glob.safeMode} onChange={(v) => setG('safeMode', v)} ariaLabel="安全模式" />
                </div>
              </div>
              <SharkHostClockField value={deltaDraft ?? String(options.sharkHost?.time_delta ?? 0)} onChange={setDeltaDraft} />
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
                  <span className="mac-setting-title">农牧发包节拍</span>
                  <span className="mac-setting-desc">普通回包后，农场等待 1 秒，牧场等待 5 秒。两域分别排队。</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={glob.enablePacing !== false} onChange={(v) => setG('enablePacing', v)} variant="green" ariaLabel="农牧发包节拍" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">老板键快捷键（THotKeyForm）</span>
                  <span className="mac-setting-desc">隐藏或恢复工作区的组合键（默认 {DEFAULT_BOSS_KEY}）</span>
                </div>
                <div className="mac-setting-ctrl">
                  <input
                    className="mac-input"
                    style={{ width: 130 }}
                    value={String(glob.bossKey ?? DEFAULT_BOSS_KEY)}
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
              {msg || '宿主时间校准由所有账号共用，其余设置应用于当前账号。'}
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

interface GlobalConfigModalProps {
  id: number;
  options: Options;
  open: boolean;
  onSaved: (o: Options) => void;
  onClose: () => void;
}

export function GlobalConfigModal({ id, options, open, onSaved, onClose }: GlobalConfigModalProps) {
  const [glob, setGlob] = useState<Record<string, unknown>>(options.global);
  const [deltaDraft, setDeltaDraft] = useState<string>();
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');

  useEffect(() => {
    setGlob(options.global);
    setDeltaDraft(undefined);
  }, [options, open]);

  useEffect(() => {
    if (!open) return;
    const onKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape') onClose();
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [open, onClose]);

  if (!open) return null;

  const setG = (k: string, v: unknown) => {
    setGlob((s) => ({ ...s, [k]: v }));
    setMsg('');
  };

  const saveGlobal = async () => {
    setSaving(true);
    try {
      const r = await api.saveOptions(id, globalChanges(options, glob, deltaDraft));
      onSaved(r.options);
      setMsg('全局系统设置已保存');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  return (
    <div
      role="dialog"
      aria-modal="true"
      aria-label="全局系统配置"
      onClick={onClose}
      style={{
        position: 'fixed',
        inset: 0,
        zIndex: 75,
        background: 'rgba(15, 23, 42, 0.42)',
        backdropFilter: 'blur(4px)',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        padding: 18,
      }}
    >
      <div
        onClick={(e) => e.stopPropagation()}
        style={{
          width: 'min(760px, 95vw)',
          maxHeight: '86vh',
          display: 'flex',
          flexDirection: 'column',
          borderRadius: 14,
          background: 'var(--bg-canvas)',
          border: '1px solid var(--border-hairline)',
          boxShadow: 'var(--shadow-sheet)',
          overflow: 'hidden',
        }}
      >
        <div
          style={{
            flexShrink: 0,
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            gap: 12,
            padding: '12px 16px',
            borderBottom: '1px solid var(--border-hairline)',
            background: 'var(--bg-elevated)',
          }}
        >
          <div style={{ display: 'flex', alignItems: 'center', gap: 9 }}>
            <span
              style={{
                width: 28,
                height: 28,
                borderRadius: 8,
                display: 'inline-flex',
                alignItems: 'center',
                justifyContent: 'center',
                background: 'var(--accent-soft, rgba(0, 122, 255, 0.12))',
                color: 'var(--accent)',
              }}
            >
              <IconSettings size={15} />
            </span>
            <div>
              <div style={{ fontSize: 14, fontWeight: 600, color: 'var(--text-primary)' }}>全局系统配置</div>
              <div style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>账号级安全、防封节拍、老板键与定时控制</div>
            </div>
          </div>
          <button
            type="button"
            className="mac-btn mac-btn--ghost mac-btn--icon"
            aria-label="关闭全局配置"
            onClick={onClose}
          >
            <IconX size={16} />
          </button>
        </div>

        <div style={{ padding: 16, overflowY: 'auto', flex: 1, minHeight: 0, display: 'flex', flexDirection: 'column', gap: 12 }}>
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
                  <span className="mac-setting-desc">暂停常规后台好友巡检和休息后的自动小手检查</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={!!glob.safeMode} onChange={(v) => setG('safeMode', v)} ariaLabel="安全模式" />
                </div>
              </div>
              <SharkHostClockField value={deltaDraft ?? String(options.sharkHost?.time_delta ?? 0)} onChange={setDeltaDraft} />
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
                  <span className="mac-setting-title">农牧发包节拍</span>
                  <span className="mac-setting-desc">普通回包后，农场等待 1 秒，牧场等待 5 秒。两域分别排队。</span>
                </div>
                <div className="mac-setting-ctrl">
                  <MacSwitch checked={glob.enablePacing !== false} onChange={(v) => setG('enablePacing', v)} variant="green" ariaLabel="农牧发包节拍" />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">老板键快捷键</span>
                  <span className="mac-setting-desc">隐藏或恢复工作区的组合键（默认 {DEFAULT_BOSS_KEY}）</span>
                </div>
                <div className="mac-setting-ctrl">
                  <input
                    className="mac-input"
                    style={{ width: 130 }}
                    value={String(glob.bossKey ?? DEFAULT_BOSS_KEY)}
                    onChange={(e) => setG('bossKey', e.target.value)}
                    aria-label="老板键快捷键"
                  />
                </div>
              </div>
              <div className="mac-setting-row">
                <div className="mac-setting-info">
                  <span className="mac-setting-title">自动关机 / 退出倒计时</span>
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
        </div>

        <div className="mac-settings-bar mac-settings-bar--docked">
          <div style={{ fontSize: 12.5, color: msg ? 'var(--green-text)' : 'var(--text-secondary)' }}>
            {msg || '宿主时间校准由所有账号共用，其余配置应用于当前账号。'}
          </div>
          <button type="button" className="mac-btn mac-btn--primary" disabled={saving} onClick={() => void saveGlobal()}>
            {saving ? '保存中…' : '保存全局设置'}
          </button>
        </div>
      </div>
    </div>
  );
}
