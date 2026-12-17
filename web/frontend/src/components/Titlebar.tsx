import React from 'react';
import type { PublicWebUser, Status, WorkDomain } from '../api';
import { AccountMenu } from './AccountMenu';
import { IconMenu, IconMoon, IconPlay, IconRefresh, IconStop, IconSun } from './Icons';
import { StatusPill } from './MacControls';
import type { NavView } from '../navigation';
import { QuickActions } from './QuickActions';
import { UserMenu } from './UserMenu';

export type MainTab = 'NC' | 'MC' | 'SYS20';

interface TitlebarProps {
  currentView: NavView;
  hasAccount: boolean;
  status: Status | null;
  mainTab?: MainTab;
  isDark: boolean;
  busyWork?: boolean;
  busyResume?: boolean;
  webUser?: PublicWebUser | null;
  onChangeMainTab?: (tab: MainTab) => void;
  onOpenMobileMenu: () => void;
  onToggleWork: (domain?: WorkDomain) => void;
  onResume: () => void;
  onOpenGlobalSettings?: () => void;
  onToggleTheme: () => void;
  onConfigureBossKey: () => void;
  onHideWorkspace: () => void;
  onSystemAction?: (action: 'clearStats' | 'rest' | 'monitor') => void;
  onLogoutQq?: () => void;
  onOpenChangePassword?: () => void;
  onOpenAdminUsers?: () => void;
  onLogoutWeb?: () => void;
}

const VIEW_TITLES: Record<NavView, string> = {
  overview: '总览',
  farm: '农场',
  ranch: '牧场',
  system20: '2.0 系统',
  activities: '互动活动',
  friends: '好友',
  assets: '资产',
  logs: '运行日志',
  settings: '账号设置',
};

/** 当前页面对应的工作域；总览等页面控制整个账号。 */
export function viewDomain(view: NavView): WorkDomain | undefined {
  if (view === 'farm') return 'farm';
  if (view === 'ranch') return 'ranch';
  return undefined;
}

export function Titlebar({
  currentView,
  hasAccount,
  status,
  isDark,
  busyWork = false,
  busyResume = false,
  webUser,
  onOpenMobileMenu,
  onToggleWork,
  onResume,
  onToggleTheme,
  onConfigureBossKey,
  onHideWorkspace,
  onSystemAction,
  onLogoutQq,
  onOpenChangePassword,
  onOpenAdminUsers,
  onLogoutWeb,
}: TitlebarProps) {
  const title = hasAccount ? VIEW_TITLES[currentView] ?? '总览' : '添加 QQ 挂机账号';
  const domain = viewDomain(currentView);
  const domainStatus = domain ? status?.workDomains?.[domain] : undefined;
  const workState = domainStatus?.state ?? status?.state;
  const isWorking = workState === 'working' || workState === 'resting' || Boolean(domainStatus?.reason);
  const workLabel = domain === 'farm' ? '农场' : domain === 'ranch' ? '牧场' : '工作';
  const domainText = domainStatus?.reason ?? (domainStatus?.state === 'resting' ? '休息中……'
    : domainStatus?.state === 'working' ? '工作中……'
    : domainStatus?.state === 'idle' ? '空闲中' : status?.stateText);

  return (
    <header className="mac-titlebar">
      <div className="mac-titlebar-left">
        <button type="button" className="mac-mobile-menu-btn" aria-label="打开侧边栏" onClick={onOpenMobileMenu}>
          <IconMenu size={16} />
        </button>
        <div className="mac-titlebar-heading">
          <div className="mac-titlebar-title-row">
            <h1 className="mac-view-title">{title}</h1>
            {hasAccount && status && (
              <span className="mac-hide-xs">
                <StatusPill state={domainStatus?.state ?? status.state} text={domainText ?? status.stateText} />
              </span>
            )}
          </div>
          <div className="mac-view-subtitle">
            {hasAccount && status ? `${status.nickname || status.qq} · QQ ${status.qq}` : '扫码、快速登录或导入授权凭据'}
          </div>
        </div>
      </div>

      <div className="mac-titlebar-right">
        {hasAccount && status && status.loggedIn && (
          <>
            <button type="button" className={`mac-btn ${isWorking ? 'mac-btn--danger' : 'mac-btn--primary'}`}
              disabled={busyWork} onClick={() => onToggleWork(domain)}>
              {isWorking ? <IconStop size={12} /> : <IconPlay size={12} />}
              <span>{busyWork ? '处理中…' : `${isWorking ? '停止' : '开始'}${workLabel}`}</span>
            </button>
            <button type="button" className="mac-btn mac-btn--ghost mac-btn--icon" disabled={busyResume} onClick={onResume}
              title={busyResume ? '正在刷新会话…' : '刷新登录会话并同步状态'} aria-label="刷新会话">
              <IconRefresh size={14} />
            </button>
            {onSystemAction && onLogoutQq && (
              <AccountMenu name={status.nickname || status.qq} qq={status.qq} isMonitoring={status.state === 'monitoring'}
                onSystemAction={onSystemAction} onLogout={onLogoutQq} />
            )}
          </>
        )}
        <span className="mac-titlebar-sep mac-hide-xs" aria-hidden="true" />
        <button type="button" className="mac-btn mac-btn--ghost mac-btn--icon mac-hide-xs" onClick={onToggleTheme}
          title={isDark ? '切换为亮色外观' : '切换为暗色外观'} aria-label={isDark ? '切换为亮色外观' : '切换为暗色外观'}>
          {isDark ? <IconSun size={15} /> : <IconMoon size={15} />}
        </button>
        {webUser && (
          <UserMenu
            user={webUser}
            isDark={isDark}
            onToggleTheme={onToggleTheme}
            onOpenChangePassword={() => onOpenChangePassword?.()}
            onOpenAdminUsers={() => onOpenAdminUsers?.()}
            onLogoutWeb={() => onLogoutWeb?.()}
          />
        )}
        <QuickActions hasAccount={hasAccount} onConfigureBossKey={onConfigureBossKey} onHideWorkspace={onHideWorkspace} />
      </div>
    </header>
  );
}
