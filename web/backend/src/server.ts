/**
 * HTTP 服务 —— 1:1 对齐鲨鱼 Next 登录模块与账号隔离设计：
 *   - QQ 互联 OAuth2 扫码登录（/api/qr/start · /api/qr/poll · /api/qr/cancel）
 *   - 兼容导入鲨鱼 Next authdata.txt 或三元组凭据（/api/accounts/import-auth）
 *   - 账号目录 data/accounts/<qq>/{authdata.txt, account.json, auto.run} 1:1 原子落盘
 *   - 全接口脱敏（绝不返回 cookie/token 原文或密文）
 *   - 单账号隔离工作器、热更新授权、独立授权过期 SSE 广播（auth_expires / auth_success）
 *   - 浏览器客户端不透明 owner Cookie 隔离扫码会话归属
 */
import express, { type Request, type Response } from 'express';
import { randomBytes } from 'node:crypto';
import { join } from 'node:path';
import {
  openDb,
  listAccounts,
  getAccount,
  getAccountById,
  upsertAccount,
  clearAccountCookie,
  deleteAccount,
  loadAllOptions,
  loadOptions,
  saveOptions,
  appendLog,
  getDb,
  readLogs,
  toPublicAccount,
  type AccountRow,
} from './db.js';
import { LogHub } from './log.js';
import { QqSession, QrAuthManager, verifyFarmAuth } from './qq/session.js';
import {
  clearAccountAuthFile,
  decryptSharkAuth,
  readAccountAuthFile,
  scanDiskAccounts,
  trashAccountDir,
  validateAuthData,
  writeAccountAuthFiles,
  writeAutoRunFlag,
  type SharkAuthData,
} from './qq/authStore.js';
import { CgiClient } from './qq/cgi.js';
import { ACTION_REGISTRY_STATS } from './qq/actionRegistry.js';
import { GameData } from './qq/gamedata.js';
import { AccountWorker } from './workers/scheduler.js';
import type { SeedMixRequest } from './workers/modules/seedMix.js';
import type { NativeModuleId } from './workers/nativeSubsystems.js';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS, nativeOptionRangeError } from './config.js';
import { httpGetBuffer } from './httpx.js';
import { SHARK_DOMAINS, SHARK_PLUGINS, sharkPluginById, sharkPluginsOf, sharkStats } from './shark/catalog.js';
import { resolveSharkConfig, type SharkAccountConfig } from './shark/engine.js';

const DATA_DIR = process.env.QQHELPER_DATA ?? join(process.cwd(), 'data');
const PORT = parseInt(process.env.PORT ?? '8080', 10);
const FRONT = process.env.QQHELPER_FRONT ?? join(process.cwd(), '..', 'frontend', 'dist');

// 宿主残留代理 env（大小写变体）会让 undici/http 走死代理 —— 统一清除并全直连
for (const k of ['HTTP_PROXY', 'HTTPS_PROXY', 'ALL_PROXY', 'http_proxy', 'https_proxy', 'all_proxy']) {
  delete process.env[k];
}
process.env.NO_PROXY = '*';

openDb(DATA_DIR);
const logs = new LogHub(join(DATA_DIR, 'logs'));
logs.subscribe(line => {
  try { appendLog(line.accountId, line.channel, `[${line.ts}] ${line.text}`); } catch { /* ignore */ }
});
const gamedata = new GameData();
const qrAuth = new QrAuthManager();

/* ---- 账号事件总线（auth_expires / auth_success / state_change） ---- */
interface AccountEvent {
  type: 'auth_expires' | 'auth_success' | 'state_change';
  accountId: number;
  qq: string;
  nickname?: string;
  isNew?: boolean;
  reason?: string;
  state?: string;
  stateText?: string;
  loggedIn?: boolean;
}
const eventListeners = new Set<(ev: AccountEvent) => void>();
function emitAccountEvent(ev: AccountEvent): void {
  for (const fn of eventListeners) {
    try { fn(ev); } catch { /* ignore */ }
  }
}

/* ---- 按账号完全隔离的运行时 Context ---- */
interface Ctx { worker: AccountWorker; session: QqSession; cgi: CgiClient; }
const workers = new Map<number, Ctx>();

function loadSharkAccountConfig(accountId: number): SharkAccountConfig {
  try {
    const row = getDb().prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?').get(accountId, 'shark') as { value: string } | undefined;
    if (row) return resolveSharkConfig(JSON.parse(row.value) as SharkAccountConfig);
  } catch { /* ignore */ }
  return resolveSharkConfig(null);
}

