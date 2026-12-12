import React, { useEffect, useId, useRef, useState } from 'react';
import { api, type PublicWebUser } from '../api';
import { formatAuthError, validatePassword } from './AuthGateView';
import { IconChevron, IconKey, IconLogOut, IconShield, IconX } from './Icons';

interface UserMenuProps {
  user: PublicWebUser;
  onOpenChangePassword: () => void;
  onOpenAdminUsers: () => void;
  onLogoutWeb: () => void;
}

export function UserMenu({
  user,
  onOpenChangePassword,
  onOpenAdminUsers,
  onLogoutWeb,
}: UserMenuProps) {
  const [open, setOpen] = useState(false);
  const container = useRef<HTMLDivElement>(null);
  const trigger = useRef<HTMLButtonElement>(null);
  const panelId = useId();

  useEffect(() => {
    if (!open) return;
    const closeOutside = (event: PointerEvent) => {
      if (event.target instanceof Node && !container.current?.contains(event.target)) {
        setOpen(false);
      }
    };
    document.addEventListener('pointerdown', closeOutside);
    return () => document.removeEventListener('pointerdown', closeOutside);
  }, [open]);

  const close = () => {
    setOpen(false);
    trigger.current?.focus();
  };

  const initial = (user.username || 'U').slice(0, 1).toUpperCase();
  const isAdmin = user.role === 'admin';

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
        className="mac-user-chip"
        aria-label={`当前站点用户 ${user.username}`}
        aria-expanded={open}
        aria-controls={panelId}
        onClick={() => setOpen((prev) => !prev)}
      >
        <span className="mac-user-avatar">{initial}</span>
        <span className="mac-user-name mac-hide-xs">{user.username}</span>
        <span className={`mac-role-badge mac-hide-xs ${isAdmin ? 'mac-role-badge--admin' : ''}`}>
          {isAdmin ? '管理员' : '成员'}
        </span>
        <IconChevron size={12} dir={open ? 'up' : 'down'} />
      </button>

      <div id={panelId} className="mac-quick-actions-panel mac-user-menu-panel" hidden={!open}>
        <div className="mac-user-menu-head">
          <div className="mac-user-menu-title">
            <strong>{user.username}</strong>
            <span className={`mac-role-badge ${isAdmin ? 'mac-role-badge--admin' : ''}`}>
              {isAdmin ? '管理员' : '成员'}
            </span>
          </div>
          <div className="mac-user-menu-sub">网站登录账号</div>
        </div>

        <div className="mac-user-menu-sep" />

        {isAdmin && (
          <button
            type="button"
            onClick={() => {
              setOpen(false);
              onOpenAdminUsers();
            }}
          >
            <span className="mac-user-menu-row">
              <IconShield size={14} />
              <span>用户管理</span>
            </span>
          </button>
        )}

        <button
          type="button"
          onClick={() => {
            setOpen(false);
            onOpenChangePassword();
          }}
        >
          <span className="mac-user-menu-row">
            <IconKey size={14} />
            <span>修改密码</span>
          </span>
        </button>

        <div className="mac-user-menu-sep" />

        <button
          type="button"
          className="mac-user-menu-danger"
          onClick={() => {
            setOpen(false);
            onLogoutWeb();
          }}
        >
          <span className="mac-user-menu-row">
            <IconLogOut size={14} />
            <span>退出网站登录</span>
          </span>
          <span className="mac-user-menu-note">仅退出网站，后台 QQ 挂机继续运行</span>
        </button>
      </div>
    </div>
  );
}

interface ChangePasswordModalProps {
  open: boolean;
  username: string;
  onClose: () => void;
  onPasswordChanged?: (user: PublicWebUser) => void;
}

