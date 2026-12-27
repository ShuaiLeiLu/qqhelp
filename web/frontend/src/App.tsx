import React, { useCallback, useEffect, useLayoutEffect, useMemo, useRef, useState } from 'react';
import {
  api,
  ApiError,
  type Account,
  type LoginOptions,
  type Options,
  type PublicWebUser,
  type Status,
  type WorkDomain,
} from './api';
import { DEFAULT_BOSS_KEY, matchesBossKey } from './bossKey';
import { ActivitiesView } from './components/ActivitiesView';
import { AdminUsersModal } from './components/AdminUsersModal';
import { AuthGateView, formatAuthError } from './components/AuthGateView';
import { ConfirmDialog } from './components/ConfirmDialog';
import { ConsoleDrawer } from './components/ConsoleDrawer';
import { FriendsView } from './components/FriendsView';
import { LoginView } from './components/LoginView';
import { AssetsView } from './components/AssetsView';
import { MainWorkspace } from './components/MainWorkspace';
import { MobileTabBar } from './components/MobileTabBar';
import { OverviewView } from './components/OverviewView';
import { BossKeyDialog } from './components/QuickActions';
import { SettingsPage } from './components/SettingsPage';
import { Sidebar } from './components/Sidebar';
import { createStorageWindows } from './components/StorageView';
import { System20View } from './components/System20View';
import { Titlebar } from './components/Titlebar';
import { ChangePasswordModal } from './components/UserMenu';
import { parseHashView, type NavView } from './navigation';

type AuthPhase = 'loading' | 'setup' | 'auth' | 'app';