function makeCtx(acc: AccountRow): Ctx {
  // 优先读取 1:1 鲨鱼 Next 磁盘 authdata.txt，其次回退 SQLite cookie 列
  const diskAuth = readAccountAuthFile(DATA_DIR, acc.qq);
  const session = new QqSession(diskAuth ?? acc.cookie);
  session.qq = acc.qq;
  session.uId = acc.uid ?? '';
  session.nickname = acc.nickname;
  session.headsrc = acc.avatar ?? '';
  const cgi = new CgiClient(session);
  const opts = loadAllOptions(acc.id);
  const worker = new AccountWorker(
    acc.id,
    session,
    cgi,
    gamedata,
    logs,
    opts.farm,
    opts.ranch,
    opts.global,
    (accountId, qq, reason) => {
      emitAccountEvent({ type: 'auth_expires', accountId, qq, reason, loggedIn: false, state: 'idle', stateText: '授权已过期' });
    },
    () => {
      try {
        const row = getDb().prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?').get(acc.id, 'friends') as { value: string } | undefined;
        if (row) {
          const parsed = JSON.parse(row.value) as { white?: number[] };
          if (Array.isArray(parsed.white)) return parsed.white;
        }
      } catch { /* ignore */ }
      return [];
    },
    () => loadSharkAccountConfig(acc.id),
    (pluginId, res) => {
      const cfg = loadSharkAccountConfig(acc.id);
      if (cfg[pluginId]) {
        cfg[pluginId].lastRunAt = Date.now();
        cfg[pluginId].lastResult = res.summary;
        saveOptions(acc.id, 'shark', cfg);
      }
    },
  );
  return { worker, session, cgi };
}

function ensureWorker(acc: AccountRow): Ctx {
  let ctx = workers.get(acc.id);
  if (!ctx) {
    ctx = makeCtx(acc);
    workers.set(acc.id, ctx);
  }
  return ctx;
}

/** 构造脱敏后的账号视图（含运行态与登录态，绝不含 cookie/token） */
function presentAccount(acc: AccountRow) {
  const ctx = workers.get(acc.id);
  const st = ctx ? ctx.worker.snapshot() : null;
  const loggedIn = ctx?.session.loggedIn ?? false;
  const authExpired = ctx?.session.authExpired ?? false;
  const authMode = ctx?.session.authMode() ?? (acc.cookie ? 'oauth' : 'none');
  const pub = toPublicAccount(acc);
  return {
    ...pub,
    state: loggedIn ? (st?.state ?? 'idle') : 'idle',
    stateText: authExpired ? '授权已过期' : loggedIn ? (st?.stateText ?? '空闲中') : '未登录',
    loggedIn,
    authExpired,
    authMode,
  };
}

/** 从请求 Cookie 中提取/签发不透明浏览器会话标识，用于隔离 QR 扫码归属 */
const OWNER_COOKIE = 'qqhelper_owner';
function getOrAssignOwnerId(req: Request, res: Response): string {
  const raw = req.headers.cookie ?? '';
  for (const part of raw.split(';')) {
    const [k, ...rest] = part.trim().split('=');
    if (k === OWNER_COOKIE) {
      const val = rest.join('=').trim();
      if (/^[0-9a-f]{32}$/i.test(val)) return val;
    }
  }
  const fresh = randomBytes(16).toString('hex');
  res.setHeader('Set-Cookie', `${OWNER_COOKIE}=${fresh}; Path=/; HttpOnly; SameSite=Lax; Max-Age=86400`);
  return fresh;
}

/** 原子保存授权凭据到 data/accounts/<qq>/{authdata.txt,account.json} + SQLite，并热更新运行中账号 */
function persistAndActivateAccount(
  auth: SharkAuthData,
  meta: { qq: string; uId: string; nickname: string; headsrc: string; raw?: unknown },
  autoStartIfConfigured = true,
) {
  const existed = getAccount(meta.qq);
  const isNew = !existed;
  const { encryptedAuth } = writeAccountAuthFiles(DATA_DIR, meta.qq, auth, {
    uid: meta.uId,
    nickname: meta.nickname,
    headsrc: meta.headsrc,
    platform: 'qq',
  });
  const acc = upsertAccount(meta.qq, meta.nickname || meta.qq, 1, encryptedAuth, meta.uId, meta.headsrc);
  const ctx = ensureWorker(acc);
  ctx.worker.applyAuth(auth, meta);
  if (meta.raw) ctx.worker.hydrateFarmData(meta.raw);
  void ctx.session.syncServerTime();

  const opts = loadAllOptions(acc.id);
  writeAutoRunFlag(DATA_DIR, acc.qq, Boolean(opts.global.autoWorkAfterLogin));
  if (autoStartIfConfigured && opts.global.autoWorkAfterLogin && ctx.worker.status.state === 'idle') {
    ctx.worker.start();
  }
  emitAccountEvent({
    type: 'auth_success',
    accountId: acc.id,
    qq: acc.qq,
    nickname: acc.nickname,
    isNew,
    loggedIn: true,
    state: ctx.worker.status.state,
    stateText: ctx.worker.status.stateText,
  });
  return { acc, ctx, isNew };
}

const app = express();
app.use(express.json({ limit: '512kb' }));

app.get('/api/health', (_req, res) => res.json({ ok: true, accounts: listAccounts().length }));

