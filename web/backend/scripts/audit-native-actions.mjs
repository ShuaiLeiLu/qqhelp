import { readdirSync, readFileSync, writeFileSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import ts from 'typescript';
import { replaceRanchAudit } from './ranch-audit-section.mjs';

const repo = resolve(dirname(fileURLToPath(import.meta.url)), '../../..');
const backend = join(repo, 'web/backend/src');
const registry = join(backend, 'qq/actionRegistry.ts');
const report = join(repo, 'docs/QQHelper_1547_Action_Audit.md');
const check = process.argv.includes('--check');
const repoPath = (path) => relative(repo, path).replaceAll('\\', '/');

function parse(path) {
  return ts.createSourceFile(path, readFileSync(path, 'utf8'), ts.ScriptTarget.Latest, true);
}

function* typescriptFiles(directory) {
  for (const entry of readdirSync(directory, { withFileTypes: true }).sort((a, b) => a.name.localeCompare(b.name, 'en'))) {
    const path = join(directory, entry.name);
    if (entry.isDirectory()) yield* typescriptFiles(path);
    else if (entry.name.endsWith('.ts')) yield path;
  }
}

function walk(node, visit) {
  visit(node);
  ts.forEachChild(node, (child) => walk(child, visit));
}

function line(node) {
  return node.getSourceFile().getLineAndCharacterOfPosition(node.getStart()).line + 1;
}

function literal(node) {
  return node && ts.isStringLiteralLike(node) ? node.text : undefined;
}

const actions = new Map();
walk(parse(registry), (node) => {
  if (!ts.isVariableDeclaration(node) || !ts.isIdentifier(node.name)) return;
  const channel = { NC_ACTIONS: 'NC', MC_ACTIONS: 'MC' }[node.name.text];
  if (!channel || !node.initializer || !ts.isAsExpression(node.initializer)) return;
  const table = node.initializer.expression;
  if (!ts.isObjectLiteralExpression(table)) throw new Error(`无法读取 ${node.name.text}`);
  for (const entry of table.properties) {
    if (!ts.isPropertyAssignment(entry) || !ts.isObjectLiteralExpression(entry.initializer)) {
      throw new Error(`动作表结构变化，检查第 ${line(entry)} 行`);
    }
    const fields = new Map(entry.initializer.properties.map((field) => [field.name.text, field.initializer]));
    const name = literal(fields.get('name'));
    const endpoint = fields.get('url');
    const url = endpoint?.kind === ts.SyntaxKind.NullKeyword ? null : literal(endpoint);
    const disabled = fields.get('disabled')?.kind === ts.SyntaxKind.TrueKeyword;
    const id = Number(fields.get('id').getText());
    const key = `${channel}:${name}`;
    if (!name || url === undefined || !Number.isInteger(id) || actions.has(key)) throw new Error(`无效动作 ${key}`);
    actions.set(key, { channel, name, url, disabled, id, line: line(entry), calls: [], literals: [], endpoints: [] });
  }
});

const endpointCalls = [];
const actionsByName = new Map();
for (const action of actions.values()) {
  const same = actionsByName.get(action.name) ?? [];
  same.push(action);
  actionsByName.set(action.name, same);
}

for (const path of typescriptFiles(backend)) {
  if (path === registry) continue;
  const source = parse(path);
  walk(source, (node) => {
    const name = literal(node);
    if (name !== undefined && actionsByName.has(name)) {
      const at = { path: repoPath(path), line: line(node) };
      for (const action of actionsByName.get(name)) action.literals.push(at);
    }
    if (!ts.isCallExpression(node) || !ts.isPropertyAccessExpression(node.expression)) return;
    const method = node.expression.name.text;
    const first = literal(node.arguments[0]);
    const actionChannel = { callNC: 'NC', callNCOnce: 'NC', callMC: 'MC', callMCOnce: 'MC' }[method];
    if (actionChannel) {
      const action = actions.get(`${actionChannel}:${first}`);
      if (action) action.calls.push({ path: repoPath(path), line: line(node) });
    }
    const endpoint = method === 'callShark' ? literal(node.arguments[1]) : first;
    const isCgiWrapper = path === join(backend, 'qq/cgi.ts') && ['post', 'postFarm', 'mc'].includes(method);
    if (endpoint && (method === 'callShark' || isCgiWrapper)) {
      endpointCalls.push({ endpoint, path: repoPath(path), line: line(node) });
    }
  });
}

function route(raw) {
  if (!raw || (!raw.startsWith('https://') && !raw.startsWith('http://') && !/^(cgi_|query\?|exchange\?)/.test(raw))) return;
  return new URL(raw.replaceAll('%s', 'qzone'), 'https://qq.com/cgi-bin/');
}

function sameRoute(actionUrl, candidateUrl) {
  if (!actionUrl || !candidateUrl || actionUrl.pathname !== candidateUrl.pathname) return false;
  if (candidateUrl.hostname !== 'qq.com' && actionUrl.hostname !== candidateUrl.hostname) return false;
  if (!Array.from(actionUrl.searchParams).every(([k, v]) => candidateUrl.searchParams.getAll(k).includes(v))) return false;
  if (!actionUrl.search && candidateUrl.searchParams.has('act')) return false;
  return true;
}

for (const action of actions.values()) {
  const actionUrl = route(action.url);
  action.endpoints = endpointCalls.filter(({ endpoint }) => sameRoute(actionUrl, route(endpoint)));
}

function refs(locations) {
  const unique = [...new Map(locations.map((ref) => [`${ref.path}:${ref.line}`, ref])).values()];
  const shown = unique.slice(0, 3).map(({ path, line: n }) => `[${path.split('/').at(-1)}:${n}](../${path}#L${n})`);
  return shown.join('、') + (unique.length > shown.length ? ` 等 ${unique.length} 处` : '');
}

const rows = [];
for (const action of actions.values()) {
  const status = action.disabled ? '原版停用' : action.url === null ? '端点未确认' : action.calls.length ? '按名直接调用'
    : action.endpoints.length ? '同路径候选' : action.literals.length ? '同名字符串' : '未定位';
  rows.push({ ...action, status, ref: refs(action.calls.length ? action.calls : action.endpoints.length ? action.endpoints : action.literals) });
}

const byChannel = (channel) => rows.filter((row) => row.channel === channel);
if (byChannel('NC').length !== 267 || byChannel('MC').length !== 95 || ['NC', 'MC'].some((c) => byChannel(c).some((row, index) => row.id !== index))) {
  throw new Error('动作数或枚举顺序与本次审计的原版基准不符');
}

const statuses = ['按名直接调用', '同名字符串', '同路径候选', '未定位', '端点未确认', '原版停用'];
const lines = [
  '# QQHelper 1.5.4.603 动作调用核对',
  '',
  '依据本地 [动作注册表](../web/backend/src/qq/actionRegistry.ts) 与 [原版 RTTI 历史记录](REA_1to1_Master_Ledger.md#三qqhelper_1547exe-完整-362-动作枚举总表delphi-rtti-原名)。本页由 TypeScript 源码静态生成。',
  '',
  '- 按名直接调用表示找到 `callNC`、`callNCOnce`、`callMC` 或 `callMCOnce` 的同域字符串参数。包装函数可能尚未被业务调用。',
  '- 同名字符串表示找到可能用于间接调用的源码字面量，包含策略数组和普通字符串。',
  '- 同路径候选表示找到相同端点路径和原注册表中的固定查询参数，主机、额外参数、调用时机和返回处理仍需复核。',
  '- 未定位表示在 `web/backend/src` 的上述搜索范围内未找到锚点，动态拼接或不同包装方式仍需人工追踪。',
  '- 端点未确认表示保留原版 RTTI 动作编号，注册表的 URL 为空，客户端收到该动作时直接返回未确认。',
  '- 原版停用表示已取证的原版发送分支被跳过，网页按动作编号调用时直接返回停用。旧编号与实际发送路径的对照见[动作入口复核](QQHelper_1547_Function_Parity.md#desktop-action-entry-audit)。',
  '',
  '更新命令 `node web/backend/scripts/audit-native-actions.mjs`。加 `--check` 验证生成结果。',
  '',
  '| 域 | 动作总数 | ' + statuses.join(' | ') + ' |',
  '|---|' + Array(statuses.length + 1).fill('---:').join('|') + '|',
];
for (const channel of ['NC', 'MC']) {
  const records = byChannel(channel);
  lines.push(`| ${channel} | ${records.length} | ${statuses.map((status) => records.filter((row) => row.status === status).length).join(' | ')} |`);
}

for (const channel of ['NC', 'MC']) {
  lines.push('', `## ${channel}`, '', '| ID | 注册动作 | 本地锚点类型 | 位置 |', '|---:|---|---|---|');
  for (const row of byChannel(channel)) {
    lines.push(`| ${row.id} | [${row.name}](../web/backend/src/qq/actionRegistry.ts#L${row.line}) | ${row.status} | ${row.ref || '—'} |`);
  }
}

const generated = `${lines.join('\n')}\n`;
const markdown = process.argv.includes('--ranch') ? replaceRanchAudit(readFileSync(report, 'utf8'), generated, 'MC') : generated;
if (check) {
  const existing = readFileSync(report, 'utf8').replaceAll('\r\n', '\n');
  if (existing !== markdown.replaceAll('\r\n', '\n')) throw new Error('动作核对文档已过期，请重新生成');
} else {
  writeFileSync(report, markdown, 'utf8');
}
