import React from 'react';

export type LandColorKey = 'yellow' | 'red' | 'black' | 'gold' | 'purple' | 'blue' | 'blackgold' | 'vip';

export interface LandStyleSpec {
  key: LandColorKey;
  dot: string;
  bg: string;
  fg: string;
  border: string;
  rowStripe: string;
}

const VALID_KEYS: ReadonlySet<string> = new Set<LandColorKey>([
  'yellow',
  'red',
  'black',
  'gold',
  'purple',
  'blue',
  'blackgold',
  'vip',
]);

function normalizeLandKey(color?: string): LandColorKey {
  if (color && VALID_KEYS.has(color)) return color as LandColorKey;
  return 'yellow';
}

export function getLandStyle(color?: string): LandStyleSpec {
  const key = normalizeLandKey(color);
  return {
    key,
    dot: `var(--land-${key}-dot)`,
    bg: `var(--land-${key}-bg)`,
    fg: `var(--land-${key}-fg)`,
    border: `var(--land-${key}-border)`,
    rowStripe: `var(--land-${key}-dot)`,
  };
}

export function magicLandColorByLevel(lv: number): LandColorKey {
  if (lv >= 6) return 'blackgold';
  if (lv === 5) return 'gold';
  if (lv === 4) return 'purple';
  if (lv === 3) return 'blue';
  if (lv === 2) return 'red';
  return 'yellow';
}

export function LandBadge({
  color,
  label,
}: {
  color?: string;
  label?: string;
}) {
  const key = normalizeLandKey(color);
  return (
    <span className={`mac-land-badge mac-land-badge--${key}`}>
      <span className="mac-land-badge-dot" aria-hidden="true" />
      <span>{label || '普通黄土'}</span>
    </span>
  );
}

export function LandSummaryBar({
  lands,
}: {
  lands: Array<{ landColor?: string; landLabel?: string; landTier?: number }>;
}) {
  if (!lands.length) return null;
  const map = new Map<string, { color: string; label: string; tier: number; count: number }>();
  for (const l of lands) {
    const color = l.landColor || 'yellow';
    const label = l.landLabel || '普通黄土';
    const key = `${color}|${label}`;
    const prev = map.get(key);
    if (prev) prev.count++;
    else map.set(key, { color, label, tier: l.landTier ?? 0, count: 1 });
  }
  const items = [...map.values()].sort((a, b) => b.tier - a.tier);
  return (
    <div className="mac-land-summary">
      <span className="mac-land-summary-label">土地分布：</span>
      {items.map((it) => (
        <LandBadge key={`${it.color}-${it.label}`} color={it.color} label={`${it.label} × ${it.count}`} />
      ))}
    </div>
  );
}
