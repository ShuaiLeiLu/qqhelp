import React, { useEffect, useState } from 'react';
import { api, type Options } from '../api';
import { DEFAULT_BOSS_KEY } from '../bossKey';
import { IconPaw, IconSettings, IconSparkles, IconSprout, IconX } from './Icons';
import { MacSwitch } from './MacControls';
import { OptionFormPanel } from './OptionFormPanel';

type SettingsSection = 'farm' | 'farm20' | 'ranch' | 'ranch20' | 'global';

const SECTIONS: Array<{ id: SettingsSection; label: string; desc: string; icon: React.ReactNode }> = [
  { id: 'farm', label: '农场', desc: '种植、收获、好友与出售', icon: <IconSprout size={15} /> },
  { id: 'farm20', label: '农场 2.0', desc: '魔法池、矿山、家族与活动', icon: <IconSparkles size={15} /> },
  { id: 'ranch', label: '牧场', desc: '动物、牧草、好友与出售', icon: <IconPaw size={15} /> },
  { id: 'ranch20', label: '牧场 2.0', desc: '科研、精灵、大树与梦境', icon: <IconSparkles size={15} /> },
  { id: 'global', label: '全局', desc: '安全、节拍、老板键与定时', icon: <IconSettings size={15} /> },
];

interface GlobalFormProps {
  id: number;
  options: Options;
  onSaved: (o: Options) => void;
  docked?: boolean;
}

/** 全局设置表单。只提交改过的字段，不会用空对象把其他全局设置还原为默认。 */
function GlobalSettingsForm({ id, options, onSaved, docked = false }: GlobalFormProps) {
  const [edits, setEdits] = useState<Record<string, unknown>>({});
  const [saving, setSaving] = useState(false);
  const [msg, setMsg] = useState('');
  const glob = { ...options.global, ...edits };
  const dirty = Object.keys(edits).length > 0;

  useEffect(() => { setEdits({}); }, [id]);

  const setG = (k: string, v: unknown) => {
    setEdits((s) => ({ ...s, [k]: v }));
    setMsg('');
  };

  const save = async () => {
    if (!dirty) return;
    setSaving(true);
    try {
      const r = await api.saveOptions(id, { global: edits });
      onSaved(r.options);
      setEdits({});
      setMsg('全局设置已保存');
    } catch (e) {
      setMsg(`保存失败：${String(e)}`);
    } finally {
      setSaving(false);
    }
  };

  const row = (title: string, desc: string, ctrl: React.ReactNode) => (
    <div className="mac-setting-row">
      <div className="mac-setting-info">
        <span className="mac-setting-title">{title}</span>
        <span className="mac-setting-desc">{desc}</span>
      </div>
      <div className="mac-setting-ctrl">{ctrl}</div>
    </div>
  );

  return (
    <>
      <section className="mac-settings-group">
        <h2 className="mac-settings-group-title">运行</h2>
        <div className="mac-settings-card">
          {row('登录后自动工作', '账号授权成功后自动启动农牧挂机循环',
            <MacSwitch checked={!!glob.autoWorkAfterLogin} onChange={(v) => setG('autoWorkAfterLogin', v)} variant="green" ariaLabel="登录后自动工作" />)}
          {row('自动校验服务器时间', '定期对齐 QQ 服务器时钟，保证成熟计时准确',
            <MacSwitch checked={!!glob.serverTimeSync} onChange={(v) => setG('serverTimeSync', v)} variant="green" ariaLabel="自动校验服务器时间" />)}
          {row('农牧发包节拍', '普通回包后，农场等待 1 秒，牧场等待 5 秒。两域分别排队。',
            <MacSwitch checked={glob.enablePacing !== false} onChange={(v) => setG('enablePacing', v)} variant="green" ariaLabel="农牧发包节拍" />)}
        </div>
      </section>
      <section className="mac-settings-group">
        <h2 className="mac-settings-group-title">安全</h2>
        <div className="mac-settings-card">
          {row('安全模式', '暂停后台好友巡检、休息后的自动小手检查和跨日赠送加工次数',
            <MacSwitch checked={!!glob.safeMode} onChange={(v) => setG('safeMode', v)} ariaLabel="安全模式" />)}
          {row('操作频率保护（防降级）', '检测到高频操作时自动警告，必要时退出农场循环',
            <MacSwitch checked={!!glob.antiFreqGuard} onChange={(v) => setG('antiFreqGuard', v)} variant="green" ariaLabel="操作频率保护" />)}
        </div>
      </section>
      <section className="mac-settings-group">
        <h2 className="mac-settings-group-title">快捷与定时</h2>
        <div className="mac-settings-card">
          {row('老板键', `隐藏或恢复工作区的组合键（默认 ${DEFAULT_BOSS_KEY}）`,
            <input className="mac-input" style={{ width: 130 }} value={String(glob.bossKey ?? DEFAULT_BOSS_KEY)}
              onChange={(e) => setG('bossKey', e.target.value)} aria-label="老板键快捷键" />)}
          {row('自动关机 / 退出倒计时', '定时退出或关机前的缓冲秒数（默认 60 秒）',
            <input type="number" min={5} max={3600} className="mac-input" style={{ width: 90 }}
              value={Number(glob.autoShutdownSeconds ?? 60)}
              onChange={(e) => setG('autoShutdownSeconds', Math.max(5, Number(e.target.value) || 60))} aria-label="自动关机倒计时秒数" />)}
        </div>
      </section>
      <div className={`mac-settings-bar${docked ? ' mac-settings-bar--docked' : ''}`}>
        <div style={{ fontSize: 12.5, color: msg && !msg.startsWith('保存失败') ? 'var(--green-text)' : 'var(--text-secondary)' }}>
          {msg || (dirty ? '有未保存的修改' : '这些设置只作用于当前 QQ 账号')}
        </div>
        <div style={{ display: 'flex', gap: 8 }}>
          {dirty && <button type="button" className="mac-btn" disabled={saving} onClick={() => { setEdits({}); setMsg(''); }}>放弃修改</button>}
          <button type="button" className="mac-btn mac-btn--primary" disabled={saving || !dirty} onClick={() => void save()}>
            {saving ? '保存中…' : '保存全局设置'}
          </button>
        </div>
      </div>
    </>
  );
}

