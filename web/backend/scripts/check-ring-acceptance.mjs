import { readFileSync, existsSync } from 'node:fs';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { ringRoster, ringSpecificIds, RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { readFunctions } from './shark-bytecode-functions.mjs';
import assert from 'node:assert/strict';

const doc = new URL('../../../docs/shark-plugins/11.md', import.meta.url);
const report = readFileSync(doc, 'utf8');
const rule = Object.fromEntries(ringRoster.map(row => [row.key, true]));
Object.assign(rule, { fsrm: { enable: true }, sjms: { enable: true }, yylm: { enable: true },
  app_farm_partConversion: ['0'], app_farm_partConversionExchange: ['0'] });
const dispatched = new Set();
const schedule = new SharkActivitySchedule('ring', 'ring-acceptance');
await schedule.run(rule, () => Date.parse('2030-01-03T20:00:00+08:00') / 1000, async id => {
  if (dispatched.has(id)) throw Error('同轮重复分派 ' + id);
  dispatched.add(id);
  return { status: 'online', actions: 0 };
});
const order = ringRoster.map(row => row.module);
if (JSON.stringify([...dispatched]) !== JSON.stringify(order)) throw Error('戒版分派或顺序与注册表不符');
const rows = [...report.matchAll(/^\|(\d+|—)\|[^\n]*?<br>`(\w+)`\|[^\n]*\|\[[^\]]+\]\(([^)]+)\)\|$/gm)];
const ids = rows.filter(row => row[1] !== '—').map(row => row[2]);
if (rows.length !== 110 || JSON.stringify(ids) !== JSON.stringify(order)) throw Error('独立验收表与注册表不符');
for (const row of rows) if (!existsSync(new URL(row[3], doc))) throw Error('缺少回放 ' + row[3]);
const own = ringSpecificIds.filter(id => dispatched.has(id)).length;
// Some JSCs store a nested helper twice. Compare the enclosing source, which includes its body.
function namedSources(path) {
  const { rows } = readFunctions(readFileSync(new URL('../../../_shark/' + path, import.meta.url)));
  const functions = [...new Set(rows.map(row => row.source.replace(/\r\n/g, '\n'))
    .filter(source => /^(?:async )?function /.test(source)))];
  assert.ok(functions.some(source => source.startsWith('async function activityLogic(')), path);
  return functions.filter(source => !functions.some(other => other !== source && other.includes(source))).sort();
}
for (const id of order.filter(id => !ringSpecificIds.includes(id))) {
  assert.deepEqual(namedSources(RING_PLUGIN + '/src/' + id + '.jsc'),
    namedSources(TOMATO_PLUGIN + '/src/activities/' + id + '.jsc'), id);
}
console.log('戒版调度分派 ' + dispatched.size + '/' + order.length + '，专有分支 ' + own +
  '，共有具名函数文本对照 ' + (dispatched.size - own) + ' 项，包内未注册 ' + (rows.length - ids.length));
