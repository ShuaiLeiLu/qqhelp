import React from 'react';

export interface LandStyleSpec {
  dot: string;
  bg: string;
  fg: string;
  border: string;
  rowStripe: string;
}

const LAND_STYLES: Record<string, LandStyleSpec> = {
  yellow: {
    dot: '#d97706',
    bg: 'rgba(245, 158, 11, 0.14)',
    fg: '#b45309',
    border: 'rgba(217, 119, 6, 0.38)',
    rowStripe: '#d97706',
  },
  red: {
    dot: '#dc2626',
    bg: 'rgba(239, 68, 68, 0.14)',
    fg: '#b91c1c',
    border: 'rgba(220, 38, 38, 0.4)',
    rowStripe: '#dc2626',
  },
  black: {
    dot: '#1f2937',
    bg: 'rgba(55, 65, 81, 0.16)',
    fg: '#1f2937',
    border: 'rgba(55, 65, 81, 0.42)',
    rowStripe: '#374151',
  },
  gold: {
    dot: '#eab308',
    bg: 'rgba(234, 179, 8, 0.2)',
    fg: '#a16207',
    border: 'rgba(202, 138, 4, 0.5)',
    rowStripe: '#eab308',
  },
  purple: {
    dot: '#9333ea',
    bg: 'rgba(147, 51, 234, 0.14)',
    fg: '#7e22ce',
    border: 'rgba(147, 51, 234, 0.42)',
    rowStripe: '#9333ea',
  },
  blue: {
    dot: '#2563eb',
    bg: 'rgba(37, 99, 235, 0.14)',
    fg: '#1d4ed8',
    border: 'rgba(37, 99, 235, 0.42)',
    rowStripe: '#2563eb',
  },
  blackgold: {
    dot: '#f59e0b',
    bg: 'linear-gradient(135deg, #18181b 0%, #27272a 100%)',
    fg: '#fbbf24',
    border: 'rgba(245, 158, 11, 0.65)',
    rowStripe: '#18181b',
  },
  vip: {
    dot: '#facc15',
    bg: 'linear-gradient(135deg, #9f1239 0%, #be123c 100%)',
    fg: '#fef08a',
    border: 'rgba(250, 204, 21, 0.65)',
    rowStripe: '#be123c',
  },
};

export function getLandStyle(color?: string): LandStyleSpec {
  return LAND_STYLES[color || 'yellow'] ?? LAND_STYLES.yellow;
}

export function magicLandColorByLevel(lv: number): string {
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
  const s = getLandStyle(color);
  return (
    <span
      style={{
        display: 'inline-flex',
        alignItems: 'center',
        gap: 5,
        padding: '2px 8px',
        borderRadius: 999,
        fontSize: 11.5,
        fontWeight: 600,
        lineHeight: 1.4,
        background: s.bg,
        color: s.fg,
        border: `1px solid ${s.border}`,
        whiteSpace: 'nowrap',
      }}
    >
      <span
        style={{
          width: 7,
          height: 7,
          borderRadius: '50%',
          background: s.dot,
          flexShrink: 0,
        }}
      />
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
    <div style={{ display: 'flex', alignItems: 'center', flexWrap: 'wrap', gap: 6, marginBottom: 8 }}>
      <span style={{ fontSize: 12, color: 'var(--text-tertiary)', marginRight: 2 }}>土地分布：</span>
      {items.map((it) => (
        <LandBadge key={`${it.color}-${it.label}`} color={it.color} label={`${it.label} × ${it.count}`} />
      ))}
    </div>
  );
}
