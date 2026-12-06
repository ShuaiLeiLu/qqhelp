/**
 * HTTP 服务 —— 对应原软件主窗体的数据出口：
 *   账号/登录/会话 · 状态（TMain 状态栏字段）· 日志流（NCLog/MCLog）·
 *   选项读写（NC/MCOptionForm）· 开始/停止（MCStartStopBtn）· 游戏数据（XML 缓存）
 * 静态托管 frontend/dist。
 */
import express from 'express';
import { join } from 'node:path';
import { openDb, listAccounts, getAccountById, upsertAccount, clearAccountCookie, deleteAccount, loadAllOptions, saveOptions, appendLog, getDb, readLogs } from './db.js';
import { LogHub } from './log.js';
import { QqSession } from './qq/session.js';
import { CgiClient } from './qq/cgi.js';
import { GameData } from './qq/gamedata.js';
import { AccountWorker } from './workers/scheduler.js';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS } from './config.js';

const DATA_DIR = process.env.QQHELPER_DATA ?? join(process.cwd(), 'data');
const PORT = parseInt(process.env.PORT ?? '8080', 10);
const FRONT = process.env.QQHELPER_FRONT ?? join(process.cwd(), '..', 'frontend', 'dist');

// 宿主残留代理 env（大小写变体）会让 undici/http 走死代理 —— 统一清除并全直连
for (const k of ['HTTP_PROXY', 'HTTPS_PROXY', 'ALL_PROXY', 'http_proxy', 'https_proxy', 'all_proxy']) {
  delete process.env[k];
}
process.env.NO_PROXY = '*';

const db = openDb(DATA_DIR);
const logs = new LogHub(join(DATA_DIR, 'logs'));
// 日志落库 + 启动回灌（对应 农场日志/牧场日志 持久化）
logs.subscribe(line => {
  try { appendLog(line.accountId, line.channel, `[${line.ts}] ${line.text}`); } catch { /* ignore */ }
});
const gamedata = new GameData();

interface Ctx { worker: AccountWorker; session: QqSession; cgi: CgiClient; }
const workers = new Map<number, Ctx>();

function makeCtx(accountId: number, qq: string, cookieJson: string): Ctx {
  let jar: Record<string, string> = {};
  try { jar = cookieJson ? JSON.parse(cookieJson) : {}; } catch { jar = {}; }
  const session = new QqSession(jar);
  session.qq = qq;
  session.loggedIn = Object.keys(jar).length > 0;
  const cgi = new CgiClient(session);
  const opts = loadAllOptions(accountId);
  const worker = new AccountWorker(accountId, session, cgi, gamedata, logs, opts.farm, opts.ranch, opts.global);
  return { worker, session, cgi };
}

function ensureWorker(accountId: number, qq: string, cookieJson: string): Ctx {
  let ctx = workers.get(accountId);
  if (!ctx) { ctx = makeCtx(accountId, qq, cookieJson); workers.set(accountId, ctx); }
  return ctx;
}

const app = express();
app.use(express.json());

app.get('/api/health', (_req, res) => res.json({ ok: true, accounts: listAccounts().length }));

app.get('/api/accounts', (_req, res) => {
  res.json(listAccounts().map(a => {
    const ctx = workers.get(a.id);
    const st = ctx ? ctx.worker.snapshot() : null;
    const loggedIn = ctx?.session.loggedIn ?? false;
    return { ...a, state: loggedIn ? (st?.state ?? 'idle') : 'idle', stateText: loggedIn ? (st?.stateText ?? '空闲中') : '未登录', loggedIn };
  }));
});

