/** The farm and pasture audits share a report. Preserve the farm author's current text. */
export function replaceRanchAudit(existing, generated, key) {
  const newline = existing.includes('\r\n') ? '\r\n' : '\n';
  const marker = `\n## ${key}\n`;
  const summary = `| ${key} |`;
  const start = existing.indexOf(marker.replaceAll('\n', newline));
  const replacement = generated.indexOf(marker);
  const row = generated.split('\n').find(line => line.startsWith(summary));
  if (start < 0 || replacement < 0 || !row) throw new Error(`缺少牧场审计段落 ${key}`);
  const lines = existing.slice(0, start).split(newline);
  const index = lines.findIndex(line => line.startsWith(summary));
  if (index < 0) throw new Error(`缺少牧场汇总行 ${key}`);
  lines[index] = row;
  return lines.join(newline) + generated.slice(replacement).replaceAll('\n', newline);
}
