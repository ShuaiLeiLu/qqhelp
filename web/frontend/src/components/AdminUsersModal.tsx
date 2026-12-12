import React, { useCallback, useEffect, useId, useState } from 'react';
import { api, ApiError, type AdminUserRow, type PublicWebUser } from '../api';
import { formatAuthError, validatePassword } from './AuthGateView';
import { IconRefresh, IconShield, IconX } from './Icons';
import { MacSwitch } from './MacControls';

interface AdminUsersModalProps {
  open: boolean;
  currentUser: PublicWebUser;
  allowRegistration: boolean;
  onAllowRegistrationChange: (next: boolean) => void;
  onClose: () => void;
}

function formatDateTime(ts: number | null | undefined): string {
  if (ts == null || !Number.isFinite(ts) || ts <= 0) return '—';
  const ms = ts < 1e12 ? ts * 1000 : ts;
  const d = new Date(ms);
  if (Number.isNaN(d.getTime())) return '—';
  return d.toLocaleString('zh-CN', { hour12: false });
}

export function AdminUsersModal({
  open,
  currentUser,
  allowRegistration,
  onAllowRegistrationChange,
  onClose,
}: AdminUsersModalProps) {
  const [users, setUsers] = useState<AdminUserRow[]>([]);
  const [nextAfter, setNextAfter] = useState<number | null>(null);
  const [regEnabled, setRegEnabled] = useState(allowRegistration);
  const [loading, setLoading] = useState(false);
  const [savingSettings, setSavingSettings] = useState(false);
  const [busyUserId, setBusyUserId] = useState<number | null>(null);
  const [resetTarget, setResetTarget] = useState<AdminUserRow | null>(null);
  const [resetPwd, setResetPwd] = useState('');
  const [error, setError] = useState('');
  const [notice, setNotice] = useState('');
  const [forbidden, setForbidden] = useState(false);
  const titleId = useId();

  useEffect(() => {
    setRegEnabled(allowRegistration);
  }, [allowRegistration]);

  const loadUsers = useCallback(async (appendAfter?: number) => {
    setLoading(true);
    if (appendAfter === undefined) setError('');
    try {
      const res = await api.adminUsers(appendAfter);
      setForbidden(false);
      setUsers((prev) => (appendAfter !== undefined ? [...prev, ...res.users] : res.users));
      setNextAfter(res.nextAfter);
      setRegEnabled(res.allowRegistration);
      onAllowRegistrationChange(res.allowRegistration);
    } catch (err) {
      if (err instanceof ApiError && err.status === 403) {
        setForbidden(true);
        setError('当前账号无管理员权限，无法访问用户管理');
      } else {
        setError(formatAuthError(err));
      }
    } finally {
      setLoading(false);
    }
  }, [onAllowRegistrationChange]);

  useEffect(() => {
    if (!open) return;
    setNotice('');
    setError('');
    setForbidden(false);
    setResetTarget(null);
    setResetPwd('');
    void loadUsers();
  }, [open, loadUsers]);

  useEffect(() => {
    if (!open) return;
    const onKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape') onClose();
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [open, onClose]);

  if (!open) return null;

  const handleToggleRegistration = async (next: boolean) => {
    setSavingSettings(true);
    setError('');
    setNotice('');
    try {
      const res = await api.adminSaveSettings(next);
      setRegEnabled(res.allowRegistration);
      onAllowRegistrationChange(res.allowRegistration);
      setNotice(res.allowRegistration ? '已开启自助注册' : '已关闭自助注册');
    } catch (err) {
      if (err instanceof ApiError && err.status === 403) setForbidden(true);
      setError(formatAuthError(err));
    } finally {
      setSavingSettings(false);
    }
  };

  const handleToggleDisabled = async (target: AdminUserRow) => {
    setBusyUserId(target.id);
    setError('');
    setNotice('');
    try {
      const nextDisabled = !target.disabled;
      const res = await api.adminUpdateUser(target.id, { disabled: nextDisabled });
      setUsers((prev) => prev.map((u) => (
        u.id === target.id
          ? { ...u, ...res.user, accountCount: typeof res.user.accountCount === 'number' ? res.user.accountCount : u.accountCount }
          : u
      )));
      setNotice(
        nextDisabled
          ? `已禁用用户「${target.username}」，其网站会话已吊销且名下挂机已停止`
          : `已重新启用用户「${target.username}」`,
      );
    } catch (err) {
      if (err instanceof ApiError && err.status === 403) setForbidden(true);
      setError(formatAuthError(err));
    } finally {
      setBusyUserId(null);
    }
  };

  const handleResetPasswordSubmit = async (e: React.FormEvent<HTMLFormElement>) => {
    e.preventDefault();
    if (!resetTarget) return;
    const pErr = validatePassword(resetPwd, '新密码');
    if (pErr) {
      setError(pErr);
      return;
    }
    setBusyUserId(resetTarget.id);
    setError('');
    setNotice('');
    try {
      await api.adminResetPassword(resetTarget.id, resetPwd);
      setNotice(`已重置用户「${resetTarget.username}」的密码，其旧登录会话已全部失效`);
      setResetTarget(null);
      setResetPwd('');
    } catch (err) {
      if (err instanceof ApiError && err.status === 403) setForbidden(true);
      setError(formatAuthError(err));
    } finally {
      setBusyUserId(null);
    }
  };

  const enabledCount = users.filter((u) => !u.disabled).length;
  const totalAccounts = users.reduce((sum, u) => sum + (u.accountCount || 0), 0);

  return (
    <div
      className="mac-modal-backdrop"
      role="dialog"
      aria-modal="true"
      aria-labelledby={titleId}
      onClick={(e) => {
        if (e.target === e.currentTarget) onClose();
      }}
    >
      <div className="mac-modal mac-modal--lg">
        <div className="mac-modal-header">
          <div className="mac-modal-title-group">
            <span className="mac-modal-icon">
              <IconShield size={15} />
            </span>
            <div>
              <div id={titleId} className="mac-modal-title">站点用户管理</div>
              <div className="mac-modal-subtitle">管理站点成员权限、启停状态、重置密码与自助注册开关（用户间 QQ 数据严格隔离）</div>
            </div>
          </div>
          <button
            type="button"
            className="mac-btn mac-btn--ghost mac-btn--icon"
            aria-label="关闭用户管理弹窗"
            onClick={onClose}
          >
            <IconX size={16} />
          </button>
        </div>

        <div className="mac-modal-body">
          {error && <div className="mac-notice mac-notice--danger" role="alert">{error}</div>}
          {notice && <div className="mac-notice mac-notice--success" role="status">{notice}</div>}

          {!forbidden && (
            <>
              <div className="mac-settings-card">
                <div className="mac-setting-row">
                  <div className="mac-setting-info">
                    <span className="mac-setting-title">开放自助注册</span>
                    <span className="mac-setting-desc">开启后访客可在站点登录页自助注册普通成员账号并独立托管 QQ</span>
                  </div>
                  <div className="mac-setting-ctrl">
                    <MacSwitch
                      checked={regEnabled}
                      disabled={savingSettings}
                      onChange={(next) => void handleToggleRegistration(next)}
                      variant="green"
                      ariaLabel="开放自助注册"
                    />
                  </div>
                </div>
              </div>

              <div className="mac-admin-toolbar">
                <div className="mac-admin-summary">
                  共 {users.length} 位用户 · 启用 {enabledCount} 位 · 托管 QQ 总数 {totalAccounts} 个
                </div>
                <button
                  type="button"
                  className="mac-btn mac-btn--sm"
                  disabled={loading}
                  onClick={() => void loadUsers()}
                >
                  <IconRefresh size={12} />
                  <span>{loading ? '刷新中…' : '刷新列表'}</span>
                </button>
              </div>

              {resetTarget && (
                <form className="mac-reset-bar" onSubmit={(e) => void handleResetPasswordSubmit(e)}>
                  <div className="mac-reset-bar-title">
                    重置用户 <strong>{resetTarget.username}</strong> 的登录密码
                  </div>
                  <div className="mac-reset-bar-fields">
                    <input
                      type="password"
                      className="mac-input"
                      aria-label={`为 ${resetTarget.username} 输入新密码`}
                      placeholder="输入 8–128 位新密码"
                      autoFocus
                      disabled={busyUserId === resetTarget.id}
                      value={resetPwd}
                      onChange={(e) => setResetPwd(e.target.value)}
                    />
                    <button
                      type="submit"
                      className="mac-btn mac-btn--primary mac-btn--sm"
                      disabled={busyUserId === resetTarget.id}
                    >
                      {busyUserId === resetTarget.id ? '重置中…' : '确认重置'}
                    </button>
                    <button
                      type="button"
                      className="mac-btn mac-btn--sm"
                      disabled={busyUserId === resetTarget.id}
                      onClick={() => {
                        setResetTarget(null);
                        setResetPwd('');
                      }}
                    >
                      取消
                    </button>
                  </div>
                </form>
              )}

              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" aria-label="站点用户列表">
                  <thead>
                    <tr>
                      <th>用户名</th>
                      <th>角色</th>
                      <th>名下 QQ 数</th>
                      <th>状态</th>
                      <th>创建时间</th>
                      <th>最近登录</th>
                      <th style={{ textAlign: 'right' }}>操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {users.length === 0 ? (
                      <tr>
                        <td colSpan={7} style={{ textAlign: 'center', color: 'var(--text-tertiary)', padding: 18 }}>
                          {loading ? '正在加载用户列表…' : '暂无用户记录'}
                        </td>
                      </tr>
                    ) : (
                      users.map((u) => {
                        const isSelf = u.id === currentUser.id;
                        const isBusy = busyUserId === u.id;
                        return (
                          <tr key={u.id}>
                            <td>
                              <span className="mac-admin-username">{u.username}</span>
                              {isSelf && <span className="mac-role-badge mac-role-badge--self">当前</span>}
                            </td>
                            <td>
                              <span className={`mac-role-badge ${u.role === 'admin' ? 'mac-role-badge--admin' : ''}`}>
                                {u.role === 'admin' ? '管理员' : '成员'}
                              </span>
                            </td>
                            <td className="tabular">{u.accountCount}</td>
                            <td>
                              <span className={`mac-user-status ${u.disabled ? 'is-disabled' : 'is-active'}`}>
                                <span className="mac-pill-dot" />
                                <span>{u.disabled ? '已禁用' : '正常'}</span>
                              </span>
                            </td>
                            <td className="tabular">{formatDateTime(u.createdAt)}</td>
                            <td className="tabular">{formatDateTime(u.lastLoginAt)}</td>
                            <td style={{ textAlign: 'right', whiteSpace: 'nowrap' }}>
                              <div style={{ display: 'inline-flex', gap: 6 }}>
                                <button
                                  type="button"
                                  className="mac-btn mac-btn--sm"
                                  disabled={isBusy}
                                  onClick={() => {
                                    setResetTarget(u);
                                    setResetPwd('');
                                    setError('');
                                  }}
                                >
                                  重置密码
                                </button>
                                <button
                                  type="button"
                                  className={`mac-btn mac-btn--sm ${u.disabled ? 'mac-btn--success' : 'mac-btn--danger'}`}
                                  disabled={isSelf || isBusy}
                                  title={isSelf ? '不能禁用当前登录的管理员账号' : undefined}
                                  onClick={() => void handleToggleDisabled(u)}
                                >
                                  {u.disabled ? '启用' : '禁用'}
                                </button>
                              </div>
                            </td>
                          </tr>
                        );
                      })
                    )}
                  </tbody>
                </table>
              </div>

              {nextAfter != null && (
                <div style={{ display: 'flex', justifyContent: 'center' }}>
                  <button
                    type="button"
                    className="mac-btn mac-btn--sm"
                    disabled={loading}
                    onClick={() => void loadUsers(nextAfter)}
                  >
                    {loading ? '加载中…' : '加载更多用户'}
                  </button>
                </div>
              )}
            </>
          )}
        </div>

        <div className="mac-settings-bar mac-settings-bar--docked">
          <div style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>
            禁用用户将立即吊销其会话并停止其名下 QQ 挂机任务（数据保留）
          </div>
          <button type="button" className="mac-btn" onClick={onClose}>关闭</button>
        </div>
      </div>
    </div>
  );
}
