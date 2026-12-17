import React, { useEffect, useState } from 'react';
import { api, ApiError, type PublicWebUser } from '../api';
import { IconMoon, IconRefresh, IconSprout, IconSun } from './Icons';
import { SegmentedControl } from './MacControls';

export const USERNAME_RE = /^[a-zA-Z0-9_-]{3,32}$/;

export function validateUsername(raw: string): string | null {
  const v = raw.trim();
  if (!v) return '请输入用户名';
  if (!USERNAME_RE.test(v)) return '用户名须为 3–32 位字母、数字、下划线或短横线';
  return null;
}

export function validatePassword(pwd: string, label = '密码'): string | null {
  if (!pwd || pwd.trim().length === 0) return `${label}不能为空或纯空格`;
  if (pwd.length < 8 || pwd.length > 128) return `${label}长度须为 8–128 位`;
  if (new TextEncoder().encode(pwd).length > 512) return `${label}字节长度不能超过 512 字节`;
  return null;
}

export function formatAuthError(err: unknown): string {
  const e = err instanceof ApiError
    ? err
    : (err && typeof err === 'object' ? (err as { code?: string; status?: number; retryAfterSec?: number; message?: string }) : null);
  const code = e?.code;
  if (code === 'INVALID_CREDENTIALS') return '用户名或密码错误';
  if (code === 'USER_DISABLED') return '该账号已被管理员禁用，请联系管理员';
  if (code === 'SETUP_COMPLETE') return '站点管理员已完成初始化，请直接登录';
  if (code === 'SETUP_REQUIRED') return '站点尚未初始化管理员，请先创建管理员账号';
  if (code === 'USERNAME_TAKEN') return '该用户名已被占用，请更换其他用户名';
  if (code === 'REGISTRATION_DISABLED') return '当前站点已关闭自助注册，请联系管理员';
  if (code === 'INVALID_CURRENT_PASSWORD') return '当前密码不正确';
  if (code === 'SELF_LOCKOUT_FORBIDDEN') return '不能禁用或降级当前登录的管理员账号';
  if (code === 'LAST_ADMIN_PROTECTED') return '站内至少需保留一名启用状态的管理员';
  if (code === 'SETUP_TOKEN_INVALID' || code === 'INVALID_SETUP_TOKEN') return '初始化令牌无效，请检查后重试';
  if (code === 'RATE_LIMITED' || e?.status === 429) {
    if (typeof e?.retryAfterSec === 'number' && e.retryAfterSec > 0) {
      return `请求过于频繁，请 ${e.retryAfterSec} 秒后再试`;
    }
    return e?.message || '请求过于频繁，请稍后再试';
  }
  if (err instanceof Error && err.message) return err.message;
  return '请求失败，请稍后重试';
}

export interface AuthGateViewProps {
  phase: 'loading' | 'setup' | 'auth';
  allowRegistration: boolean;
  setupTokenRequired: boolean;
  bootstrapError: string;
  notice: string;
  isDark: boolean;
  onToggleTheme: () => void;
  onRetryBootstrap: () => void;
  onRefreshStatus: () => Promise<void>;
  onRegistrationDisabled: () => void;
  onAuthenticated: (user: PublicWebUser, opts?: { allowRegistration?: boolean }) => void;
}

type AuthMode = 'login' | 'register';

