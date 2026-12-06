import React, { useEffect, useRef, useState } from 'react';
import type { Status } from '../api';
import {
  IconHeart,
  IconMenu,
  IconMoon,
  IconPaw,
  IconPlay,
  IconRefresh,
  IconSprout,
  IconStop,
  IconSun,
} from './Icons';
import { SegmentedControl, StatusPill } from './MacControls';
import type { NavView } from './Sidebar';

interface TitlebarProps {
  currentView: NavView;
  hasAccount: boolean;
  status: Status | null;
  mainTab: 'NC' | 'MC';
  isDark: boolean;
  onChangeMainTab: (tab: 'NC' | 'MC') => void;
  onOpenMobileMenu: () => void;
  onToggleWork: () => void;
  onResume: () => void;
  onToggleTheme: () => void;
}

const VIEW_META: Record<NavView, { title: string; subtitle: string }> = {
  main: { title: '主面板', subtitle: '农场与牧场实时托管' },
  bag: { title: '我的背包', subtitle: '种子、工具与鱼食管理' },
  storage: { title: '我的仓库', subtitle: '收获作物、成鱼与加工成品' },
  shop: { title: '农场商店', subtitle: '全量种子目录与批量购买' },
  friends: { title: '好友名单', subtitle: '白名单、祝福、送礼与互加好友' },
  opts: { title: '偏好设置', subtitle: '农场、牧场与全局策略配置' },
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
  const [donateOpen, setDonateOpen] = useState(false);
  const popRef = useRef<HTMLDivElement>(null);

  useEffect(() => {
    if (!donateOpen) return;
    const h = (e: MouseEvent) => {
      if (popRef.current && !popRef.current.contains(e.target as Node)) {
        setDonateOpen(false);
      }
    };
    window.addEventListener('mousedown', h);
    return () => window.removeEventListener('mousedown', h);
  }, [donateOpen]);

  const meta = hasAccount
    ? VIEW_META[currentView]
    : { title: '账号登录', subtitle: '普通密码、扫码或快速恢复会话' };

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
            value={mainTab}
            onChange={onChangeMainTab}
            options={[
              { value: 'NC', label: '农场', icon: <IconSprout size={14} /> },
              { value: 'MC', label: '牧场', icon: <IconPaw size={14} /> },
            ]}
          />
        </div>
      )}

      <div className="mac-titlebar-right">
        {hasAccount && status && (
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
              title="恢复账号登录会话并刷新状态"
            >
              <IconRefresh size={13} />
              <span className="mac-hide-xs">重新登录</span>
            </button>
          </>
        )}

        <div className="mac-popover-wrap" ref={popRef}>
          <button
            type="button"
            className="mac-btn mac-btn--ghost"
            onClick={() => setDonateOpen((o) => !o)}
            aria-expanded={donateOpen}
            title="打赏助手"
          >
            <IconHeart size={14} />
            <span className="mac-hide-xs">打赏助手</span>
          </button>
          {donateOpen && (
            <div className="mac-popover" role="dialog" aria-label="打赏与关于">
              <div style={{ fontWeight: 600, fontSize: 13 }}>QQ农牧助手 · 网页版</div>
              <div style={{ fontSize: 12, color: 'var(--text-secondary)', lineHeight: 1.55 }}>
                原软件 QQHelper V1.547 的网页端重实现，支持农场、牧场、鱼塘与多账号服务端托管。
              </div>
              <div style={{ display: 'flex', gap: 6, marginTop: 4 }}>
                <a
                  className="mac-btn mac-btn--primary mac-btn--sm"
                  style={{ flex: 1, textDecoration: 'none' }}
                  href="http://www.qqhelper.net"
                  target="_blank"
                  rel="noreferrer"
                >
                  访问官网
                </a>
                <button
                  type="button"
                  className="mac-btn mac-btn--sm"
                  onClick={() => setDonateOpen(false)}
                >
                  关闭
                </button>
              </div>
            </div>
          )}
        </div>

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
