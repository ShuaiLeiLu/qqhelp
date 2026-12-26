import React, { useEffect, useState } from 'react';
import { api, ApiError, type PublicWebUser } from '../api';
import {
  IconClock,
  IconEye,
  IconEyeOff,
  IconMoon,
  IconRefresh,
  IconShield,
  IconSprout,
  IconSun,
} from './Icons';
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

function AuthContourArt() {
  return (
    <svg
      className="mac-auth-contour"
      viewBox="0 0 640 820"
      fill="none"
      preserveAspectRatio="xMidYMid slice"
      aria-hidden="true"
    >
      <path d="M-40 610C95 560 205 645 340 595C475 545 555 460 690 485" stroke="currentColor" strokeWidth="1.2" />
      <path d="M-40 660C115 612 225 692 365 642C505 592 570 520 690 540" stroke="currentColor" strokeWidth="1.2" />
      <path d="M-40 712C135 668 248 740 390 690C532 640 595 578 690 596" stroke="currentColor" strokeWidth="1.2" />
      <path d="M-40 764C155 724 275 788 415 740C555 692 618 638 690 652" stroke="currentColor" strokeWidth="1.2" />
      <path d="M-40 165C95 190 190 115 325 142C460 169 545 92 690 112" stroke="currentColor" strokeWidth="1" strokeDasharray="4 6" />
      <path d="M-40 210C105 235 205 162 340 188C475 214 560 144 690 162" stroke="currentColor" strokeWidth="1" />
      <circle cx="520" cy="148" r="68" stroke="currentColor" strokeWidth="1" />
      <circle cx="520" cy="148" r="108" stroke="currentColor" strokeWidth="0.8" strokeDasharray="3 7" />
    </svg>
  );
}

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
  const [showPassword, setShowPassword] = useState(false);
  const [showConfirm, setShowConfirm] = useState(false);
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
    setShowPassword(false);
    setShowConfirm(false);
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
    <div className="mac-auth-gate mac-auth-page">
      <aside className="mac-auth-showcase" aria-label="QQ农牧助手介绍">
        <AuthContourArt />
        <div className="mac-auth-showcase-inner">
          <div className="mac-auth-brand">
            <div className="mac-auth-emblem">
              <IconSprout size={21} />
            </div>
            <div className="mac-auth-brand-text">
              <span className="mac-auth-brand-name">QQ农牧助手</span>
              <span className="mac-auth-brand-tag">Web 托管控制台</span>
            </div>
          </div>

          <div className="mac-auth-copy">
            <h1 className="mac-auth-headline">
              全天候服务端
              <br />
              农牧托管工作台
            </h1>
            <p className="mac-auth-lead">
              农田播种、牧场养殖、深海鱼塘与日常活动在服务端按策略持续运行，退出网页或关闭浏览器均不中断挂机。
            </p>

            <ul className="mac-auth-highlights">
              <li className="mac-auth-highlight">
                <span className="mac-auth-highlight-icon">
                  <IconShield size={16} />
                </span>
                <div className="mac-auth-highlight-body">
                  <strong>多用户与多账号严格隔离</strong>
                  <span>每位站点用户独立管理名下 QQ 挂机凭据、作物策略与历史日志。</span>
                </div>
              </li>
              <li className="mac-auth-highlight">
                <span className="mac-auth-highlight-icon">
                  <IconSprout size={16} />
                </span>
                <div className="mac-auth-highlight-body">
                  <strong>农场牧场全周期自动巡检</strong>
                  <span>覆盖普通菜地、时光农地、牧场动物、蜂巢鱼塘与互动活动中心。</span>
                </div>
              </li>
              <li className="mac-auth-highlight">
                <span className="mac-auth-highlight-icon">
                  <IconClock size={16} />
                </span>
                <div className="mac-auth-highlight-body">
                  <strong>网页会话与后台挂机解耦</strong>
                  <span>随时登录查看实时收益、调整策略，登出网页后服务端继续自动作业。</span>
                </div>
              </li>
            </ul>
          </div>

          <div className="mac-auth-showcase-foot">
            <span>服务端常驻运行</span>
            <span>亮暗双主题适配</span>
          </div>
        </div>
      </aside>

      <main className="mac-auth-panel">
        <header className="mac-auth-topbar">
          <div className="mac-auth-mobile-brand">
            <div className="mac-auth-emblem mac-auth-emblem--sm">
              <IconSprout size={17} />
            </div>
            <span className="mac-auth-brand-name">QQ农牧助手</span>
          </div>

          <button
            type="button"
            className="mac-btn mac-btn--ghost mac-auth-theme-toggle"
            onClick={onToggleTheme}
            title={isDark ? '切换为亮色外观' : '切换为暗色外观'}
            aria-label={isDark ? '切换为亮色外观' : '切换为暗色外观'}
          >
            {isDark ? <IconSun size={15} /> : <IconMoon size={15} />}
            <span>{isDark ? '亮色外观' : '暗色外观'}</span>
          </button>
        </header>

        <div className="mac-auth-panel-body">
          <div className="mac-auth-form-wrap">
            {phase === 'loading' ? (
              <div className="mac-auth-loading">
                <div className="mac-auth-header">
                  <h2>QQ农牧助手</h2>
                  <p>{bootstrapError ? '无法连接控制台服务，请检查服务状态后重试' : '正在检查站点登录状态…'}</p>
                </div>
                {bootstrapError && (
                  <>
                    <div className="mac-notice mac-notice--danger" role="alert">
                      {bootstrapError}
                    </div>
                    <button
                      type="button"
                      className="mac-btn mac-btn--primary mac-auth-submit"
                      onClick={onRetryBootstrap}
                    >
                      <IconRefresh size={14} />
                      <span>重新检测</span>
                    </button>
                  </>
                )}
              </div>
            ) : phase === 'setup' ? (
              <>
                <div className="mac-auth-header">
                  <h2>初始化站点管理员</h2>
                  <p>当前站点尚未配置管理员，请创建首个管理员账号后进入挂机控制台</p>
                </div>

                {error && (
                  <div className="mac-notice mac-notice--danger" role="alert">
                    {error}
                  </div>
                )}

                <form onSubmit={(e) => void handleSetupSubmit(e)} className="mac-auth-form">
                  <div className="mac-auth-field">
                    <label className="mac-auth-field-label" htmlFor="setup-username">用户名</label>
                    <input
                      id="setup-username"
                      className="mac-auth-input"
                      autoComplete="username"
                      autoFocus
                      disabled={busy}
                      value={username}
                      onChange={(e) => setUsername(e.target.value)}
                      placeholder="3–32 位字母、数字、_ 或 -"
                    />
                  </div>

                  <div className="mac-auth-field">
                    <label className="mac-auth-field-label" htmlFor="setup-password">管理员密码</label>
                    <div className="mac-auth-input-wrap">
                      <input
                        id="setup-password"
                        type={showPassword ? 'text' : 'password'}
                        className="mac-auth-input mac-auth-input--with-action"
                        autoComplete="new-password"
                        disabled={busy}
                        value={password}
                        onChange={(e) => setPassword(e.target.value)}
                        placeholder="8–128 位字符，不可纯空格"
                      />
                      <button
                        type="button"
                        className="mac-auth-eye-btn"
                        disabled={busy}
                        onClick={() => setShowPassword((v) => !v)}
                        aria-label={showPassword ? '隐藏密码' : '显示密码'}
                        title={showPassword ? '隐藏密码' : '显示密码'}
                      >
                        {showPassword ? <IconEyeOff size={16} /> : <IconEye size={16} />}
                      </button>
                    </div>
                  </div>

                  <div className="mac-auth-field">
                    <label className="mac-auth-field-label" htmlFor="setup-confirm">确认密码</label>
                    <div className="mac-auth-input-wrap">
                      <input
                        id="setup-confirm"
                        type={showConfirm ? 'text' : 'password'}
                        className="mac-auth-input mac-auth-input--with-action"
                        autoComplete="new-password"
                        disabled={busy}
                        value={confirmPassword}
                        onChange={(e) => setConfirmPassword(e.target.value)}
                        placeholder="请再次输入管理员密码"
                      />
                      <button
                        type="button"
                        className="mac-auth-eye-btn"
                        disabled={busy}
                        onClick={() => setShowConfirm((v) => !v)}
                        aria-label={showConfirm ? '隐藏确认密码' : '显示确认密码'}
                        title={showConfirm ? '隐藏确认密码' : '显示确认密码'}
                      >
                        {showConfirm ? <IconEyeOff size={16} /> : <IconEye size={16} />}
                      </button>
                    </div>
                  </div>

                  {setupTokenRequired && (
                    <div className="mac-auth-field">
                      <label className="mac-auth-field-label" htmlFor="setup-token">初始化令牌</label>
                      <input
                        id="setup-token"
                        type="password"
                        className="mac-auth-input mono"
                        autoComplete="off"
                        disabled={busy}
                        value={setupToken}
                        onChange={(e) => setSetupToken(e.target.value)}
                        placeholder="请输入部署配置的初始化令牌"
                      />
                    </div>
                  )}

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
                    className="mac-btn mac-btn--primary mac-auth-submit"
                    disabled={busy}
                  >
                    {busy ? '正在初始化…' : '创建管理员并进入控制台'}
                  </button>
                </form>
              </>
            ) : (
              <>
                <div className="mac-auth-header">
                  <h2>{mode === 'register' ? '注册站点账号' : '站点登录'}</h2>
                  <p>
                    {mode === 'register'
                      ? '创建你的站点控制台账号，用于管理名下 QQ 挂机任务'
                      : '登录后管理你名下的 QQ 挂机账号，多用户数据与日志完全隔离'}
                  </p>
                </div>

                {allowRegistration && (
                  <div className="mac-auth-switcher">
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
                    <div className="mac-auth-field">
                      <label className="mac-auth-field-label" htmlFor="auth-username">用户名</label>
                      <input
                        id="auth-username"
                        className="mac-auth-input"
                        autoComplete="username"
                        autoFocus
                        disabled={busy}
                        value={username}
                        onChange={(e) => setUsername(e.target.value)}
                        placeholder="请输入站点用户名"
                      />
                    </div>

                    <div className="mac-auth-field">
                      <label className="mac-auth-field-label" htmlFor="auth-password">密码</label>
                      <div className="mac-auth-input-wrap">
                        <input
                          id="auth-password"
                          type={showPassword ? 'text' : 'password'}
                          className="mac-auth-input mac-auth-input--with-action"
                          autoComplete="current-password"
                          disabled={busy}
                          value={password}
                          onChange={(e) => setPassword(e.target.value)}
                          placeholder="请输入站点密码"
                        />
                        <button
                          type="button"
                          className="mac-auth-eye-btn"
                          disabled={busy}
                          onClick={() => setShowPassword((v) => !v)}
                          aria-label={showPassword ? '隐藏密码' : '显示密码'}
                          title={showPassword ? '隐藏密码' : '显示密码'}
                        >
                          {showPassword ? <IconEyeOff size={16} /> : <IconEye size={16} />}
                        </button>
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
                      className="mac-btn mac-btn--primary mac-auth-submit"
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
                    <div className="mac-auth-field">
                      <label className="mac-auth-field-label" htmlFor="reg-username">用户名</label>
                      <input
                        id="reg-username"
                        className="mac-auth-input"
                        autoComplete="username"
                        autoFocus
                        disabled={busy}
                        value={username}
                        onChange={(e) => setUsername(e.target.value)}
                        placeholder="3–32 位字母、数字、_ 或 -"
                      />
                    </div>

                    <div className="mac-auth-field">
                      <label className="mac-auth-field-label" htmlFor="reg-password">密码</label>
                      <div className="mac-auth-input-wrap">
                        <input
                          id="reg-password"
                          type={showPassword ? 'text' : 'password'}
                          className="mac-auth-input mac-auth-input--with-action"
                          autoComplete="new-password"
                          disabled={busy}
                          value={password}
                          onChange={(e) => setPassword(e.target.value)}
                          placeholder="8–128 位字符，不可纯空格"
                        />
                        <button
                          type="button"
                          className="mac-auth-eye-btn"
                          disabled={busy}
                          onClick={() => setShowPassword((v) => !v)}
                          aria-label={showPassword ? '隐藏密码' : '显示密码'}
                          title={showPassword ? '隐藏密码' : '显示密码'}
                        >
                          {showPassword ? <IconEyeOff size={16} /> : <IconEye size={16} />}
                        </button>
                      </div>
                    </div>

                    <div className="mac-auth-field">
                      <label className="mac-auth-field-label" htmlFor="reg-confirm">确认密码</label>
                      <div className="mac-auth-input-wrap">
                        <input
                          id="reg-confirm"
                          type={showConfirm ? 'text' : 'password'}
                          className="mac-auth-input mac-auth-input--with-action"
                          autoComplete="new-password"
                          disabled={busy}
                          value={confirmPassword}
                          onChange={(e) => setConfirmPassword(e.target.value)}
                          placeholder="请再次输入密码"
                        />
                        <button
                          type="button"
                          className="mac-auth-eye-btn"
                          disabled={busy}
                          onClick={() => setShowConfirm((v) => !v)}
                          aria-label={showConfirm ? '隐藏确认密码' : '显示确认密码'}
                          title={showConfirm ? '隐藏确认密码' : '显示确认密码'}
                        >
                          {showConfirm ? <IconEyeOff size={16} /> : <IconEye size={16} />}
                        </button>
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
                      className="mac-btn mac-btn--primary mac-auth-submit"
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

        <footer className="mac-auth-panel-foot">
          <span>网站登录仅用于管理控制台，退出网页不会影响后台 QQ 挂机任务。</span>
        </footer>
      </main>
    </div>
  );
}