export function AuthGateView({
  phase,
  allowRegistration,
  setupTokenRequired,
  bootstrapError,
  notice,
  isDark,
  onToggleTheme,
  onRetryBootstrap,
  onRefreshStatus,
  onRegistrationDisabled,
  onAuthenticated,
}: AuthGateViewProps) {
  const [mode, setMode] = useState<AuthMode>('login');
  const [username, setUsername] = useState('');
  const [password, setPassword] = useState('');
  const [confirmPassword, setConfirmPassword] = useState('');
  const [setupToken, setSetupToken] = useState('');
  const [rememberMe, setRememberMe] = useState(false);
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState('');

  useEffect(() => {
    if (!allowRegistration && mode === 'register') {
      setMode('login');
    }
  }, [allowRegistration, mode]);

  const switchMode = (next: string) => {
    setMode(next as AuthMode);
    setError('');
    setPassword('');
    setConfirmPassword('');
  };

  const handleSetupSubmit = async (e: React.FormEvent<HTMLFormElement>) => {
    e.preventDefault();
    const uErr = validateUsername(username);
    if (uErr) { setError(uErr); return; }
    const pErr = validatePassword(password, '管理员密码');
    if (pErr) { setError(pErr); return; }
    if (password !== confirmPassword) { setError('两次输入的密码不一致'); return; }
    if (setupTokenRequired && !setupToken.trim()) { setError('请输入初始化令牌'); return; }

    setError('');
    setBusy(true);
    try {
      const payload: { username: string; password: string; setupToken?: string; rememberMe?: boolean } = {
        username: username.trim(),
        password,
        rememberMe,
      };
      if (setupTokenRequired) payload.setupToken = setupToken.trim();
      const res = await api.authSetup(payload);
      onAuthenticated(res.user, { allowRegistration: res.allowRegistration });
    } catch (err) {
      const msg = formatAuthError(err);
      setError(msg);
      if (err instanceof ApiError && (err.code === 'SETUP_COMPLETE' || err.status === 409)) {
        await onRefreshStatus();
      }
    } finally {
      setBusy(false);
    }
  };

  const handleLoginSubmit = async (e: React.FormEvent<HTMLFormElement>) => {
    e.preventDefault();
    const trimmed = username.trim();
    if (!trimmed) { setError('请输入用户名'); return; }
    if (!password) { setError('请输入密码'); return; }

    setError('');
    setBusy(true);
    try {
      const res = await api.authLogin({ username: trimmed, password, rememberMe });
      onAuthenticated(res.user, { allowRegistration: res.allowRegistration });
    } catch (err) {
      setError(formatAuthError(err));
      if (err instanceof ApiError && err.code === 'SETUP_REQUIRED') {
        await onRefreshStatus();
      }
    } finally {
      setBusy(false);
    }
  };

  const handleRegisterSubmit = async (e: React.FormEvent<HTMLFormElement>) => {
    e.preventDefault();
    const uErr = validateUsername(username);
    if (uErr) { setError(uErr); return; }
    const pErr = validatePassword(password, '密码');
    if (pErr) { setError(pErr); return; }
    if (password !== confirmPassword) { setError('两次输入的密码不一致'); return; }

    setError('');
    setBusy(true);
    try {
      const res = await api.authRegister({ username: username.trim(), password, rememberMe });
      onAuthenticated(res.user, { allowRegistration: res.allowRegistration });
    } catch (err) {
      setError(formatAuthError(err));
      if (err instanceof ApiError) {
        if (err.code === 'REGISTRATION_DISABLED' || err.status === 403) {
          onRegistrationDisabled();
          setMode('login');
        } else if (err.code === 'SETUP_REQUIRED') {
          await onRefreshStatus();
        }
      }
    } finally {
      setBusy(false);
    }
  };

  return (
    <div className="mac-auth-gate">
      <button
        type="button"
        className="mac-btn mac-btn--ghost mac-btn--icon mac-auth-theme-btn"
        onClick={onToggleTheme}
        title={isDark ? '切换为亮色外观' : '切换为暗色外观'}
        aria-label={isDark ? '切换为亮色外观' : '切换为暗色外观'}
      >
        {isDark ? <IconSun size={15} /> : <IconMoon size={15} />}
      </button>

      <div className="mac-login-stage">
        <div className="mac-login-sheet">
          {phase === 'loading' ? (
            <>
              <div className="mac-login-hero">
                <div className="mac-app-emblem">
                  <IconSprout size={28} />
                </div>
                <h2>QQ农牧助手</h2>
                <p>{bootstrapError ? '无法连接控制台服务' : '正在检查站点登录状态…'}</p>
              </div>
              {bootstrapError && (
                <>
                  <div className="mac-notice mac-notice--danger" role="alert">
                    {bootstrapError}
                  </div>
                  <button
                    type="button"
                    className="mac-btn mac-btn--primary mac-btn--lg"
                    style={{ width: '100%' }}
                    onClick={onRetryBootstrap}
                  >
                    <IconRefresh size={13} />
                    <span>重新检测</span>
                  </button>
                </>
              )}
            </>
          ) : phase === 'setup' ? (
            <>
              <div className="mac-login-hero">
                <div className="mac-app-emblem">
                  <IconSprout size={28} />
                </div>
                <h2>初始化站点管理员</h2>
                <p>当前站点尚未配置管理员，请创建首个管理员账号后进入挂机控制台</p>
              </div>

              {error && (
                <div className="mac-notice mac-notice--danger" role="alert">
                  {error}
                </div>
              )}

              <form onSubmit={(e) => void handleSetupSubmit(e)} className="mac-auth-form">
                <div className="mac-form-group">
                  <div className="mac-form-row">
                    <label className="mac-form-label mac-form-label--wide" htmlFor="setup-username">用户名</label>
                    <input
                      id="setup-username"
                      className="mac-form-input"
                      autoComplete="username"
                      autoFocus
                      disabled={busy}
                      value={username}
                      onChange={(e) => setUsername(e.target.value)}
                      placeholder="3–32 位字母、数字、_ 或 -"
                    />
                  </div>
                  <div className="mac-form-row">
                    <label className="mac-form-label mac-form-label--wide" htmlFor="setup-password">管理员密码</label>
                    <input
                      id="setup-password"
                      type="password"
                      className="mac-form-input"
                      autoComplete="new-password"
                      disabled={busy}
                      value={password}
                      onChange={(e) => setPassword(e.target.value)}
                      placeholder="8–128 位字符，不可纯空格"
                    />
                  </div>
                  <div className="mac-form-row">
                    <label className="mac-form-label mac-form-label--wide" htmlFor="setup-confirm">确认密码</label>
                    <input
                      id="setup-confirm"
                      type="password"
                      className="mac-form-input"
                      autoComplete="new-password"
                      disabled={busy}
                      value={confirmPassword}
                      onChange={(e) => setConfirmPassword(e.target.value)}
                      placeholder="请再次输入管理员密码"
                    />
                  </div>
                  {setupTokenRequired && (
                    <div className="mac-form-row">
                      <label className="mac-form-label mac-form-label--wide" htmlFor="setup-token">初始化令牌</label>
                      <input
                        id="setup-token"
                        type="password"
                        className="mac-form-input mono"
                        autoComplete="off"
                        disabled={busy}
                        value={setupToken}
                        onChange={(e) => setSetupToken(e.target.value)}
                        placeholder="请输入部署配置的初始化令牌"
                      />
                    </div>
                  )}
                </div>

                <label className="mac-check mac-auth-check">
                  <input
                    type="checkbox"
                    className="mac-checkbox"
                    checked={rememberMe}
                    disabled={busy}
                    onChange={(e) => setRememberMe(e.target.checked)}
                  />
                  <span>记住登录（30 天免登，未勾选默认保持 7 天）</span>
                </label>

                <button
                  type="submit"
                  className="mac-btn mac-btn--primary mac-btn--lg"
                  style={{ width: '100%' }}
                  disabled={busy}
                >
                  {busy ? '正在初始化…' : '创建管理员并进入控制台'}
                </button>
              </form>
            </>
          ) : (
            <>
              <div className="mac-login-hero">
                <div className="mac-app-emblem">
                  <IconSprout size={28} />
                </div>
                <h2>{mode === 'register' ? '注册站点账号' : '站点登录'}</h2>
                <p>登录后管理你名下的 QQ 挂机账号，多用户数据与日志完全隔离</p>
              </div>

              {allowRegistration && (
                <div style={{ display: 'flex', justifyContent: 'center' }}>
                  <SegmentedControl
                    ariaLabel="站点认证方式"
                    size="lg"
                    value={mode}
                    onChange={switchMode}
                    options={[
                      { value: 'login', label: '登录' },
                      { value: 'register', label: '注册账号' },
                    ]}
                  />
                </div>
              )}

              {notice && !error && (
                <div className="mac-notice" role="status">
                  {notice}
                </div>
              )}

              {error && (
                <div className="mac-notice mac-notice--danger" role="alert">
                  {error}
                </div>
              )}

              {mode === 'login' ? (
                <form onSubmit={(e) => void handleLoginSubmit(e)} className="mac-auth-form">
                  <div className="mac-form-group">
                    <div className="mac-form-row">
                      <label className="mac-form-label mac-form-label--wide" htmlFor="auth-username">用户名</label>
                      <input
                        id="auth-username"
                        className="mac-form-input"
                        autoComplete="username"
                        autoFocus
                        disabled={busy}
                        value={username}
                        onChange={(e) => setUsername(e.target.value)}
                        placeholder="请输入站点用户名"
                      />
                    </div>
                    <div className="mac-form-row">
                      <label className="mac-form-label mac-form-label--wide" htmlFor="auth-password">密码</label>
                      <input
                        id="auth-password"
                        type="password"
                        className="mac-form-input"
                        autoComplete="current-password"
                        disabled={busy}
                        value={password}
                        onChange={(e) => setPassword(e.target.value)}
                        placeholder="请输入站点密码"
                      />
                    </div>
                  </div>

                  <label className="mac-check mac-auth-check">
                    <input
                      type="checkbox"
                      className="mac-checkbox"
                      checked={rememberMe}
                      disabled={busy}
                      onChange={(e) => setRememberMe(e.target.checked)}
                    />
                    <span>记住登录（30 天免登，未勾选默认保持 7 天）</span>
                  </label>

                  <button
                    type="submit"
                    className="mac-btn mac-btn--primary mac-btn--lg"
                    style={{ width: '100%' }}
                    disabled={busy}
                  >
                    {busy ? '正在登录…' : '登录控制台'}
                  </button>

                  {!allowRegistration && (
                    <div className="mac-auth-hint">当前站点已关闭自助注册，请联系管理员开通账号</div>
                  )}
                </form>
              ) : (
                <form onSubmit={(e) => void handleRegisterSubmit(e)} className="mac-auth-form">
                  <div className="mac-form-group">
                    <div className="mac-form-row">
                      <label className="mac-form-label mac-form-label--wide" htmlFor="reg-username">用户名</label>
                      <input
                        id="reg-username"
                        className="mac-form-input"
                        autoComplete="username"
                        autoFocus
                        disabled={busy}
                        value={username}
                        onChange={(e) => setUsername(e.target.value)}
                        placeholder="3–32 位字母、数字、_ 或 -"
                      />
                    </div>
                    <div className="mac-form-row">
                      <label className="mac-form-label mac-form-label--wide" htmlFor="reg-password">密码</label>
                      <input
                        id="reg-password"
                        type="password"
                        className="mac-form-input"
                        autoComplete="new-password"
                        disabled={busy}
                        value={password}
                        onChange={(e) => setPassword(e.target.value)}
                        placeholder="8–128 位字符，不可纯空格"
                      />
                    </div>
                    <div className="mac-form-row">
                      <label className="mac-form-label mac-form-label--wide" htmlFor="reg-confirm">确认密码</label>
                      <input
                        id="reg-confirm"
                        type="password"
                        className="mac-form-input"
                        autoComplete="new-password"
                        disabled={busy}
                        value={confirmPassword}
                        onChange={(e) => setConfirmPassword(e.target.value)}
                        placeholder="请再次输入密码"
                      />
                    </div>
                  </div>

                  <label className="mac-check mac-auth-check">
                    <input
                      type="checkbox"
                      className="mac-checkbox"
                      checked={rememberMe}
                      disabled={busy}
                      onChange={(e) => setRememberMe(e.target.checked)}
                    />
                    <span>记住登录（30 天免登，未勾选默认保持 7 天）</span>
                  </label>

                  <button
                    type="submit"
                    className="mac-btn mac-btn--primary mac-btn--lg"
                    style={{ width: '100%' }}
                    disabled={busy}
                  >
                    {busy ? '正在注册…' : '注册并进入控制台'}
                  </button>
                </form>
              )}
            </>
          )}
        </div>
      </div>
    </div>
  );
}
