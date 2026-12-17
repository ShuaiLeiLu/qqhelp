import React, { useEffect, useId, useLayoutEffect, useRef } from 'react';
import { IconX } from './Icons';

export interface MacModalProps {
  open: boolean;
  title: React.ReactNode;
  ariaLabel?: string;
  subtitle?: React.ReactNode;
  icon?: React.ReactNode;
  size?: 'sm' | 'md' | 'lg' | 'xl';
  nested?: boolean;
  busy?: boolean;
  onClose: () => void;
  headerExtra?: React.ReactNode;
  footer?: React.ReactNode;
  children: React.ReactNode;
}

const modalStack: symbol[] = [];

export function MacModal({
  open,
  title,
  ariaLabel,
  subtitle,
  icon,
  size = 'md',
  nested = false,
  busy = false,
  onClose,
  headerExtra,
  footer,
  children,
}: MacModalProps) {
  const titleId = useId();
  const tokenRef = useRef<symbol | null>(null);
  const previousFocusRef = useRef<HTMLElement | null>(null);
  const dialogRef = useRef<HTMLDivElement>(null);
  const onCloseRef = useRef(onClose);
  const busyRef = useRef(busy);

  onCloseRef.current = onClose;
  busyRef.current = busy;

  const wasOpenRef = useRef(false);
  if (open && !wasOpenRef.current) {
    if (typeof document !== 'undefined' && document.activeElement instanceof HTMLElement) {
      previousFocusRef.current = document.activeElement;
    }
  }
  wasOpenRef.current = open;

  useLayoutEffect(() => {
    if (!open) return;
    return () => {
      const prev = previousFocusRef.current;
      previousFocusRef.current = null;
      if (prev && prev.isConnected) {
        try { prev.focus(); } catch { /* ignore */ }
      }
    };
  }, [open]);

  useEffect(() => {
    if (!open) return;
    const token = Symbol('mac-modal');
    tokenRef.current = token;
    modalStack.push(token);

    const focusTimer = window.setTimeout(() => {
      const container = dialogRef.current;
      if (!container) return;
      if (container.contains(document.activeElement)) return;
      const target = container.querySelector<HTMLElement>(
        '[autofocus], input:not([disabled]), select:not([disabled]), textarea:not([disabled]), button:not([disabled])',
      );
      (target ?? container).focus();
    }, 0);

    const onKey = (e: KeyboardEvent) => {
      if (e.key !== 'Escape') return;
      if (modalStack[modalStack.length - 1] !== token) return;
      if (busyRef.current) return;
      e.preventDefault();
      e.stopPropagation();
      onCloseRef.current();
    };
    window.addEventListener('keydown', onKey, true);

    return () => {
      window.clearTimeout(focusTimer);
      window.removeEventListener('keydown', onKey, true);
      const idx = modalStack.lastIndexOf(token);
      if (idx >= 0) modalStack.splice(idx, 1);
      tokenRef.current = null;
    };
  }, [open]);

  if (!open) return null;

  return (
    <div
      className={`mac-modal-backdrop ${nested ? 'mac-modal-backdrop--nested' : ''}`}
      role="dialog"
      aria-modal="true"
      aria-label={ariaLabel}
      aria-labelledby={ariaLabel ? undefined : titleId}
      onClick={(e) => {
        if (e.target === e.currentTarget && !busy) onClose();
      }}
    >
      <div
        ref={dialogRef}
        tabIndex={-1}
        className={`mac-modal mac-modal--${size}`}
        onClick={(e) => e.stopPropagation()}
      >
        <div className="mac-modal-header">
          <div className="mac-modal-title-group">
            {icon && <span className="mac-modal-icon">{icon}</span>}
            <div style={{ minWidth: 0 }}>
              <div id={titleId} className="mac-modal-title">{title}</div>
              {subtitle && <div className="mac-modal-subtitle">{subtitle}</div>}
            </div>
          </div>
          <div className="mac-modal-header-actions">
            {headerExtra}
            <button
              type="button"
              className="mac-btn mac-btn--ghost mac-btn--icon"
              aria-label="关闭"
              title="关闭"
              disabled={busy}
              onClick={onClose}
            >
              <IconX size={16} />
            </button>
          </div>
        </div>
        <div className="mac-modal-body">{children}</div>
        {footer && <div className="mac-modal-footer mac-settings-bar mac-settings-bar--docked">{footer}</div>}
      </div>
    </div>
  );
}

export interface ConfirmDialogProps {
  open: boolean;
  title: string;
  message: React.ReactNode;
  detail?: React.ReactNode;
  confirmLabel?: string;
  cancelLabel?: string;
  tone?: 'danger' | 'primary';
  busy?: boolean;
  nested?: boolean;
  onConfirm: () => void;
  onCancel: () => void;
}

export function ConfirmDialog({
  open,
  title,
  message,
  detail,
  confirmLabel = '确定',
  cancelLabel = '取消',
  tone = 'primary',
  busy = false,
  nested = true,
  onConfirm,
  onCancel,
}: ConfirmDialogProps) {
  return (
    <MacModal
      open={open}
      title={title}
      size="sm"
      nested={nested}
      busy={busy}
      onClose={onCancel}
      footer={
        <>
          <span />
          <div className="mac-modal-footer-actions">
            <button type="button" className="mac-btn" disabled={busy} onClick={onCancel}>
              {cancelLabel}
            </button>
            <button
              type="button"
              autoFocus
              className={`mac-btn ${tone === 'danger' ? 'mac-btn--danger' : 'mac-btn--primary'}`}
              disabled={busy}
              onClick={onConfirm}
            >
              {busy ? '处理中…' : confirmLabel}
            </button>
          </div>
        </>
      }
    >
      <div className="mac-confirm-body">
        <p className="mac-confirm-message">{message}</p>
        {detail && <div className="mac-notice mac-notice--warn">{detail}</div>}
      </div>
    </MacModal>
  );
}
