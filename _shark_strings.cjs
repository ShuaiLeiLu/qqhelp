// Extract readable strings (CJK + ASCII) from bytenode .jsc bytecode constant pools.
const fs = require('fs');
const path = require('path');
const root = 'C:/workspace/qqhelper/_shark';
const outDir = path.join(root, 'strings');
fs.mkdirSync(outDir, { recursive: true });
const pluginDirs = fs.readdirSync(root, { withFileTypes: true }).filter(d => d.isDirectory() && !['strings', 'catalog'].includes(d.name));
const report = [];
for (const pd of pluginDirs) {
  const dir = path.join(root, pd.name);
  const jsces = [];
  (function walk(d) {
    for (const e of fs.readdirSync(d, { withFileTypes: true })) {
      const f = path.join(d, e.name);
      if (e.isDirectory()) walk(f);
      else if (e.name.endsWith('.jsc')) jsces.push(f);
    }
  })(dir);
  const chunks = [];
  for (const f of jsces) {
    const buf = fs.readFileSync(f);
    // strings: runs of >=4 printable ascii OR CJK chars, scanned as utf8 with replacement
    const txt = buf.toString('utf8');
    const re = /[\u4e00-\u9fffA-Za-z0-9_，。、：:；;（）()\[\]{}·\-—！？!?％%．.\/]{4,}/g;
    let m;
    const seen = new Set();
    while ((m = re.exec(txt))) {
      const s = m[0];
      if (!/[一-鿿]/.test(s) && !/^[\x20-\x7e]+$/.test(s)) continue;
      if (s.length < 4) continue;
      if (!seen.has(s)) { seen.add(s); chunks.push(s); }
      if (chunks.length > 4000) break;
    }
  }
  const out = path.join(outDir, pd.name + '.txt');
  fs.writeFileSync(out, chunks.join('\n'), 'utf8');
  report.push(`${pd.name}: ${jsces.length} jsc, ${chunks.length} strings`);
}
console.log(report.join('\n'));