/* ---- REA 静态清单与协议元数据 ---- */
app.get('/api/rea/coverage', (_req, res) => {
  res.json({
    qqhelper: {
      version: '1.5.4.603',
      scope: 'static-inventory',
      actions: ACTION_REGISTRY_STATS,
      dfmForms: 24,
      dfmOptions: { nc: 355, mc: 108, total: 463 },
      popupMenus: 13,
      popupMenuItems: 43,
      timers: 10,
    },
    shark: sharkStats(),
  });
});

/* ---- shark 插件功能库（农场/牧场目录 + 去重标记 + 统计 + 账号规则存取与实时执行） ---- */
app.get('/api/shark', (_req, res) => {
  res.json({ domains: SHARK_DOMAINS, plugins: SHARK_PLUGINS, stats: sharkStats() });
});

app.get('/api/shark/domain/:domain', (req, res) => {
  const d = req.params.domain === 'ranch' ? 'ranch' : 'farm';
  res.json({ domain: d, plugins: sharkPluginsOf(d) });
});

app.get('/api/accounts/:id/shark', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  res.json({ config: loadSharkAccountConfig(id) });
});

app.put('/api/accounts/:id/shark/:pluginId', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const plugin = sharkPluginById(req.params.pluginId);
  if (!plugin) { res.status(404).json({ error: 'no plugin' }); return; }
  const body = (req.body ?? {}) as { enabled?: boolean; rule?: Record<string, unknown> };
  const cfg = loadSharkAccountConfig(id);
  const cur = cfg[plugin.id] ?? { enabled: false, rule: { ...plugin.defaultRule } };
  cfg[plugin.id] = {
    ...cur,
    enabled: body.enabled !== undefined ? Boolean(body.enabled) : cur.enabled,
    rule: body.rule && typeof body.rule === 'object' ? { ...cur.rule, ...body.rule } : cur.rule,
  };
  saveOptions(id, 'shark', cfg);
  logs.push(id, plugin.domain === 'ranch' ? 'ranch' : 'farm', `[鲨鱼·${plugin.plugin}] 已${cfg[plugin.id].enabled ? '启用' : '停用'}并保存规则`);
  res.json({ ok: true, state: cfg[plugin.id] });
});

app.post('/api/accounts/:id/shark/:pluginId/run', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const plugin = sharkPluginById(req.params.pluginId);
  if (!plugin) { res.status(404).json({ error: 'no plugin' }); return; }
  const ctx = ensureWorker(acc);
  const body = (req.body ?? {}) as { rule?: Record<string, unknown> };
  const result = await ctx.worker.runSharkPluginNow(plugin.id, body.rule);
  res.json({ result, status: ctx.worker.snapshot() });
});

app.get('/api/accounts', (_req, res) => {
  res.json(listAccounts().map(presentAccount));
});

/* ---- 兼容导入鲨鱼 Next authdata.txt 密文或三元组 {appid, openid, token} ---- */
app.post('/api/accounts/import-auth', async (req, res) => {
  try {
    const body = (req.body ?? {}) as { authdata?: string; appid?: string; openid?: string; token?: string };
    let auth: SharkAuthData;
    if (typeof body.authdata === 'string' && body.authdata.trim()) {
      auth = decryptSharkAuth(body.authdata.trim());
    } else {
      auth = validateAuthData({
        appid: body.appid || '101880988',
        openid: body.openid,
        token: body.token,
      });
    }
    const verified = await verifyFarmAuth(auth, true);
    const { acc } = persistAndActivateAccount(auth, verified, true);
    res.json({ ok: true, account: presentAccount(acc), message: `账号 ${acc.qq} 授权导入成功` });
  } catch (e) {
    res.status(400).json({ ok: false, account: null, message: e instanceof Error ? e.message : String(e) });
  }
});

/* ---- 1:1 鲨鱼 Next QQ 互联 OAuth2 扫码登录 ---- */
app.post('/api/qr/start', async (req, res) => {
  const ownerId = getOrAssignOwnerId(req, res);
  const randomValue = typeof req.body?.randomValue === 'string' ? req.body.randomValue : undefined;
  try {
    const r = await qrAuth.start(ownerId, randomValue);
    // 保留 token 作为 sessionId 别名便于平滑兼容；绝不下发 qrsig/QQ Cookie
    res.json({
      ok: true,
      sessionId: r.sessionId,
      token: r.sessionId,
      qrImage: r.qrImage,
      expiresAt: r.expiresAt,
      message: r.message,
    });
  } catch (e) {
    res.json({
      ok: false,
      sessionId: '',
      token: '',
      qrImage: '',
      expiresAt: 0,
      message: `扫码初始化失败：${e instanceof Error ? e.message : String(e)}`,
    });
  }
});

