import React from 'react';
import type { NavView } from '../navigation';
import { IconActivity, IconGrid, IconMenu, IconPaw, IconSprout } from './Icons';

const TABS: Array<{ id: NavView; label: string; icon: React.ReactNode }> = [
  { id: 'overview', label: '总览', icon: <IconGrid size={18} /> },
  { id: 'farm', label: '农场', icon: <IconSprout size={18} /> },
  { id: 'ranch', label: '牧场', icon: <IconPaw size={18} /> },
  { id: 'activities', label: '活动', icon: <IconActivity size={18} /> },
];

interface MobileTabBarProps {
  current: NavView;
  onSelect: (view: NavView) => void;
  onOpenMore: () => void;
}

/** 窄屏底部导航：四个最常用页面，其余页面在「更多」打开的侧栏里。 */
export function MobileTabBar({ current, onSelect, onOpenMore }: MobileTabBarProps) {
  return (
    <nav className="mac-tabbar" aria-label="底部导航">
      {TABS.map((t) => (
        <button key={t.id} type="button" aria-current={current === t.id ? 'page' : undefined}
          className={current === t.id ? 'is-active' : undefined} onClick={() => onSelect(t.id)}>
          {t.icon}<span>{t.label}</span>
        </button>
      ))}
      <button type="button" onClick={onOpenMore}><IconMenu size={18} /><span>更多</span></button>
    </nav>
  );
}
