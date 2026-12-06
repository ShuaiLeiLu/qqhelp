import React, { useCallback, useEffect, useState } from 'react';
import { api, type Account, type Options, type Status } from './api';
import { BagView } from './components/BagView';
import { ConsoleDrawer } from './components/ConsoleDrawer';
import { FriendsView } from './components/FriendsView';
import { IconEyeOff } from './components/Icons';
import { LoginView } from './components/LoginView';
import { MainWorkspace } from './components/MainWorkspace';
import { SettingsView } from './components/SettingsView';
import { ShopView } from './components/ShopView';
import { Sidebar, type NavView, type UpdateInfo } from './components/Sidebar';
import { StorageView } from './components/StorageView';
import { Titlebar } from './components/Titlebar';

function parseHashView(): NavView | null {
  const h = window.location.hash.replace(/^#/, '');
  if (h === 'friends' || h === 'shop' || h === 'bag' || h === 'storage' || h === 'opts' || h === 'main') {
    return h;
  }
  return null;
}

export default function App() {
  const [accounts, setAccounts] = useState<Account[]>([]);
  const [sel, setSel] = useState<number | null>(null);
  const [detail, setDetail] = useState<{ account: Account; options: Options; status: Status } | null>(null);
  const [view, setView] = useState<NavView>(() => parseHashView() ?? 'main');
  const [mainTab, setMainTab] = useState<'NC' | 'MC'>('NC');
  const [upd, setUpd] = useState<UpdateInfo | null>(null);
  const [boss, setBoss] = useState(false);
  const [mobileOpen, setMobileOpen] = useState(false);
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

  // 监听 URL hash 变化（兼容 #friends/#shop/#bag/#storage/#opts/#dark）
  useEffect(() => {
    const onHash = () => {
      const hv = parseHashView();
      if (hv) setView(hv);
      if (window.location.hash.includes('dark')) setIsDark(true);
    };
    window.addEventListener('hashchange', onHash);
    return () => window.removeEventListener('hashchange', onHash);
  }, []);

  // 老板键（THotKeyForm）：匹配修饰键+键值 → 隐藏主内容
  useEffect(() => {
    const h = (e: KeyboardEvent) => {
      const spec = String(detail?.options.global.bossKey ?? '').trim();
      if (!spec) return;
      const parts = spec
        .toLowerCase()
        .split('+')
        .map((s) => s.trim())
        .filter(Boolean);
      if (!parts.length) return;
      const key = parts[parts.length - 1];
      const needCtrl = parts.includes('ctrl');
      const needAlt = parts.includes('alt');
      const needShift = parts.includes('shift');
      if (key.length === 1 && e.key.toLowerCase() !== key) return;
      if (needCtrl !== e.ctrlKey || needAlt !== e.altKey || needShift !== e.shiftKey) return;
      if (['control', 'alt', 'shift', 'meta'].includes(key)) return;
      e.preventDefault();
      setBoss((b) => !b);
    };
    window.addEventListener('keydown', h);
    return () => window.removeEventListener('keydown', h);
  }, [detail]);

  useEffect(() => {
    void api.updateCheck().then(setUpd).catch(() => {
      /* 更新服务器不可达 */
    });
  }, []);

  const refreshAccounts = useCallback(async () => {
    try {
      const list = await api.accounts();
      setAccounts(list);
      setSel((prev) => (prev == null && list.length > 0 ? list[0].id : prev));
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
      setDetail(d);
    } catch {
      /* ignore */
    }
  }, [sel]);

  useEffect(() => {
    void refreshAccounts();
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

  // 标题栏状态徽标
  useEffect(() => {
    document.title = detail
      ? `${detail.status.stateText} · ${detail.account.qq || 'QQ农牧助手'}`
      : 'QQ农牧助手 · 网页版';
  }, [detail]);

  const handleToggleWork = async () => {
    if (sel == null || !detail) return;
    if (detail.status.state === 'working') {
      await api.stop(sel);
    } else {
      await api.start(sel);
    }
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  const handleResume = async () => {
    if (sel == null) return;
    await api.resume(sel);
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  const handleSystemAction = async (action: 'clearStats' | 'rest' | 'monitor') => {
    if (sel == null) return;
    await api.system(sel, action, action === 'rest' ? 300 : undefined);
    await Promise.all([refreshDetail(), refreshAccounts()]);
  };

  const handleToggleFullscreen = () => {
    if (!document.fullscreenElement) {
      void document.documentElement.requestFullscreen?.().catch(() => {});
    } else {
      void document.exitFullscreen?.().catch(() => {});
    }
  };

  const hasAccount = sel != null && detail != null;
  const st = detail?.status ?? null;

  return (
    <div className="mac-shell">
      <Sidebar
        accounts={accounts}
        selectedId={sel}
        currentView={view}
        isDark={isDark}
        isMonitoring={st?.state === 'monitoring'}
        mobileOpen={mobileOpen}
        upd={upd}
        onCloseMobile={() => setMobileOpen(false)}
        onSelectAccount={(id) => {
          setSel(id);
          setBoss(false);
        }}
        onAddAccount={() => {
          setSel(null);
          setDetail(null);
          setBoss(false);
        }}
        onSelectView={(v) => {
          setView(v);
          setBoss(false);
        }}
        onToggleTheme={() => setIsDark((d) => !d)}
        onToggleBoss={() => setBoss((b) => !b)}
        onSystemAction={(a) => void handleSystemAction(a)}
        onRestart={() => window.location.reload()}
        onToggleFullscreen={handleToggleFullscreen}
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
          onResume={() => void handleResume()}
          onToggleTheme={() => setIsDark((d) => !d)}
        />

        <main className="mac-stage">
          {boss ? (
            <div className="mac-boss-screen">
              <div className="mac-boss-icon">
                <IconEyeOff size={24} />
              </div>
              <div style={{ fontSize: 15, fontWeight: 600, color: 'var(--text-primary)' }}>
                老板键模式已开启
              </div>
              <div style={{ fontSize: 13, maxWidth: 340 }}>
                主内容已临时隐藏，后台任务仍在正常运行。再次按下老板键或点击下方按钮即可恢复显示。
              </div>
              <button
                type="button"
                className="mac-btn mac-btn--primary"
                onClick={() => setBoss(false)}
              >
                恢复主界面
              </button>
            </div>
          ) : !hasAccount ? (
            <LoginView
              accounts={accounts}
              onResume={(a) => {
                void api.resume(a.id).then(() => {
                  void refreshAccounts();
                  setSel(a.id);
                  setView('main');
                });
              }}
              onDone={(acc) => {
                void refreshAccounts();
                setSel(acc.id);
                setView('main');
              }}
            />
          ) : (
            <>
              {view === 'main' && <MainWorkspace id={sel} status={detail.status} tab={mainTab} />}
              {view === 'shop' && <ShopView id={sel} />}
              {view === 'bag' && <BagView id={sel} />}
              {view === 'storage' && <StorageView id={sel} />}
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

        {/* 底部原生 macOS 状态栏 */}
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
                {st.shutdownIn != null && (
                  <>
                    <span className="mac-statusbar-sep" />
                    <span className="mac-statusbar-item tabular" style={{ color: 'var(--red-text)' }}>
                      距离自动关机还剩 {st.shutdownIn} 秒
                    </span>
                  </>
                )}
              </>
            ) : (
              <span className="mac-statusbar-item">就绪 · 请选择或登录 QQ 账号</span>
            )}
          </div>
          <div className="mac-statusbar-group">
            <span className="mac-statusbar-item tabular">
              {st ? `服务器 ${new Date(st.serverTime).toLocaleTimeString('zh-CN')}` : 'QQ农牧助手 V1.547'}
            </span>
          </div>
        </footer>
      </div>
    </div>
  );
}
