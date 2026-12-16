import React, { useEffect, useId, useRef, useState } from 'react';
import { IconChevron, IconClock, IconLogOut, IconRadar, IconTrash } from './Icons';

interface AccountMenuProps {
  name: string;
  qq: string;
  isMonitoring: boolean;
  onSystemAction: (action: 'clearStats' | 'rest' | 'monitor') => void;
  onLogout: () => void;
}

/** 当前 QQ 账号的托管操作：监控、休息、清空统计、注销 QQ。 */
export function AccountMenu({ name, qq, isMonitoring, onSystemAction, onLogout }: AccountMenuProps) {
  const [open, setOpen] = useState(false);
  const container = useRef<HTMLDivElement>(null);
  const trigger = useRef<HTMLButtonElement>(null);
  const panelId = useId();

  useEffect(() => {
    if (!open) return;
    const closeOutside = (event: PointerEvent) => {
      if (event.target instanceof Node && !container.current?.contains(event.target)) setOpen(false);
    };
    document.addEventListener('pointerdown', closeOutside);
    return () => document.removeEventListener('pointerdown', closeOutside);
  }, [open]);

  const run = (fn: () => void) => () => { setOpen(false); fn(); };

  return (
    <div
      ref={container}
      className="mac-quick-actions"
      onBlur={(event) => { if (!event.currentTarget.contains(event.relatedTarget)) setOpen(false); }}
      onKeyDown={(event) => {
        if (open && event.key === 'Escape') { event.preventDefault(); setOpen(false); trigger.current?.focus(); }
      }}
    >
      <button type="button" ref={trigger} className="mac-btn mac-btn--ghost mac-account-menu-trigger"
        aria-label="当前 QQ 账号操作" aria-expanded={open} aria-controls={panelId} onClick={() => setOpen((v) => !v)}>
        <span>托管</span>
        <IconChevron size={12} dir={open ? 'up' : 'down'} />
      </button>
      <div id={panelId} className="mac-quick-actions-panel mac-account-menu-panel" hidden={!open}>
        <div className="mac-user-menu-head">
          <div className="mac-user-menu-title"><strong>{name}</strong></div>
          <div className="mac-user-menu-sub">QQ {qq}</div>
        </div>
        <div className="mac-user-menu-sep" />
        <button type="button" aria-pressed={isMonitoring} onClick={run(() => onSystemAction('monitor'))}>
          <span className="mac-user-menu-row"><IconRadar size={14} /><span>{isMonitoring ? '退出监控模式' : '进入监控模式'}</span></span>
        </button>
        <button type="button" onClick={run(() => onSystemAction('rest'))}>
          <span className="mac-user-menu-row"><IconClock size={14} /><span>休息 5 分钟</span></span>
        </button>
        <button type="button" onClick={run(() => onSystemAction('clearStats'))}>
          <span className="mac-user-menu-row"><IconTrash size={14} /><span>清空昨日统计</span></span>
        </button>
        <div className="mac-user-menu-sep" />
        <button type="button" className="mac-user-menu-danger" onClick={run(onLogout)}>
          <span className="mac-user-menu-row"><IconLogOut size={14} /><span>注销当前 QQ 挂机</span></span>
          <span className="mac-user-menu-note">停止任务并清除该 QQ 授权，不退出网站</span>
        </button>
      </div>
    </div>
  );
}