app.post('/api/qr/poll', async (req, res) => {
  const ownerId = getOrAssignOwnerId(req, res);
  const body = (req.body ?? {}) as { sessionId?: string; token?: string };
  const sessionId = String(body.sessionId ?? body.token ?? '').trim();
  if (!sessionId) {
    res.status(400).json({ qrCodeState: -1, state: 'expired', account: null, login: { ok: false, message: '缺少扫码会话标识' } });
    return;
  }
  try {
    const r = await qrAuth.poll(sessionId, ownerId);
    if (r.qrCodeState > 0 && r.auth && r.verified) {
      const { acc } = persistAndActivateAccount(r.auth, r.verified, true);
      res.json({
        qrCodeState: 1,
        state: 'success',
        account: presentAccount(acc),
        login: { ok: true, message: r.message },
      });
      return;
    }
    res.json({
      qrCodeState: r.qrCodeState,
      state: r.state,
      account: null,
      login: { ok: false, message: r.message },
    });
  } catch (e) {
    const message = e instanceof Error ? e.message : String(e);
    res.json({
      qrCodeState: -1,
      state: 'error',
      account: null,
      login: { ok: false, message: `扫码状态检查失败：${message}` },
    });
  }
});

app.post('/api/qr/cancel', (req, res) => {
  const ownerId = getOrAssignOwnerId(req, res);
  const body = (req.body ?? {}) as { sessionId?: string; token?: string };
  const sessionId = String(body.sessionId ?? body.token ?? '').trim();
  const cancelled = sessionId ? qrAuth.cancel(sessionId, ownerId) : false;
  res.json({ ok: true, cancelled });
});

app.get('/api/accounts/:id', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json({ account: presentAccount(acc), options: loadAllOptions(id), status: ctx.worker.snapshot() });
});

app.put('/api/accounts/:id/options', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = req.body ?? {};
  const previous = loadAllOptions(id);
  const rangeError = (body.farm && nativeOptionRangeError('farm', body.farm, previous.farm))
    || (body.ranch && nativeOptionRangeError('ranch', body.ranch, previous.ranch));
  if (rangeError) { res.status(400).json({ message: rangeError }); return; }
  // 设置页用空对象明确还原该域，普通更新保留请求没有提交的设置。
  if (body.farm) saveOptions(id, 'farm', Object.keys(body.farm).length ? { ...previous.farm, ...body.farm } : FARM_DEFAULTS);
  if (body.ranch) saveOptions(id, 'ranch', Object.keys(body.ranch).length ? { ...previous.ranch, ...body.ranch } : RANCH_DEFAULTS);
  if (body.global) {
    const mergedGlobal = Object.keys(body.global).length ? { ...previous.global, ...body.global } : GLOBAL_DEFAULTS;
    saveOptions(id, 'global', mergedGlobal);
    writeAutoRunFlag(DATA_DIR, acc.qq, Boolean(mergedGlobal.autoWorkAfterLogin));
  }
  const ctx = ensureWorker(acc);
  const o = loadAllOptions(id);
  ctx.worker.farm = o.farm; ctx.worker.ranch = o.ranch; ctx.worker.global = o.global;
  ctx.cgi.setPacing(Boolean(o.global.enablePacing));
  const changed = [body.farm ? '农场设置' : '', body.ranch ? '牧场设置' : '', body.global ? '全局设置' : ''].filter(Boolean).join(' / ') || '设置';
  ctx.worker.onOptionsChanged(changed);
  res.json({ options: o });
});

app.post('/api/accounts/:id/start', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id); if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  if (!ctx.session.loggedIn || !ctx.session.hasCredentials()) {
    res.json({ ok: false, message: '请先扫码授权 QQ 账号后再开始工作', status: ctx.worker.snapshot() });
    return;
  }
  ctx.worker.start();
  emitAccountEvent({ type: 'state_change', accountId: id, qq: acc.qq, state: ctx.worker.status.state, stateText: ctx.worker.status.stateText, loggedIn: true });
  res.json({ ok: true, status: ctx.worker.snapshot() });
});

app.post('/api/accounts/:id/stop', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const ctx = workers.get(id);
  if (ctx) ctx.worker.stop();
  if (acc && ctx) {
    emitAccountEvent({ type: 'state_change', accountId: id, qq: acc.qq, state: ctx.worker.status.state, stateText: ctx.worker.status.stateText, loggedIn: ctx.session.loggedIn });
  }
  res.json({ status: ctx?.worker.snapshot() ?? null });
});

app.post('/api/accounts/:id/logout', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const ctx = workers.get(id);
  if (ctx) {
    ctx.worker.stop();
    ctx.session.clearAuth();
    logs.push(id, 'system', '已退出登录并清除本地授权凭据');
  }
  clearAccountCookie(id);
  if (acc) {
    clearAccountAuthFile(DATA_DIR, acc.qq);
    writeAutoRunFlag(DATA_DIR, acc.qq, false);
    emitAccountEvent({ type: 'state_change', accountId: id, qq: acc.qq, state: 'idle', stateText: '未登录', loggedIn: false });
  }
  res.json({ ok: true, status: ctx?.worker.snapshot() ?? null });
});

app.delete('/api/accounts/:id', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const ctx = workers.get(id);
  if (ctx) {
    ctx.worker.stop();
    ctx.session.clearAuth();
    workers.delete(id);
  }
  const removed = deleteAccount(id);
  logs.clearAccount(id);
  if (removed) {
    trashAccountDir(DATA_DIR, removed.qq);
  }
  res.json({ ok: true });
});

