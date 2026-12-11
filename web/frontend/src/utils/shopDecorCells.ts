export function shopDecorRatio(value: number | null): string {
  return value === null ? '' : value.toFixed(4);
}

/** Both desktop shops add eight hours to Unix time before formatting the expiry cell. */
export function shopDecorExpiry(row: { active: boolean | null; validTime: number }): string {
  if (row.active !== true || row.validTime <= 0) return '';
  const local = new Date((row.validTime + 8 * 3600) * 1000);
  return Number.isFinite(local.getTime()) ? local.toISOString().slice(0, 19).replace('T', ' ') : '';
}
