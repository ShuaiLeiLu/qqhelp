import React from 'react';
import type { Status } from '../api';
import {
  IconMenu,
  IconMoon,
  IconPaw,
  IconPlay,
  IconRefresh,
  IconSparkles,
  IconSprout,
  IconStop,
  IconSun,
} from './Icons';
import { SegmentedControl, StatusPill } from './MacControls';
import type { NavView } from './Sidebar';

export type MainTab = 'NC' | 'MC' | 'SYS20';

interface TitlebarProps {
  currentView: NavView;
  hasAccount: boolean;
  status: Status | null;
  mainTab: MainTab;
  isDark: boolean;
  onChangeMainTab: (tab: MainTab) => void;
  onOpenMobileMenu: () => void;
  onToggleWork: () => void;
  onResume: () => void;
  onToggleTheme: () => void;
}

const VIEW_META: Record<NavView, { title: string; subtitle: string }> = {
  main: { title: '主面板', subtitle: '农场、牧场与 2.0 系统实时托管' },
  friends: { title: '好友名单', subtitle: '双击查看好友农牧场 · 白名单、祝福与送礼' },
  opts: { title: '偏好设置', subtitle: '农场、牧场与全局策略配置' },
  shark: { title: '插件功能', subtitle: 'shark 插件功能库 · 农场/牧场目录' },
};

export function Titlebar({
  currentView,
  hasAccount,
  status,
  mainTab,
  isDark,
  onChangeMainTab,
  onOpenMobileMenu,
  onToggleWork,
  onResume,
  onToggleTheme,
}: TitlebarProps) {
  const meta = hasAccount
    ? VIEW_META[currentView]
    : { title: '账号登录', subtitle: '普通密码、扫码或恢复会话' };

  const isWorking = status?.state === 'working';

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
                <StatusPill state={status.state} text={status.stateText} />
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
              onClick={onToggleWork}
            >
              {isWorking ? <IconStop size={12} /> : <IconPlay size={12} />}
              <span>{isWorking ? '停止工作' : '开始工作'}</span>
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
      </div>
    </header>
  );
}