app.get('/api/accounts/:id/log', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const after = parseInt((req.query.after as string) ?? '0', 10);
  const channel = (req.query.channel as string) || null;
  const rows = logs.since(id, after, 500).filter(l => !channel || l.channel === channel);
  res.json({ lines: rows, lastId: rows.length ? rows[rows.length - 1].id : after });
});

app.get('/api/accounts/:id/log/history', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const channel = (req.query.channel as string) || null;
  const limit = parseInt((req.query.limit as string) ?? '200', 10);
  res.json({ rows: readLogs(id, channel, 0, limit) });
});

/** SSE 实时流：按 accountId 隔离推送日志 + auth_expires / auth_success / state_change 事件 */
app.get('/api/events', (req, res) => {
  const accountId = parseInt((req.query.account as string) ?? '0', 10);
  res.writeHead(200, { 'content-type': 'text/event-stream', 'cache-control': 'no-cache', connection: 'keep-alive' });
  const unsubLog = logs.subscribe(line => {
    if (!accountId || line.accountId === accountId) {
      res.write(`data: ${JSON.stringify(line)}\n\n`);
    }
  });
  const unsubEv = (ev: AccountEvent) => {
    if (!accountId || ev.accountId === accountId) {
      res.write(`event: ${ev.type}\ndata: ${JSON.stringify(ev)}\n\n`);
    }
  };
  eventListeners.add(unsubEv);
  req.on('close', () => {
    unsubLog();
    eventListeners.delete(unsubEv);
  });
});

app.get('/api/gamedata', (_req, res) => {
  res.json({ crops: gamedata.crops.length, animals: gamedata.animals.length, lastFetch: gamedata.lastFetch, sample: { crops: gamedata.crops.slice(0, 8), animals: gamedata.animals.slice(0, 8) } });
});

/* ---- 快速恢复会话（检查本地 authdata.txt 并校验有效性） ---- */
app.post('/api/accounts/:id/resume', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  // 若内存未加载但磁盘 authdata.txt 存在，尝试重新加载
  if (!ctx.session.hasCredentials()) {
    const diskAuth = readAccountAuthFile(DATA_DIR, acc.qq);
    if (diskAuth) ctx.session.applyAuth(diskAuth, { qq: acc.qq, uId: acc.uid, nickname: acc.nickname, headsrc: acc.avatar });
  }
  if (!ctx.session.hasCredentials()) {
    ctx.session.loggedIn = false;
    res.json({ ok: false, message: '该账号尚未授权或授权已清除，请使用手机 QQ 扫码登录', account: presentAccount(acc), status: ctx.worker.snapshot() });
    return;
  }
  // 1:1 鲨鱼 Next：仅当农场接口返回 ecode === -10004 时判过期；临时网络波动继续使用本地缓存凭据
  if (ctx.session.auth && req.body?.verify !== false) {
    const check = await ctx.session.verify();
    if (check.expired) {
      ctx.worker.handleAuthExpired(check.error || '账号授权已过期，请重新扫码授权');
      res.json({ ok: false, message: '账号授权已过期，请重新扫码授权', account: presentAccount(acc), status: ctx.worker.snapshot() });
      return;
    }
    if (check.ok && check.verified?.raw) {
      ctx.worker.hydrateFarmData(check.verified.raw);
    } else if (!check.ok) {
      ctx.session.loggedIn = true;
      ctx.session.authExpired = false;
      logs.push(id, 'system', `刷新失败，继续使用本地缓存：${check.error || '网络异常'}`);
    }
  } else {
    ctx.session.loggedIn = true;
    ctx.session.authExpired = false;
  }
  const g = loadAllOptions(id);
  if (g.global.autoWorkAfterLogin) ctx.worker.start();
  logs.push(id, 'system', `恢复授权会话：${acc.qq}`);
  res.json({ ok: true, account: presentAccount(acc), status: ctx.worker.snapshot() });
});

/* ---- 商店 / 背包 / 仓库 ---- */
app.get('/api/accounts/:id/shop', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const page = parseInt((req.query.page as string) ?? '0', 10);
  const size = parseInt((req.query.size as string) ?? '50', 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json(ctx.worker.shopCrops(page, size));
});

app.get('/api/accounts/:id/shop/seed-mix', async (req, res) => {
  const acc = getAccountById(parseInt(req.params.id, 10));
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  res.json(await ensureWorker(acc).worker.seedMixCatalog());
});

app.post('/api/accounts/:id/shop/seed-mix', async (req, res) => {
  const acc = getAccountById(parseInt(req.params.id, 10));
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const { targetId, count, useStock, purchaseLimit } = (req.body ?? {}) as Partial<SeedMixRequest>;
  if (typeof targetId !== 'number' || !Number.isSafeInteger(targetId) || targetId <= 0 ||
      typeof count !== 'number' || !Number.isSafeInteger(count) || typeof useStock !== 'boolean') {
    res.status(400).json({ error: '请选择目标种子并填写合成数量' });
    return;
  }
  res.json(await ensureWorker(acc).worker.mixSeeds({ targetId, count, useStock, purchaseLimit }));
});