app.post('/api/accounts', async (req, res) => {
  const { qq, password, verifycode = '', remember = 0 } = req.body ?? {};
  if (!qq || !password) { res.status(400).json({ error: '需要 qq 与 password' }); return; }
  const tempSession = new QqSession({});
  const r = await tempSession.loginPassword(String(qq), String(password), String(verifycode));
  if (r.ok) {
    const nick = r.nickname || String(qq);
    const cookieJson = JSON.stringify(tempSession.jar);
    const acc = upsertAccount(String(qq), nick, remember ? 1 : 0, cookieJson);
    const ctx = ensureWorker(acc.id, acc.qq, cookieJson);
    ctx.session.jar = { ...tempSession.jar };
    ctx.session.qq = acc.qq;
    ctx.session.nickname = nick;
    ctx.session.loggedIn = true;
    logs.push(acc.id, 'system', `登录成功：${acc.qq}`);
    const g = loadAllOptions(acc.id);
    if (g.global.autoWorkAfterLogin) ctx.worker.start();
    res.json({ account: { ...acc, loggedIn: true }, login: r });
  } else {
    res.json({ account: null, login: r });
  }
});

app.get('/api/accounts/:id', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(id, acc.qq, acc.cookie);
  res.json({ account: acc, options: loadAllOptions(id), status: ctx.worker.snapshot() });
});

app.put('/api/accounts/:id/options', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const body = req.body ?? {};
  if (body.farm) saveOptions(id, 'farm', { ...FARM_DEFAULTS, ...body.farm });
  if (body.ranch) saveOptions(id, 'ranch', { ...RANCH_DEFAULTS, ...body.ranch });
  if (body.global) saveOptions(id, 'global', { ...GLOBAL_DEFAULTS, ...body.global });
  const ctx = ensureWorker(id, getAccountById(id)?.qq ?? '', getAccountById(id)?.cookie ?? '');
  const o = loadAllOptions(id);
  ctx.worker.farm = o.farm; ctx.worker.ranch = o.ranch; ctx.worker.global = o.global;
  res.json({ options: o });
});

app.post('/api/accounts/:id/start', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id); if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(id, acc.qq, acc.cookie);
  if (!ctx.session.loggedIn && Object.keys(ctx.session.jar).length === 0) {
    res.json({ ok: false, message: '请先登录 QQ 账号后再开始工作', status: ctx.worker.snapshot() });
    return;
  }
  ctx.worker.start();
  res.json({ ok: true, status: ctx.worker.snapshot() });
});

app.post('/api/accounts/:id/stop', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  if (ctx) ctx.worker.stop();
  res.json({ status: ctx?.worker.snapshot() ?? null });
});

app.post('/api/accounts/:id/logout', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  if (ctx) {
    ctx.worker.stop();
    ctx.session.jar = {};
    ctx.session.loggedIn = false;
    logs.push(id, 'system', '已退出登录');
  }
  clearAccountCookie(id);
  res.json({ ok: true, status: ctx?.worker.snapshot() ?? null });
});

app.delete('/api/accounts/:id', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  if (ctx) {
    ctx.worker.stop();
    workers.delete(id);
  }
  deleteAccount(id);
  res.json({ ok: true });
});

app.get('/api/accounts/:id/log', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const after = parseInt((req.query.after as string) ?? '0', 10);
  const channel = (req.query.channel as string) || null;
  const rows = logs.since(id, after, 500).filter(l => !channel || l.channel === channel);
  res.json({ lines: rows, lastId: rows.length ? rows[rows.length - 1].id : after });
});

/** 历史日志（落库部分，重启不丢） */
app.get('/api/accounts/:id/log/history', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const channel = (req.query.channel as string) || null;
  const limit = parseInt((req.query.limit as string) ?? '200', 10);
  res.json({ rows: readLogs(id, channel, 0, limit) });
});

/** SSE 日志流（替代 TRichEdit 实时刷新） */
app.get('/api/events', (req, res) => {
  const accountId = parseInt((req.query.account as string) ?? '0', 10);
  res.writeHead(200, { 'content-type': 'text/event-stream', 'cache-control': 'no-cache', connection: 'keep-alive' });
  const unsub = logs.subscribe(line => {
    if (!accountId || line.accountId === accountId) {
      res.write(`data: ${JSON.stringify(line)}\n\n`);
    }
  });
  req.on('close', unsub);
});

app.get('/api/gamedata', (_req, res) => {
  res.json({ crops: gamedata.crops.length, animals: gamedata.animals.length, lastFetch: gamedata.lastFetch, sample: { crops: gamedata.crops.slice(0, 8), animals: gamedata.animals.slice(0, 8) } });
});

