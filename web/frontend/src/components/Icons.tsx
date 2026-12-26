import React from 'react';

interface IconProps {
  size?: number;
  className?: string;
}

const base = (size = 15) => ({
  width: size,
  height: size,
  viewBox: '0 0 20 20',
  fill: 'none',
  stroke: 'currentColor',
  strokeWidth: 1.65,
  strokeLinecap: 'round' as const,
  strokeLinejoin: 'round' as const,
  'aria-hidden': true as const,
});

export function IconSprout({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M10 17V9" />
      <path d="M10 10C10 6.2 12.8 3.5 16.5 3.5C16.5 7.4 13.8 10 10 10Z" />
      <path d="M10 11.5C10 8.2 7.4 5.8 3.8 5.8C3.8 9.2 6.4 11.5 10 11.5Z" />
    </svg>
  );
}

export function IconPaw({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="6" cy="7.2" r="1.4" />
      <circle cx="10" cy="5.5" r="1.4" />
      <circle cx="14" cy="7.2" r="1.4" />
      <path d="M6.4 14.8c0-2.1 1.6-3.8 3.6-3.8s3.6 1.7 3.6 3.8c0 1-.8 1.7-1.9 1.7-1 0-1.3-.4-1.7-.4s-.7.4-1.7.4c-1.1 0-1.9-.7-1.9-1.7Z" />
    </svg>
  );
}

export function IconActivity({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M3 10h3l1.5-4 3 8 1.7-4H17" />
    </svg>
  );
}

export function IconGrid({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <rect x="3" y="3" width="5.5" height="5.5" rx="1.4" />
      <rect x="11.5" y="3" width="5.5" height="5.5" rx="1.4" />
      <rect x="3" y="11.5" width="5.5" height="5.5" rx="1.4" />
      <rect x="11.5" y="11.5" width="5.5" height="5.5" rx="1.4" />
    </svg>
  );
}

export function IconBag({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M4.5 7h11l-.9 9.2a1.5 1.5 0 0 1-1.5 1.3H6.9a1.5 1.5 0 0 1-1.5-1.3L4.5 7Z" />
      <path d="M7.2 7V5.5a2.8 2.8 0 0 1 5.6 0V7" />
    </svg>
  );
}

export function IconArchive({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <rect x="2.8" y="3.5" width="14.4" height="3.8" rx="1.2" />
      <path d="M4.2 7.3v8a1.5 1.5 0 0 0 1.5 1.5h8.6a1.5 1.5 0 0 0 1.5-1.5v-8" />
      <path d="M8.2 10.8h3.6" />
    </svg>
  );
}

export function IconStore({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M3.2 8.2 4.6 4h10.8l1.4 4.2" />
      <path d="M3.2 8.2a2.2 2.2 0 0 0 4.4 0 2.2 2.2 0 0 0 4.4 0 2.2 2.2 0 0 0 4.8 0" />
      <path d="M4.6 10.4v6.1h10.8v-6.1" />
    </svg>
  );
}

export function IconUsers({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="8" cy="7" r="2.6" />
      <path d="M3.2 16c.6-2.5 2.5-4 4.8-4s4.2 1.5 4.8 4" />
      <circle cx="14.2" cy="7.8" r="2" />
      <path d="M13.5 12.2c1.6.4 2.8 1.7 3.3 3.8" />
    </svg>
  );
}

export function IconSettings({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="10" cy="10" r="2.6" />
      <path d="M10 3v1.8M10 15.2V17M3 10h1.8M15.2 10H17M5.1 5.1l1.3 1.3M13.6 13.6l1.3 1.3M14.9 5.1l-1.3 1.3M6.4 13.6l-1.3 1.3" />
    </svg>
  );
}

export function IconPlus({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M10 4.5v11M4.5 10h11" />
    </svg>
  );
}

export function IconPlay({ size = 14, className }: IconProps) {
  return (
    <svg width={size} height={size} viewBox="0 0 20 20" fill="currentColor" aria-hidden="true" className={className}>
      <path d="M6.2 4.3a1 1 0 0 1 1.5-.86l8.3 5.2a1 1 0 0 1 0 1.72l-8.3 5.2A1 1 0 0 1 6.2 14.7V4.3Z" />
    </svg>
  );
}

export function IconStop({ size = 14, className }: IconProps) {
  return (
    <svg width={size} height={size} viewBox="0 0 20 20" fill="currentColor" aria-hidden="true" className={className}>
      <rect x="5" y="5" width="10" height="10" rx="2" />
    </svg>
  );
}

export function IconRefresh({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M16 10a6 6 0 1 1-1.7-4.2" />
      <path d="M16 4.2v3.3h-3.3" />
    </svg>
  );
}

export function IconSearch({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="9" cy="9" r="5" />
      <path d="m13 13 3.5 3.5" />
    </svg>
  );
}

export function IconX({ size = 12, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="m5.5 5.5 9 9M14.5 5.5l-9 9" />
    </svg>
  );
}

export function IconSun({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="10" cy="10" r="3.2" />
      <path d="M10 2.8v1.6M10 15.6v1.6M2.8 10h1.6M15.6 10h1.6M4.9 4.9l1.1 1.1M14 14l1.1 1.1M15.1 4.9 14 6M6 14l-1.1 1.1" />
    </svg>
  );
}

