import React, { useCallback, useEffect, useMemo, useState } from 'react';
import { IconChevron, IconSearch, IconX } from './Icons';

/* ============ macOS NSSwitch ============ */
export function MacSwitch({
  checked,
  onChange,
  variant = 'accent',
  ariaLabel,
  disabled,
}: {
  checked: boolean;
  onChange: (next: boolean) => void;
  variant?: 'accent' | 'green';
  ariaLabel?: string;
  disabled?: boolean;
}) {
  return (
    <button
      type="button"
      role="switch"
      aria-checked={checked}
      aria-label={ariaLabel}
      disabled={disabled}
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
  disabled?: boolean;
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
          disabled={it.disabled}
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

/* ============ Unified Table Pagination ============ */
export interface PaginationState<T> {
  page: number;
  pageSize: number;
  total: number;
  totalPages: number;
  startIndex: number;
  endIndex: number;
  pageItems: T[];
  setPage: (p: number) => void;
  setPageSize: (size: number) => void;
}

export function usePagination<T>(
  items: readonly T[],
  defaultPageSize = 20,
  resetKey?: string | number,
): PaginationState<T> {
  const [page, setPageState] = useState(0);
  const [pageSize, setPageSizeState] = useState(defaultPageSize);

  useEffect(() => {
    setPageState(0);
  }, [resetKey]);

  const total = items.length;
  const totalPages = Math.max(1, Math.ceil(total / pageSize));
  const safePage = Math.min(Math.max(0, page), totalPages - 1);

  const pageItems = useMemo(
    () => items.slice(safePage * pageSize, (safePage + 1) * pageSize),
    [items, safePage, pageSize],
  );

  const setPage = useCallback(
    (next: number) => {
      const clamped = Math.min(Math.max(0, Math.floor(next)), totalPages - 1);
      setPageState(clamped);
    },
    [totalPages],
  );

  const setPageSize = useCallback((nextSize: number) => {
    const valid = Math.max(1, Math.floor(nextSize));
    setPageSizeState(valid);
    setPageState(0);
  }, []);

  const startIndex = total === 0 ? 0 : safePage * pageSize + 1;
  const endIndex = Math.min(total, (safePage + 1) * pageSize);

  return {
    page: safePage,
    pageSize,
    total,
    totalPages,
    startIndex,
    endIndex,
    pageItems,
    setPage,
    setPageSize,
  };
}

export function TablePager<T>({
  pagination,
  pageSizeOptions = [10, 20, 50, 100],
  compact = false,
}: {
  pagination: PaginationState<T>;
  pageSizeOptions?: number[];
  compact?: boolean;
}) {
  const { page, pageSize, total, totalPages, startIndex, endIndex, setPage, setPageSize } = pagination;
  const [jumpVal, setJumpVal] = useState(String(page + 1));

  useEffect(() => {
    setJumpVal(String(page + 1));
  }, [page]);

  const sizeOptions = useMemo(() => {
    const set = new Set<number>(pageSizeOptions);
    set.add(pageSize);
    return [...set].sort((a, b) => a - b);
  }, [pageSizeOptions, pageSize]);

  const commitJump = () => {
    const parsed = parseInt(jumpVal, 10);
    if (!Number.isFinite(parsed) || parsed < 1) {
      setJumpVal(String(page + 1));
      return;
    }
    const target = Math.min(totalPages, Math.max(1, parsed)) - 1;
    setPage(target);
    setJumpVal(String(target + 1));
  };

  return (
    <div className={`mac-pager ${compact ? 'mac-pager--compact' : ''}`}>
      <span className="mac-pager-info tabular">
        {total > 0
          ? `第 ${page + 1} / ${totalPages} 页 · 显示 ${startIndex}–${endIndex} / 共 ${total.toLocaleString()} 条`
          : '第 1 / 1 页 · 共 0 条'}
      </span>
      <div className="mac-pager-controls">
        <select
          className="mac-select mac-pager-size"
          aria-label="每页显示条数"
          value={pageSize}
          onChange={(e) => setPageSize(Number(e.target.value))}
        >
          {sizeOptions.map((sz) => (
            <option key={sz} value={sz}>
              {sz} 条/页
            </option>
          ))}
        </select>
        <button
          type="button"
          className="mac-btn mac-btn--sm"
          disabled={page <= 0}
          onClick={() => setPage(0)}
        >
          首页
        </button>
        <button
          type="button"
          className="mac-btn mac-btn--sm"
          disabled={page <= 0}
          onClick={() => setPage(page - 1)}
        >
          <IconChevron dir="left" size={12} />
          <span>上一页</span>
        </button>
        <label className="mac-pager-jump" aria-label="跳转页码">
          <input
            type="number"
            min={1}
            max={totalPages}
            className="mac-input mac-pager-jump-input tabular"
            value={jumpVal}
            onChange={(e) => setJumpVal(e.target.value)}
            onBlur={commitJump}
            onKeyDown={(e) => {
              if (e.key === 'Enter') commitJump();
            }}
          />
          <span className="tabular">/ {totalPages}</span>
        </label>
        <button
          type="button"
          className="mac-btn mac-btn--sm"
          disabled={page + 1 >= totalPages}
          onClick={() => setPage(page + 1)}
        >
          <span>下一页</span>
          <IconChevron dir="right" size={12} />
        </button>
        <button
          type="button"
          className="mac-btn mac-btn--sm"
          disabled={page + 1 >= totalPages}
          onClick={() => setPage(totalPages - 1)}
        >
          末页
        </button>
      </div>
    </div>
  );
}
