// Extract human-readable UI labels + section titles from shark plugin vue/json5 sources.
const fs = require('fs');
const path = require('path');
const root = 'C:/workspace/qqhelper/_shark';
const plugins = process.argv.slice(2);
for (const p of plugins) {
  const dir = path.join(root, p);
  console.log('===== ' + p + ' =====');
  const files = [];
  (function walk(d) {
    for (const e of fs.readdirSync(d, { withFileTypes: true })) {
      const f = path.join(d, e.name);
      if (e.isDirectory()) walk(f);
      else if (/\.(vue|json5)$/.test(e.name)) files.push(f);
    }
  })(dir);
  const out = new Set();
  for (const f of files) {
    const t = fs.readFileSync(f, 'utf8');
    const re = /(?:<el-text>|<span[^>]*>|label="|placeholder="|title="|<h[1-4][^>]*>|\/\/\s|=)\s*([^<>"{}]{3,60})/g;
    let m;
    while ((m = re.exec(t))) {
      const s = m[1].trim();
      if (s && !/^[a-z_.\-\[\]]+$/i.test(s) && !/^\s*$/.test(s)) out.add(s);
    }
  }
  console.log([...out].slice(0, 45).join('\n'));
}