app.get('/api/accounts/:id/bag', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.bagData());
});

app.get('/api/accounts/:id/storage', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const rawTab = String(req.query.tab ?? 'crop');
  const tab = (rawTab === 'fish' || rawTab === 'product' || rawTab === 'made' || rawTab === 'stone') ? rawTab : 'crop';
  const ctx = ensureWorker(acc);
  const { items, error } = await ctx.worker.storageData(tab);
  const pageRaw = req.query.page !== undefined ? parseInt(String(req.query.page), 10) : NaN;
  const sizeRaw = req.query.size !== undefined ? parseInt(String(req.query.size), 10) : NaN;
  if (Number.isFinite(pageRaw) && Number.isFinite(sizeRaw) && sizeRaw > 0) {
    const page = Math.max(0, pageRaw);
    const size = Math.min(500, Math.max(1, sizeRaw));
    const slice = items.slice(page * size, (page + 1) * size);
    res.json({ tab, total: items.length, page, size, items: slice, ...(error ? { error } : {}) });
    return;
  }
  res.json({ tab, total: items.length, items, ...(error ? { error } : {}) });
});

app.post('/api/accounts/:id/storage/sell', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { tab?: string; items?: Array<{ id: number; num: number }> };
  const rawTab = String(body.tab ?? 'crop');
  const tab = (rawTab === 'fish' || rawTab === 'product' || rawTab === 'made' || rawTab === 'stone') ? rawTab : 'crop';
  const ctx = ensureWorker(acc);
  const message = await ctx.worker.sellStorageCategory(tab, body.items);
  res.json({ ok: true, message });
});

app.post('/api/accounts/:id/buy', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const { seedId, num } = (req.body ?? {}) as { seedId: number; num: number };
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.buySeed(Number(seedId), Number(num)) });
});

app.post('/api/accounts/:id/sell', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const { items } = (req.body ?? {}) as { items: Array<{ id: number; num: number }> };
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.sellSeeds(items ?? []) });
});

app.post('/api/accounts/:id/lock', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const { kind, ids } = (req.body ?? {}) as { kind: 'plant' | 'sell'; ids: number[] };
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.lockSeeds(kind === 'sell' ? 'sell' : 'plant', ids ?? []) });
});

/* ---- 1:1 牧场商店 / 牧场背包 / 幼崽出售与放养 / 仓库单项锁定 ---- */
app.get('/api/accounts/:id/mc-shop', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const page = parseInt((req.query.page as string) ?? '0', 10) || 0;
  const size = parseInt((req.query.size as string) ?? '5000', 10) || 5000;
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.shopAnimals(page, size));
});

app.post('/api/accounts/:id/mc-buy', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { cId?: number; num?: number; cType?: number; itemId?: number };
  const ctx = ensureWorker(acc);
  if (body.itemId) {
    res.json({ message: await ctx.worker.buyMcItem(Number(body.itemId)) });
    return;
  }
  res.json({ message: await ctx.worker.buyAnimal(Number(body.cId ?? 0), Number(body.num ?? 1), Number(body.cType ?? 1)) });
});

app.get('/api/accounts/:id/mc-bag', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.mcBagData());
});

app.post('/api/accounts/:id/mc-sell-cub', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { items?: Array<{ id: number; num: number }>; saleAll?: boolean };
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.sellMcCubs(body.items ?? [], Boolean(body.saleAll)) });
});

app.post('/api/accounts/:id/mc-raise-cub', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { cId?: number; num?: number };
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.raiseMcCub(Number(body.cId ?? 0), Number(body.num ?? 1)) });
});

app.post('/api/accounts/:id/storage/lock', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { tab?: 'crop' | 'fish' | 'product' | 'made' | 'cub'; itemId?: number; lock?: boolean };
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.toggleStorageLock(body.tab ?? 'crop', Number(body.itemId ?? 0), Boolean(body.lock)) });
});

app.post('/api/accounts/:id/action', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const body = (req.body ?? {}) as Record<string, unknown>;
  const label = String(body.label ?? '');
  const channel = (body.channel as 'farm' | 'ranch' | 'system') ?? 'farm';
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  const addToWhiteList = body.menu === 'WhiteMenu' ? whiteListActions.get(label) : undefined;
  if (addToWhiteList !== undefined) {
    const qq = Number(body.targetId);
    if (!Number.isSafeInteger(qq) || qq <= 0) {
      res.status(400).json({ ok: false, message: '缺少好友 QQ 号' });
      return;
    }
    const lists = readFriendsLists(id);
    if (lists.white.includes(qq) !== addToWhiteList) {
      lists.white = addToWhiteList ? [...lists.white, qq] : lists.white.filter((item) => item !== qq);
      saveOptions(id, 'friends', lists);
    }
    const message = `${label} (${qq})`;
    ctx.worker.userAction(message, channel);
    res.json({ ok: true, message, status: ctx.worker.snapshot() });
    return;
  }
  const result = await ctx.worker.executePopupAction(label, channel, body);
  res.json({ ok: result.ok, message: result.message, smallHandRows: result.smallHandRows, status: ctx.worker.snapshot() });
});

