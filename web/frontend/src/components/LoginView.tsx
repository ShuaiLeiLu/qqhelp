/**
 * 1:1 还原鲨鱼 Next 登录板块：
 *   - 默认主通道：QQ 互联 OAuth2 扫码授权（64-hex 不透明 sessionId + 3s 轮询 + 竞态代数保护 + 显式 cancel 释放）
 *   - 移动端支持「手机 QQ 一键授权」：解码二维码 URL，暂存 sessionId 到 localStorage，唤起 wtloginmqq3:// / wtloginmqq://，切回自动恢复轮询
 *   - 辅助通道：导入鲨鱼 Next authdata.txt 密文或 (appid, openid, token) 三元组
 *   - 快速登录：选择、双击或按 Enter 使用已保存授权，支持重新扫码和移除记录
 */
import React, { useCallback, useEffect, useRef, useState } from 'react';
import { api, type Account, type LoginOptions } from '../api';
import { IconKey, IconQr, IconRefresh, IconSprout, IconTrash } from './Icons';
import { SegmentedControl } from './MacControls';

interface LoginViewProps {
  accounts: Account[];
  prefillQq?: string;
  externalNotice?: string;
  onResume: (a: Account, options?: LoginOptions) => Promise<void>;
  onDeleteAccount: (a: Account) => void;
  onDone: (acc: Account) => void;
}

const PENDING_QR_STORAGE_KEY = 'qqhelper-pending-mobile-qr';
const PENDING_QR_MAX_AGE_MS = 3 * 60_000;
const SESSION_ID_RE = /^[0-9a-f]{64}$/i;
const DEFAULT_LOGIN_OPTIONS: LoginOptions = { loginFarm: true, loginRanch: true, autoWorkAfterLogin: true };
const LOGIN_OPTION_FIELDS = [
  ['loginFarm', '农场'],
  ['loginRanch', '牧场'],
  ['autoWorkAfterLogin', '登录后自动工作'],
] as const;

type QrUiPhase = 'loading' | 'waiting' | 'scanned' | 'expired' | 'error' | 'resuming';
type LoginMode = 'qr' | 'quick' | 'import';

interface PendingQrRecord {
  time: number;
  sessionId: string;
  loginOptions?: LoginOptions;
}

function clearPendingQr(): void {
  try { localStorage.removeItem(PENDING_QR_STORAGE_KEY); } catch { /* ignore */ }
}

function readPendingQr(): PendingQrRecord | null {
  try {
    const raw = localStorage.getItem(PENDING_QR_STORAGE_KEY);
    if (!raw) return null;
    const parsed = JSON.parse(raw) as Partial<PendingQrRecord>;
    if (
      typeof parsed.time !== 'number' ||
      Date.now() - parsed.time > PENDING_QR_MAX_AGE_MS ||
      typeof parsed.sessionId !== 'string' ||
      !SESSION_ID_RE.test(parsed.sessionId)
    ) {
      clearPendingQr();
      return null;
    }
    const candidate = parsed.loginOptions;
    const loginOptions = candidate && LOGIN_OPTION_FIELDS.every(([key]) => typeof candidate[key] === 'boolean')
      && (candidate.loginFarm || candidate.loginRanch) ? candidate : undefined;
    return { time: parsed.time, sessionId: parsed.sessionId, loginOptions };
  } catch {
    clearPendingQr();
    return null;
  }
}

/** 尝试利用浏览器内置 BarcodeDetector 解码二维码 PNG（用于手机端一键唤起手 Q） */
async function decodeQrUrlFromDataUri(dataUri: string): Promise<string | null> {
  const BD = (window as unknown as { BarcodeDetector?: new (opts: { formats: string[] }) => { detect: (src: ImageBitmap) => Promise<Array<{ rawValue?: string }>> } }).BarcodeDetector;
  if (!BD) return null;
  try {
    const res = await fetch(dataUri);
    const blob = await res.blob();
    const bitmap = await createImageBitmap(blob);
    try {
      const detector = new BD({ formats: ['qr_code'] });
      const hits = await detector.detect(bitmap);
      const val = hits[0]?.rawValue?.trim();
      return val || null;
    } finally {
      bitmap.close();
    }
  } catch {
    return null;
  }
}