interface SettingsViewProps {
  id: number;
  options: Options;
  onSaved: (o: Options) => void;
}

/** 账号设置页：左侧分类，右侧当前分类的表单。 */
export function SettingsView({ id, options, onSaved }: SettingsViewProps) {
  const [section, setSection] = useState<SettingsSection>('farm');
  const current = SECTIONS.find((s) => s.id === section)!;

  return (
    <div className="mac-stage-scroll">
      <div className="mac-settings-layout">
        <nav className="mac-settings-nav" aria-label="设置分类">
          {SECTIONS.map((s) => (
            <button key={s.id} type="button" aria-current={section === s.id ? 'page' : undefined}
              className={`mac-settings-nav-item ${section === s.id ? 'is-active' : ''}`} onClick={() => setSection(s.id)}>
              <span className="mac-settings-nav-ico">{s.icon}</span>
              <span className="mac-settings-nav-copy"><strong>{s.label}</strong><span>{s.desc}</span></span>
            </button>
          ))}
        </nav>
        <div className="mac-settings-content">
          <div className="mac-page-head-copy mac-settings-content-head">
            <h2>{current.label}设置</h2>
            <p>{current.desc}。只保存你改动过的项目。</p>
          </div>
          {section === 'farm' && <OptionFormPanel key="farm" id={id} domain="farm" scope="1.0" options={options} onSaved={onSaved} />}
          {section === 'farm20' && <OptionFormPanel key="farm20" id={id} domain="farm" scope="2.0" options={options} onSaved={onSaved} />}
          {section === 'ranch' && <OptionFormPanel key="ranch" id={id} domain="ranch" scope="1.0" options={options} onSaved={onSaved} />}
          {section === 'ranch20' && <OptionFormPanel key="ranch20" id={id} domain="ranch" scope="2.0" options={options} onSaved={onSaved} />}
          {section === 'global' && <GlobalSettingsForm id={id} options={options} onSaved={onSaved} />}
        </div>
      </div>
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

/** 全局设置的弹窗版本，供其他入口快速打开。 */
export function GlobalConfigModal({ id, options, open, onSaved, onClose }: GlobalConfigModalProps) {
  useEffect(() => {
    if (!open) return;
    const onKey = (e: KeyboardEvent) => { if (e.key === 'Escape') onClose(); };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [open, onClose]);

  if (!open) return null;

  return (
    <div role="dialog" aria-modal="true" aria-label="全局系统配置" className="mac-sheet-scrim" onClick={onClose}>
      <div className="mac-sheet" onClick={(e) => e.stopPropagation()}>
        <div className="mac-sheet-head">
          <div>
            <div className="mac-sheet-title">全局设置</div>
            <div className="mac-sheet-sub">安全、发包节拍、老板键与定时控制</div>
          </div>
          <button type="button" className="mac-btn mac-btn--ghost mac-btn--icon" aria-label="关闭全局配置" onClick={onClose}>
            <IconX size={16} />
          </button>
        </div>
        <div className="mac-sheet-body">
          <GlobalSettingsForm id={id} options={options} onSaved={onSaved} docked />
        </div>
      </div>
    </div>
  );
}