export function ChangePasswordModal({
  open,
  username,
  onClose,
  onPasswordChanged,
}: ChangePasswordModalProps) {
  const [currentPassword, setCurrentPassword] = useState('');
  const [newPassword, setNewPassword] = useState('');
  const [confirmPassword, setConfirmPassword] = useState('');
  const [saving, setSaving] = useState(false);
  const [error, setError] = useState('');
  const [success, setSuccess] = useState('');
  const titleId = useId();

  useEffect(() => {
    if (!open) return;
    setCurrentPassword('');
    setNewPassword('');
    setConfirmPassword('');
    setError('');
    setSuccess('');
    setSaving(false);
  }, [open]);

  useEffect(() => {
    if (!open) return;
    const onKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape' && !saving) onClose();
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [open, saving, onClose]);

  if (!open) return null;

  const submit = async (e: React.FormEvent<HTMLFormElement>) => {
    e.preventDefault();
    if (!currentPassword) { setError('请输入当前密码'); return; }
    const pErr = validatePassword(newPassword, '新密码');
    if (pErr) { setError(pErr); return; }
    if (newPassword !== confirmPassword) { setError('两次输入的新密码不一致'); return; }
    if (newPassword === currentPassword) { setError('新密码不能与当前密码相同'); return; }

    setError('');
    setSuccess('');
    setSaving(true);
    try {
      const res = await api.authChangePassword({ currentPassword, newPassword });
      onPasswordChanged?.(res.user);
      setSuccess('密码已更新，其他设备登录会话已自动失效');
      setCurrentPassword('');
      setNewPassword('');
      setConfirmPassword('');
      window.setTimeout(() => {
        onClose();
      }, 600);
    } catch (err) {
      setError(formatAuthError(err));
    } finally {
      setSaving(false);
    }
  };

  return (
    <div
      className="mac-modal-backdrop"
      role="dialog"
      aria-modal="true"
      aria-labelledby={titleId}
      onClick={(e) => {
        if (e.target === e.currentTarget && !saving) onClose();
      }}
    >
      <div className="mac-modal mac-modal--sm">
        <div className="mac-modal-header">
          <div className="mac-modal-title-group">
            <span className="mac-modal-icon">
              <IconKey size={15} />
            </span>
            <div>
              <div id={titleId} className="mac-modal-title">修改站点密码</div>
              <div className="mac-modal-subtitle">账号：{username} · 修改后将保留当前会话并注销其他设备</div>
            </div>
          </div>
          <button
            type="button"
            className="mac-btn mac-btn--ghost mac-btn--icon"
            aria-label="关闭修改密码弹窗"
            disabled={saving}
            onClick={onClose}
          >
            <IconX size={16} />
          </button>
        </div>

        <form onSubmit={(e) => void submit(e)}>
          <div className="mac-modal-body">
            {error && <div className="mac-notice mac-notice--danger" role="alert">{error}</div>}
            {success && <div className="mac-notice mac-notice--success" role="status">{success}</div>}

            <div className="mac-form-group">
              <div className="mac-form-row">
                <label className="mac-form-label mac-form-label--wide" htmlFor="pwd-current">当前密码</label>
                <input
                  id="pwd-current"
                  type="password"
                  className="mac-form-input"
                  autoComplete="current-password"
                  autoFocus
                  disabled={saving}
                  value={currentPassword}
                  onChange={(e) => setCurrentPassword(e.target.value)}
                  placeholder="请输入当前密码"
                />
              </div>
              <div className="mac-form-row">
                <label className="mac-form-label mac-form-label--wide" htmlFor="pwd-new">新密码</label>
                <input
                  id="pwd-new"
                  type="password"
                  className="mac-form-input"
                  autoComplete="new-password"
                  disabled={saving}
                  value={newPassword}
                  onChange={(e) => setNewPassword(e.target.value)}
                  placeholder="8–128 位字符，不可纯空格"
                />
              </div>
              <div className="mac-form-row">
                <label className="mac-form-label mac-form-label--wide" htmlFor="pwd-confirm">确认新密码</label>
                <input
                  id="pwd-confirm"
                  type="password"
                  className="mac-form-input"
                  autoComplete="new-password"
                  disabled={saving}
                  value={confirmPassword}
                  onChange={(e) => setConfirmPassword(e.target.value)}
                  placeholder="请再次输入新密码"
                />
              </div>
            </div>
          </div>

          <div className="mac-settings-bar mac-settings-bar--docked">
            <button type="button" className="mac-btn" disabled={saving} onClick={onClose}>取消</button>
            <button type="submit" className="mac-btn mac-btn--primary" disabled={saving}>
              {saving ? '保存中…' : '确认修改密码'}
            </button>
          </div>
        </form>
      </div>
    </div>
  );
}
