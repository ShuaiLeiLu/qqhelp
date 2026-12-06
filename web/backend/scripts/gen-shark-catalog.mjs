/**
 * gen-shark-catalog.mjs — 把 shark（QQ农场鲨鱼助手）插件的功能清单生成后端目录模块。
 *
 * 输入：
 *   _shark/catalog/{A,B,C,D}.json   子代理提取的 插件→版块→功能→配置键 清单
 *   _shark/<插件>/shark.json5       插件清单（author/version/restart/order/description/default-rule 权威源）
 *   _shark/rea-inventory.json       REA 扫描的 .spz sha256 与成员表
 * 输出：
 *   web/backend/src/shark/catalog.ts  （类型 + SHARK_PLUGINS + 农场/牧场目录树 + 统计）
 *
 * 归类规则：domain=farm → 「农场」目录；domain=ranch → 「牧场」目录。
 * 去重规则：功能重复时 canonical=true 的一方为保留项（更详细），merged[] 记录被吸收来源。
 * 校验：default-rule 的每个键必须落入某 feature 的 keys；漏网的自动补进该插件「未归类配置」功能，保证不丢功能。
 *
 * 用法：node web/backend/scripts/gen-shark-catalog.mjs   （仓库根目录执行）
 */
import { readFileSync, writeFileSync, readdirSync, mkdirSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = dirname(dirname(dirname(dirname(fileURLToPath(import.meta.url))))); // 仓库根（scripts→backend→web→root）
const SHARK_DIR = join(ROOT, '_shark');
const OUT = join(ROOT, 'web', 'backend', 'src', 'shark', 'catalog.ts');

/* ---------- 极简 JSON5 解析（清单够用：注释/裸键/单引号/尾逗号） ---------- */
function parseJson5(text) {
  let out = '';
  let i = 0;
  let inStr = null; // 当前字符串引号
  while (i < text.length) {
    const c = text[i];
    const c2 = text[i + 1];
    if (inStr) {
      out += c;
      if (c === '\\') { out += c2 ?? ''; i += 2; continue; }
      if (c === inStr) inStr = null;
      i += 1; continue;
    }
    if (c === '"' || c === "'") { inStr = c; out += c; i += 1; continue; }
    if (c === '/' && c2 === '/') { while (i < text.length && text[i] !== '\n') i += 1; continue; }
    if (c === '/' && c2 === '*') { i += 2; while (i < text.length && !(text[i] === '*' && text[i + 1] === '/')) i += 1; i += 2; continue; }
    out += c; i += 1;
  }
  // 单引号字符串 → 双引号（清单内字符串不含转义双引号）
  out = out.replace(/'((?:[^'\\]|\\.)*)'/g, (m, s) => `"${s.replace(/"/g, '\\"')}"`);
  // 裸键加引号：行首或 { , 后面的标识符/带点键
  out = out.replace(/(^|[{,]\s*)([A-Za-z_$][A-Za-z0-9_$.-]*|[\u4e00-\u9fff][\u4e00-\u9fffA-Za-z0-9_$.-]*)(\s*:)/g, '$1"$2"$3');
  // 尾逗号
  out = out.replace(/,\s*([}\]])/g, '$1');
  return JSON.parse(out);
}

/* ---------- 读取输入 ---------- */
const catalogs = readdirSync(join(SHARK_DIR, 'catalog')).filter((f) => /^[A-Z]\.json$/.test(f)).flatMap((f) => {
  const p = join(SHARK_DIR, 'catalog', f);
  try { return [JSON.parse(readFileSync(p, 'utf8'))]; } catch (e) { console.warn(`[warn] 读取 ${f} 失败: ${e.message}`); return []; }
});
const pluginEntries = catalogs.flatMap((c) => c.plugins ?? []);

const reaInv = (() => {
  try { return JSON.parse(readFileSync(join(SHARK_DIR, 'rea-inventory.json'), 'utf8')); } catch { return { artifacts: [] }; }
})();
const shaByFile = new Map((reaInv.artifacts ?? []).map((a) => [a.file, a.sha256]));

const pluginDirs = readdirSync(SHARK_DIR, { withFileTypes: true }).filter((d) => d.isDirectory() && !['strings', 'catalog'].includes(d.name));
const manifests = new Map();
for (const d of pluginDirs) {
  const f = join(SHARK_DIR, d.name, 'shark.json5');
  try { manifests.set(d.name, { dir: d.name, ...(parseJson5(readFileSync(f, 'utf8')) ?? {}) }); }
  catch (e) { console.warn(`[warn] shark.json5 解析失败 ${d.name}: ${e.message}`); manifests.set(d.name, { dir: d.name }); }
}
// 目录名形如 "名字[作者]@版本"
function splitDirName(dir) {
  const m = /^(.*)\[(.*)\]@(.*)$/.exec(dir);
  return m ? { name: m[1], author: m[2], version: m[3] } : { name: dir, author: '', version: '' };
}

/* ---------- 合并：清单(权威 meta) + 子代理(功能分组) ---------- */
const plugins = [];
const warnings = [];
for (const entry of pluginEntries) {
  const meta = splitDirName(entry.plugin ?? '');
  const man = manifests.get(entry.plugin) ?? manifests.get(meta.name) ?? {};
  const dirName = Object.keys(manifests).find((k) => k === entry.plugin || k.startsWith(meta.name + '[')) ?? entry.plugin;
  const spzFile = readdirSync(join(ROOT, 'shark-plugins')).find((f) => f.startsWith(`${meta.name}[${man.author ?? meta.author}]@`) || f.startsWith(`${meta.name}[`) && f.includes(`@${man.version ?? meta.version}`));
  const defaultRule = (man['default-rule'] ?? {}) ?? {};
  const modules = (entry.modules ?? []).map((m) => ({
    id: m.id, name: m.name,
    features: (m.features ?? []).map((f) => ({
      id: f.id, name: f.name, desc: f.desc ?? '', canonical: f.canonical !== false,
      merged: f.merged ?? [],
      keys: (f.keys ?? []).map((k) => ({ key: k.key, def: k.default ?? null, desc: k.desc ?? '' })),
    })),
  }));
  // 校验 default-rule 键覆盖
  const covered = new Set();
  for (const m of modules) for (const f of m.features) for (const k of f.keys) covered.add(k.key);
  const missing = Object.keys(defaultRule).filter((k) => !covered.has(k));
  if (missing.length) {
    warnings.push(`${entry.plugin}: default-rule 漏 ${missing.length} 键 → 未归类配置`);
    modules.push({
      id: 'misc', name: '未归类配置',
      features: [{
        id: 'misc-config', name: '未归类配置项', desc: '清单 default-rule 中未归入版块的配置键（生成器自动补全，保证不丢功能）。',
        canonical: true, merged: [],
        keys: missing.map((k) => ({ key: k, def: defaultRule[k] ?? null, desc: '' })),
      }],
    });
  }
  plugins.push({
    plugin: entry.plugin,
    author: man.author ?? meta.author,
    version: String(man.version ?? meta.version),
    domain: entry.domain === 'ranch' ? 'ranch' : 'farm',
    description: (man.description ?? entry.description ?? '').replace(/\n/g, ' '),
    restart: man.restart ?? '',
    order: typeof man.order === 'number' ? man.order : null,
    spz: spzFile ?? '',
    sha256: shaByFile.get(spzFile ?? '') ?? '',
    modules,
    dedupNotes: entry.dedupNotes ?? '',
  });
}
plugins.sort((a, b) => (a.domain === b.domain ? a.plugin.localeCompare(b.plugin, 'zh') : a.domain.localeCompare(b.domain)));

/* ---------- 统计 ---------- */
function countFeatures(list) {
  let features = 0, canonical = 0, merged = 0, keys = 0, modules = 0;
  for (const p of list) for (const m of p.modules) { modules += 1; for (const f of m.features) { features += 1; if (f.canonical) canonical += 1; merged += f.merged.length; keys += f.keys.length; } }
  return { features, canonical, mergedSources: merged, keys, modules };
}
const farm = plugins.filter((p) => p.domain === 'farm');
const ranch = plugins.filter((p) => p.domain === 'ranch');

/* ---------- 生成 TS ---------- */
const ts = `/**
 * shark 插件功能目录 —— 由 web/backend/scripts/gen-shark-catalog.mjs 自动生成，勿手改。
 * 来源：/opt/shark/shark-data/plugins 下 25 个 .spz（QQ农场鲨鱼助手 shark 6.2.6）。
 * 归类：domain=farm → 「农场」目录；domain=ranch → 「牧场」目录。
 * 去重：功能重复时 canonical=true 为保留项（更详细者），merged[] 为被吸收来源。
 */
${'/* eslint-disable */'}

export interface SharkKey { key: string; def: unknown; desc: string }
export interface SharkFeature { id: string; name: string; desc: string; canonical: boolean; merged: string[]; keys: SharkKey[] }
export interface SharkModule { id: string; name: string; features: SharkFeature[] }
export interface SharkPlugin {
  plugin: string; author: string; version: string;
  domain: 'farm' | 'ranch';
  description: string; restart: string; order: number | null;
  spz: string; sha256: string;
  modules: SharkModule[]; dedupNotes: string;
}
export interface SharkDomain { id: 'farm' | 'ranch'; label: string }

export const SHARK_DOMAINS: SharkDomain[] = [
  { id: 'farm', label: '农场' },
  { id: 'ranch', label: '牧场' },
];

export const SHARK_PLUGINS: SharkPlugin[] = ${JSON.stringify(plugins, null, 1)};

export function sharkPluginsOf(domain: 'farm' | 'ranch'): SharkPlugin[] {
  return SHARK_PLUGINS.filter((p) => p.domain === domain);
}

export function sharkStats() {
  const farm = sharkPluginsOf('farm');
  const ranch = sharkPluginsOf('ranch');
  const cnt = (list: SharkPlugin[]) => {
    let features = 0, canonical = 0, mergedSources = 0, keys = 0, modules = 0;
    for (const p of list) for (const m of p.modules) { modules += 1; for (const f of m.features) { features += 1; if (f.canonical) canonical += 1; mergedSources += f.merged.length; keys += f.keys.length; } }
    return { plugins: list.length, modules, features, canonical, mergedSources, keys };
  };
  return {
    plugins: SHARK_PLUGINS.length,
    farm: cnt(farm),
    ranch: cnt(ranch),
    mergedPlugins: SHARK_PLUGINS.filter((p) => p.modules.some((m) => m.features.some((f) => !f.canonical))).map((p) => p.plugin),
  };
}
`;

mkdirSync(dirname(OUT), { recursive: true });
writeFileSync(OUT, ts, 'utf8');
console.log(`[ok] ${OUT}`);
console.log(`plugins=${plugins.length} farm=${farm.length} ranch=${ranch.length}`);
for (const p of plugins) console.log(`  ${p.domain === 'farm' ? '农场' : '牧场'} | ${p.plugin}@${p.version} modules=${p.modules.length} features=${p.modules.reduce((s, m) => s + m.features.length, 0)} keys=${p.modules.reduce((s, m) => s + m.features.reduce((t, f) => t + f.keys.length, 0), 0)}`);
for (const w of warnings) console.log(`  [warn] ${w}`);