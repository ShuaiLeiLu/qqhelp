import React, { useEffect, useRef, useState } from 'react';
import { api, type Account } from '../api';
import { IconKey, IconQr, IconRefresh, IconSprout } from './Icons';
import { SegmentedControl } from './MacControls';

interface LoginViewProps {
  accounts: Account[];
  onResume: (a: Account) => void;
  onDone: (acc: Account) => void;
}

export function LoginView({ accounts, onResume, onDone }: LoginViewProps) {
  const [qq, setQq] = useState('');
  const [pw, setPw] = useState('');
  const [vc, setVc] = useState('');
  const [remember, setRemember] = useState(true);
  const [autoWork, setAutoWork] = useState(true);
  const [nc, setNc] = useState(true);
  const [mc, setMc] = useState(true);
  const [msg, setMsg] = useState('');
  const [busy, setBusy] = useState(false);
  const [mode, setMode] = useState<'normal' | 'qr'>('normal');
  const [qr, setQr] = useState<{ token: string; qrImage: string; ptqrtoken: string } | null>(null);
  const [showCap, setShowCap] = useState(false);

  const pollRef = useRef<number | null>(null);
  const stopPoll = () => {
    if (pollRef.current !== null) {
      window.clearInterval(pollRef.current);
      pollRef.current = null;
    }
  };

  useEffect(() => () => stopPoll(), []);

  const submit = async (e?: React.FormEvent) => {
    e?.preventDefault();
    setBusy(true);
    setMsg('');
    try {
      const r = await api.login(qq, pw, vc, remember);
      if (r.login.ok) onDone(r.account);
      else setMsg(r.login.message + (r.login.needCaptcha ? '（填验证码重试）' : ''));
    } catch (err) {
      setMsg(String(err));
    } finally {
      setBusy(false);
    }
  };

  const startQr = async () => {
    stopPoll();
    setMode('qr');
    setMsg('');
    setQr(null);
    try {
      const r = await api.qrStart();
      setQr(r);
      if (!r.token) {
        setMsg(r.message ?? '二维码获取失败，请重试');
        return;
      }
      pollRef.current = window.setInterval(async () => {
        try {
          const p = await api.qrPoll(r.token, r.ptqrtoken, qq);
          if (p.account) {
            stopPoll();
            onDone(p.account);
          } else {
            setMsg(p.login.message);
          }
        } catch (err) {
          setMsg(String(err));
        }
      }, 3000);
    } catch (err) {
      setMsg(String(err));
    }
  };

  const handleModeChange = (next: 'normal' | 'qr') => {
    if (next === 'qr') {
      void startQr();
    } else {
      stopPoll();
      setMode('normal');
      setMsg('');
    }
  };

  return (
    <div className="mac-login-stage">
      <div className="mac-login-sheet">
        <div className="mac-login-hero">
          <div className="mac-app-emblem">
            <IconSprout size={28} />
          </div>
          <h2>登录 QQ 农牧助手</h2>
          <p>支持账密登录、手机 QQ 扫码以及已授权账号免密恢复</p>
        </div>

        <div style={{ display: 'flex', justifyContent: 'center' }}>
          <SegmentedControl
            size="lg"
            value={mode}
            onChange={handleModeChange}
            options={[
              { value: 'normal', label: '普通登录', icon: <IconKey size={14} /> },
              { value: 'qr', label: '扫码登录', icon: <IconQr size={14} /> },
            ]}
          />
        </div>

        {mode === 'normal' ? (
          <form onSubmit={submit} style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
            <div className="mac-form-group">
              <div className="mac-form-row">
                <label className="mac-form-label" htmlFor="login-qq">QQ号码</label>
                <input
                  id="login-qq"
                  className="mac-form-input mono"
                  value={qq}
                  onChange={(e) => setQq(e.target.value)}
                  placeholder="请输入 QQ 号码"
                  autoComplete="username"
                />
              </div>
              <div className="mac-form-row">
                <label className="mac-form-label" htmlFor="login-pw">QQ密码</label>
                <input
                  id="login-pw"
                  type="password"
                  className="mac-form-input"
                  value={pw}
                  onChange={(e) => setPw(e.target.value)}
                  placeholder="请输入密码"
                  autoComplete="current-password"
                />
                <label className="mac-check" style={{ fontSize: 12 }}>
                  <input
                    type="checkbox"
                    checked={remember}
                    onChange={(e) => setRemember(e.target.checked)}
                  />
                  <span>记住</span>
                </label>
              </div>
              <div className="mac-form-row">
                <label className="mac-form-label" htmlFor="login-vc">验证码</label>
                <input
                  id="login-vc"
                  className="mac-form-input mono"
                  value={vc}
                  onChange={(e) => setVc(e.target.value)}
                  placeholder="需要时填写验证码…"
                />
                <button
                  type="button"
                  className={`mac-btn mac-btn--sm ${showCap ? 'mac-btn--primary' : ''}`}
                  onClick={() => setShowCap((s) => !s)}
                >
                  网页读取
                </button>
              </div>
            </div>

            {showCap && (
              <iframe
                className="mac-capframe"
                title="验证码"
                src="https://xui.ptlogin2.qq.com/cgi-bin/xlogin?appid=549000912&pt_3rd_aid=0&style=20&solo=tt_url%3Dhttps%253A%252F%252Fqzs.qzone.qq.com%252Fqzone%252Fv5%252Floginsucc.html%253Fpara%253Dizone"
              />
            )}

            <div className="mac-notice" style={{ fontSize: 12, lineHeight: 1.5 }}>
              <span>扫码登录已升级【不掉线】，授权后的账号将显示在列表中，无需每次扫码，选中列表即可直接登录。</span>
            </div>

            <div style={{ display: 'flex', alignItems: 'center', gap: 14, flexWrap: 'wrap', padding: '0 2px' }}>
              <label className="mac-check">
                <input type="checkbox" checked={autoWork} onChange={(e) => setAutoWork(e.target.checked)} />
                <span>登录后自动工作</span>
              </label>
              <label className="mac-check">
                <input type="checkbox" checked={nc} onChange={(e) => setNc(e.target.checked)} />
                <span>农场</span>
              </label>
              <label className="mac-check">
                <input type="checkbox" checked={mc} onChange={(e) => setMc(e.target.checked)} />
                <span>牧场</span>
              </label>
            </div>

            {msg && <div className="mac-notice mac-notice--danger">{msg}</div>}

            <button type="submit" disabled={busy} className="mac-btn mac-btn--primary mac-btn--lg" style={{ width: '100%' }}>
              {busy ? '登录中…' : '登录'}
            </button>
          </form>
        ) : (
          <div className="mac-qr-box">
            {qr?.qrImage ? (
              <img className="mac-qr-img" src={qr.qrImage} alt="QQ 登录二维码" />
            ) : (
              <div
                className="mac-qr-img"
                style={{
                  display: 'flex',
                  alignItems: 'center',
                  justifyContent: 'center',
                  color: 'var(--text-tertiary)',
                  fontSize: 12,
                }}
              >
                二维码读取中…
              </div>
            )}
            <div style={{ textAlign: 'center' }}>
              <div style={{ fontWeight: 550, fontSize: 13 }}>请用手机 QQ 扫描二维码</div>
              <div style={{ fontSize: 12, color: 'var(--text-tertiary)', marginTop: 2 }}>
                {msg || '扫码并在手机上确认后将自动进入主面板'}
              </div>
            </div>
            <button type="button" className="mac-btn mac-btn--sm" onClick={() => void startQr()}>
              <IconRefresh size={12} />
              <span>刷新二维码</span>
            </button>
          </div>
        )}

        {accounts.length > 0 && (
          <div style={{ display: 'flex', flexDirection: 'column', gap: 6, marginTop: 2 }}>
            <div style={{ fontSize: 11.5, fontWeight: 600, color: 'var(--text-tertiary)', paddingLeft: 2 }}>
              快速登录（已保存账号）
            </div>
            <div className="mac-quick-list">
              {accounts.map((a) => (
                <div key={a.id} className="mac-quick-row">
                  <div style={{ minWidth: 0 }}>
                    <div style={{ fontWeight: 550, fontSize: 13 }}>{a.nickname || a.qq}</div>
                    <div style={{ fontSize: 11.5, color: 'var(--text-tertiary)' }}>
                      {a.qq} · {a.stateText}
                    </div>
                  </div>
                  <button
                    type="button"
                    className="mac-btn mac-btn--sm mac-btn--primary"
                    onClick={() => onResume(a)}
                  >
                    登录
                  </button>
                </div>
              ))}
            </div>
          </div>
        )}
      </div>
    </div>
  );
}
