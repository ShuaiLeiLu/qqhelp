/** Desktop shop rows append the atlas status directly to the series name. */
export function shopBookLabel(seriesId: number | undefined, series: string | null, harvest: number | null, stars: number | null): string {
  const name = seriesId && seriesId > 0 ? series ?? '未知系列' : '其他';
  if (harvest === null || stars === null) return `${name}(未同步)`;
  if (harvest === 0) return `${name}(未点亮)`;
  return `${name}(${'★'.repeat(stars)}${'☆'.repeat(3 - stars)})`;
}
