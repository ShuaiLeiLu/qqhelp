import React, { useEffect, useId, useRef, useState } from 'react';
import { api, type Options } from '../api';
import { recordBossKey } from '../bossKey';
import { IconMore } from './Icons';

interface QuickActionsProps {
  hasAccount: boolean;
  onConfigureBossKey: () => void;
  onHideWorkspace: () => void;
}

export function QuickActions({ hasAccount, onConfigureBossKey, onHideWorkspace }: QuickActionsProps) {
  const [open, setOpen] = useState(false);
  const container = useRef<HTMLDivElement>(null);
  const trigger = useRef<HTMLButtonElement>(null);
  const about = useRef<HTMLDialogElement>(null);
  const panelId = useId();
  const aboutTitleId = useId();

  useEffect(() => {
    if (!open) return;
    const closeOutside = (event: PointerEvent) => {
      if (event.target instanceof Node && !container.current?.contains(event.target)) setOpen(false);
    };
    document.addEventListener('pointerdown', closeOutside);
    return () => document.removeEventListener('pointerdown', closeOutside);
  }, [open]);

  const close = () => {
    setOpen(false);
    trigger.current?.focus();
  };

  return (
    <div
      ref={container}
      className="mac-quick-actions"
      onBlur={(event) => {
        if (!event.currentTarget.contains(event.relatedTarget)) setOpen(false);
      }}
      onKeyDown={(event) => {
        if (open && event.key === 'Escape') {
          event.preventDefault();
          close();
        }
      }}
    >
      <button
        type="button"
        ref={trigger}
        className="mac-btn mac-btn--ghost mac-btn--icon"
        aria-label="快捷操作"
        title="快捷操作"
        aria-expanded={open}
        aria-controls={panelId}
        onClick={() => setOpen((previous) => !previous)}
      >
        <IconMore size={17} />
      </button>
      <div id={panelId} className="mac-quick-actions-panel" hidden={!open}>
        <button type="button" onClick={() => window.location.reload()}>重新打开界面</button>
        <a href={window.location.href} target="_blank" rel="noopener noreferrer" onClick={close}>新开助手</a>
        <button type="button" disabled={!hasAccount} title={hasAccount ? undefined : '请先登录'} onClick={() => {
          close();
          onConfigureBossKey();
        }}>老板键</button>
        <button type="button" onClick={() => {
          close();
          onHideWorkspace();
        }}>隐藏工作区</button>
        <button type="button" onClick={() => {
          close();
          about.current?.showModal();
        }}>帮助</button>
      </div>
      <dialog
        ref={about}
        className="mac-quick-action-dialog"
        aria-labelledby={aboutTitleId}
        onKeyDown={(event) => event.stopPropagation()}
      >
        <h2 id={aboutTitleId}>关于 QQ 农牧助手</h2>
        <p>原版对照版本 QQHelper 1547</p>
        <p>历史帮助文档暂不可用。</p>
        <form method="dialog" className="mac-quick-action-footer">
          <button type="submit" className="mac-btn">关闭</button>
        </form>
      </dialog>
    </div>
  );
}

interface BossKeyDialogProps {
  accountId: number;
  value: string;
  onSaved: (options: Options) => void;
  onClose: () => void;
}

export function BossKeyDialog({ accountId, value, onSaved, onClose }: BossKeyDialogProps) {
  const [shortcut, setShortcut] = useState(value);
  const [saving, setSaving] = useState(false);
  const [error, setError] = useState('');
  const dialog = useRef<HTMLDialogElement>(null);
  const input = useRef<HTMLInputElement>(null);
  const titleId = useId();
  const hintId = useId();

  useEffect(() => {
    const element = dialog.current;
    element?.showModal();
    input.current?.focus();
    return () => element?.close();
  }, []);

  const save = async (event: React.FormEvent<HTMLFormElement>) => {
    event.preventDefault();
    setSaving(true);
    setError('');
    try {
      const { options } = await api.saveOptions(accountId, { global: { bossKey: shortcut } });
      onSaved(options);
      onClose();
    } catch (cause) {
      setError(`保存失败。${cause instanceof Error ? cause.message : String(cause)}`);
    } finally {
      setSaving(false);
    }
  };

  return (
    <dialog ref={dialog} className="mac-quick-action-dialog" aria-labelledby={titleId} onCancel={(event) => {
      event.preventDefault();
      if (!saving) onClose();
    }}>
      <form onSubmit={(event) => void save(event)}>
        <h2 id={titleId}>设置老板键</h2>
        <p id={hintId}>按下组合键，可在当前标签页隐藏或恢复工作区。</p>
        <div className="mac-boss-key-field">
          <input
            ref={input}
            className="mac-input"
            aria-label="录入老板键"
            aria-describedby={hintId}
            readOnly
            placeholder="未设置"
            value={shortcut}
            onKeyDown={(event) => {
              if (event.key === 'Tab' || event.key === 'Escape') return;
              event.preventDefault();
              if (saving || event.repeat) return;
              const recorded = recordBossKey(event.nativeEvent);
              if (recorded) setShortcut(recorded);
            }}
          />
          <button type="button" className="mac-btn" disabled={saving || !shortcut} onClick={() => setShortcut('')}>清除</button>
        </div>
        {error && <p className="mac-boss-key-error" role="alert">{error}</p>}
        <div className="mac-quick-action-footer">
          <button type="button" className="mac-btn" disabled={saving} onClick={onClose}>取消</button>
          <button type="submit" className="mac-btn mac-btn--primary" disabled={saving || shortcut === value}>
            {saving ? '保存中…' : '确定'}
          </button>
        </div>
      </form>
    </dialog>
  );
}
