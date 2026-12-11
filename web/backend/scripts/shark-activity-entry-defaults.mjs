import { readFileSync, writeFileSync } from 'node:fs';
import JSON5 from 'json5';
import ts from 'typescript';

const docs = new URL('../../../docs/', import.meta.url);
const audit = readFileSync(new URL('SHARK_ACTIVITY_FUNCTIONS.md', docs), 'utf8');
const rows = audit.split(/\r?\n/).filter(line => /^\|[^|]+（`\w+`）\|/.test(line));
if (rows.length !== 112) throw Error('活动清单行数不符');
const editions = [
  ['番茄', '农•活动[番茄]@0.0.1'],
  ['戒', '活动[戒]@2.7.1'],
];
const output = ['# 两版活动的原包开关、时段判断与重试声明', '',
  '每行对应一个包内活动函数。「顺序」沿用原包自动调度序号，横线表示包内有函数但未注册。开关取自入口直接读取的 player.rule 字段，默认值取自同一包的 shark.json5。', '',
  '时段列列出入口直接调用的时钟、活动期与缓存方法。请求列按源码中 delayRequest 调用点的出现顺序列出 retryCount。循环内的一个调用点可以执行多次，省略参数时由宿主决定重试策略。辅助函数内部的请求及真实网络重试未计入。各活动的开放标识、动作及本地实现见[执行入口对照](SHARK_ACTIVITY_FUNCTIONS.md)。', ''];

for (const [index, [edition, folder]] of editions.entries()) {
  const manifest = new URL('../_shark/' + encodeURIComponent(folder) + '/shark.json5', docs);
  const defaults = JSON5.parse(readFileSync(manifest, 'utf8'))['default-rule'];
  output.push('## ' + edition, '', '|活动|顺序|入口读取的开关及原始默认值|时段和缓存调用|请求重试声明|',
    '|---|---:|---|---|---|');
  let count = 0;
  for (const row of rows) {
    const cells = row.split('|');
    const reference = [...cells[5].matchAll(/\[\d+\]\(([^)]+)\)/g)]
      .find(match => decodeURIComponent(match[1]).includes('/' + folder + '/'));
    if (!reference) continue;
    const decoded = readFileSync(new URL(reference[1], docs)).map(byte => byte ^ 123).toString();
    const start = decoded.indexOf('async function activityLogic(');
    const end = decoded.indexOf('\n}', start);
    if (start < 0 || end < start) throw Error(reference[1]);
    const source = ts.createSourceFile('activity.js', decoded.slice(start, end + 2), ts.ScriptTarget.Latest, true, ts.ScriptKind.JS);
    if (source.parseDiagnostics.length) throw Error('活动函数解析失败 ' + reference[1]);
    const keys = new Set(), timing = new Set(), retries = [];
    function inspect(node) {
      if (ts.isPropertyAccessExpression(node) && node.expression.getText(source) === 'player.rule') keys.add(node.name.text);
      if (ts.isCallExpression(node)) {
        const callee = node.expression.getText(source);
        if (/^(time\.|cache\.|utils\.isActivity|timestamp$)/.test(callee)) timing.add(callee);
        if (callee === 'delayRequest') {
          const options = node.arguments[0];
          const retry = options && ts.isObjectLiteralExpression(options)
            ? options.properties.find(p => p.name?.getText(source) === 'retryCount') : undefined;
          retries.push(retry?.initializer?.getText(source) ?? (options && ts.isObjectLiteralExpression(options) ? '省略' : '间接传参'));
        }
      }
      ts.forEachChild(node, inspect);
    }
    inspect(source);
    const values = [...keys].map(key => '`' + key + '` ' +
      (Object.hasOwn(defaults, key) ? '`' + JSON.stringify(defaults[key]).replaceAll('|', '\\|') + '`' : '未声明'));
    const rank = cells.at(-2).split(' / ')[index].split(' @ ')[0];
    const name = cells[1].split('（`')[0];
    output.push('|' + ['[' + name + '](' + reference[1] + ')', rank, values.join('<br>') || '—',
      [...timing].join('<br>') || '—', retries.join('、') || '—'].join('|') + '|');
    count++;
  }
  if (count !== 110) throw Error(edition + '活动数 ' + count);
  output.push('');
}

const path = new URL('SHARK_ACTIVITY_ENTRY_DEFAULTS.md', docs);
const report = output.join('\n');
if (process.argv.includes('--check')) {
  if (readFileSync(path, 'utf8').replaceAll('\r\n', '\n') !== report) throw Error('活动开关表需更新');
} else writeFileSync(path, report);