export function LoginView({
  accounts,
  prefillQq = '',
  externalNotice = '',
  onResume,
  onDeleteAccount,
  onDone,
}: LoginViewProps) {
  const [mode, setMode] = useState<LoginMode>('qr');
  const [qrPhase, setQrPhase] = useState<QrUiPhase>('loading');
  const [qrImage, setQrImage] = useState('');
  const [qrTip, setQrTip] = useState('正在获取 QQ 授权二维码…');
  const [canMobileJump, setCanMobileJump] = useState(false);
  const [notice, setNotice] = useState(externalNotice);
  const [selectedAccountId, setSelectedAccountId] = useState<number>();
  const [resumingAccountId, setResumingAccountId] = useState<number>();
  const [loginEdits, setLoginEdits] = useState<Partial<LoginOptions>>({});
  const resumePending = useRef(false);
  const prefilledAccount = accounts.find(({ qq }) => qq === prefillQq);
  const selectedAccount = accounts.find(({ id }) => id === selectedAccountId)
    ?? prefilledAccount;
  const loginAccount = mode === 'quick' ? selectedAccount : prefilledAccount;
  const loginChoices = { ...(loginAccount?.loginOptions ?? DEFAULT_LOGIN_OPTIONS), ...loginEdits };
  const editedLoginOptions = Object.keys(loginEdits).length ? loginChoices : undefined;
  const canLogIn = loginChoices.loginFarm || loginChoices.loginRanch;
  const qrLogin = useRef({ canLogIn, options: editedLoginOptions });

  // 导入凭据表单（兼容鲨鱼 Next authdata.txt 或三元组）
  const [importKind, setImportKind] = useState<'authdata' | 'triple'>('authdata');
  const [authdataText, setAuthdataText] = useState('');
  const [appid, setAppid] = useState('101880988');
  const [openid, setOpenid] = useState('');
  const [token, setToken] = useState('');
  const [busy, setBusy] = useState(false);

  // 竞态代数计数 + 当前活跃 sessionId（1:1 复刻鲨鱼 Next sl / Da 机制）
  const genRef = useRef(0);
  const sessionIdRef = useRef<string | null>(null);
  const decodedQrUrlRef = useRef<string | null>(null);
  const mountedRef = useRef(true);

  useEffect(() => {
    if (externalNotice) setNotice(externalNotice);
  }, [externalNotice]);

  useEffect(() => {
    qrLogin.current = { canLogIn, options: editedLoginOptions };
  });

  const cancelSessionQuietly = useCallback((sid: string | null) => {
    if (!sid) return;
    void api.qrCancel(sid).catch(() => { /* ignore */ });
  }, []);

  const stopActiveQr = useCallback((alsoClearStorage = true) => {
    genRef.current += 1;
    const prev = sessionIdRef.current;
    sessionIdRef.current = null;
    decodedQrUrlRef.current = null;
    setCanMobileJump(false);
    if (alsoClearStorage) clearPendingQr();
    cancelSessionQuietly(prev);
  }, [cancelSessionQuietly]);

  /** 轮询循环：每 3s 检查一次扫码状态，直到成功 / 失效 / 被新一代会话替换 */
  const pollLoop = useCallback(async (sid: string, gen: number, immediate = false) => {
    let runNow = immediate;
    while (mountedRef.current && gen === genRef.current) {
      if (!runNow) {
        await new Promise((r) => window.setTimeout(r, 3000));
      }
      runNow = false;
      if (!mountedRef.current || gen !== genRef.current) return;
      if (!qrLogin.current.canLogIn) continue;

      try {
        const res = await api.qrPoll(sid, qrLogin.current.options);
        if (!mountedRef.current || gen !== genRef.current) return;

        if (res.qrCodeState > 0 && res.account) {
          clearPendingQr();
          sessionIdRef.current = null;
          setQrTip('扫码授权成功，正在进入工作区…');
          onDone(res.account);
          return;
        }
        if (res.qrCodeState < 0) {
          clearPendingQr();
          sessionIdRef.current = null;
          setQrImage('');
          setCanMobileJump(false);
          setQrPhase(res.state === 'error' ? 'error' : 'expired');
          setQrTip(res.login.message || '二维码已失效，请点击重新获取');
          return;
        }
        setQrPhase(res.state === 'scanned' ? 'scanned' : 'waiting');
        setQrTip(res.login.message || '请使用手机 QQ 扫描下方二维码');
      } catch (err) {
        if (!mountedRef.current || gen !== genRef.current) return;
        const prev = sessionIdRef.current;
        sessionIdRef.current = null;
        clearPendingQr();
        cancelSessionQuietly(prev);
        setQrImage('');
        setCanMobileJump(false);
        setQrPhase('error');
        setQrTip(`扫码授权失败：${err instanceof Error ? err.message : String(err)}`);
        return;
      }
    }
  }, [cancelSessionQuietly, onDone]);

  /** 发起新的扫码会话 */
  const startQr = useCallback(async () => {
    const gen = ++genRef.current;
    const prev = sessionIdRef.current;
    sessionIdRef.current = null;
    decodedQrUrlRef.current = null;
    clearPendingQr();
    setCanMobileJump(false);
    setQrImage('');
    setQrPhase('loading');
    if (prev) {
      setQrTip('正在释放上一次扫码会话…');
      await api.qrCancel(prev).catch(() => { /* ignore */ });
      if (!mountedRef.current || gen !== genRef.current) return;
    }

    setQrTip('正在初始化 QQ 互联登录会话并获取二维码…');
    try {
      const r = await api.qrStart();
      if (!mountedRef.current || gen !== genRef.current) {
        if (r.sessionId) cancelSessionQuietly(r.sessionId);
        return;
      }
      if (!r.ok || !r.sessionId || !r.qrImage) {
        setQrPhase('error');
        setQrTip(r.message || '二维码获取失败，请稍后重试');
        return;
      }
      sessionIdRef.current = r.sessionId;
      setQrImage(r.qrImage);
      setQrPhase('waiting');
      setQrTip(r.message || '请使用手机 QQ 扫描下方二维码');

      // 异步尝试解码二维码内容，支持手机端一键唤起手 Q
      void decodeQrUrlFromDataUri(r.qrImage).then((url) => {
        if (!mountedRef.current || gen !== genRef.current) return;
        decodedQrUrlRef.current = url;
        setCanMobileJump(Boolean(url));
      });

      void pollLoop(r.sessionId, gen, false);
    } catch (err) {
      if (!mountedRef.current || gen !== genRef.current) return;
      setQrPhase('error');
      setQrTip(`获取二维码失败：${err instanceof Error ? err.message : String(err)}`);
    }
  }, [cancelSessionQuietly, pollLoop]);

  /** 手机端切回页面时，若存在未过期的拉起手 Q 会话则立即检查授权结果（1:1 鲨鱼 Next xp()） */
  const resumePendingMobileQr = useCallback(() => {
    const pending = readPendingQr();
    if (!pending) return false;
    if (pending.loginOptions) {
      setLoginEdits(pending.loginOptions);
      qrLogin.current = { canLogIn: true, options: pending.loginOptions };
    }
    const gen = ++genRef.current;
    sessionIdRef.current = pending.sessionId;
    setMode('qr');
    setQrImage('');
    setQrPhase('resuming');
    setQrTip('正在检查上次手机 QQ 授权结果…');
    void pollLoop(pending.sessionId, gen, true);
    return true;
  }, [pollLoop]);

  // 首次挂载：优先恢复手机拉起会话，否则自动拉取二维码
  useEffect(() => {
    mountedRef.current = true;
    if (!resumePendingMobileQr()) {
      void startQr();
    }
    const onVisible = () => {
      if (document.visibilityState === 'visible') {
        const pending = readPendingQr();
        if (pending && sessionIdRef.current !== pending.sessionId) {
          resumePendingMobileQr();
        }
      }
    };
    document.addEventListener('visibilitychange', onVisible);
    return () => {
      mountedRef.current = false;
      document.removeEventListener('visibilitychange', onVisible);
      // 保留 pending 标记仅当用户在移动端主动跳转手 Q 时；正常卸载取消后端会话
      const hasPending = Boolean(readPendingQr());
      if (!hasPending) {
        stopActiveQr(false);
      } else {
        genRef.current += 1;
      }
    };
  }, [resumePendingMobileQr, startQr, stopActiveQr]);

  /** 1:1 鲨鱼 Next 手机 QQ 一键拉起授权 */
  const handleMobileJump = () => {
    const sid = sessionIdRef.current;
    const qrUrl = decodedQrUrlRef.current;
    if (!sid || !qrUrl) return;
    try {
      localStorage.setItem(PENDING_QR_STORAGE_KEY, JSON.stringify({ time: Date.now(), sessionId: sid, loginOptions: editedLoginOptions }));
      const isIos = /(?:iPhone|iPad|iPod)/iu.test(navigator.userAgent);
      const deepLink = isIos
        ? `wtloginmqq3://ptlogin/qlogin?qrcode=${encodeURIComponent(qrUrl)}&p=${encodeURIComponent(window.location.href)}`
        : `wtloginmqq://ptlogin/qlogin?qrcode=${encodeURIComponent(qrUrl)}&schemacallback=${encodeURIComponent('googlechrome://')}`;
      window.location.href = deepLink;
    } catch (err) {
      clearPendingQr();
      setNotice(`无法拉起手机 QQ：${err instanceof Error ? err.message : String(err)}`);
    }
  };

  const handleModeChange = (next: LoginMode) => {
    if (next === mode || resumePending.current || busy) return;
    setMode(next);
    setNotice('');
    if (next === 'qr') {
      void startQr();
    } else {
      stopActiveQr(true);
    }
  };

  const resumeSavedAccount = async (account: Account) => {
    if (resumePending.current) return;
    setSelectedAccountId(account.id);
    const options = { ...(account.loginOptions ?? DEFAULT_LOGIN_OPTIONS), ...loginEdits };
    if (!options.loginFarm && !options.loginRanch) return;
    if (!account.loggedIn && (!account.hasAuth || account.authExpired)) {
      setMode('qr');
      setNotice(`请使用手机 QQ 扫码重新授权账号 ${account.qq}`);
      await startQr();
      return;
    }
    setNotice('');
    resumePending.current = true;
    setResumingAccountId(account.id);
    try {
      await onResume(account, editedLoginOptions ? options : undefined);
    } catch (error) {
      setNotice(error instanceof Error ? error.message : '快速登录失败，请重试');
    } finally {
      resumePending.current = false;
      setResumingAccountId(undefined);
    }
  };

  const submitImport = async (e: React.FormEvent) => {
    e.preventDefault();
    if (!canLogIn) return;
    setNotice('');
    setBusy(true);
    try {
      const payload = importKind === 'authdata'
        ? { authdata: authdataText.trim() }
        : { appid: appid.trim() || '101880988', openid: openid.trim(), token: token.trim() };
      const res = await api.importAuth({ ...payload, loginOptions: editedLoginOptions });
      if (res.ok && res.account) {
        onDone(res.account);
      } else {
        setNotice(res.message || '导入失败');
      }
    } catch (err) {
      setNotice(err instanceof Error ? err.message : String(err));
    } finally {
      setBusy(false);
    }
  };

  return (
    <div className="mac-login-stage">
      <div className="mac-login-sheet">
        <div className="mac-login-hero">
          <div className="mac-app-emblem">
            <IconSprout size={28} />
          </div>
          <h2>添加 / 授权 QQ 挂机账号</h2>
          <p>采用 QQ 互联 OAuth2 独立凭据授权，仅归属当前站点用户，账号与日志严格隔离</p>
        </div>

        <div style={{ display: 'flex', justifyContent: 'center' }}>
          <SegmentedControl
            ariaLabel="登录方式"
            size="lg"
            value={mode}
            onChange={handleModeChange}
            options={[
              { value: 'qr', label: '扫码登录', icon: <IconQr size={14} /> },
              { value: 'quick', label: '快速登录' },
              { value: 'import', label: '导入凭据', icon: <IconKey size={14} /> },
            ]}
          />
        </div>

        {(notice || (mode === 'qr' && prefillQq)) && (
          <div className="mac-notice mac-notice--danger" role="alert" style={{ fontSize: 12, lineHeight: 1.5 }}>
            {notice || `请使用手机 QQ 重新扫码授权账号 ${prefillQq}`}
          </div>
        )}

        <fieldset className="mac-login-options" disabled={busy || resumingAccountId !== undefined}>
          <legend>登录选项</legend>
          <div>
            {LOGIN_OPTION_FIELDS.map(([key, label]) => (
              <label key={key}>
                <input type="checkbox" className="mac-checkbox" checked={loginChoices[key]} onChange={(event) => {
                  setLoginEdits({ ...loginEdits, [key]: event.target.checked });
                }} />
                {label}
              </label>
            ))}
          </div>
          {!canLogIn && <div className="mac-login-options-error" role="alert">请至少选择一个登录选项</div>}
        </fieldset>

        {mode === 'qr' ? (
          <div className="mac-qr-box">
            {qrImage ? (
              <img className="mac-qr-img" src={qrImage} alt="QQ 授权二维码" />
            ) : (
              <div
                className="mac-qr-img"
                style={{
                  display: 'flex',
                  alignItems: 'center',
                  justifyContent: 'center',
                  textAlign: 'center',
                  padding: 12,
                  color: qrPhase === 'expired' || qrPhase === 'error' ? 'var(--red)' : 'var(--text-tertiary)',
                  fontSize: 12,
                }}
              >
                {qrPhase === 'loading' || qrPhase === 'resuming'
                  ? '二维码加载中…'
                  : qrPhase === 'expired'
                    ? '二维码已失效'
                    : '获取失败'}
              </div>
            )}

            <div style={{ textAlign: 'center' }}>
              <div style={{ display: 'inline-flex', alignItems: 'center', gap: 6, fontWeight: 550, fontSize: 13 }}>
                <span
                  className="mac-pill-dot"
                  style={{
                    background:
                      qrPhase === 'scanned'
                        ? 'var(--green)'
                        : qrPhase === 'expired' || qrPhase === 'error'
                          ? 'var(--red)'
                          : 'var(--accent)',
                  }}
                />
                <span>
                  {qrPhase === 'scanned'
                    ? '已扫码，请在手机 QQ 上点击确认'
                    : qrPhase === 'expired'
                      ? '二维码已失效，请重新获取'
                      : qrPhase === 'error'
                        ? '扫码授权异常'
                        : qrPhase === 'resuming'
                          ? '正在恢复上次手机 QQ 授权'
                          : '请使用手机 QQ 扫描二维码'}
                </span>
              </div>
              <div style={{ fontSize: 12, color: 'var(--text-tertiary)', marginTop: 4 }}>
                {qrTip}
              </div>
            </div>

            <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap', justifyContent: 'center' }}>
              <button
                type="button"
                className={`mac-btn mac-btn--sm ${qrPhase === 'expired' || qrPhase === 'error' ? 'mac-btn--primary' : ''}`}
                onClick={() => void startQr()}
              >
                <IconRefresh size={12} />
                <span>{qrPhase === 'expired' || qrPhase === 'error' ? '重新获取二维码' : '刷新二维码'}</span>
              </button>
              {canLogIn && canMobileJump && qrPhase === 'waiting' && (
                <button
                  type="button"
                  className="mac-btn mac-btn--sm mac-btn--primary"
                  onClick={handleMobileJump}
                >
                  手机 QQ 一键授权
                </button>
              )}
            </div>
          </div>
        ) : mode === 'quick' ? (
          <form className="mac-quick-login" aria-label="快速登录" onSubmit={(event) => {
            event.preventDefault();
            if (selectedAccount) void resumeSavedAccount(selectedAccount);
          }}>
            {accounts.length ? (
              <fieldset className="mac-quick-list" disabled={resumingAccountId !== undefined} aria-label="已保存账号">
                <div className="mac-quick-row mac-quick-head" aria-hidden="true">
                  <span />
                  <span>QQ</span>
                  <span>昵称</span>
                </div>
                {accounts.map((account) => {
                  const selected = selectedAccount?.id === account.id;
                  const loginStatus = account.loggedIn ? '已登录' : account.authExpired ? '授权已过期' : account.hasAuth ? '已保存授权' : '未授权';
                  return (
                    <div key={account.id} className={`mac-quick-row${selected ? ' is-selected' : ''}`}>
                      <label className="mac-quick-choice" onDoubleClick={() => void resumeSavedAccount(account)}>
                        <input
                          type="radio"
                          name="quick-account"
                          checked={selected}
                          onChange={() => {
                            setSelectedAccountId(account.id);
                            setNotice('');
                          }}
                          onKeyDown={(event) => {
                            if (event.key === 'Enter') {
                              event.preventDefault();
                              void resumeSavedAccount(account);
                            }
                          }}
                        />
                        <span className="mono">{account.qq}</span>
                        <span className="mac-quick-account-name">
                          <strong>{account.nickname || '—'}</strong>
                          <span>{loginStatus}</span>
                        </span>
                      </label>
                      <button
                        type="button"
                        className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                        title={`移除账号 ${account.qq}（将移入回收目录）`}
                        aria-label={`移除账号 ${account.qq}`}
                        onClick={() => onDeleteAccount(account)}
                      >
                        <IconTrash size={12} />
                      </button>
                    </div>
                  );
                })}
              </fieldset>
            ) : (
              <div className="mac-notice">当前站点用户尚未添加 QQ 挂机账号，请扫码授权或导入凭据。</div>
            )}
            <button type="submit" className="mac-btn mac-btn--primary mac-btn--lg" disabled={!selectedAccount || !canLogIn || resumingAccountId !== undefined}>
              {resumingAccountId !== undefined ? '正在验证授权…'
                : selectedAccount && !selectedAccount.loggedIn && (!selectedAccount.hasAuth || selectedAccount.authExpired)
                  ? '扫码重新授权' : '登录'}
            </button>
          </form>
        ) : (
          <form onSubmit={submitImport} style={{ display: 'flex', flexDirection: 'column', gap: 12 }}>
            <div style={{ display: 'flex', gap: 8, justifyContent: 'center' }}>
              <button
                type="button"
                className={`mac-btn mac-btn--sm ${importKind === 'authdata' ? 'mac-btn--primary' : ''}`}
                onClick={() => setImportKind('authdata')}
              >
                鲨鱼 authdata.txt 密文
              </button>
              <button
                type="button"
                className={`mac-btn mac-btn--sm ${importKind === 'triple' ? 'mac-btn--primary' : ''}`}
                onClick={() => setImportKind('triple')}
              >
                OAuth 三元组
              </button>
            </div>

            {importKind === 'authdata' ? (
              <div className="mac-form-group">
                <div className="mac-form-row" style={{ alignItems: 'flex-start' }}>
                  <label className="mac-form-label" htmlFor="import-authdata" style={{ paddingTop: 6 }}>
                    密文内容
                  </label>
                  <textarea
                    id="import-authdata"
                    className="mac-form-input mono"
                    rows={4}
                    value={authdataText}
                    onChange={(e) => setAuthdataText(e.target.value)}
                    placeholder="直接粘贴鲨鱼 Next accounts/<QQ>/authdata.txt 全文（U2FsdGVkX1...）"
                    style={{ resize: 'vertical', minHeight: 76 }}
                  />
                </div>
              </div>
            ) : (
              <div className="mac-form-group">
                <div className="mac-form-row">
                  <label className="mac-form-label" htmlFor="import-appid">appid</label>
                  <input
                    id="import-appid"
                    className="mac-form-input mono"
                    value={appid}
                    onChange={(e) => setAppid(e.target.value)}
                    placeholder="101880988"
                  />
                </div>
                <div className="mac-form-row">
                  <label className="mac-form-label" htmlFor="import-openid">openid</label>
                  <input
                    id="import-openid"
                    className="mac-form-input mono"
                    value={openid}
                    onChange={(e) => setOpenid(e.target.value)}
                    placeholder="请输入 32 位 openid"
                  />
                </div>
                <div className="mac-form-row">
                  <label className="mac-form-label" htmlFor="import-token">token</label>
                  <input
                    id="import-token"
                    type="password"
                    className="mac-form-input mono"
                    value={token}
                    onChange={(e) => setToken(e.target.value)}
                    placeholder="请输入 access_token"
                  />
                </div>
              </div>
            )}

            <div className="mac-notice" style={{ fontSize: 12, lineHeight: 1.5 }}>
              导入后会立即通过农场接口验证有效性，并以与鲨鱼 Next 完全一致的加密格式落盘至
              <span className="mono"> data/accounts/&lt;QQ&gt;/authdata.txt</span>。
            </div>

            <button type="submit" disabled={busy || !canLogIn} className="mac-btn mac-btn--primary mac-btn--lg" style={{ width: '100%' }}>
              {busy ? '正在校验授权…' : '验证并导入账号'}
            </button>
          </form>
        )}

      </div>
    </div>
  );
}