export function IconMoon({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M15.6 12.2A6 6 0 0 1 7.8 4.4a6 6 0 1 0 7.8 7.8Z" />
    </svg>
  );
}

export function IconTerminal({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <rect x="2.8" y="3.8" width="14.4" height="12.4" rx="2.2" />
      <path d="m6.2 8.2 2.4 2-2.4 2M10.4 12.2h3.4" />
    </svg>
  );
}

export function IconLock({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <rect x="4.5" y="9" width="11" height="7.5" rx="1.8" />
      <path d="M7 9V6.8a3 3 0 0 1 6 0V9" />
    </svg>
  );
}

export function IconRadar({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="10" cy="10" r="6.5" />
      <circle cx="10" cy="10" r="3" />
      <path d="M10 10 14.5 5.5" />
    </svg>
  );
}

export function IconClock({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="10" cy="10" r="6.5" />
      <path d="M10 6.5V10l2.4 1.6" />
    </svg>
  );
}

export function IconSparkles({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M10 3.2 11.4 7.6 15.8 9 11.4 10.4 10 14.8 8.6 10.4 4.2 9 8.6 7.6 10 3.2Z" />
      <path d="M15.4 13.6v2.6M14.1 14.9h2.6" />
    </svg>
  );
}

export function IconChevron({ size = 14, dir = 'down', className }: IconProps & { dir?: 'up' | 'down' | 'left' | 'right' }) {
  const rot = { down: 0, up: 180, left: 90, right: -90 }[dir];
  return (
    <svg {...base(size)} className={className} style={{ transform: `rotate(${rot}deg)` }}>
      <path d="m5.8 8 4.2 4.2L14.2 8" />
    </svg>
  );
}

export function IconMenu({ size = 16, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M3.5 5.5h13M3.5 10h13M3.5 14.5h13" />
    </svg>
  );
}

export function IconMore({ size = 15, className }: IconProps) {
  return (
    <svg width={size} height={size} viewBox="0 0 20 20" fill="currentColor" aria-hidden="true" className={className}>
      <circle cx="5" cy="10" r="1.4" />
      <circle cx="10" cy="10" r="1.4" />
      <circle cx="15" cy="10" r="1.4" />
    </svg>
  );
}

export function IconQr({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <rect x="3.5" y="3.5" width="5" height="5" rx="1" />
      <rect x="11.5" y="3.5" width="5" height="5" rx="1" />
      <rect x="3.5" y="11.5" width="5" height="5" rx="1" />
      <path d="M12 12h1.5v1.5H12zM15 15h1.5v1.5H15zM15 12h1.5M12 15.5h1.5" />
    </svg>
  );
}

export function IconKey({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="7.5" cy="10" r="3.2" />
      <path d="M10.7 10h6.1M14.5 10v2.4M16.8 10v1.8" />
    </svg>
  );
}

export function IconTrash({ size = 14, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M4.2 5.8h11.6M8 3.6h4M6 5.8l.7 10.2a1.2 1.2 0 0 0 1.2 1.1h4.2a1.2 1.2 0 0 0 1.2-1.1l.7-10.2" />
    </svg>
  );
}

export function IconFish({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M16.5 10c-2 3.2-5 4.2-8.2 3.4L4 15.2l1.2-3.4C4.4 11 4 10.5 4 10s.4-1 1.2-1.8L4 4.8l4.3 1.8C11.5 5.8 14.5 6.8 16.5 10Z" />
      <circle cx="12.5" cy="9.6" r=".6" fill="currentColor" />
    </svg>
  );
}

export function IconUser({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <circle cx="10" cy="7.2" r="3.1" />
      <path d="M4.2 16.4c.8-2.9 3-4.6 5.8-4.6s5 1.7 5.8 4.6" />
    </svg>
  );
}

export function IconShield({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M10 3.2 15.6 5.4v4.4c0 3.5-2.3 5.9-5.6 7.1-3.3-1.2-5.6-3.6-5.6-7.1V5.4L10 3.2Z" />
      <path d="m7.6 10 1.7 1.7 3.2-3.4" />
    </svg>
  );
}

export function IconLogOut({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M8.5 4.2H5.4a1.6 1.6 0 0 0-1.6 1.6v8.4a1.6 1.6 0 0 0 1.6 1.6h3.1" />
      <path d="M12.6 6.8 16 10l-3.4 3.2M16 10H8.4" />
    </svg>
  );
}

export function IconEye({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M2.5 10s2.8-4.5 7.5-4.5S17.5 10 17.5 10s-2.8 4.5-7.5 4.5S2.5 10 2.5 10Z" />
      <circle cx="10" cy="10" r="2.2" />
    </svg>
  );
}

export function IconEyeOff({ size = 15, className }: IconProps) {
  return (
    <svg {...base(size)} className={className}>
      <path d="M8.4 5.7A7.4 7.4 0 0 1 10 5.5c4.7 0 7.5 4.5 7.5 4.5a13.2 13.2 0 0 1-2.2 2.7" />
      <path d="M11.6 14.3A7.4 7.4 0 0 1 10 14.5c-4.7 0-7.5-4.5-7.5-4.5a13.3 13.3 0 0 1 2.7-3.1" />
      <path d="M8.5 8.5a2.1 2.1 0 0 0 3 3" />
      <path d="m3.5 3.5 13 13" />
    </svg>
  );
}
