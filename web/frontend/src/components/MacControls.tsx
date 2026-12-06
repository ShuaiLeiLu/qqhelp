import React, { useCallback, useEffect, useState } from 'react';
import { IconSearch, IconX } from './Icons';

/* ============ macOS NSSwitch ============ */
export function MacSwitch({
  checked,
  onChange,
  variant = 'accent',
  ariaLabel,
}: {
  checked: boolean;
  onChange: (next: boolean) => void;
  variant?: 'accent' | 'green';
  ariaLabel?: string;
}) {
  return (
    <button
      type="button"
      role="switch"
      aria-checked={checked}
      aria-label={ariaLabel}
      className={`mac-switch ${variant === 'green' ? 'mac-switch--green' : ''} ${checked ? 'is-on' : ''}`}
      onClick={() => onChange(!checked)}
    >
      <span className="mac-switch-thumb" />
    </button>
  );
}

/* ============ macOS NSSegmentedControl ============ */
export interface SegmentOption<T extends string> {
  value: T;
  label: string;
  icon?: React.ReactNode;
  badge?: number | string;
}

export function SegmentedControl<T extends string>({
  options,
  value,
  onChange,
  size = 'md',
  ariaLabel,
}: {
  options: SegmentOption<T>[];
  value: T;
  onChange: (val: T) => void;
  size?: 'md' | 'lg';
  ariaLabel?: string;
}) {
  return (
    <div
      className={`mac-segmented ${size === 'lg' ? 'mac-segmented--lg' : ''}`}
      role="tablist"
      aria-label={ariaLabel}
    >
      {options.map((opt) => (
        <button
          key={opt.value}
          type="button"
          role="tab"
          aria-selected={value === opt.value}
          className={`mac-segmented-btn ${value === opt.value ? 'is-active' : ''}`}
          onClick={() => onChange(opt.value)}
        >
          {opt.icon}
          <span>{opt.label}</span>
          {opt.badge !== undefined && (
            <span className="tabular" style={{ opacity: 0.65, fontSize: 11 }}>
              {opt.badge}
            </span>
          )}
        </button>
      ))}
    </div>
  );
}

/* ============ macOS SearchField ============ */
export function SearchField({
  value,
  onChange,
  placeholder = '搜索…',
  style,
}: {
  value: string;
  onChange: (val: string) => void;
  placeholder?: string;
  style?: React.CSSProperties;
}) {
  return (
    <div className="mac-search" style={style}>
      <span className="mac-search-ico">
        <IconSearch size={13} />
      </span>
      <input
        type="text"
        value={value}
        placeholder={placeholder}
        onChange={(e) => onChange(e.target.value)}
      />
      {value && (
        <button
          type="button"
          className="mac-search-clear"
          aria-label="清除搜索"
          onClick={() => onChange('')}
        >
          <IconX size={9} />
        </button>
      )}
    </div>
  );
}

/* ============ Semantic Status Pill ============ */
export function StatusPill({ state, text }: { state: string; text: string }) {
  const tone =
    state === 'working'
      ? 'working'
      : state === 'monitoring'
        ? 'monitoring'
        : state === 'resting'
          ? 'resting'
          : state === 'striking'
            ? 'striking'
            : 'idle';
  return (
    <span className={`mac-pill mac-pill--${tone}`}>
      <span className="mac-pill-dot" />
      <span>{text}</span>
    </span>
  );
}

/* ============ macOS Empty State ============ */
export function EmptyState({
  icon,
  title,
  desc,
}: {
  icon?: React.ReactNode;
  title: string;
  desc?: string;
}) {
  return (
    <div className="mac-empty-box">
      {icon && <div className="mac-empty-ico">{icon}</div>}
      <div className="mac-empty-title">{title}</div>
      {desc && <div className="mac-empty-desc">{desc}</div>}
    </div>
  );
}

/* ============ macOS Native Translucent Context Menu ============ */
export interface CtxMenuItem {
  label: string;
  onClick?: () => void;
}

export interface CtxMenuState {
  x: number;
  y: number;
  items: CtxMenuItem[];
}

export function useContextMenu(): [
  CtxMenuState | null,
  (e: React.MouseEvent, items: CtxMenuItem[]) => void,
  () => void,
] {
  const [menu, setMenu] = useState<CtxMenuState | null>(null);

  const open = useCallback((e: React.MouseEvent, items: CtxMenuItem[]) => {
    e.preventDefault();
    e.stopPropagation();
    const maxW = 200;
    const maxH = items.length * 32 + 16;
    const x = Math.min(e.clientX, window.innerWidth - maxW - 8);
    const y = Math.min(e.clientY, window.innerHeight - maxH - 8);
    setMenu({ x: Math.max(8, x), y: Math.max(8, y), items });
  }, []);

  const close = useCallback(() => setMenu(null), []);

  return [menu, open, close];
}

export function ContextMenu({ menu, close }: { menu: CtxMenuState | null; close: () => void }) {
  useEffect(() => {
    if (!menu) return;
    const onDown = () => close();
    const onKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape') close();
    };
    window.addEventListener('click', onDown);
    window.addEventListener('keydown', onKey);
    return () => {
      window.removeEventListener('click', onDown);
      window.removeEventListener('keydown', onKey);
    };
  }, [menu, close]);

  if (!menu) return null;

  return (
    <div
      className="mac-ctxmenu"
      style={{ left: menu.x, top: menu.y }}
      role="menu"
      onClick={(e) => e.stopPropagation()}
    >
      {menu.items.map((it, idx) => (
        <button
          key={idx}
          type="button"
          role="menuitem"
          className="mac-ctxmenu-item"
          onClick={() => {
            it.onClick?.();
            close();
          }}
        >
          {it.label}
        </button>
      ))}
    </div>
  );
}
