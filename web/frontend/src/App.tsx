import React, { useCallback, useEffect, useState } from 'react';
import { api, type Account, type Options, type Status } from './api';
import { ConsoleDrawer } from './components/ConsoleDrawer';
import { FriendsView } from './components/FriendsView';
import { LoginView } from './components/LoginView';
import { MainWorkspace } from './components/MainWorkspace';
import { SettingsView } from './components/SettingsView';
import { SharkView } from './components/SharkView';
import { Sidebar, type NavView } from './components/Sidebar';
import { System20View } from './components/System20View';
import { Titlebar, type MainTab } from './components/Titlebar';

function parseHashView(): NavView | null {
  const h = window.location.hash.replace(/^#/, '');
  if (h === 'friends' || h === 'opts' || h === 'main' || h === 'shark') {
    return h;
  }
  return null;
}

export default function App() {
  const [accounts, setAccounts] = useState<Account[]>([]);
  const [sel, setSel] = useState<number | null>(null);
  const [detail, setDetail] = useState<{ account: Account; options: Options; status: Status } | null>(null);
  const [view, setView] = useState<NavView>(() => parseHashView() ?? 'main');
  const [mainTab, setMainTab] = useState<MainTab>('NC');
  const [mobileOpen, setMobileOpen] = useState(false);
  const [prefillQq, setPrefillQq] = useState('');
  const [loginNotice, setLoginNotice] = useState('');
  const [bossHidden, setBossHidden] = useState(false);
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
    try {
      const list = await api.accounts();
      setAccounts(list);
      setSel((prev) => {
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
    if (sel == null) {
      setDetail(null);
      return;
    }
    try {
      const d = await api.account(sel);
      if (!d.status.loggedIn) {
        setDetail(null);
        setSel(null);
        setPrefillQq(d.account.qq);
        setLoginNotice(`账号 ${d.account.qq} 登录会话已过期或未登录，请重新登录`);
        return;
      }
      setDetail(d);
    } catch {
      /* ignore */
    }
  }, [sel]);

  useEffect(() => {
    void refreshAccounts();
  }, [refreshAccounts]);

  // 订阅后端单账号隔离事件（auth_expires / auth_success / state_change）
  useEffect(() => {
    return api.accountEvents((ev) => {
      if (ev.type === 'auth_expires') {
        void refreshAccounts();
        setSel((cur) => {
          if (cur === ev.accountId) {
            setDetail(null);
            setPrefillQq(ev.qq);
            setLoginNotice(ev.reason || `账号 ${ev.qq} 授权已过期，请重新扫码授权`);
            return null;
          }
          return cur;
        });
      } else if (ev.type === 'auth_success' || ev.type === 'state_change') {
        void refreshAccounts();
      }
    });
  }, [refreshAccounts]);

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

  const hasAccount = sel != null && detail != null && detail.status.loggedIn;
  const st = hasAccount ? detail.status : null;

  // 标题栏状态徽标
  useEffect(() => {
    document.title = st
      ? `${st.stateText} · ${detail?.account.qq || 'QQ农牧助手'}`
      : 'QQ农牧助手 · 请登录账号';
  }, [st, detail]);

  // 老板键快捷键监听（默认 Ctrl+Alt+H，按偏好设置 global.bossKey 生效）
  useEffect(() => {
    const combo = String(detail?.options?.global?.bossKey ?? '').trim().toLowerCase();
    if (!combo) return;
    const parts = combo.split('+').map((p) => p.trim()).filter(Boolean);
    const needCtrl = parts.includes('ctrl') || parts.includes('control');
    const needAlt = parts.includes('alt');
    const needShift = parts.includes('shift');
    const mainKey = parts.find((p) => !['ctrl', 'control', 'alt', 'shift'].includes(p)) ?? '';
    const onKey = (e: KeyboardEvent) => {
      if (
        e.ctrlKey === needCtrl &&
        e.altKey === needAlt &&
        e.shiftKey === needShift &&
        mainKey &&
        e.key.toLowerCase() === mainKey
      ) {
        e.preventDefault();
        setBossHidden((v) => !v);
      }
    };
    window.addEventListener('keydown', onKey);
    return () => window.removeEventListener('keydown', onKey);
  }, [detail?.options?.global?.bossKey]);

  const handleSelectAccount = async (a: Account) => {
    if (!a.loggedIn) {
      setSel(null);
      setDetail(null);
      setPrefillQq(a.qq);
      setLoginNotice(`账号 ${a.qq} 当前未登录，请输入密码或扫码完成登录`);
      return;
    }
    setLoginNotice('');
    setSel(a.id);
  };

  const handleResumeAccount = async (a: Account) => {
    const r = await api.resume(a.id);
    if (r.ok === false || !r.status.loggedIn) {
      setPrefillQq(a.qq);
      setLoginNotice(r.message ?? `账号 ${a.qq} 尚未登录或会话已过期，请重新登录`);
      setSel(null);
      setDetail(null);
      await refreshAccounts();
      return;
    }
    setLoginNotice('');
    await refreshAccounts();
    setSel(a.id);
    setView('main');
  };

  const handleDeleteAccount = async (a: Account) => {
    if (!window.confirm(`确定要移除账号记录「${a.nickname || a.qq}」吗？`)) return;
    await api.deleteAccount(a.id);
    if (sel === a.id) {
      setSel(null);
      setDetail(null);
    }
    await refreshAccounts();
  };

  const handleLogout = async () => {
    if (sel == null) return;
    await api.logout(sel);
    setSel(null);
    setDetail(null);
    setLoginNotice('已退出当前账号，后台任务已停止');
    await refreshAccounts();
  };

  const handleToggleWork = async () => {
    if (sel == null || !st) return;
    if (st.state === 'working') {
      await api.stop(sel);
    } else {
      const r = await api.start(sel);
      if (r.ok === false && r.message) {
        setLoginNotice(r.message);
      }
    }
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  const handleResumeActive = async () => {
    if (sel == null || !detail) return;
    const r = await api.resume(sel);
    if (r.ok === false || !r.status.loggedIn) {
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

  if (bossHidden) {
    const combo = String(detail?.options?.global?.bossKey ?? 'Ctrl+Alt+H');
    return (
      <div
        style={{
          height: '100vh',
          display: 'flex',
          flexDirection: 'column',
          alignItems: 'center',
          justifyContent: 'center',
          gap: 12,
          background: 'var(--bg-canvas)',
          color: 'var(--text-tertiary)',
        }}
      >
        <div style={{ fontSize: 14 }}>工作区已通过老板键隐藏（后台托管仍在运行）</div>
        <button type="button" className="mac-btn mac-btn--sm" onClick={() => setBossHidden(false)}>
          恢复窗口（{combo}）
        </button>
      </div>
    );
  }

  return (
    <div className="mac-shell">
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
          onToggleWork={() => void handleToggleWork()}
          onResume={() => void handleResumeActive()}
          onToggleTheme={() => setIsDark((d) => !d)}
        />

        <main className="mac-stage">
          {view === 'shark' ? (
            <SharkView accountId={sel} />
          ) : !hasAccount ? (
            <LoginView
              accounts={accounts}
              prefillQq={prefillQq}
              externalNotice={loginNotice}
              onResume={(a) => void handleResumeAccount(a)}
              onDeleteAccount={(a) => void handleDeleteAccount(a)}
              onDone={(acc) => {
                setLoginNotice('');
                void refreshAccounts().then(() => {
                  setSel(acc.id);
                  setView('main');
                });
              }}
            />
          ) : (
            <>
              {view === 'main' && mainTab !== 'SYS20' && (
                <MainWorkspace
                  id={sel}
                  status={detail.status}
                  tab={mainTab}
                  options={detail.options}
                  onSavedOptions={(o) => setDetail((d) => (d ? { ...d, options: o } : d))}
                  onStatusUpdate={(s) => setDetail((d) => (d ? { ...d, status: s } : d))}
                />
              )}
              {view === 'main' && mainTab === 'SYS20' && (
                <System20View
                  id={sel}
                  status={detail.status}
                  options={detail.options}
                  onSavedOptions={(o) => setDetail((d) => (d ? { ...d, options: o } : d))}
                  onStatusUpdate={(s) => setDetail((d) => (d ? { ...d, status: s } : d))}
                />
              )}
              {view === 'friends' && <FriendsView id={sel} />}
              {view === 'opts' && (
                <SettingsView
                  id={sel}
                  options={detail.options}
                  onSaved={(o) => setDetail((d) => (d ? { ...d, options: o } : d))}
                />
              )}
              {view !== 'opts' && <ConsoleDrawer accountId={sel} />}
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
