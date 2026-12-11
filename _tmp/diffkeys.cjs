const fs = require('fs');
function loadJson5(p) {
  let t = fs.readFileSync(p, 'utf8');
  t = t.replace(/^\s*\/\/.*$/gm, '');
  t = t.replace(/([^:])\/\/.*$/gm, '$1');
  t = t.replace(/\/\*[\s\S]*?\*\//g, '');
  t = t.replace(/,(\s*[}\]])/g, '$1');
  t = t.replace(/'/g, '"');
  t = t.replace(/([{,]\s*)([A-Za-z_$][A-Za-z0-9_$]*)\s*:/g, '$1"$2":');
  return JSON.parse(t);
}
function flat(rule, prefix, out) {
  for (const [k, v] of Object.entries(rule)) {
    const key = prefix ? prefix + '.' + k : k;
    if (v && typeof v === 'object' && !Array.isArray(v)) flat(v, key, out);
    else out.push([key, JSON.stringify(v)]);
  }
  return out;
}
const A = flat(loadJson5('C:/workspace/qqhelper/_shark/农•活动[番茄]@0.0.1/shark.json5')['default-rule'], '', []);
const B = flat(loadJson5('C:/workspace/qqhelper/_shark/活动[戒]@2.7.1/shark.json5')['default-rule'], '', []);
const am = new Map(A), bm = new Map(B);
console.log('农•活动 keys:', A.length, ' 活动 keys:', B.length);
console.log('--- only in 农•活动 ---');
for (const [k, v] of A) if (!bm.has(k)) console.log(k, '=', v);
console.log('--- only in 活动 ---');
for (const [k, v] of B) if (!am.has(k)) console.log(k, '=', v);
console.log('--- same key different default ---');
for (const [k, v] of B) if (am.has(k) && am.get(k) !== v) console.log(k, ': 农=', am.get(k), ' 戒=', v);
