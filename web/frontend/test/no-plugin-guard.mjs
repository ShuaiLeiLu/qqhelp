import assert from 'node:assert/strict';
import { existsSync, readdirSync, readFileSync, statSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';

const frontendRoot = fileURLToPath(new URL('..', import.meta.url));
const srcDir = join(frontendRoot, 'src');
const publicDir = join(frontendRoot, 'public');
const distDir = join(frontendRoot, 'dist');

const FORBIDDEN_ASSETS = [
  join(publicDir, 'shark-land-plant-author.png'),
  join(publicDir, 'shark-ring-support.png'),
  join(distDir, 'shark-land-plant-author.png'),
  join(distDir, 'shark-ring-support.png'),
];

for (const asset of FORBIDDEN_ASSETS) {
  assert.equal(existsSync(asset), false, `违规赞赏码静态资源未删除: ${asset}`);
}

const FORBIDDEN_PATTERNS = [
  /启用插件/,
  /打开王叔/,
  /赞赏码/,
  /鲨鱼宿主/,
  /\[鲨鱼·/,
  /农•功能|农•时光|农•活动|牧•功能/,
  /戒版|朝暮夕阳|毛巴马|养鲨鱼的高哥|王叔|\[番茄\]|\[柠檬\]|\[戒\]|\[婷婷\]/,
  /PasturePlugin|SharkHostClockField|IconPlugin/,
  /shark-land-plant-author\.png|shark-ring-support\.png|donation\.png/,
  /\/api\/shark|\/farm-plugin|\/time-plugin|\/shark-tomato|\/shark-ring/,
  /qqhelper\.net|shark5\.cn|vicp\.fun|bizhi\.likew\.net/i,
];

function walkFiles(dir, out = []) {
  if (!existsSync(dir)) return out;
  for (const name of readdirSync(dir)) {
    const full = join(dir, name);
    const st = statSync(full);
    if (st.isDirectory()) walkFiles(full, out);
    else if (/\.(ts|tsx|css|js|mjs|html|json)$/.test(name)) out.push(full);
  }
  return out;
}

const targets = [...walkFiles(srcDir), ...walkFiles(publicDir), ...(existsSync(distDir) ? walkFiles(distDir) : [])];
const violations = [];
for (const file of targets) {
  const content = readFileSync(file, 'utf8');
  for (const rx of FORBIDDEN_PATTERNS) {
    const match = rx.exec(content);
    if (match) violations.push(`${file}: 命中违禁模式 ${rx} (${match[0]})`);
  }
}

assert.deepEqual(violations, [], `前端静态/产物违禁扫描失败:\n${violations.join('\n')}`);
console.log(`no-plugin-guard.mjs OK (scanned ${targets.length} files, 0 violations)`);
