export interface LandPlantRule {
  lands: number[]; // 1-based land indices
  target: string; // cropId string or #1/#2/#3 (jieqi index)
}

/** 解析逐地种植规则字符串（支持 `1-6=8|7-10=#1` 或 `1,2,3:6085`） */
export function parseLandPlantRules(raw: string): LandPlantRule[] {
  const out: LandPlantRule[] = [];
  const segs = String(raw || '')
    .split(/[|;；\n]+/)
    .map((s) => s.trim())
    .filter(Boolean);
  for (const seg of segs) {
    const m = seg.match(/^([0-9,\-\s]+)\s*[=:]\s*(#?\d+)$/);
    if (!m) continue;
    const lands: number[] = [];
    for (const tok of m[1].split(/[,\s]+/).filter(Boolean)) {
      const range = tok.match(/^(\d+)-(\d+)$/);
      if (range) {
        const a = parseInt(range[1], 10);
        const b = parseInt(range[2], 10);
        for (let i = Math.min(a, b); i <= Math.max(a, b); i++) lands.push(i);
      } else {
        const n = parseInt(tok, 10);
        if (n > 0) lands.push(n);
      }
    }
    if (lands.length > 0) out.push({ lands: Array.from(new Set(lands)), target: m[2] });
  }
  return out;
}