export default function App() {
  const [authPhase, setAuthPhase] = useState<AuthPhase>('loading');
  const [webUser, setWebUser] = useState<PublicWebUser | null>(null);
  const [allowRegistration, setAllowRegistration] = useState(false);
  const [setupTokenRequired, setSetupTokenRequired] = useState(false);
  const [authNotice, setAuthNotice] = useState('');
  const [bootstrapError, setBootstrapError] = useState('');
  const bootstrapGenRef = useRef(0);
  const [changePwdOpen, setChangePwdOpen] = useState(false);
  const [adminUsersOpen, setAdminUsersOpen] = useState(false);

  const [accounts, setAccounts] = useState<Account[]>([]);
  const [accountsLoaded, setAccountsLoaded] = useState(false);
  const accountListRequests = useRef({ next: 0, applied: 0 });
  const [storageWindows] = useState(createStorageWindows);
  const ranchTimeMode = useState(false);
  const [sel, setSel] = useState<number | null>(null);
  const selection = useMemo(() => ({ id: sel }), [sel]);
  const activeSelection = useRef<typeof selection | null>(null);
  useLayoutEffect(() => {
    activeSelection.current = selection;
    return () => { activeSelection.current = null; };
  }, [selection]);
  const [detail, setDetail] = useState<{ account: Account; options: Options; status: Status } | null>(null);
  const [detailError, setDetailError] = useState('');
  const [view, setView] = useState<NavView>(() => parseHashView() ?? 'overview');
  const [mobileOpen, setMobileOpen] = useState(false);
  const [prefillQq, setPrefillQq] = useState('');
  const [loginNotice, setLoginNotice] = useState('');
  const [workNotice, setWorkNotice] = useState<{ selection: typeof selection; message: string } | null>(null);
  const workRequest = useRef(0);
  const keepLoginOpen = useRef(false);
  const loginSelectionRevision = useRef(0);
  const [bossHidden, setBossHidden] = useState(false);
  const [bossKeyAccountId, setBossKeyAccountId] = useState<number | null>(null);
  const [pendingDeleteAccount, setPendingDeleteAccount] = useState<Account | null>(null);
  const [busyWork, setBusyWork] = useState(false);
  const [busyResume, setBusyResume] = useState(false);
  const [isDark, setIsDark] = useState<boolean>(() => {
    try {
      return localStorage.getItem('qqhelper-skin') === 'dark' || window.location.hash.includes('dark');
    } catch {
      return false;
    }
  });

  // 同步暗色/亮色主题到 body.dark 及 meta[name="theme-color"]
  useEffect(() => {
    document.body.classList.toggle('dark', isDark);
    const meta = document.querySelector<HTMLMetaElement>('meta[name="theme-color"]');
    if (meta) {
      const tokenColor = getComputedStyle(document.body).getPropertyValue('--theme-color').trim();
      if (tokenColor) meta.content = tokenColor;
    }
    try {
      localStorage.setItem('qqhelper-skin', isDark ? 'dark' : 'light');
    } catch {
      /* ignore */
    }
  }, [isDark]);

  useEffect(() => {
    storageWindows.retain(new Set(accounts.filter(({ loggedIn }) => loggedIn).map(({ id }) => id)));
  }, [accounts, storageWindows]);

  // 监听 URL hash 变化
  useEffect(() => {
    const onHash = () => {
      const hv = parseHashView();
      if (hv) setView(hv);
      if (window.location.hash.includes('dark')) setIsDark(true);
    };
    window.addEventListener('hashchange', onHash);
    return () => window.removeEventListener('hashchange', onHash);
  }, []);

  // 仅当存在「已登录」的账号时才自动选中进入工作区；未登录时默认停留在登录页
  const refreshAccounts = useCallback(async () => {
    const request = ++accountListRequests.current.next;
    try {
      const list = await api.accounts();
      if (request < accountListRequests.current.applied) return;
      accountListRequests.current.applied = request;
      setAccounts(list);
      setAccountsLoaded(true);
      setSel((prev) => {
        if (keepLoginOpen.current) return prev;
        if (prev != null) {
          const cur = list.find((a) => a.id === prev);
          if (cur && cur.loggedIn) return prev;
          return null;
        }
        const active = list.find((a) => a.loggedIn);
        return active ? active.id : null;
      });
    } catch {
      if (request >= accountListRequests.current.applied) setAccountsLoaded(true);
    }
  }, []);

  const refreshDetail = useCallback(async () => {
    if (activeSelection.current !== selection) return;
    if (sel == null) {
      setDetail(null);
      setDetailError('');
      return;
    }
    try {
      const d = await api.account(sel);
      if (activeSelection.current !== selection || d.account.id !== sel) return;
      setDetailError('');
      if (!d.status.loggedIn) {
        keepLoginOpen.current = true;
        setDetail(null);
        setSel(null);
        setPrefillQq(d.account.qq);
        setLoginNotice(`账号 ${d.account.qq} 登录会话已过期或未登录，请重新登录`);
        return;
      }
      setDetail((current) => {
        const ranch = current?.account.id === d.account.id ? current.status.ranch : undefined;
        if (!ranch?.experience || ranch.experience.revision <= (d.status.ranch.experience?.revision ?? 0)) return d;
        return { ...d, status: { ...d.status, ranch: { ...d.status.ranch, level: ranch.level, experience: ranch.experience } } };
      });
    } catch (err) {
      if (activeSelection.current !== selection) return;
      setDetailError(err instanceof Error && err.message ? err.message : '加载账号信息失败，请重试');
    }
  }, [sel, selection]);

  const clearWorkspaceState = useCallback(() => {
    accountListRequests.current.next++;
    accountListRequests.current.applied = accountListRequests.current.next;
    loginSelectionRevision.current++;
    keepLoginOpen.current = false;
    setAccounts([]);
    setAccountsLoaded(false);
    setSel(null);
    setDetail(null);
    setDetailError('');
    setPrefillQq('');
    setLoginNotice('');
    setWorkNotice(null);
    setPendingDeleteAccount(null);
    setBusyWork(false);
    setBusyResume(false);
    setChangePwdOpen(false);
    setAdminUsersOpen(false);
    setBossHidden(false);
    setBossKeyAccountId(null);
    setMobileOpen(false);
    storageWindows.retain(new Set());
  }, [storageWindows]);

  const bootstrapAuth = useCallback(async () => {
    const gen = ++bootstrapGenRef.current;
    setBootstrapError('');
    try {
      const st = await api.authStatus();
      if (gen !== bootstrapGenRef.current) return;
      setAllowRegistration(Boolean(st.allowRegistration));
      setSetupTokenRequired(Boolean(st.setupTokenRequired));
      if (st.setupRequired || !st.initialized) {
        setWebUser(null);
        setAuthPhase('setup');
        return;
      }
      if (st.user && !st.user.disabled) {
        api.resetUnauthorizedGuard();
        setWebUser(st.user);
        setAuthPhase('app');
        return;
      }
      try {
        const me = await api.authMe();
        if (gen !== bootstrapGenRef.current) return;
        if (typeof me.allowRegistration === 'boolean') {
          setAllowRegistration(me.allowRegistration);
        }
        if (me.user && !me.user.disabled) {
          api.resetUnauthorizedGuard();
          setWebUser(me.user);
          setAuthPhase('app');
          return;
        }
        setWebUser(null);
        setAuthPhase('auth');
      } catch (err) {
        if (gen !== bootstrapGenRef.current) return;
        if (err instanceof ApiError && err.status === 401) {
          setWebUser(null);
          setAuthPhase('auth');
          return;
        }
        setBootstrapError(formatAuthError(err));
        setAuthPhase('loading');
      }
    } catch (err) {
      if (gen !== bootstrapGenRef.current) return;
      setBootstrapError(formatAuthError(err));
      setAuthPhase('loading');
    }
  }, []);

  useEffect(() => {
    void bootstrapAuth();
  }, [bootstrapAuth]);

  useEffect(() => {
    api.setUnauthorizedHandler(({ message }) => {
      clearWorkspaceState();
      setWebUser(null);
      setAuthPhase('auth');
      setAuthNotice(message && !message.includes('-> 401') ? message : '登录状态已失效，请重新登录');
    });
    return () => {
      api.setUnauthorizedHandler(null);
    };
  }, [clearWorkspaceState]);

  const handleAuthenticated = useCallback((user: PublicWebUser, opts?: { allowRegistration?: boolean }) => {
    bootstrapGenRef.current++;
    api.resetUnauthorizedGuard();
    if (typeof opts?.allowRegistration === 'boolean') {
      setAllowRegistration(opts.allowRegistration);
    }
    setAuthNotice('');
    setBootstrapError('');
    clearWorkspaceState();
    setWebUser(user);
    setAuthPhase('app');
  }, [clearWorkspaceState]);

  const handleLogoutWeb = useCallback(async () => {
    const gen = ++bootstrapGenRef.current;
    try {
      await api.authLogout();
    } catch {
      /* ignore */
    }
    clearWorkspaceState();
    setWebUser(null);
    setAuthPhase('auth');
    setAuthNotice('已退出网站登录，后台 QQ 挂机任务仍在继续运行');
    try {
      const st = await api.authStatus();
      if (gen !== bootstrapGenRef.current) return;
      setAllowRegistration(Boolean(st.allowRegistration));
      setSetupTokenRequired(Boolean(st.setupTokenRequired));
    } catch {
      /* ignore */
    }
  }, [clearWorkspaceState]);

  useEffect(() => {
    if (authPhase !== 'app') return;
    void refreshAccounts();
  }, [authPhase, refreshAccounts]);

  // 订阅后端单账号隔离事件（仅已登录站点后连接 SSE）
  useEffect(() => {
    if (authPhase !== 'app') return;
    return api.accountEvents((ev) => {
      if (ev.type === 'auth_expires') {
        storageWindows.discard(ev.accountId);
        void refreshAccounts();
        setSel((cur) => {
          if (cur === ev.accountId) {
            keepLoginOpen.current = true;
            setDetail(null);
            setPrefillQq(ev.qq);
            setLoginNotice(ev.reason || `账号 ${ev.qq} 授权已过期，请重新扫码授权`);
            return null;
          }
          return cur;
        });
      } else if (ev.type === 'ranch_experience' && ev.ranchExperience) {
        const { level, ...experience } = ev.ranchExperience;
        setDetail((current) => {
          if (!current || current.account.id !== ev.accountId
            || (current.status.ranch.experience?.revision ?? 0) >= experience.revision) return current;
          return { ...current, status: { ...current.status, ranch: { ...current.status.ranch, level, experience } } };
        });
      } else if (ev.type === 'auth_success' || ev.type === 'state_change') {
        if (ev.type === 'auth_success' || ev.loggedIn === false) storageWindows.discard(ev.accountId);
        void refreshAccounts();
      }
    });
  }, [authPhase, refreshAccounts, storageWindows]);

  useEffect(() => {
    if (authPhase !== 'app') return;
    void refreshDetail();
  }, [authPhase, refreshDetail]);

  useEffect(() => {
    if (authPhase !== 'app' || sel == null) return;
    const t = window.setInterval(() => {
      void refreshDetail();
      void refreshAccounts();
    }, 5000);
    return () => window.clearInterval(t);
  }, [authPhase, sel, refreshDetail, refreshAccounts]);

  const applyOptions = (options: Options) => {
    setDetail(current => activeSelection.current === selection && current?.account.id === selection.id
      ? { ...current, options } : current);
  };
  const applyStatus = (status: Status) => {
    setDetail(current => activeSelection.current === selection && current?.account.id === selection.id
      ? { ...current, status } : current);
  };

  const selectedAccount = sel != null ? accounts.find((a) => a.id === sel) ?? null : null;
  const hasAccount = sel != null && detail?.account.id === sel && detail.status.loggedIn;
  const isLoadingAccount = !accountsLoaded || (sel != null && !hasAccount && Boolean(selectedAccount?.loggedIn));
  const st = hasAccount ? detail.status : null;
  const bossKey = hasAccount ? String(detail.options.global.bossKey ?? DEFAULT_BOSS_KEY).trim() : '';
  const bossKeyDialogOpen = hasAccount && bossKeyAccountId === sel && detail.account.id === sel;

  // 标题栏状态徽标
  useEffect(() => {
    if (authPhase === 'loading') {
      document.title = 'QQ农牧助手';
      return;
    }
    if (authPhase === 'setup') {
      document.title = 'QQ农牧助手 · 初始化管理员';
      return;
    }
    if (authPhase === 'auth') {
      document.title = 'QQ农牧助手 · 站点登录';
      return;
    }
    document.title = bossHidden ? 'QQ农牧助手' : st
      ? `${st.stateText} · ${detail?.account.qq || 'QQ农牧助手'}`
      : isLoadingAccount
        ? `QQ农牧助手 · ${selectedAccount?.qq || '加载中'}`
        : 'QQ农牧助手 · 添加 QQ 挂机账号';
  }, [authPhase, st, detail, bossHidden, isLoadingAccount, selectedAccount]);

  useEffect(() => {
    if (authPhase !== 'app' || !bossKey || bossKeyDialogOpen || changePwdOpen || adminUsersOpen || pendingDeleteAccount) return;
    const onKey = (e: KeyboardEvent) => {
      if (matchesBossKey(bossKey, e)) {
        e.preventDefault();
        setBossHidden((v) => !v);
      }
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [authPhase, bossKey, bossKeyDialogOpen, changePwdOpen, adminUsersOpen, pendingDeleteAccount]);

  const handleSelectAccount = async (a: Account) => {
    loginSelectionRevision.current++;
    if (!a.loggedIn) {
      keepLoginOpen.current = true;
      setSel(null);
      setDetail(null);
      setDetailError('');
      setPrefillQq(a.qq);
      setLoginNotice(`账号 ${a.qq} 当前未登录，请使用快速登录或扫码授权`);
      return;
    }
    keepLoginOpen.current = false;
    setLoginNotice('');
    setDetailError('');
    setSel(a.id);
  };

  const handleResumeAccount = async (a: Account, loginOptions?: LoginOptions) => {
    const revision = ++loginSelectionRevision.current;
    keepLoginOpen.current = true;
    const r = await api.resume(a.id, true, loginOptions);
    if (revision !== loginSelectionRevision.current) return;
    if (r.ok === false || !r.status.loggedIn) {
      setPrefillQq(a.qq);
      setLoginNotice(r.message ?? `账号 ${a.qq} 尚未登录或会话已过期，请重新登录`);
      setSel(null);
      setDetail(null);
      await refreshAccounts();
      return;
    }
    setLoginNotice('');
    setPrefillQq('');
    await refreshAccounts();
    if (revision !== loginSelectionRevision.current) return;
    keepLoginOpen.current = false;
    setSel(a.id);
    setView('overview');
  };

  const handleLoginDone = useCallback((account: Account) => {
    const revision = ++loginSelectionRevision.current;
    keepLoginOpen.current = true;
    setLoginNotice('');
    setPrefillQq('');
    void refreshAccounts().then(() => {
      if (revision !== loginSelectionRevision.current) return;
      keepLoginOpen.current = false;
      setSel(account.id);
      setView('overview');
    });
  }, [refreshAccounts]);

  const handleDeleteAccount = (a: Account) => {
    setPendingDeleteAccount(a);
  };

  const confirmDeleteAccount = async () => {
    const a = pendingDeleteAccount;
    if (!a) return;
    setPendingDeleteAccount(null);
    await api.deleteAccount(a.id);
    storageWindows.discard(a.id);
    if (activeSelection.current === selection && sel === a.id) {
      keepLoginOpen.current = true;
      setSel(null);
      setDetail(null);
    }
    await refreshAccounts();
  };

  const handleLogout = async () => {
    if (sel == null) return;
    await api.logout(sel);
    storageWindows.discard(sel);
    if (activeSelection.current === selection) {
      keepLoginOpen.current = true;
      setSel(null);
      setDetail(null);
      setLoginNotice('已注销当前 QQ 挂机账号，后台任务已停止');
    }
    await refreshAccounts();
  };

  const handleToggleWork = async (domain?: WorkDomain) => {
    if (sel == null || !st || busyWork) return;
    const domainStatus = domain ? st.workDomains?.[domain] : undefined;
    const state = domainStatus?.state ?? st.state;
    const request = ++workRequest.current;
    setWorkNotice(null);
    setBusyWork(true);
    let message: string | undefined;
    try {
      if (state === 'working' || state === 'resting' || domainStatus?.reason) {
        await api.stop(sel, domain);
      } else {
        const r = await api.start(sel, domain);
        if (r.ok === false) message = r.message || '启动任务失败';
      }
    } catch (error) {
      message = error instanceof Error ? error.message : '任务请求失败';
    } finally {
      if (request === workRequest.current) setBusyWork(false);
    }
    if (message && activeSelection.current === selection && request === workRequest.current) {
      setWorkNotice({ selection, message });
    }
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  const handleResumeActive = async () => {
    if (sel == null || !detail || busyResume) return;
    setBusyResume(true);
    try {
      const r = await api.resume(sel);
      if (activeSelection.current !== selection) {
        await refreshAccounts();
        return;
      }
      if (r.ok === false || !r.status.loggedIn) {
        keepLoginOpen.current = true;
        setPrefillQq(detail.account.qq);
        setLoginNotice(r.message ?? '登录态已失效，请重新登录');
        setSel(null);
        setDetail(null);
        await refreshAccounts();
        return;
      }
      await Promise.all([refreshDetail(), refreshAccounts()]);
    } finally {
      setBusyResume(false);
    }
  };

  const handleSystemAction = async (action: 'clearStats' | 'rest' | 'monitor') => {
    if (sel == null || !hasAccount) return;
    await api.system(sel, action, action === 'rest' ? 300 : undefined);
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  if (authPhase !== 'app') {
    return (
      <AuthGateView
        phase={authPhase}
        allowRegistration={allowRegistration}
        setupTokenRequired={setupTokenRequired}
        bootstrapError={bootstrapError}
        notice={authNotice}
        isDark={isDark}
        onToggleTheme={() => setIsDark((d) => !d)}
        onRetryBootstrap={() => void bootstrapAuth()}
        onRefreshStatus={bootstrapAuth}
        onRegistrationDisabled={() => setAllowRegistration(false)}
        onAuthenticated={handleAuthenticated}
      />
    );
  }

  return (
    <div className="mac-shell" data-workspace-hidden={bossHidden}>
      {bossHidden && (
        <div className="mac-hidden-workspace">
          <div>工作区已隐藏</div>
          <button type="button" className="mac-btn" autoFocus onClick={() => setBossHidden(false)}>
            {bossKey ? `恢复窗口（${bossKey}）` : '恢复窗口'}
          </button>
        </div>
      )}
      <Sidebar
        accounts={accounts}
        selectedId={sel}
        hasLoggedInActive={hasAccount}
        currentView={view}
        mobileOpen={mobileOpen}
        onCloseMobile={() => setMobileOpen(false)}
        onSelectAccount={(a) => void handleSelectAccount(a)}
        onAddAccount={() => {
          loginSelectionRevision.current++;
          keepLoginOpen.current = true;
          setSel(null);
          setDetail(null);
          setPrefillQq('');
          setLoginNotice('');
        }}
        onSelectView={setView}
      />

      <div className="mac-main-pane">
        <Titlebar
          currentView={view}
          hasAccount={hasAccount}
          status={st}
          isDark={isDark}
          busyWork={busyWork}
          busyResume={busyResume}
          webUser={webUser}
          onOpenMobileMenu={() => setMobileOpen(true)}
          onToggleWork={(domain) => void handleToggleWork(domain)}
          onResume={() => void handleResumeActive()}
          onToggleTheme={() => setIsDark((d) => !d)}
          onConfigureBossKey={() => setBossKeyAccountId(sel)}
          onHideWorkspace={() => setBossHidden(true)}
          onSystemAction={(a) => void handleSystemAction(a)}
          onLogoutQq={() => void handleLogout()}
          onOpenChangePassword={() => setChangePwdOpen(true)}
          onOpenAdminUsers={() => setAdminUsersOpen(true)}
          onLogoutWeb={() => void handleLogoutWeb()}
        />

        {hasAccount && workNotice?.selection === selection && (
          <div className="mac-notice mac-notice--warn" role="alert"><span>{workNotice.message}</span></div>
        )}
        <main className="mac-stage">
          {isLoadingAccount ? (
            <div className="mac-stage-loading" role="status">
              <div className="mac-stage-loading-card">
                <div className="mac-stage-loading-title">
                  {selectedAccount ? `正在切换至 ${selectedAccount.nickname || selectedAccount.qq}…` : '正在加载挂机账号列表…'}
                </div>
                {selectedAccount && (
                  <div className="mac-stage-loading-sub mono">QQ {selectedAccount.qq}</div>
                )}
                {detailError && (
                  <>
                    <div className="mac-notice mac-notice--danger" role="alert">{detailError}</div>
                    <button
                      type="button"
                      className="mac-btn mac-btn--primary mac-btn--sm"
                      onClick={() => { setDetailError(''); void refreshDetail(); }}
                    >
                      重新加载
                    </button>
                  </>
                )}
              </div>
            </div>
          ) : !hasAccount ? (
            <LoginView
              accounts={accounts}
              prefillQq={prefillQq}
              externalNotice={loginNotice}
              onResume={handleResumeAccount}
              onDeleteAccount={(a) => void handleDeleteAccount(a)}
              onDone={handleLoginDone}
            />
          ) : (
            <>
              {view === 'overview' && <OverviewView status={detail.status} onOpen={setView} />}
              <MainWorkspace
                key={sel}
                ranchTimeMode={ranchTimeMode}
                visible={view === 'farm' || view === 'ranch'}
                id={sel}
                status={detail.status}
                tab={view === 'ranch' ? 'MC' : 'NC'}
                options={detail.options}
                storageWindows={storageWindows}
                onSavedOptions={applyOptions}
                onStatusUpdate={applyStatus}
              />
              <AssetsView
                key={`assets|${sel}`}
                id={sel}
                status={detail.status}
                options={detail.options}
                storageWindows={storageWindows}
                visible={view === 'assets'}
                onSavedOptions={applyOptions}
              />
              {view === 'system20' && (
                <System20View
                  id={sel}
                  ranchTimeMode={ranchTimeMode}
                  status={detail.status}
                  options={detail.options}
                  onSavedOptions={applyOptions}
                  onStatusUpdate={applyStatus}
                  onOpenActivities={() => setView('activities')}
                />
              )}
              {view === 'activities' && (
                <ActivitiesView
                  id={sel}
                  options={detail.options}
                  onSavedOptions={applyOptions}
                  onStatusUpdate={applyStatus}
                />
              )}
              {view === 'friends' && (
                <FriendsView
                  key={sel}
                  id={sel}
                  status={detail.status}
                  options={detail.options}
                  onSavedOptions={applyOptions}
                />
              )}
              {view === 'logs' && <ConsoleDrawer accountId={sel} canReadDesktopLog={webUser?.role === 'admin'} />}
              {view === 'settings' && <SettingsPage key={sel} id={sel} options={detail.options} onSaved={applyOptions} />}
              {bossKeyDialogOpen && (
                <BossKeyDialog
                  key={sel}
                  accountId={sel}
                  value={bossKey}
                  onSaved={applyOptions}
                  onClose={() => setBossKeyAccountId(null)}
                />
              )}
            </>
          )}
        </main>

        {hasAccount && <MobileTabBar current={view} onSelect={setView} onOpenMore={() => setMobileOpen(true)} />}

        {/* 底部状态栏 */}
        <footer className="mac-statusbar">
          <div className="mac-statusbar-group">
            {st ? (
              <>
                <span className="mac-statusbar-item">
                  <span
                    className="mac-pill-dot"
                    style={{
                      background:
                        st.state === 'working'
                          ? 'var(--green)'
                          : st.state === 'monitoring'
                            ? 'var(--indigo)'
                            : st.state === 'resting'
                              ? 'var(--orange)'
                              : st.state === 'striking'
                                ? 'var(--red)'
                                : 'var(--text-quaternary)',
                    }}
                  />
                  <span>状态：{st.stateText}</span>
                </span>
                <span className="mac-statusbar-sep mac-hide-xs" />
                <span className="mac-statusbar-item mac-hide-xs">
                  最后动作：{st.lastAction || '—'}
                </span>
                <span className="mac-statusbar-sep mac-hide-xs" />
                <span className="mac-statusbar-item tabular mac-hide-xs">
                  操作次数：{st.opCount}
                </span>
              </>
            ) : (
              <span className="mac-statusbar-item">尚未选择 QQ 挂机账号 · 请在左侧选择或扫码添加 QQ 挂机账号</span>
            )}
          </div>
          {st && (
            <div className="mac-statusbar-group">
              <span className="mac-statusbar-item tabular">
                服务器 {new Date(st.serverTime).toLocaleTimeString('zh-CN')}
              </span>
            </div>
          )}
        </footer>
      </div>

      {webUser && (
        <ChangePasswordModal
          open={changePwdOpen}
          username={webUser.username}
          onClose={() => setChangePwdOpen(false)}
          onPasswordChanged={(nextUser) => setWebUser(nextUser)}
        />
      )}

      {webUser && webUser.role === 'admin' && (
        <AdminUsersModal
          open={adminUsersOpen}
          currentUser={webUser}
          allowRegistration={allowRegistration}
          onAllowRegistrationChange={setAllowRegistration}
          onClose={() => setAdminUsersOpen(false)}
        />
      )}

      <ConfirmDialog
        open={pendingDeleteAccount !== null}
        title="移除 QQ 账号记录"
        message={pendingDeleteAccount ? `确定要移除账号记录「${pendingDeleteAccount.nickname || pendingDeleteAccount.qq}」吗？` : ''}
        detail="移除后将清除此 QQ 账号的本地授权记录，需重新扫码或导入凭据才可恢复挂机。"
        confirmLabel="确认移除"
        tone="danger"
        onConfirm={() => void confirmDeleteAccount()}
        onCancel={() => setPendingDeleteAccount(null)}
      />
    </div>
  );
}
