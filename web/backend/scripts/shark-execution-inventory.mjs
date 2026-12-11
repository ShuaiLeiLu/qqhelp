import { readFileSync, writeFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { fileURLToPath } from 'node:url';
import { resolve } from 'node:path';
import ts from 'typescript';

const root = fileURLToPath(new URL('../../../', import.meta.url));
const packages = JSON.parse(readFileSync(resolve(root, '_shark/rea-inventory.json'), 'utf8')).artifacts;

import { readFunctions } from './shark-bytecode-functions.mjs';

function details(body, operations, location) {
  const names = new Set(), rules = new Set(), urls = new Set();
  const tree = ts.createSourceFile('fn.js', '(' + body + '\n)', ts.ScriptTarget.Latest, true, ts.ScriptKind.JS);
  const labelOf = value => !value ? '' : ts.isStringLiteralLike(value) ? value.text : value.getText(tree);
  function record(node, name, url, data, options = '') {
    const conditions = [];
    for (let inner = node, parent = node.parent; parent; inner = parent, parent = parent.parent) {
      if (ts.isIfStatement(parent) && parent.expression !== inner) {
        const test = parent.expression.getText(tree);
        conditions.unshift(parent.elseStatement === inner ? '!(' + test + ')' : test);
      } else if ((ts.isWhileStatement(parent) || ts.isDoStatement(parent)) && parent.statement === inner) {
        conditions.unshift(parent.expression.getText(tree));
      } else if (ts.isForStatement(parent) && parent.statement === inner && parent.condition) {
        conditions.unshift(parent.condition.getText(tree));
      }
    }
    const op = [labelOf(name), labelOf(url), labelOf(data), options, conditions.join(' && ')];
    const key = JSON.stringify(op);
    if (!operations.has(key)) operations.set(key, [location, ...op]);
  }
  function visit(node) {
    if (ts.isObjectLiteralExpression(node)) {
      const fields = new Map();
      for (const p of node.properties) {
        if (ts.isPropertyAssignment(p) || ts.isShorthandPropertyAssignment(p)) {
          const key = ts.isStringLiteral(p.name) ? p.name.text : p.name.getText(tree);
          fields.set(key, ts.isPropertyAssignment(p) ? p.initializer : p.name);
        }
      }
      if (fields.has('url')) {
        const options = node.properties.filter(p => !p.name || !['name', 'url', 'data'].includes(
          ts.isStringLiteral(p.name) ? p.name.text : p.name.getText(tree)));
        record(node, fields.get('name'), fields.get('url'), fields.get('data'), options.map(p => p.getText(tree)).join(', '));
      }
    }
    if (ts.isCallExpression(node) && node.expression.getText(tree) === 'bizUtils.actpost' && node.arguments.length >= 3) {
      const [, name, url, data] = node.arguments;
      record(node, name, url, data);
      names.add(labelOf(name));
      urls.add(labelOf(url));
    }
    if (ts.isPropertyAssignment(node)) {
      const key = node.name.getText(tree), value = node.initializer;
      const label = ts.isStringLiteralLike(value) ? value.text : value.getText(tree);
      if (key === 'name' && /[\u3400-\u9fff]/.test(label) && label.length < 160) names.add(label);
      if (key === 'url') urls.add(label);
    }
    if (ts.isPropertyAccessExpression(node) && node.expression.getText(tree) === 'player.rule') rules.add(node.name.text);
    if (ts.isBinaryExpression(node) && ['===','=='].includes(node.operatorToken.getText(tree))
        && ['action','cmd','command','op'].includes(node.left.getText(tree)) && ts.isStringLiteral(node.right)) names.add(node.right.text);
    ts.forEachChild(node, visit);
  }
  visit(tree);
  return [names, rules, urls];
}
function cell(values) {
  return [...values].map(s => s.replaceAll('|', '\\|').replace(/\s+/g, ' ').replaceAll('<', '&lt;').replaceAll('>', '&gt;')).join('、') || '—';
}
let files = 0, functions = 0, withSource = 0;
const sections = [];
const counts = [];
for (const [i, pkg] of packages.entries()) {
  const dir = pkg.file.slice(0, -4);
  const id = String(i + 1).padStart(2, '0');
  const scripts = pkg.entries.filter(entry => entry.path.endsWith('.jsc'));
  let sourceBodies = 0, rootsWithoutSource = 0, otherWithoutSource = 0;
  if (createHash('sha256').update(readFileSync(resolve(root, 'shark-plugins', pkg.file))).digest('hex') !== pkg.sha256) throw Error(dir);
  sections.push('', '<a id="plugin-' + id + '"></a>', '', '## ' + (i + 1) + '　' + dir);
  for (const entry of scripts) {
    const path = resolve(root, '_shark', dir, entry.path);
    let parsed;
    try { parsed = readFunctions(readFileSync(path)); } catch (err) { throw Error(path, { cause: err }); }
    files++;
    const url = '../_shark/' + [dir, ...entry.path.split('/')].map(encodeURIComponent).join('/');
    sections.push('', '### [' + entry.path + '](' + url + ')', '',
      '| 函数与偏移 | 操作名称或分支 | 直接读取的规则 | 请求通道或 URL 表达式 |', '|---|---|---|---|');
    const operations = new Map();
    for (const row of parsed.rows) {
      functions++;
      if (row.source) sourceBodies++;
      else if (row.moduleRoot) rootsWithoutSource++;
      else otherWithoutSource++;
      const label = row.moduleRoot ? '模块入口' : row.name.startsWith('#') ? '回调 ' + row.name : row.name;
      sections.push('| ' + cell([label]) + ' @ ' + row.offset + (row.source ? '' : '（字节码）')
        + ' | ' + details(row.source, operations, label + ' @ ' + row.offset).map(cell).join(' | ') + ' |');
    }
    const host = parsed.imports.filter(i => i.dependency === 'shark').map(i => i.name);
    if (host.length) sections.push('', '从 Shark 宿主导入 ' + cell(host) + '。');
    if (operations.size) {
      sections.push('', '| 函数 | 原包操作 | 通道 | 请求数据 | 请求对象的其他字段（含重试） | 外层判断 |', '|---|---|---|---|---|---|');
      for (const values of operations.values()) sections.push('| ' + values.map(v => v ? cell([v]) : '—').join(' | ') + ' |');
    }
  }
  withSource += sourceBodies;
  counts.push(`|${id}　${dir}|${scripts.length}|${sourceBodies}|${rootsWithoutSource}|${otherWithoutSource}|[函数与偏移](#plugin-${id}) · [逐项验收](shark-plugins/${id}.md)|`);
}
const intro = ['# 十五个 Shark 插件的原包执行功能', '',
  '依 REA 清单读取 ' + files + ' 份 JSC，按 QuickJS-ng 序列化结构定位 ' + functions + ' 个函数记录，其中 ' + withSource + ' 个带原包函数文本。每个解包文件均解析至末尾。两个包使用相同代码时分别计数。', '',
  '操作明细逐模块列出带 url 的对象及 bizUtils.actpost 的位置参数、请求数据和外层分支与循环条件，相同明细在同一模块内合并。提前返回、辅助函数和上层调用者也可能限制发包；空判断不能视为无条件执行。偏移以解码后的 JSC 字节为单位。有函数文本时指向文本，否则指向字节码。操作栏摘录中文 name 属性、actpost 操作参数和 action 等选择分支。空栏表示未从该记录的函数文本提取到对应字段。入口调用、默认值、宿主行为与本地实现的差异见[逐插件对照](SHARK_15_FUNCTION_AUDIT.md)。'];
const output = resolve(root, 'docs/SHARK_15_EXECUTION_FUNCTIONS.md');
const markdown = [...intro, '', '下表按包统计静态证据。判断一次操作是否与原包一致，还需查看对应验收记录中的触发条件、输入、回包和结果。', '',
  '|包|JSC|带文本的函数|仅字节码的模块入口|仅字节码的其他函数|证据|',
  '|---|---:|---:|---:|---:|---|', ...counts, ...sections].join('\n') + '\n';
if (process.argv.includes('--check')) {
  if (readFileSync(output, 'utf8').replaceAll('\r\n', '\n') !== markdown) {
    throw new Error('函数索引与原包不一致，请运行 shark-execution-inventory.mjs 重新生成');
  }
} else {
  writeFileSync(output, markdown);
}
console.log({ files, functions, withSource });