/* ---- 扫码登录（TLogin QRLogin tab：QR_Image + ptqrlogin 轮询） ---- */
const qrSess = new Map<string, QqSession>();
app.post('/api/qr/start', async (_req, res) => {
  const s = new QqSession();
  try {
    const r = await s.qrStart();
    const token = `qr${Date.now()}`;
    qrSess.set(token, s);
    res.json({ token, ...r });
  } catch (e) {
    res.json({ token: '', qrImage: '', ptqrtoken: '', message: `扫码初始化失败: ${e}` });
  }
});
app.post('/api/qr/poll', async (req, res) => {
  const { token, ptqrtoken, qq = '' } = (req.body ?? {}) as { token: string; ptqrtoken: string; qq?: string };
  const s = qrSess.get(token);
  if (!s) { res.status(404).json({ error: 'no qr session' }); return; }
  const r = await s.qrPoll(ptqrtoken);
  if (r.ok) {
    const acc = upsertAccount(qq || s.qq || String(Date.now()), r.nickname || '', 1, JSON.stringify(s.jar));
    const ctx = ensureWorker(acc.id, acc.qq, acc.cookie);
    const g = loadAllOptions(acc.id);
    if (g.global.autoWorkAfterLogin) ctx.worker.start();
    res.json({ account: acc, login: r });
  } else {
    res.json({ account: null, login: r });
  }
});

/* ---- 快速登录（SpeedLoginList：remember 账号免密码恢复会话） ---- */
app.post('/api/accounts/:id/resume', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(id, acc.qq, acc.cookie);
  const hasCookie = Object.keys(ctx.session.jar).length > 0;
  ctx.session.loggedIn = hasCookie;
  if (!hasCookie) {
    res.json({ ok: false, message: '该账号尚未登录或登录态已过期，请使用密码或扫码登录', account: acc, status: ctx.worker.snapshot() });
    return;
  }
  const g = loadAllOptions(id);
  if (g.global.autoWorkAfterLogin) ctx.worker.start();
  logs.push(id, 'system', `快速登录：${acc.qq}`);
  res.json({ ok: true, account: acc, status: ctx.worker.snapshot() });
});

/* ---- 商店 / 背包 / 仓库（TNCShopForm / TMyBags / TMyStorage 的网页对应） ---- */
app.get('/api/accounts/:id/shop', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const page = parseInt((req.query.page as string) ?? '0', 10);
  const size = parseInt((req.query.size as string) ?? '50', 10);
  const ctx = workers.get(id);
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  res.json(ctx.worker.shopCrops(page, size));
});

app.get('/api/accounts/:id/bag', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  res.json({ seeds: await ctx.worker.bagSeeds() });
});

app.post('/api/accounts/:id/buy', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  const { seedId, num } = (req.body ?? {}) as { seedId: number; num: number };
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  res.json({ message: await ctx.worker.buySeed(Number(seedId), Number(num)) });
});

app.post('/api/accounts/:id/sell', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  const { items } = (req.body ?? {}) as { items: Array<{ id: number; num: number }> };
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  res.json({ message: await ctx.worker.sellSeeds(items ?? []) });
});

app.post('/api/accounts/:id/lock', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  const { kind, ids } = (req.body ?? {}) as { kind: 'plant' | 'sell'; ids: number[] };
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  res.json({ message: await ctx.worker.lockSeeds(kind === 'sell' ? 'sell' : 'plant', ids ?? []) });
});

/* ---- 通用动作（右键菜单 OnClick：翻地/捐赠/捞取/提交订单/…） ---- */
app.post('/api/accounts/:id/action', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  const { label, channel } = (req.body ?? {}) as { label: string; channel?: string };
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  ctx.worker.userAction(label, (channel as 'farm' | 'ranch' | 'system') ?? 'farm');
  res.json({ ok: true });
});