const CURRENT_VERSION = '1.5.4.603';
app.get('/api/update-check', async (_req, res) => {
  try {
    const buf = await httpGetBuffer('http://www.qqhelper.net/');
    const t = new TextDecoder('gb18030').decode(buf);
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

app.post('/api/accounts/:id/system', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  const { action, seconds, on } = (req.body ?? {}) as { action: string; seconds?: number; on?: boolean };
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  if (action === 'clearStats') ctx.worker.clearYesterdayStats();
  else if (action === 'rest') ctx.worker.restNow(seconds ?? 300);
  else if (action === 'monitor') ctx.worker.monitor(on ?? ctx.worker.status.state !== 'monitoring');
  else ctx.worker.userAction(action, 'system');
  res.json({ ok: true, status: ctx.worker.snapshot() });
});

interface FriendsLists { white: number[]; bless: number[]; gift: number[]; }
const whiteListActions = new Map<string, boolean>([
  ['加入白名单', true],
  ['从白名单去除', false],
]);

function readFriendsLists(accountId: number): FriendsLists {
  return loadOptions<FriendsLists>(accountId, 'friends', { white: [], bless: [], gift: [] });
}
interface RealFriendRow {
  qq: number;
  uid: number;
  nick: string;
  farmLevel: number;
  ranchLevel: number;
  fishLevel: number;
}
function expToLv(exp: number): number {
  return exp > 0 ? Math.floor((Math.sqrt(1 + (4 * exp) / 100) - 1) / 2) : 0;
}
app.get('/api/accounts/:id/friends', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const lists = readFriendsLists(id);
  const acc = getAccountById(id);
  let chat: unknown[] = [];
  let friends: RealFriendRow[] = [];
  if (acc) {
    const ctx = ensureWorker(acc);
    if (ctx.session.loggedIn) {
      const [flRes, chatRes] = await Promise.all([
        ctx.cgi.getPastureFriendList(true),
        ctx.cgi.getAllInfo(true),
      ]);
      if (flRes.authExpired) {
        ctx.worker.handleAuthExpired(flRes.message);
      } else if (flRes.ok && Array.isArray(flRes.data)) {
        const num = (v: unknown) => { const n = Number(v); return Number.isFinite(n) ? n : 0; };
        friends = flRes.data
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((rec) => ({
            qq: num(rec.uin),
            uid: num(rec.uId),
            nick: String(rec.userName || rec.nickname || rec.uin || '').trim(),
            farmLevel: expToLv(num(rec.exp)),
            ranchLevel: expToLv(num(rec.pastrueExp ?? rec.pastureExp)),
            fishLevel: num(rec.fishlv),
          }))
          .filter((f) => f.qq > 0 || f.uid > 0)
          .sort((a, b) => b.farmLevel - a.farmLevel);
      }
      if (!chatRes.authExpired && chatRes.data && typeof chatRes.data === 'object') {
        const d = chatRes.data as Record<string, unknown>;
        const arr = d['friends'] ?? d['chat'] ?? d['list'];
        if (Array.isArray(arr)) chat = arr;
      }
    }
  }
  res.json({ lists, friends, chat });
});

app.post('/api/accounts/:id/friends', (req, res) => {
  const id = parseInt(req.params.id, 10);
  const { lists } = (req.body ?? {}) as { lists: FriendsLists };
  saveOptions(id, 'friends', lists ?? { white: [], bless: [], gift: [] });
  const label = (req.body as Record<string, unknown>)?.['label'] as string | undefined;
  if (label) workers.get(id)?.worker.userAction(label, 'farm');
  res.json({ ok: true });
});

/* ---- 好友农场/牧场实地查看与手动操作（1:1 复刻原版双击好友进入对方农牧场） ---- */
app.get('/api/accounts/:id/friend-inspect', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const uid = String(req.query.uid ?? '').trim();
  const qq = String(req.query.qq ?? uid).trim();
  if (!uid) { res.status(400).json({ ok: false, message: '缺少好友 uid' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.inspectFriend(uid, qq));
});

app.post('/api/accounts/:id/friend-action', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { uid?: string | number; qq?: string | number; kind?: string; target?: number };
  const uid = String(body.uid ?? '').trim();
  const qq = String(body.qq ?? uid).trim();
  const kind = String(body.kind ?? '').trim();
  if (!uid || !kind) { res.status(400).json({ ok: false, message: '缺少好友 uid 或操作类型' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.executeFriendAction(uid, qq, kind, Number(body.target ?? 0)));
});

/* ---- 时光小院（TimeYard）状态同步与交互 ---- */
app.get('/api/accounts/:id/timeyard', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.getTimeYardData());
});

app.post('/api/accounts/:id/timeyard/action', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  const body = (req.body ?? {}) as { action?: string; roomId?: number; npcId?: number; giftId?: number; itemId?: number };
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.executeTimeYardAction(String(body.action ?? ''), body));
});

