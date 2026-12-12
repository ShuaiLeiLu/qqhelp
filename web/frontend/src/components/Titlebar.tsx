import React from 'react';
import type { PublicWebUser, Status, WorkDomain } from '../api';
import {
  IconMenu,
  IconMoon,
  IconPaw,
  IconPlay,
  IconRefresh,
  IconSettings,
  IconSparkles,
  IconSprout,
  IconStop,
  IconSun,
} from './Icons';
import { SegmentedControl, StatusPill } from './MacControls';
import { QuickActions } from './QuickActions';
import type { NavView } from './Sidebar';
import { UserMenu } from './UserMenu';

export type MainTab = 'NC' | 'MC' | 'SYS20';

interface TitlebarProps {
  currentView: NavView;
  hasAccount: boolean;
  status: Status | null;
  mainTab: MainTab;
  isDark: boolean;
  webUser?: PublicWebUser | null;
  onChangeMainTab: (tab: MainTab) => void;
  onOpenMobileMenu: () => void;
  onToggleWork: (domain?: WorkDomain) => void;
  onResume: () => void;
  onOpenGlobalSettings: () => void;
  onToggleTheme: () => void;
  onConfigureBossKey: () => void;
  onHideWorkspace: () => void;
  onOpenChangePassword?: () => void;
  onOpenAdminUsers?: () => void;
  onLogoutWeb?: () => void;
}

const VIEW_META: Record<NavView, { title: string; subtitle: string }> = {
  main: { title: '主面板', subtitle: '农场、牧场与 2.0 系统实时托管' },
  activities: { title: '互动活动', subtitle: '农场活动(71项)与牧场活动(37项)独立自动托管' },
  friends: { title: '好友名单', subtitle: '双击查看好友农牧场 · 白名单、祝福与送礼' },
};

export function Titlebar({
  currentView,
  hasAccount,
  status,
  mainTab,
  isDark,
  webUser,
  onChangeMainTab,
  onOpenMobileMenu,
  onToggleWork,
  onResume,
  onOpenGlobalSettings,
  onToggleTheme,
  onConfigureBossKey,
  onHideWorkspace,
  onOpenChangePassword,
  onOpenAdminUsers,
  onLogoutWeb,
}: TitlebarProps) {
  const meta = hasAccount
    ? VIEW_META[currentView]
    : { title: '添加 QQ 挂机账号', subtitle: '扫码、快速恢复或导入 QQ 授权凭据' };

  const domain = currentView === 'main' && mainTab !== 'SYS20' ? (mainTab === 'NC' ? 'farm' : 'ranch') : undefined;
  const domainStatus = domain ? status?.workDomains?.[domain] : undefined;
  const workState = domainStatus?.state ?? status?.state;
  const isWorking = workState === 'working' || workState === 'resting' || Boolean(domainStatus?.reason);
  const workLabel = domain === 'farm' ? '农场工作' : domain === 'ranch' ? '牧场工作' : '工作';
  const domainText = domainStatus?.reason ?? (domainStatus?.state === 'resting' ? '休息中……'
    : domainStatus?.state === 'working' ? '工作中……'
    : domainStatus?.state === 'idle' ? '空闲中' : status?.stateText);

  return (
    <header className="mac-titlebar">
      <div className="mac-titlebar-left">
        <button
          type="button"
          className="mac-mobile-menu-btn"
          aria-label="打开侧边栏"
          onClick={onOpenMobileMenu}
        >
          <IconMenu size={16} />
        </button>
        <div style={{ minWidth: 0 }}>
          <div style={{ display: 'flex', alignItems: 'center', gap: 8 }}>
            <h1 className="mac-view-title">{meta.title}</h1>
            {hasAccount && status && (
              <span className="mac-hide-xs">
                <StatusPill state={domainStatus?.state ?? status.state} text={domainText ?? status.stateText} />
              </span>
            )}
          </div>
          <div className="mac-view-subtitle">
            {hasAccount && status
              ? `${status.nickname || status.qq} · ${meta.subtitle}`
              : meta.subtitle}
          </div>
        </div>
      </div>

      {hasAccount && currentView === 'main' && (
        <div className="mac-titlebar-center">
          <SegmentedControl
            ariaLabel="主视图切换"
            value={mainTab}
            onChange={(val) => onChangeMainTab(val as MainTab)}
            options={[
              { value: 'NC', label: '农场', icon: <IconSprout size={14} /> },
              { value: 'MC', label: '牧场', icon: <IconPaw size={14} /> },
              { value: 'SYS20', label: '2.0系统', icon: <IconSparkles size={14} /> },
            ]}
          />
        </div>
      )}

      <div className="mac-titlebar-right">
        {hasAccount && status && status.loggedIn && (
          <>
            <button
              type="button"
              className={`mac-btn ${isWorking ? 'mac-btn--danger' : 'mac-btn--success'}`}
              onClick={() => onToggleWork(domain)}
            >
              {isWorking ? <IconStop size={12} /> : <IconPlay size={12} />}
              <span>{isWorking ? '停止' : '开始'}{workLabel}</span>
            </button>
            <button
              type="button"
              className="mac-btn"
              onClick={onResume}
              title="刷新登录会话并同步状态"
            >
              <IconRefresh size={13} />
              <span className="mac-hide-xs">刷新会话</span>
            </button>
            <button
              type="button"
              className="mac-btn mac-btn--ghost mac-btn--icon"
              onClick={onOpenGlobalSettings}
              title="全局系统配置"
              aria-label="全局系统配置"
            >
              <IconSettings size={15} />
            </button>
          </>
        )}

        <button
          type="button"
          className="mac-btn mac-btn--ghost mac-btn--icon"
          onClick={onToggleTheme}
          title={isDark ? '切换为亮色外观' : '切换为暗色外观'}
          aria-label={isDark ? '切换为亮色外观' : '切换为暗色外观'}
        >
          {isDark ? <IconSun size={15} /> : <IconMoon size={15} />}
        </button>
        {webUser && (
          <UserMenu
            user={webUser}
            onOpenChangePassword={() => onOpenChangePassword?.()}
            onOpenAdminUsers={() => onOpenAdminUsers?.()}
            onLogoutWeb={() => onLogoutWeb?.()}
          />
        )}
        <QuickActions
          hasAccount={hasAccount}
          onConfigureBossKey={onConfigureBossKey}
          onHideWorkspace={onHideWorkspace}
        />
      </div>
    </header>
  );
}