/* ---- 更新检查（TimerCheckUpdate：www.qqhelper.net 更新说明(X.Y.Z)） ---- */
const CURRENT_VERSION = '1.5.4.603';
import { httpGetBuffer } from './httpx.js';
app.get('/api/update-check', async (_req, res) => {
  try {
    const buf = await httpGetBuffer('http://www.qqhelper.net/');
    const t = new TextDecoder('gb18030').decode(buf);   // 首页为 GB2312
    const m = t.match(/更新说明\(([^)]+)\)/);
    const remote = m ? m[1] : null;
    res.json({
      current: CURRENT_VERSION,
      remote,
      newer: remote != null && remote !== CURRENT_VERSION,
      message: remote ? (remote !== CURRENT_VERSION ? `检测到新版本！(${remote}) 助手将关闭，请重开升级！` : '已是最新版本') : '更新页无版本信息（站点可能暂停）',
      faq: 'http://www.qqhelper.net/faq.html',
      bbs: 'http://bbs.qqhelper.net',
    });
  } catch (e) {
    res.json({ current: CURRENT_VERSION, remote: null, newer: false, message: `更新检查失败: ${e}`, faq: 'http://www.qqhelper.net/faq.html', bbs: 'http://bbs.qqhelper.net' });
  }
});

/* ---- 系统动作（清空昨日统计/休息） ---- */
app.post('/api/accounts/:id/system', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  const { action, seconds, on } = (req.body ?? {}) as { action: string; seconds?: number; on?: boolean };
  if (!ctx) { res.status(404).json({ error: 'no account' }); return; }
  if (action === 'clearStats') ctx.worker.clearYesterdayStats();
  else if (action === 'rest') ctx.worker.restNow(seconds ?? 300);
  else if (action === 'monitor') ctx.worker.monitor(on ?? ctx.worker.status.state !== 'monitoring');
  else ctx.worker.userAction(action, 'system');
  res.json({ ok: true, status: ctx.worker.snapshot() });
});

/* ---- 好友名单（WhiteMenu：白名单/祝福/送礼；TChat：互加好友） ---- */
interface FriendsLists { white: number[]; bless: number[]; gift: number[]; }
app.get('/api/accounts/:id/friends', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const row = getDb().prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?').get(id, 'friends') as { value: string } | undefined;
  let lists: FriendsLists = { white: [], bless: [], gift: [] };
  try { if (row) lists = { ...lists, ...JSON.parse(row.value) }; } catch { /* 损坏 → 空 */ }
  const ctx = workers.get(id);
  let chat: unknown[] = [];
  if (ctx) {
    const r = await ctx.cgi.getAllInfo();
    const d = r.data as Record<string, unknown> | null;
    const arr = d && typeof d === 'object' ? (d['friends'] ?? d['chat'] ?? d['list']) : null;
    if (Array.isArray(arr)) chat = arr;
  }
  res.json({ lists, chat });
});
app.post('/api/accounts/:id/friends', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const { lists } = (req.body ?? {}) as { lists: FriendsLists };
  saveOptions(id, 'friends', lists ?? { white: [], bless: [], gift: [] });
  const label = (req.body as Record<string, unknown>)?.['label'] as string | undefined;
  if (label) workers.get(id)?.worker.userAction(label, 'farm');
  res.json({ ok: true });
});

app.use(express.static(FRONT));
app.get('*', (_req, res) => { res.sendFile(join(FRONT, 'index.html')); });

app.listen(PORT, () => {
  console.log(`qqhelper backend on :${PORT} (data=${DATA_DIR}, front=${FRONT})`);
  // 恢复账号会话（"登录后自动工作"语义：有 cookie 才自动开工；无 cookie 等登录）
  for (const a of listAccounts()) {
    const ctx = ensureWorker(a.id, a.qq, a.cookie);
    void ctx.session.syncServerTime();
    const g = loadAllOptions(a.id);
    if (g.global.autoWorkAfterLogin && a.remember && Object.keys(ctx.session.jar).length > 0) {
      ctx.worker.start();
    }
  }
  void gamedata.refresh();
  // 空数据补试（启动瞬时失败时 60s 内自愈）
  const retryEmpty = setInterval(() => {
    if (!gamedata.crops.length || !gamedata.animals.length) void gamedata.refresh();
    else clearInterval(retryEmpty);
  }, 60_000);
  setInterval(() => { void gamedata.refresh(); }, 30 * 60_000);
});