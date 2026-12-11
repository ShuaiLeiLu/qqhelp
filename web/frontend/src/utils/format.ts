const CN_UNITS: ReadonlyArray<{ threshold: number; suffix: string }> = [
  { threshold: 1e8, suffix: '亿' },
  { threshold: 1e7, suffix: '千万' },
  { threshold: 1e6, suffix: '百万' },
  { threshold: 1e4, suffix: '万' },
];

function trimDecimals(n: number, maxDecimals: number): string {
  return n.toFixed(maxDecimals).replace(/\.?0+$/, '');
}

/**
 * 按中文习惯简写大数值：万 / 百万 / 千万 / 亿
 * 小于 1 万保持原整数显示；四舍五入进位时自动升档避免出现「100万」「10百万」「10千万」。
 */
export function formatCnNumber(value: number | null | undefined, maxDecimals = 2): string {
  const n = Number(value ?? 0);
  if (!Number.isFinite(n)) return '0';
  const sign = n < 0 ? '-' : '';
  const abs = Math.abs(n);
  if (abs < 1e4) {
    return sign + (Number.isInteger(abs) ? String(abs) : trimDecimals(abs, maxDecimals));
  }

  const factor = 10 ** maxDecimals;
  for (let i = 0; i < CN_UNITS.length; i++) {
    const { threshold, suffix } = CN_UNITS[i];
    if (abs >= threshold) {
      const scaled = Math.round((abs / threshold) * factor) / factor;
      if (i > 0) {
        const nextThreshold = CN_UNITS[i - 1].threshold;
        const ratio = nextThreshold / threshold;
        if (scaled >= ratio) {
          return `${sign}${trimDecimals(scaled / ratio, maxDecimals)}${CN_UNITS[i - 1].suffix}`;
        }
      }
      return `${sign}${trimDecimals(scaled, maxDecimals)}${suffix}`;
    }
  }
  return sign + String(abs);
}

/** 返回带千分位的精确数值，供 tooltip 悬停查看 */
export function formatExactNumber(value: number | string | null | undefined): string {
  if (typeof value === 'string' && /^-?\d+$/.test(value)) return BigInt(value).toLocaleString('zh-CN');
  const n = Number(value ?? 0);
  if (!Number.isFinite(n)) return '0';
  return n.toLocaleString('zh-CN');
}
