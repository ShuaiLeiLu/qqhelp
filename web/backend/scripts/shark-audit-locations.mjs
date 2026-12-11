import { existsSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { basename, dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import ts from 'typescript';
import JSON5 from 'json5';
import { tomatoRoster } from '../src/shark/tomatoRoster.ts';
import { ringRoster } from '../src/shark/ringRoster.ts';

const root = fileURLToPath(new URL('../../../', import.meta.url));
const rulesPath = resolve(root, 'docs/SHARK_15_FUNCTION_AUDIT.md');
const activitiesPath = resolve(root, 'docs/SHARK_ACTIVITY_FUNCTIONS.md');
const rules = readFileSync(rulesPath, 'utf8');
const activities = readFileSync(activitiesPath, 'utf8');
const artifacts = JSON.parse(readFileSync(resolve(root, '_shark/rea-inventory.json'), 'utf8')).artifacts;
const functions = readFileSync(resolve(root, 'docs/SHARK_15_EXECUTION_FUNCTIONS.md'), 'utf8');
const schedulerPath = resolve(root, 'web/backend/src/workers/scheduler.ts');
const scheduler = ts.createSourceFile(schedulerPath, readFileSync(schedulerPath, 'utf8'), ts.ScriptTarget.Latest, true);
const workerModules = new Map();
for (const declaration of scheduler.statements) {
  if (!ts.isImportDeclaration(declaration)) continue;
  const bindings = declaration.importClause?.namedBindings;
  if (!bindings || !ts.isNamedImports(bindings)) continue;
  for (const binding of bindings.elements) {
    if (!binding.isTypeOnly) workerModules.set(binding.name.text, declaration.moduleSpecifier.text);
  }
}
// Primary implementation used by each plugin; per-action paths are in the package reports.
const entryBindings = ['createFarmPlugin', 'SharkTimeFarmRunner', 'SharkActivitySchedule', 'runSharkStorageLock',
  'FarmHelperWork', 'LandPlantSession', 'reloadGuardWhenIdle', 'runGemSynthRound', 'runFamilyTechPlugin',
  'DreamArenaPlugin', 'SharkActivitySchedule', 'runSharkSubmarine', 'runSharkLingbao', 'createPasture', 'RanchFamilySchedule'];
let overviewCount = 0;
function workerLink(binding) {
  const specifier = workerModules.get(binding);
  if (!specifier) throw Error('Missing worker import: ' + binding);
  const path = resolve(dirname(schedulerPath), specifier);
  const source = [path.replace(/\.js$/, '.ts'), path].find(file => existsSync(file));
  if (!source) throw Error('Missing worker source: ' + path);
  const label = relative(resolve(root, 'web/backend/src'), source).replaceAll('\\', '/');
  return `[${label}](../web/backend/src/${label})`;
}
function overviewRow(_, number, title, features) {
  const index = Number(number) - 1;
  if (!artifacts[index] || index !== overviewCount) throw Error('Missing or unordered plugin row: ' + number);
  overviewCount++;
  const id = number.padStart(2, '0');
  const dir = artifacts[index].file.replace(/\.spz$/, '');
  const label = dir.replaceAll('[', '\\[').replaceAll(']', '\\]');
  if (title !== `[${label}](#rules-${id})`) throw Error('Plugin label or rules anchor differs: ' + dir);
  for (const [document, anchor] of [[rules,'rules'], [functions,'plugin']]) {
    if (!document.includes(`<a id="${anchor}-${id}"></a>`)) throw Error('Missing anchor for ' + dir + ': ' + anchor);
  }
  const report = 'shark-plugins/' + id + '.md';
  if (!existsSync(resolve(root, 'docs', report))) throw Error('Missing report: ' + report);
  const binding = entryBindings[index];
  const implementation = binding === 'SharkActivitySchedule'
    ? [binding, 'runSharkActivity'].map(workerLink).join(' · ') : workerLink(binding);
  const manifest = JSON5.parse(readFileSync(resolve(root, '_shark', dir, 'shark.json5'), 'utf8'));
  const defaults = Object.keys(manifest['default-rule'] ?? {}).length;
  return `|${number}|${title}|${features}|${implementation} · [原包函数](SHARK_15_EXECUTION_FUNCTIONS.md#plugin-${id}) · [逐项验收](${report})|${defaults}|`;
}
const keys = new Set([...rules.matchAll(/^\|`([^`]+)`\|/gm)].map(m => m[1]));
const hits = new Map();
const registrations = new Map();
let total = 0, located = 0;

for (const area of ['shark', 'workers']) {
  const folder = resolve(root, 'web/backend/src', area);
  for (const name of readdirSync(folder, { recursive: true }).sort()) {
    if (!/\.(ts|js)$/.test(name) || name.endsWith('.d.ts') || basename(name) === 'catalog.ts') continue;
    const file = join(folder, name);
    const tree = ts.createSourceFile(file, readFileSync(file, 'utf8'), ts.ScriptTarget.Latest, true);
    const seen = new Set();
    function visit(node) {
      if ((ts.isIdentifier(node) || ts.isStringLiteral(node)) && keys.has(node.text) && !seen.has(node.text)) {
        seen.add(node.text);
        const refs = hits.get(node.text) ?? [];
        hits.set(node.text, refs);
        const line = tree.getLineAndCharacterOfPosition(node.getStart(tree)).line + 1;
        const path = relative(root, file).replaceAll('\\', '/');
        if (refs.length < 2) refs.push('[' + basename(file) + ':' + line + '](../' + path + '#L' + line + ')');
      }
      if (basename(file) === 'activitiesSuite.ts' && ts.isVariableDeclaration(node)
          && node.name.getText(tree) === 'ACTIVITY_CATALOG' && ts.isArrayLiteralExpression(node.initializer)) {
        for (const item of node.initializer.elements) {
          const id = ts.isCallExpression(item) ? item.arguments[0]
            : item.properties?.find(p => ts.isPropertyAssignment(p) && p.name.getText(tree) === 'id')?.initializer ?? item.properties?.find(p => ts.isSpreadAssignment(p) && ts.isCallExpression(p.expression))?.expression.arguments[0];
          if (!id || !ts.isStringLiteral(id)) throw Error('Unknown activity registration: ' + item.getText(tree));
          if (registrations.has(id.text)) throw Error('Duplicate activity ' + id.text);
          registrations.set(id.text, tree.getLineAndCharacterOfPosition(item.getStart(tree)).line + 1);
        }
      }
      ts.forEachChild(node, visit);
    }
    visit(tree);
  }
}
// 活动表记录每个原包的入口；原生目录的注册数不能代表插件调度覆盖数。
const activityIds = new Set();
const scheduleLabels = new Map();
let tomato = 0, ring = 0, pending = 0;
for (const row of activities.split(/\r?\n/)) {
  const match = /^\|[^|]+（`(\w+)`）\|/.exec(row);
  if (!match) continue;
  if (activityIds.has(match[1])) throw Error('Duplicate activity row ' + match[1]);
  activityIds.add(match[1]);
  const id = match[1];
  const ranks = row.split('|').at(-2).split(' / ').map(value => Number.parseInt(value, 10) || 0);
  const localRanks = [tomatoRoster, ringRoster].map(roster => roster.findIndex(entry => entry.module === id) + 1);
  if (ranks.length !== 2 || !ranks.every((rank, i) => rank === localRanks[i])) throw Error('Schedule order differs: ' + id);
  const [inTomato, inRing] = localRanks;
  scheduleLabels.set(id, inTomato && inRing ? '两版已接入' : inRing ? '戒已接入'
    : inTomato ? (row.includes('戒未注册') ? '番茄已接入；戒未注册' : '番茄已接入') : '待接入');
  if (inTomato) tomato++;
  if (inRing) ring++;
  if (!inTomato && !inRing) pending++;
}
if (activityIds.size !== 112) throw Error('Expected 112 distinct activities, found ' + activityIds.size);
const coverage = /番茄已接入 \d+ 个，戒版已接入 \d+ 个(?:，另外 \d+ 种仍待接入插件调度|，两个版本的调度顺序均与原包注册表相符)/;
if (!coverage.test(rules)) throw Error('Missing activity coverage summary');
const scheduleSummary = `番茄已接入 ${tomato} 个，戒版已接入 ${ring} 个` +
  (pending ? `，另外 ${pending} 种仍待接入插件调度` : '，两个版本的调度顺序均与原包注册表相符');
const nextRules = rules.replace(coverage, scheduleSummary).replace(/^(\|`([^`]+)`\|[^\r\n]*\|)[^|\r\n]*\|$/gm, (_, prefix, key) => {
  total++;
  const refs = hits.get(key);
  if (refs) located++;
  return prefix + (refs?.join('、') ?? '未命中') + '|';
}).replace(/^\|(\d+)\|(\[[^|\r\n]+?\]\(#rules-\d+\))\|([^|\r\n]+)\|[^|\r\n]*\|\d+\|$/gm, overviewRow)
  .replace(/共 \d+ 个插件内规则条目，其中 \d+ 项在上述范围有同名标识，余 \d+ 项/,
  '共 ' + total + ' 个插件内规则条目，其中 ' + located + ' 项在上述范围有同名标识，余 ' + (total - located) + ' 项');
const nextActivities = activities.replace(/^\|[^\r\n]*?（`(\w+)`）[^\r\n]*/gm, (row, id) => {
  const cells = row.split('|');
  cells[cells.length - 3] = scheduleLabels.get(id);
  row = cells.join('|');
  if (!row.includes('[注册项]')) return row;
  if (!registrations.has(id)) throw Error('Unresolved registration ' + id);
  return row.replace(/activitiesSuite\.ts#L\d+/, 'activitiesSuite.ts#L' + registrations.get(id));
});

if (overviewCount !== artifacts.length || overviewCount !== entryBindings.length) throw Error('Incomplete plugin overview: ' + overviewCount);
if (!total || !registrations.size) throw Error('Empty inventory');
const check = process.argv.includes('--check');
for (const [file, before, after] of [[rulesPath, rules, nextRules], [activitiesPath, activities, nextActivities]]) {
  if (before === after) continue;
  if (check) {
    console.error('Stale references: ' + basename(file));
    process.exitCode = 1;
  } else {
    writeFileSync(file, after);
  }
}
console.log({ pluginRows: overviewCount, ruleRows: total, rowsWithLocalName: located, nativeRegistrations: registrations.size,
  scheduledTomato: tomato, scheduledRing: ring, unscheduledInBoth: pending });