/* ---- 原生业务子系统（矿山/魔法池扩展/灵宝/家族科技神兽/限时活动/仓库批锁/牧场家族/老农梦境/精灵扩展） ---- */
const NATIVE_MODULES = new Set<NativeModuleId>([
  'mine',
  'magic_ext',
  'deepsea',
  'lingbao',
  'family',
  'activities',
  'storage_lock',
  'farm_ext',
  'ranch_family',
  'ranch_ext',
  'dreamland',
  'sprite_ext',
]);

app.get('/api/accounts/:id/native/:module', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const mod = String(req.params.module ?? '') as NativeModuleId;
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  if (!NATIVE_MODULES.has(mod)) { res.status(400).json({ error: 'unknown native module' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.getNativeModule(mod));
});

app.post('/api/accounts/:id/native/:module/action', async (req, res) => {
  const id = parseInt(req.params.id, 10);
  const mod = String(req.params.module ?? '') as NativeModuleId;
  const acc = getAccountById(id);
  if (!acc) { res.status(404).json({ error: 'no account' }); return; }
  if (!NATIVE_MODULES.has(mod)) { res.status(400).json({ error: 'unknown native module' }); return; }
  const body = (req.body ?? {}) as { action?: string; payload?: Record<string, unknown> };
  const ctx = ensureWorker(acc);
  const result = await ctx.worker.runNativeModuleAction(mod, String(body.action ?? 'run'), body.payload ?? {});
  const snapshot = mod !== 'storage_lock' ? await ctx.worker.getNativeModule(mod) : null;
  res.json({ result, snapshot, status: ctx.worker.snapshot() });
});

/* ---- 作物、动物及秘方检索 ---- */
app.get('/api/gamedata/list', (req, res) => {
  const kind = String(req.query.kind ?? 'crops');
  const q = String(req.query.q ?? '').trim().toLowerCase();
  const limit = Math.min(5000, Math.max(10, parseInt(String(req.query.limit ?? '120'), 10) || 120));
  if (kind === 'animals') {
    const filtered = gamedata.animals
      .filter((a) => !q || a.name.toLowerCase().includes(q) || String(a.id).includes(q))
      .slice(0, limit)
      .map((a) => ({ id: a.id, name: a.name, level: a.level, extra: a.house === 'pe' ? '棚' : '窝' }));
    res.json({ kind: 'animals', total: gamedata.animals.length, items: filtered });
    return;
  }
  if (kind === 'recipes') {
    const recipes = gamedata.workRecipes().filter((recipe) => recipe.materials?.length);
    const items = recipes
      .filter((recipe) => !q || recipe.name.toLowerCase().includes(q) || String(recipe.id).includes(q))
      .slice(0, limit)
      .map((recipe) => ({ id: recipe.id, name: recipe.name, level: recipe.level, extra: recipe.desc }));
    res.json({ kind, total: recipes.length, items });
    return;
  }
  const filtered = gamedata.crops
    .filter((c) => !q || c.name.toLowerCase().includes(q) || String(c.id).includes(q))
    .slice(0, limit)
    .map((c) => ({ id: c.id, name: c.name, level: c.level ?? 0, extra: c.premium ? 'VIP/特殊' : `售价${c.sellPrice}` }));
  res.json({ kind: 'crops', total: gamedata.crops.length, items: filtered });
});

app.use(express.static(FRONT));
app.get('*', (_req, res) => { res.sendFile(join(FRONT, 'index.html')); });

app.listen(PORT, () => {
  console.log(`qqhelper backend on :${PORT} (data=${DATA_DIR}, front=${FRONT})`);

  // 0. 优先同步加载本地 XML 作物与动物配置，避免首个小循环缺少中文名与成长时间
  void gamedata.refresh();

  // 1. 扫描 data/accounts/<qq>/ 目录，自动发现鲨鱼 Next 兼容格式账号与 authdata.txt
  for (const disk of scanDiskAccounts(DATA_DIR)) {
    const encrypted = disk.auth ? new QqSession(disk.auth).exportEncryptedAuth() : '';
    upsertAccount(
      disk.qq,
      disk.account.nickname || disk.qq,
      disk.autoRun ? 1 : 0,
      encrypted,
      disk.account.uid,
      disk.account.headsrc,
    );
  }

  // 2. 恢复所有独立账号运行时上下文
  for (const a of listAccounts()) {
    const ctx = ensureWorker(a);
    void ctx.session.syncServerTime();
    const g = loadAllOptions(a.id);
    if (g.global.autoWorkAfterLogin && a.remember && ctx.session.hasCredentials()) {
      ctx.worker.start();
    }
  }

  const retryEmpty = setInterval(() => {
    if (!gamedata.crops.length || !gamedata.animals.length) void gamedata.refresh();
    else clearInterval(retryEmpty);
  }, 60_000);
  setInterval(() => { void gamedata.refresh(); }, 30 * 60_000);
});
