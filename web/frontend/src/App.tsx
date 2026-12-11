import React, { useCallback, useEffect, useLayoutEffect, useMemo, useRef, useState } from 'react';
import { api, type Account, type LoginOptions, type Options, type Status, type WorkDomain } from './api';
import { DEFAULT_BOSS_KEY, matchesBossKey } from './bossKey';
import { ActivitiesView } from './components/ActivitiesView';
import { ConsoleDrawer } from './components/ConsoleDrawer';
import { FriendsView } from './components/FriendsView';
import { LoginView } from './components/LoginView';
import { MainWorkspace } from './components/MainWorkspace';
import { BossKeyDialog } from './components/QuickActions';
import { GlobalConfigModal } from './components/SettingsView';
import { Sidebar, type NavView } from './components/Sidebar';
import { createStorageWindows } from './components/StorageView';
import { System20View } from './components/System20View';
import { Titlebar, type MainTab } from './components/Titlebar';

function parseHashView(): NavView | null {
  const h = window.location.hash.replace(/^#/, '');
  if (h === 'friends' || h === 'main' || h === 'activities') {
    return h;
  }
  return null;
}

export default function App() {
  const [accounts, setAccounts] = useState<Account[]>([]);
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
  const [view, setView] = useState<NavView>(() => parseHashView() ?? 'main');
  const [mainTab, setMainTab] = useState<MainTab>('NC');
  const [mobileOpen, setMobileOpen] = useState(false);
  const [prefillQq, setPrefillQq] = useState('');
  const [loginNotice, setLoginNotice] = useState('');
  const [workNotice, setWorkNotice] = useState<{ selection: typeof selection; message: string } | null>(null);
  const workRequest = useRef(0);
  const keepLoginOpen = useRef(false);
  const loginSelectionRevision = useRef(0);
  const [bossHidden, setBossHidden] = useState(false);
  const [bossKeyAccountId, setBossKeyAccountId] = useState<number | null>(null);
  const [globalConfigOpen, setGlobalConfigOpen] = useState(false);
  const [isDark, setIsDark] = useState<boolean>(() => {
    try {
      return localStorage.getItem('qqhelper-skin') === 'dark' || window.location.hash.includes('dark');
    } catch {
      return false;
    }
  });

  // 同步暗色/亮色主题到 body.dark
  useEffect(() => {
    document.body.classList.toggle('dark', isDark);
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
      /* ignore */
    }
  }, []);

  const refreshDetail = useCallback(async () => {
    if (activeSelection.current !== selection) return;
    if (sel == null) {
      setDetail(null);
      return;
    }
    try {
      const d = await api.account(sel);
      if (activeSelection.current !== selection || d.account.id !== sel) return;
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
    } catch {
      /* ignore */
    }
  }, [sel, selection]);

  useEffect(() => {
    void refreshAccounts();
  }, [refreshAccounts]);

  // 订阅后端单账号隔离事件（auth_expires / auth_success / state_change）
  useEffect(() => {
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
  }, [refreshAccounts, storageWindows]);

  useEffect(() => {
    void refreshDetail();
  }, [refreshDetail]);

  useEffect(() => {
    if (sel == null) return;
    const t = window.setInterval(() => {
      void refreshDetail();
      void refreshAccounts();
    }, 5000);
    return () => window.clearInterval(t);
  }, [sel, refreshDetail, refreshAccounts]);

  const applyOptions = (options: Options) => {
    setDetail(current => activeSelection.current === selection && current?.account.id === selection.id
      ? { ...current, options } : current);
  };
  const applyStatus = (status: Status) => {
    setDetail(current => activeSelection.current === selection && current?.account.id === selection.id
      ? { ...current, status } : current);
  };

  const hasAccount = sel != null && detail?.account.id === sel && detail.status.loggedIn;
  const st = hasAccount ? detail.status : null;
  const bossKey = hasAccount ? String(detail.options.global.bossKey ?? DEFAULT_BOSS_KEY).trim() : '';
  const bossKeyDialogOpen = hasAccount && bossKeyAccountId === sel && detail.account.id === sel;

  // 标题栏状态徽标
  useEffect(() => {
    document.title = bossHidden ? 'QQ农牧助手' : st
      ? `${st.stateText} · ${detail?.account.qq || 'QQ农牧助手'}`
      : 'QQ农牧助手 · 请登录账号';
  }, [st, detail, bossHidden]);

  useEffect(() => {
    if (!bossKey || bossKeyDialogOpen || globalConfigOpen) return;
    const onKey = (e: KeyboardEvent) => {
      if (matchesBossKey(bossKey, e)) {
        e.preventDefault();
        setBossHidden((v) => !v);
      }
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [bossKey, bossKeyDialogOpen, globalConfigOpen]);

  const handleSelectAccount = async (a: Account) => {
    loginSelectionRevision.current++;
    if (!a.loggedIn) {
      keepLoginOpen.current = true;
      setSel(null);
      setDetail(null);
      setPrefillQq(a.qq);
      setLoginNotice(`账号 ${a.qq} 当前未登录，请使用快速登录或扫码授权`);
      return;
    }
    keepLoginOpen.current = false;
    setLoginNotice('');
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
    setView('main');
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
      setView('main');
    });
  }, [refreshAccounts]);

  const handleDeleteAccount = async (a: Account) => {
    if (!window.confirm(`确定要移除账号记录「${a.nickname || a.qq}」吗？`)) return;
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
      setLoginNotice('已退出当前账号，后台任务已停止');
    }
    await refreshAccounts();
  };

  const handleToggleWork = async (domain?: WorkDomain) => {
    if (sel == null || !st) return;
    const domainStatus = domain ? st.workDomains?.[domain] : undefined;
    const state = domainStatus?.state ?? st.state;
    const request = ++workRequest.current;
    setWorkNotice(null);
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
    }
    if (message && activeSelection.current === selection && request === workRequest.current) {
      setWorkNotice({ selection, message });
    }
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  const handleResumeActive = async () => {
    if (sel == null || !detail) return;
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
  };

  const handleSystemAction = async (action: 'clearStats' | 'rest' | 'monitor') => {
    if (sel == null || !hasAccount) return;
    await api.system(sel, action, action === 'rest' ? 300 : undefined);
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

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
        isMonitoring={st?.state === 'monitoring'}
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
        onSystemAction={(a) => void handleSystemAction(a)}
        onLogout={() => void handleLogout()}
      />

      <div className="mac-main-pane">
        <Titlebar
          currentView={view}
          hasAccount={hasAccount}
          status={st}
          mainTab={mainTab}
          isDark={isDark}
          onChangeMainTab={setMainTab}
          onOpenMobileMenu={() => setMobileOpen(true)}
          onToggleWork={(domain) => void handleToggleWork(domain)}
          onResume={() => void handleResumeActive()}
          onOpenGlobalSettings={() => setGlobalConfigOpen(true)}
          onToggleTheme={() => setIsDark((d) => !d)}
          onConfigureBossKey={() => setBossKeyAccountId(sel)}
          onHideWorkspace={() => setBossHidden(true)}
        />

        {hasAccount && workNotice?.selection === selection && (
          <div className="mac-notice mac-notice--warn" role="alert"><span>{workNotice.message}</span></div>
        )}
        <main className="mac-stage">
          {!hasAccount ? (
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
              <MainWorkspace
                key={sel}
                ranchTimeMode={ranchTimeMode}
                visible={view === 'main' && mainTab !== 'SYS20'}
                id={sel}
                status={detail.status}
                tab={mainTab === 'MC' ? 'MC' : 'NC'}
                options={detail.options}
                storageWindows={storageWindows}
                onSavedOptions={applyOptions}
                onStatusUpdate={applyStatus}
              />
              {view === 'main' && mainTab === 'SYS20' && (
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
              <ConsoleDrawer accountId={sel} />
              <GlobalConfigModal
                id={sel}
                options={detail.options}
                open={globalConfigOpen}
                onSaved={applyOptions}
                onClose={() => setGlobalConfigOpen(false)}
              />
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
              <span className="mac-statusbar-item">未登录 · 请先登录 QQ 账号后再开始托管</span>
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
    </div>
  );
}
