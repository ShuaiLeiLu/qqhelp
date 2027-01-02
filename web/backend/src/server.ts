/**
 * HTTP 服务 —— 登录模块与账号隔离设计：
 *   - QQ 互联 OAuth2 扫码登录（/api/qr/start · /api/qr/poll · /api/qr/cancel）
 *   - 兼容导入 authdata.txt 或三元组凭据（/api/accounts/import-auth）
 *   - 账号目录 data/accounts/<qq>/{authdata.txt, account.json, auto.run} 原子落盘
 *   - 全接口脱敏（绝不返回 cookie/token 原文或密文）
 *   - 单账号隔离工作器、热更新授权、独立授权过期 SSE 广播（auth_expires / auth_success）
 *   - Web 会话与 QQ 账号属主隔离
 */
import express, { type NextFunction, type Request, type RequestHandler, type Response } from 'express';
import { EMPTY_FRIEND_LISTS, friendInWhiteList, type FriendsLists } from './friendLists.js';
import { basename, join } from 'node:path';
import {
  openDb,
  listEnabledAccounts,
  listOwnedAccounts,
  getOwnedAccount,
  getAccount,
  getAccountById,
  getDb,
  inImmediateTransaction,
  upsertAccountInTransaction,
  AccountAlreadyBound,
  clearAccountCookie,
  deleteAccount,
  loadAllOptions,
  loadOptions,
  saveOptions,
  saveWindowCloseOptions,
  appendLog,
  readLogs,
  pruneOldLogs,
  toPublicAccount,
  farmFriendObservationStore,
  accountExperienceLimits,
  type AccountRow,
} from './db.js';
import { LogHub } from './log.js';
import { readDesktopLogs } from './desktopLogs.js';
import { QqSession, QrAuthManager, verifyFarmAuth } from './qq/session.js';
import {
  clearAccountAuthFile,
  decryptSharkAuth,
  encryptSharkAuth,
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
import { queryActivityRows } from './qq/activityConfig.js';
import { AccountWorker } from './workers/scheduler.js';
import { isZxzPanelView } from './workers/modules/magicPoolZxzPanel.js';
import { experienceDay, expToLevel } from './workers/experience.js';
import { farmFriendId, parseFarmFriendRoster } from './workers/modules/farmFriends.js';
import { parseRanchFriendRow } from './workers/modules/ranchFriends.js';
import { RanchDailyLedger } from './workers/modules/ranchDaily.js';
import { FARM_DAILY_TOTALS, FarmDailyLedger } from './workers/modules/farmDaily.js';
import { FarmWeeklyGiftKeys } from './workers/modules/farmWeeklyGift.js';
import { restorePublicSite } from './workers/modules/desktopPublicHosts.js';
import { parseRanchShopPurchase } from './workers/modules/ranchShop.js';
import type { SeedMixRequest } from './workers/modules/seedMix.js';
import { saveTimeLandInheritance, timePickedSeedMinimumBitmap } from './workers/modules/timePlanting.js';
import { nativeSeedLandBitmap } from './workers/modules/farmOutput.js';
import { saveFarmPlotInheritance } from './workers/modules/desktopFarmPlanting.js';
import { discoverDesktopPlantingSettings } from './desktopPlantingImport.js';
import { discoverDesktopDaily } from './desktopDailyImport.js';
import type { NativeModuleId } from './workers/nativeSubsystems.js';
import type { DreamArenaPanelInput, FarmHelperPanelInput, TimeFarmActionInput } from './workers/nativeContracts.js';
import { ranchFamilyFields } from './workers/modules/ranchNative.js';
import { validateActivityRunInput } from './workers/modules/activitiesCenter.js';
import { GLOBAL_DEFAULTS, nativeOptionRangeError, type GlobalOptions } from './config.js';
import { restoreDesktopFarmOptions, restoreDesktopRanchOptions } from './desktopOptionDefaults.js';
import { createWebAuth, positiveId, readWebSession, sendWebError, WebAuthError, type WebSession } from './webAuth.js';
import { withAccountKeyedLock } from './workers/nativeLocks.js';

const DATA_DIR = process.env.QQHELPER_DATA ?? join(process.cwd(), 'data');
const DESKTOP_ROOT = process.env.QQHELPER_DESKTOP_ROOT;
const PORT = parseInt(process.env.PORT ?? '8080', 10);
const FRONT = process.env.QQHELPER_FRONT ?? join(process.cwd(), '..', 'frontend', 'dist');

// 宿主残留代理 env（大小写变体）会让 undici/http 走死代理 —— 统一清除并全直连
for (const k of ['HTTP_PROXY', 'HTTPS_PROXY', 'ALL_PROXY', 'http_proxy', 'https_proxy', 'all_proxy']) {
  delete process.env[k];
}
process.env.NO_PROXY = '*';

openDb(DATA_DIR);
const publicSite = restorePublicSite(DESKTOP_ROOT);
void publicSite.startProbe();
const logs = new LogHub(join(DATA_DIR, 'logs'));
logs.subscribe(line => {
  try { appendLog(line.accountId, line.channel, `[${line.ts}] ${line.text}`); } catch { /* ignore */ }
});
const gamedata = new GameData();
const qrAuth = new QrAuthManager();

/* ---- 账号事件总线 ---- */
interface AccountEvent {
  type: 'auth_expires' | 'auth_success' | 'state_change' | 'ranch_experience';
  accountId: number;
  qq: string;
  nickname?: string;
  isNew?: boolean;
  reason?: string;
  state?: string;
  stateText?: string;
  loggedIn?: boolean;
  ranchExperience?: { level: number; current: number; target: number; revision: number };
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
const farmWeeklyGiftKeys = new FarmWeeklyGiftKeys(undefined, publicSite);

function makeCtx(acc: AccountRow): Ctx {
  const session = new QqSession(acc.cookie, DATA_DIR);
  session.qq = acc.qq;
  session.uId = acc.uid ?? '';
  session.nickname = acc.nickname;
  session.headsrc = acc.avatar ?? '';
  const cgi = new CgiClient(session, '', {
    ranchSessionRevision: () => worker.ranchSessionRevision,
    onDesktopAuthExpired: reason => worker.handleAuthExpired(reason),
    onAuthWarning: detail => logs.push(acc.id, 'system', detail),
    onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply),
    onFarmNativeReply: (action, reply, params) => worker.observeFarmNativeReply(action, reply, params),
  });
  const ranchDaily = new RanchDailyLedger(acc.id, () => ({ uid: session.uId || session.qq, now: Math.floor(session.ranchNow() / 1000) }));
  const opts = loadAllOptions(acc.id);
  const worker: AccountWorker = new AccountWorker(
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
    () => readFriendsLists(acc.id),
    undefined,
    undefined,
    ranchDaily,
    () => farmWeeklyGiftKeys.read(),
    (level, experience) => emitAccountEvent({ type: 'ranch_experience', accountId: acc.id,
      qq: session.qq, ranchExperience: { level, ...experience } }),
    accountExperienceLimits(acc.id, () => session.uId || session.qq),
    new FarmDailyLedger({
      identity: () => ({ uid: session.uId || session.qq, qq: session.qq, now: Math.floor(session.farmNow() / 1000) }),
      catalog: gamedata,
      transportEventActive: (now) => gamedata.transportRefreshEventActive(now),
      load: () => loadOptions(acc.id, 'farmDaily', { ...FARM_DAILY_TOTALS, exact: {}, uid: '', day: '' }),
      save: (state) => { if (getAccountById(acc.id)) saveOptions(acc.id, 'farmDaily', state); },
    }),
    farmFriendObservationStore(acc.id),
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
type LoginOptions = Pick<GlobalOptions, 'autoWorkAfterLogin' | 'loginFarm' | 'loginRanch'>;

function readLoginOptions(value: unknown): LoginOptions | string | undefined {
  if (value === undefined) return;
  const input = value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : {};
  const { loginFarm, loginRanch, autoWorkAfterLogin } = input;
  if (typeof loginFarm !== 'boolean' || typeof loginRanch !== 'boolean' || typeof autoWorkAfterLogin !== 'boolean') {
    return '登录选项格式无效';
  }
  if (!loginFarm && !loginRanch) return '请至少选择一个登录选项';
  return { loginFarm, loginRanch, autoWorkAfterLogin };
}

/** 0x6c75cc writes per-account NC/MC. The AutoWork checkbox controls the current login. */
function applyLoginOptions(acc: AccountRow, ctx: Ctx, options?: LoginOptions): boolean {
  if (!options) return ctx.worker.global.autoWorkAfterLogin;
  const { loginFarm, loginRanch } = options;
  const global = ctx.worker.global;
  if (global.loginFarm !== loginFarm || global.loginRanch !== loginRanch) {
    const updated = { ...global, loginFarm, loginRanch };
    saveOptions(acc.id, 'global', updated);
    ctx.worker.global = updated;
  }
  if (ctx.worker.status.state !== 'idle') ctx.worker.stop();
  return options.autoWorkAfterLogin;
}

function presentAccount(acc: AccountRow) {
  const ctx = workers.get(acc.id);
  const st = ctx ? ctx.worker.snapshot() : null;
  const loggedIn = ctx?.session.loggedIn ?? false;
  const authExpired = ctx?.session.authExpired ?? false;
  const authMode = ctx?.session.authMode() ?? (acc.cookie ? 'oauth' : 'none');
  const pub = toPublicAccount(acc);
  const { loginFarm, loginRanch, autoWorkAfterLogin } = ctx?.worker.global ?? loadOptions(acc.id, 'global', GLOBAL_DEFAULTS);
  return {
    ...pub,
    state: loggedIn ? (st?.state ?? 'idle') : 'idle',
    stateText: authExpired ? '授权已过期' : loggedIn ? (st?.stateText ?? '空闲中') : '未登录',
    loggedIn,
    authExpired,
    authMode,
    loginOptions: { loginFarm, loginRanch, autoWorkAfterLogin },
  };
}

function registerAccount(ownerId: number, qq: string, nickname: string, remember: number, encryptedAuth: string, uid: string, avatar: string) {
  const existing = getAccount(qq);
  if (existing && existing.owner_user_id !== ownerId) throw new AccountAlreadyBound();
  const isNew = !existing;
  let desktop: ReturnType<typeof discoverDesktopPlantingSettings>;
  const daily: NonNullable<ReturnType<typeof discoverDesktopDaily>>[] = [];
  let desktopReadFailed = false;
  if (isNew && DESKTOP_ROOT) {
    try {
      desktop = discoverDesktopPlantingSettings(DESKTOP_ROOT, qq);
    } catch {
      desktopReadFailed = true;
    }
    if (uid) {
      const day = experienceDay(Date.now() / 1000);
      for (const domain of ['farm', 'ranch'] as const) {
        try {
          const found = discoverDesktopDaily(DESKTOP_ROOT, qq, domain);
          if (found?.daily.day === day) daily.push(found);
        } catch {
          // An unreadable snapshot in either domain should not prevent account enrollment.
        }
      }
    }
  }
  const acc = upsertAccountInTransaction(qq, nickname, remember, encryptedAuth, uid, avatar,
    desktop?.settings, daily.map((item) => item.daily), ownerId);
  const notices: string[] = [];
  if (desktop) notices.push(`已从${/\.bak$/i.test(desktop.source) ? '原版设置备份' : '原版设置'}加载本账号的作业设置、播种规则和种子锁。`);
  else if (desktopReadFailed) notices.push('原版 setting.dat 和可用备份均无法读取，已加载网页默认设置。');
  for (const item of daily) notices.push(`已从原版 ${basename(item.source)} 恢复今日${item.daily.domain === 'farm' ? '农场' : '牧场'}统计。`);
  return { acc, isNew, notices };
}

/** 校验站点会话及属主后登记 SQLite，再更新兼容镜像与运行上下文。 */
function persistAndActivateAccount(
  session: WebSession,
  auth: SharkAuthData,
  meta: { qq: string; uId: string; nickname: string; headsrc: string; raw?: unknown },
  loginOptions?: LoginOptions,
  consumeQr?: () => boolean,
) {
  return withAccountKeyedLock('qq-binding', meta.qq, async () => {
    const { acc, isNew, notices } = inImmediateTransaction(() => {
      assertCurrentSession(session);
      if (consumeQr && !consumeQr()) throw new WebAuthError(409, 'QR_EXPIRED', '二维码已失效，请重新获取。');
      return registerAccount(session.user.id, meta.qq, meta.nickname || meta.qq, 1, encryptSharkAuth(auth), meta.uId, meta.headsrc);
    });
    try {
      writeAccountAuthFiles(DATA_DIR, meta.qq, auth, { uid: meta.uId, nickname: meta.nickname, headsrc: meta.headsrc });
    } catch {
      logs.push(acc.id, 'system', 'QQ 授权已保存，磁盘兼容镜像写入失败。');
    }
    for (const notice of notices) logs.push(acc.id, 'system', notice);
    const ctx = ensureWorker(acc);
    ctx.worker.applyAuth(auth, meta);
    const autoWork = applyLoginOptions(acc, ctx, loginOptions);
    ctx.worker.enableWarehouseStartup();
    void ctx.session.syncServerTime();
    if (meta.raw && ctx.worker.global.loginFarm) {
      ctx.worker.hydrateFarmData(meta.raw);
      void ctx.worker.initializeDesktopFarmLogin(meta.raw, autoWork);
    }
    if (ctx.worker.global.loginRanch) void ctx.worker.initializeRanchLogin();
    mirrorAutoRun(acc, Boolean(ctx.worker.global.autoWorkAfterLogin));
    if (autoWork && ctx.worker.status.state === 'idle') ctx.worker.start();
    emitAccountEvent({
      type: 'auth_success', accountId: acc.id, qq: acc.qq, nickname: acc.nickname, isNew,
      loggedIn: true, state: ctx.worker.status.state, stateText: ctx.worker.status.stateText,
    });
    return { acc, ctx, isNew };
  });
}

function mirrorAutoRun(acc: AccountRow, enabled: boolean) {
  try { writeAutoRunFlag(DATA_DIR, acc.qq, enabled); }
  catch { logs.push(acc.id, 'system', 'QQ 作业设置已保存，磁盘启动标记写入失败。'); }
}

function assertCurrentSession(session: WebSession) {
  if (readWebSession(session.key)?.user.id !== session.user.id) {
    throw new WebAuthError(401, 'UNAUTHORIZED', '网站会话已结束。');
  }
}

function migrateLegacyAccounts(ownerId: number) {
  for (const disk of scanDiskAccounts(DATA_DIR)) {
    const existing = getAccount(disk.qq);
    const credential = disk.auth ? encryptSharkAuth(disk.auth) : '';
    if (!existing) {
      registerAccount(ownerId, disk.qq, disk.account.nickname || disk.qq,
        disk.autoRun ? 1 : 0, credential, disk.account.uid, disk.account.headsrc);
    } else if (!existing.cookie && credential) {
      getDb().prepare('UPDATE accounts SET cookie = ? WHERE id = ? AND owner_user_id = ?').run(credential, existing.id, ownerId);
    }
  }
}

function restoreOwnedWorkers() {
  for (const account of listEnabledAccounts()) {
    const ctx = ensureWorker(account);
    if (ctx.session.hasCredentials()) void ctx.session.syncServerTime();
    const options = loadAllOptions(account.id);
    if (options.global.autoWorkAfterLogin && account.remember && ctx.session.hasCredentials()) {
      ctx.worker.enableWarehouseStartup();
      ctx.worker.start();
    }
  }
}

interface EventStream { session: WebSession; accountId: number; close(): void }
const streams = new Set<EventStream>();
const app = express();
const accountRoutes = express.Router();
const ownedAccounts = new WeakMap<Request, AccountRow>();
const webAuth = createWebAuth(app, {
  migrateLegacyAccounts,
  initialized: restoreOwnedWorkers,
  revokeSession: key => {
    qrAuth.revokeSession(key);
    for (const stream of streams) if (stream.session.key === key) stream.close();
  },
  revokeUser: id => {
    qrAuth.revokeUser(id);
    for (const stream of streams) if (stream.session.user.id === id) stream.close();
  },
  disableUser: id => {
    for (const account of listOwnedAccounts(id)) {
      workers.get(account.id)?.worker.suspendForDisabledOwner();
      workers.delete(account.id);
    }
  },
});
await webAuth.provisionEnvironmentAdmin();

function requireOwnedAccount(req: Request): AccountRow {
  const session = webAuth.requireRequest(req);
  const id = positiveId(req.params.id);
  const account = id === undefined ? undefined : getOwnedAccount(id, session.user.id);
  if (!account) throw new WebAuthError(404, 'ACCOUNT_NOT_FOUND', '找不到该 QQ 账号。');
  return account;
}

accountRoutes.param('id', (req, _res, next) => {
  try { ownedAccounts.set(req, requireOwnedAccount(req)); next(); }
  catch (error) { next(error); }
});

function ownedAccount(req: Request): AccountRow {
  return ownedAccounts.get(req)!;
}

function asyncAccountRoute(handler: (req: Request, res: Response, next: NextFunction) => Promise<unknown>): RequestHandler {
  return (req, res, next) => { void handler(req, res, next).catch(next); };
}

// Express dispatches HEAD to GET routes in the absence of an explicit HEAD handler.
app.head(['/api/health', '/api/auth/status'], webAuth.requireLogin, (_req, _res, next) => next('route'));
app.get('/api/health', (_req, res) => res.json({ ok: true }));
app.use('/api', (_req, res, next) => { res.set('Cache-Control', 'no-store'); next(); });
webAuth.mountPublic();
app.use('/api', webAuth.requireLogin, webAuth.writeGuard, express.json({ limit: '512kb' }));
webAuth.mountPrivate();

/* ---- REA 静态清单与协议元数据 ---- */
app.get('/api/rea/coverage', webAuth.requireAdmin, (_req, res) => {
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
  });
});

/* ---- 原生牧场家族字段、活动配置库、时光农地、土地/助手/灵宝/竞技场专用接口 ---- */
app.get('/api/gamedata/ranch-family/fields', (_req, res) => {
  res.json(ranchFamilyFields(gamedata));
});

accountRoutes.post('/:id/farm-helper/panel', asyncAccountRoute(async (req, res, next) => {
  const acc = ownedAccount(req);
  try {
    const body = (req.body ?? {}) as FarmHelperPanelInput;
    res.json(await ensureWorker(acc).worker.farmHelperPanelAction(body));
  } catch (error) { next(error); }
}));

accountRoutes.get('/:id/time-farm/status', (req, res) => {
  const acc = ownedAccount(req);
  res.set('Cache-Control', 'no-store');
  res.json(ensureWorker(acc).worker.getTimeFarmStatus());
});

accountRoutes.post('/:id/time-farm/action', asyncAccountRoute(async (req, res, next) => {
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as Record<string, unknown>;
  const action = String(body.action ?? '');
  const landId = body.landId === undefined ? undefined : Number(body.landId);
  const confirmed = body.confirmed === true;
  if (!['refresh', 'harvest', 'dig', 'ripen', 'score', 'steal'].includes(action)) {
    res.status(400).json({ ok: false, message: '未知时光农地动作' });
    return;
  }
  if (landId !== undefined && (!Number.isSafeInteger(landId) || landId < 1 || landId > 30)) {
    res.status(400).json({ ok: false, message: '时光农地编号须在 1 至 30 之间' });
    return;
  }
  if ((action === 'dig' || action === 'ripen') && !confirmed) {
    res.status(400).json({ ok: false, message: '铲除或催熟时光农地需要二次确认' });
    return;
  }
  try {
    const { worker } = ensureWorker(acc);
    const input = {
      action,
      landId,
      confirmed,
      acknowledgeStart: body.acknowledgeStart === true,
    } as TimeFarmActionInput;
    const result = await worker.runTimeFarmAction(input);
    res.json({ result, status: worker.snapshot() });
  } catch (error) { next(error); }
}));

accountRoutes.get('/:id/lingbao/panel', asyncAccountRoute(async (req, res) => {
  const account = ownedAccount(req);
  if (!account) { res.sendStatus(404); return; }
  try {
    const since = req.query.since !== undefined ? Number(req.query.since) : undefined;
    res.json(await ensureWorker(account).worker.lingbaoPanel(Number.isFinite(since) ? since : undefined, req.query.check === '1'));
  } catch (error) { res.status(409).json({ message: String(error) }); }
}));

accountRoutes.post('/:id/lingbao/organize', asyncAccountRoute(async (req, res) => {
  const account = ownedAccount(req);
  if (!account) { res.sendStatus(404); return; }
  try {
    res.json(await ensureWorker(account).worker.organizeLingbao());
  } catch (error) { res.status(409).json({ message: String(error) }); }
}));

app.get('/api/gamedata/activity-configs', (req, res) => {
  try {
    const rows = gamedata.readActivityRows(req.query.refresh === 'true');
    res.json(queryActivityRows(rows, req.query, Date.now() / 1000));
  } catch (error) {
    const msg = error instanceof Error ? error.message : String(error);
    console.warn('queryActivityConfig 出错: ' + msg);
    res.json({ isok: false, msg });
  }
});

accountRoutes.post('/:id/land-plant/panel', asyncAccountRoute(async (req, res) => {
  const account = ownedAccount(req);
  if (!account) { res.status(404).json({ error: '账号不存在' }); return; }
  const { action, time, land, confirmed } = req.body ?? {};
  if (!['show', 'dig', 'ripe'].includes(action) || (action !== 'show' && confirmed !== true)
    || (time !== undefined && typeof time !== 'boolean')
    || (land !== undefined && (!Number.isSafeInteger(land) || land < 1 || (time && land > 30)))) {
    res.status(400).json({ error: '请确认操作并选择有效的地块' }); return;
  }
  res.json(await ensureWorker(account).worker.runLandPanel({ action, time, land, confirmed }));
}));

accountRoutes.post('/:id/dream-arena/:action', asyncAccountRoute(async (req, res) => {
  const account = ownedAccount(req);
  if (!account) { res.status(404).json({ error: '账号不存在' }); return; }
  const action = String(req.params.action ?? '');
  if (!['loadingTeam', 'up', 'down', 'calculationTime'].includes(action)) {
    res.status(400).json({ ok: false, message: '不支持的竞技场动作' });
    return;
  }
  const body = (req.body ?? {}) as Record<string, unknown>;
  const input: DreamArenaPanelInput = action === 'calculationTime'
    ? {
        action: 'calculationTime',
        type: (body.type === '0' || body.type === '1' || body.type === '3' ? body.type : '0'),
        miners: String(body.miners ?? ''),
        gear: String(body.gear ?? ''),
      }
    : {
        action: action as 'loadingTeam' | 'up' | 'down',
        teamIndex: [1, 2, 3, 4].includes(Number(body.teamIndex)) ? (Number(body.teamIndex) as 1 | 2 | 3 | 4) : undefined,
      };
  try {
    res.json(await ensureWorker(account).worker.dreamArenaPanel(input));
  } catch (err) { res.status(400).json({ message: err instanceof Error ? err.message : '竞技场操作失败' }); }
}));

app.get('/api/accounts', (req, res) => {
  res.json(listOwnedAccounts(webAuth.requireRequest(req).user.id).map(presentAccount));
});

app.post('/api/accounts/import-auth', async (req, res) => {
  try {
    const session = webAuth.requireRequest(req);
    const body = (req.body ?? {}) as { authdata?: string; appid?: string; openid?: string; token?: string; loginOptions?: unknown };
    const loginOptions = readLoginOptions(body.loginOptions);
    if (typeof loginOptions === 'string') {
      res.status(400).json({ ok: false, account: null, message: loginOptions });
      return;
    }
    const auth = typeof body.authdata === 'string' && body.authdata.trim()
      ? decryptSharkAuth(body.authdata.trim())
      : validateAuthData({ appid: body.appid || '101880988', openid: body.openid, token: body.token });
    const verified = await verifyFarmAuth(auth, true);
    const { acc } = await persistAndActivateAccount(session, auth, verified, loginOptions);
    res.json({ ok: true, account: presentAccount(acc), message: 'QQ 账号授权导入成功。' });
  } catch (error) {
    if (error instanceof WebAuthError) { sendWebError(res, error); return; }
    if (error instanceof AccountAlreadyBound) {
      res.status(409).json({ ok: false, code: 'QQ_ALREADY_BOUND', account: null, message: '该 QQ 账号已绑定。' });
      return;
    }
    res.status(400).json({ ok: false, account: null, message: 'QQ 授权导入失败，请检查凭据。' });
  }
});

app.post('/api/qr/start', async (req, res) => {
  try {
    const session = webAuth.requireRequest(req);
    const owner = { userId: session.user.id, sessionKey: session.key };
    const randomValue = typeof req.body?.randomValue === 'string' ? req.body.randomValue : undefined;
    const result = await qrAuth.start(owner, randomValue, () => readWebSession(session.key)?.user.id === owner.userId);
    assertCurrentSession(session);
    res.json({ ok: true, ...result, token: result.sessionId });
  } catch (error) {
    if (error instanceof WebAuthError) { sendWebError(res, error); return; }
    res.json({ ok: false, sessionId: '', token: '', qrImage: '', expiresAt: 0, message: '扫码初始化失败，请重试。' });
  }
});

app.post('/api/qr/poll', async (req, res) => {
  try {
    const session = webAuth.requireRequest(req);
    const owner = { userId: session.user.id, sessionKey: session.key };
    const body = (req.body ?? {}) as { sessionId?: string; token?: string; loginOptions?: unknown };
    const sessionId = String(body.sessionId ?? body.token ?? '').trim();
    if (!sessionId) {
      res.status(400).json({ qrCodeState: -1, state: 'expired', account: null, login: { ok: false, message: '缺少扫码会话标识' } });
      return;
    }
    const loginOptions = readLoginOptions(body.loginOptions);
    if (typeof loginOptions === 'string') {
      res.status(400).json({ qrCodeState: 0, state: 'waiting', account: null, login: { ok: false, message: loginOptions } });
      return;
    }
    await withAccountKeyedLock('qr-poll', sessionId, async () => {
      assertCurrentSession(session);
      const result = await qrAuth.poll(sessionId, owner);
      assertCurrentSession(session);
      if (result.qrCodeState > 0 && result.auth && result.verified) {
        const { acc } = await persistAndActivateAccount(session, result.auth, result.verified, loginOptions,
          () => qrAuth.cancel(sessionId, owner));
        res.json({ qrCodeState: 1, state: 'success', account: presentAccount(acc), login: { ok: true, message: result.message } });
        return;
      }
      res.json({ qrCodeState: result.qrCodeState, state: result.state, account: null, login: { ok: false, message: result.message } });
    });
  } catch (error) {
    if (error instanceof AccountAlreadyBound) {
      res.status(409).json({ qrCodeState: -1, state: 'error', code: 'QQ_ALREADY_BOUND', account: null,
        login: { ok: false, message: '该 QQ 账号已绑定。' } });
      return;
    }
    if (error instanceof WebAuthError) { sendWebError(res, error); return; }
    res.json({ qrCodeState: -1, state: 'error', account: null, login: { ok: false, message: '扫码状态检查失败，请重试。' } });
  }
});

app.post('/api/qr/cancel', (req, res) => {
  const session = webAuth.requireRequest(req);
  const sessionId = String(req.body?.sessionId ?? req.body?.token ?? '').trim();
  const cancelled = sessionId ? qrAuth.cancel(sessionId, { userId: session.user.id, sessionKey: session.key }) : false;
  res.json({ ok: true, cancelled });
});

accountRoutes.get('/:id', (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  res.json({ account: presentAccount(acc), options: loadAllOptions(id), status: ctx.worker.snapshot() });
});

accountRoutes.put('/:id/options', (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const body = req.body ?? {};
  const previous = loadAllOptions(id);
  const rangeError = (body.farm && nativeOptionRangeError('farm', body.farm, previous.farm))
    || (body.ranch && nativeOptionRangeError('ranch', body.ranch, previous.ranch));
  if (rangeError) { res.status(400).json({ message: rangeError }); return; }
  const ctx = ensureWorker(acc);
  // 设置页用空对象明确还原该域，普通更新保留请求没有提交的设置。
  let nextFarm = previous.farm;
  let nextRanch = previous.ranch;
  if (body.farm) {
    const farm = Object.keys(body.farm).length
      ? { ...previous.farm, ...body.farm }
      : restoreDesktopFarmOptions(previous.farm);
    const farmPlotsChanged = ['farmPlotRules', 'landSameToPre', 'autoPlantSeed', 'landPlantStrategy', 'landPlantFallback']
      .some((key) => Object.hasOwn(body.farm, key));
    const timePlotsChanged = ['timeLandRules', 'timeLandSameToPre', 'autoPlantTimeSeed', 'timeLandPlantStrategy', 'timeLandPlantFallback',
      'timeLandPrimarySeedId', 'timeLandFallbackSeedId']
      .some((key) => Object.hasOwn(body.farm, key));
    if (farmPlotsChanged || timePlotsChanged) {
      const { lands, timeLands } = ctx.worker.snapshot().farm;
      if (farmPlotsChanged) farm.farmPlotRules = saveFarmPlotInheritance(lands.map((land) => ({
        slot: land.vipSlot ?? land.landId, vip: land.vipSlot !== undefined,
      })), farm);
      if (timePlotsChanged) farm.timeLandRules = saveTimeLandInheritance(timeLands.map((land) => ({ id: land.landId })), farm);
    }
    nextFarm = farm;
  }
  if (body.ranch) {
    const ranch = Object.keys(body.ranch).length
      ? { ...previous.ranch, ...body.ranch }
      : restoreDesktopRanchOptions(previous.ranch);
    nextRanch = ranch;
  }
  const closeIsMin = body.ranch?.closeIsMin ?? body.farm?.closeIsMin;
  if (typeof closeIsMin === 'boolean') {
    saveWindowCloseOptions(id, nextFarm, nextRanch, closeIsMin);
  } else {
    if (body.farm) saveOptions(id, 'farm', nextFarm);
    if (body.ranch) saveOptions(id, 'ranch', nextRanch);
  }
  if (body.global) {
    const mergedGlobal = Object.keys(body.global).length ? { ...previous.global, ...body.global } : GLOBAL_DEFAULTS;
    saveOptions(id, 'global', mergedGlobal);
    mirrorAutoRun(acc, Boolean(mergedGlobal.autoWorkAfterLogin));
  }
  const o = loadAllOptions(id);
  ctx.worker.farm = o.farm; ctx.worker.ranch = o.ranch; ctx.worker.global = o.global;
  ctx.cgi.setPacing(Boolean(o.global.enablePacing));
  const changed = [body.farm || body.applyFarmOptions === true ? '农场设置' : '',
    body.ranch || body.applyRanchOptions === true ? '牧场设置' : '', body.global ? '全局设置' : ''].filter(Boolean).join(' / ') || '设置';
  const timedKeys = ['workUntil', 'workUntilMinutes', 'workUntilAction', 'onlyOneTime'] as const;
  const exitChanges = (['farm', 'ranch'] as const).filter((domain) => {
    const options = body[domain];
    return options && timedKeys.some((key) => Object.hasOwn(options, key) || previous[domain][key] !== o[domain][key]);
  });
  const jieqiStealChanged = (['jqStealEnable', 'jqStealFriends', 'jqStealOtherHour'] as const)
    .some((key) => previous.farm[key] !== o.farm[key]);
  const desktopJieqiChanged = (['hbAutoShopBuy', 'hbAutoShopBuyItem', 'hbWishSkill', 'hbWishSkillItem', 'hbOnlyWedGift',
    'jieqiScoreReward', 'jieqiSkillUpgrade', 'jieqiToolExchange', 'autoHbOrderCommit', 'autoHbCommitLastDay', 'hbOrderKeep',
    'hbOrderLastOne', 'hbOrderLastOneMax', 'hbOrderSunRadio', 'hbOrderSunRadioMin', 'hbSpOrderMust', 'hbOrderExcept',
    'hbWeekScoreLimit', 'hbWeekScoreLimitMax', 'hbFirstWeekScoreLimit', 'hbTodayOrderLimit', 'hbTodayOrderLimitMax'] as const)
    .some((key) => previous.farm[key] !== o.farm[key]);
  const nutrientsChanged = previous.farm.yingyangyeTask !== o.farm.yingyangyeTask || previous.farm.yingyangyeFreeBuy !== o.farm.yingyangyeFreeBuy;
  ctx.worker.onOptionsChanged(changed, exitChanges, jieqiStealChanged, desktopJieqiChanged, nutrientsChanged);
  if ((body.ranch || body.applyRanchOptions === true) && body.confirmRanchOptions === true) void ctx.worker.confirmRanchOptions();
  res.json({ options: o });
});

accountRoutes.post('/:id/start', (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const domain: unknown = req.body?.domain;
  if (domain !== undefined && domain !== 'farm' && domain !== 'ranch') { res.status(400).json({ message: '请选择农场或牧场' }); return; }
  const ctx = ensureWorker(acc);
  if (!ctx.session.loggedIn || !ctx.session.hasCredentials()) {
    res.json({ ok: false, message: '请先扫码授权 QQ 账号后再开始工作', status: ctx.worker.snapshot() });
    return;
  }
  ctx.worker.enableWarehouseStartup();
  ctx.worker.start(domain);
  emitAccountEvent({ type: 'state_change', accountId: id, qq: acc.qq, state: ctx.worker.status.state, stateText: ctx.worker.status.stateText, loggedIn: true });
  res.json({ ok: true, status: ctx.worker.snapshot() });
});

accountRoutes.post('/:id/stop', (req, res) => {
  const id = ownedAccount(req).id;
  const domain: unknown = req.body?.domain;
  if (domain !== undefined && domain !== 'farm' && domain !== 'ranch') { res.status(400).json({ message: '请选择农场或牧场' }); return; }
  const acc = ownedAccount(req);
  const ctx = workers.get(id);
  if (ctx) ctx.worker.stop(domain);
  if (acc && ctx) {
    emitAccountEvent({ type: 'state_change', accountId: id, qq: acc.qq, state: ctx.worker.status.state, stateText: ctx.worker.status.stateText, loggedIn: ctx.session.loggedIn });
  }
  res.json({ status: ctx?.worker.snapshot() ?? null });
});

accountRoutes.post('/:id/logout', asyncAccountRoute(async (req, res, next) => {
  try {
    await withAccountKeyedLock('qq-binding', ownedAccount(req).qq, async () => {
      const acc = requireOwnedAccount(req);
      const ctx = workers.get(acc.id);
      if (ctx) {
        ctx.worker.stop();
        ctx.session.clearAuth();
        ctx.worker.clearRanchSession();
        logs.push(acc.id, 'system', '已退出登录并清除本地授权凭据');
      }
      clearAccountCookie(acc.id);
      clearAccountAuthFile(DATA_DIR, acc.qq);
      mirrorAutoRun(acc, false);
      emitAccountEvent({ type: 'state_change', accountId: acc.id, qq: acc.qq, state: 'idle', stateText: '未登录', loggedIn: false });
      res.json({ ok: true, status: ctx?.worker.snapshot() ?? null });
    });
  } catch (error) { next(error); }
}));

accountRoutes.delete('/:id', asyncAccountRoute(async (req, res, next) => {
  try {
    await withAccountKeyedLock('qq-binding', ownedAccount(req).qq, async () => {
      const acc = requireOwnedAccount(req);
      trashAccountDir(DATA_DIR, acc.qq);
      workers.get(acc.id)?.worker.suspendForDisabledOwner();
      workers.delete(acc.id);
      deleteAccount(acc.id);
      logs.clearAccount(acc.id);
      for (const stream of streams) if (stream.accountId === acc.id) stream.close();
      res.json({ ok: true });
    });
  } catch (error) { next(error); }
}));

accountRoutes.get('/:id/log', (req, res) => {
  const id = ownedAccount(req).id;
  const after = req.query.after === undefined || req.query.after === '0' ? 0 : positiveId(req.query.after);
  if (after === undefined) return res.status(400).json({ message: '日志游标无效。' });
  const channel = (req.query.channel as string) || null;
  const rows = logs.since(id, after, 500).filter(l => !channel || l.channel === channel);
  res.json({ lines: rows, lastId: rows.length ? rows[rows.length - 1].id : after });
});

accountRoutes.get('/:id/log/history', (req, res) => {
  const id = ownedAccount(req).id;
  const channel = (req.query.channel as string) || null;
  const limit = req.query.limit === undefined ? 200 : positiveId(req.query.limit);
  if (limit === undefined) return res.status(400).json({ message: '日志页大小无效。' });
  res.json({ rows: readLogs(id, channel, 0, Math.min(500, limit)) });
});

app.get('/api/accounts/:id/log/desktop', webAuth.requireAdmin, async (req, res, next) => {
  let account: AccountRow;
  try { account = requireOwnedAccount(req); }
  catch (error) { next(error); return; }
  const { channel, version, format = 'txt' } = req.query;
  if (channel !== 'farm' && channel !== 'ranch') return res.status(400).json({ message: '请选择农场或牧场日志。' });
  if (format !== 'txt' && format !== 'rtf') return res.status(400).json({ message: '请选择文本或富文本日志。' });
  const offset = req.query.offset === undefined ? 0
    : typeof req.query.offset === 'string' && /^\d+$/.test(req.query.offset) ? Number(req.query.offset) : NaN;
  if (!Number.isSafeInteger(offset)) return res.status(400).json({ message: '日志页码无效。' });
  if (!DESKTOP_ROOT) return res.status(404).json({ message: '后端尚未配置原版数据目录。' });
  try {
    const page = await readDesktopLogs(DESKTOP_ROOT, account.qq, channel, offset, format);
    webAuth.requireRequest(req, true);
    requireOwnedAccount(req);
    if (!page) return res.status(404).json({ message: '原版数据目录下找不到该账号的日志文件。' });
    if (version !== undefined && version !== page.version) {
      return res.status(409).json({ message: '原版日志已更新，请返回最新记录。' });
    }
    return res.json(page);
  } catch (error) {
    if (error instanceof WebAuthError) return next(error);
    return res.status(422).json({ message: '无法读取或解码该账号的原版日志。' });
  }
});

/** 日志和账号事件发出前均复核当前会话与账号属主。 */
app.get('/api/events', (req, res) => {
  const session = webAuth.requireRequest(req);
  const accountId = req.query.account === undefined || req.query.account === '0' ? 0 : positiveId(req.query.account);
  if (accountId === undefined) throw new WebAuthError(400, 'INVALID_ACCOUNT', '账号标识无效。');
  if (accountId && !getOwnedAccount(accountId, session.user.id)) {
    throw new WebAuthError(404, 'ACCOUNT_NOT_FOUND', '找不到该 QQ 账号。');
  }
  if ([...streams].filter(stream => stream.session.user.id === session.user.id).length >= 12) {
    throw new WebAuthError(429, 'TOO_MANY_STREAMS', '实时日志连接过多。');
  }
  res.set({ 'Content-Type': 'text/event-stream', 'Cache-Control': 'no-store', 'X-Accel-Buffering': 'no' });
  res.flushHeaders();
  const stream: EventStream = { session, accountId, close };
  const live = () => {
    if (readWebSession(session.key)?.user.id === session.user.id) return true;
    close();
    return false;
  };
  const canSend = (id: number) => (!accountId || accountId === id) && live() && getOwnedAccount(id, session.user.id);
  function write(value: string) {
    if (!res.write(value)) close();
  }
  const unsubscribe = logs.subscribe(line => {
    if (canSend(line.accountId)) write('data: ' + JSON.stringify(line) + '\n\n');
  });
  const onEvent = (event: AccountEvent) => {
    if (canSend(event.accountId)) write('event: ' + event.type + '\ndata: ' + JSON.stringify(event) + '\n\n');
  };
  const heartbeat = setInterval(() => { if (live()) write(': heartbeat\n\n'); }, 15_000);
  function close() {
    if (!streams.delete(stream)) return;
    clearInterval(heartbeat);
    unsubscribe();
    eventListeners.delete(onEvent);
    res.end();
  }
  streams.add(stream);
  eventListeners.add(onEvent);
  res.once('close', close);
  write(': connected\n\n');
});

app.get('/api/gamedata', (_req, res) => {
  res.json({ crops: gamedata.crops.length, animals: gamedata.animals.length, lastFetch: gamedata.lastFetch, sample: { crops: gamedata.crops.slice(0, 8), animals: gamedata.animals.slice(0, 8) } });
});

/* ---- 快速恢复会话并校验 SQLite 中的 QQ 授权 ---- */
accountRoutes.post('/:id/resume', asyncAccountRoute(async (req, res, next) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const loginOptions = readLoginOptions(req.body?.loginOptions);
  if (typeof loginOptions === 'string') {
    res.status(400).json({ ok: false, message: loginOptions });
    return;
  }
  const ctx = ensureWorker(acc);
  if (!ctx.session.hasCredentials()) {
    ctx.session.loggedIn = false;
    res.json({ ok: false, message: '该账号尚未授权或授权已清除，请使用手机 QQ 扫码登录', account: presentAccount(acc), status: ctx.worker.snapshot() });
    return;
  }
  // 1:1 鲨鱼 Next：仅当农场接口返回 ecode === -10004 时判过期；临时网络波动继续使用本地缓存凭据
  let verifiedHome: unknown;
  if (ctx.session.auth && req.body?.verify !== false) {
    const session = webAuth.requireRequest(req);
    const auth = ctx.session.auth;
    const check = await ctx.session.verify(() => readWebSession(session.key)?.user.id === session.user.id
      && workers.get(id) === ctx && Boolean(getOwnedAccount(id, session.user.id)));
    try {
      requireOwnedAccount(req);
      if (workers.get(id) !== ctx || (ctx.session.auth !== auth && !check.expired)) {
        throw new WebAuthError(409, 'QQ_AUTH_CHANGED', 'QQ 授权已变更，请重试。');
      }
    } catch (error) { next(error); return; }
    if (check.expired) {
      ctx.worker.handleAuthExpired(check.error || '账号授权已过期，请重新扫码授权');
      res.json({ ok: false, message: '账号授权已过期，请重新扫码授权', account: presentAccount(acc), status: ctx.worker.snapshot() });
      return;
    }
    if (check.ok && check.verified?.raw) {
      verifiedHome = check.verified.raw;
    } else if (!check.ok) {
      ctx.session.loggedIn = true;
      ctx.session.authExpired = false;
      logs.push(id, 'system', '刷新失败，继续使用本地缓存：网络异常');
    }
  } else {
    ctx.session.loggedIn = true;
    ctx.session.authExpired = false;
  }
  const autoWork = applyLoginOptions(acc, ctx, loginOptions);
  ctx.worker.enableWarehouseStartup();
  if (verifiedHome && ctx.worker.global.loginFarm) {
    ctx.worker.hydrateFarmData(verifiedHome);
    void ctx.worker.initializeDesktopFarmLogin(verifiedHome, autoWork);
  }
  if (ctx.worker.global.loginRanch) void ctx.worker.initializeRanchLogin();
  if (autoWork) ctx.worker.start();
  logs.push(id, 'system', `恢复授权会话：${acc.qq}`);
  res.json({ ok: true, account: presentAccount(acc), status: ctx.worker.snapshot() });
}));

/* ---- 商店 / 背包 / 仓库 ---- */
accountRoutes.get('/:id/shop', (req, res) => {
  const page = parseInt((req.query.page as string) ?? '0', 10);
  const size = parseInt((req.query.size as string) ?? '50', 10);
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  res.json(ctx.worker.shopCrops(page, size));
});

accountRoutes.get('/:id/shop/catalog', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const worker = ensureWorker(acc).worker;
  if (req.query.kind === 'seed') { res.json(await worker.shopFarmSeeds()); return; }
  if (req.query.kind === 'fish') { res.json(await worker.shopFarmFish()); return; }
  if (req.query.kind === 'decor') { res.json(await worker.shopFarmDecor()); return; }
  res.status(400).json({ error: '未知农场商店分类' });
}));

accountRoutes.post('/:id/shop/purchase', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const { kind, id, count, currency, maxUnitPrice, ids, maxPrice, confirmedUnlock, occurrences } = (req.body ?? {}) as {
    occurrences?: number[];
    kind?: unknown; id?: number; count?: number; currency?: unknown; maxUnitPrice?: number; ids?: number[]; maxPrice?: number;
    confirmedUnlock?: { coins: number; crystals: string };
  };
  const worker = ensureWorker(acc).worker;
  if (kind === 'decor' && Array.isArray(ids) && ids.length > 0 && ids.every((id) => Number.isSafeInteger(id) && id > 0) &&
      typeof maxPrice === 'number' && Number.isSafeInteger(maxPrice) && maxPrice > 0) {
    if (occurrences !== undefined && (!Array.isArray(occurrences) || occurrences.length !== ids.length ||
        !occurrences.every(n => Number.isSafeInteger(n) && n >= 0))) {
      res.status(400).json({ error: '装饰行号无效' }); return;
    }
    res.json(await worker.buyFarmShop({ kind, ids, maxPrice, occurrences }));
    return;
  }
  if ((kind === 'seed' || kind === 'fish') && typeof id === 'number' && Number.isSafeInteger(id) && id > 0 &&
      typeof count === 'number' && Number.isSafeInteger(count) && count >= 1 && count <= 10_000 &&
      (currency === 'coins' || currency === 'coupons') && typeof maxUnitPrice === 'number' && Number.isSafeInteger(maxUnitPrice) && maxUnitPrice > 0) {
    if (confirmedUnlock !== undefined && (kind !== 'fish' || currency !== 'coins' || !confirmedUnlock
        || !Number.isSafeInteger(confirmedUnlock.coins) || confirmedUnlock.coins < 0 || typeof confirmedUnlock.crystals !== 'string'
        || (confirmedUnlock.crystals !== '' && !/^\d+,\d+(?:\|\d+,\d+)*$/.test(confirmedUnlock.crystals)))) {
      res.status(400).json({ error: '请核对鱼苗解锁报价' });
      return;
    }
    res.json(await worker.buyFarmShop({ kind, id, count, currency, maxUnitPrice, confirmedUnlock }));
    return;
  }
  res.status(400).json({ error: '请选择有效商品和购买数量' });
}));

accountRoutes.get('/:id/seed-essence/inventory', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.seedEssenceInventory());
}));

accountRoutes.get('/:id/fish-stock/choices', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.fishStockChoices());
}));

accountRoutes.get('/:id/farm-fertilizer/choices', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.farmFertilizerChoices());
}));

accountRoutes.get('/:id/farm-sale/options', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const kind = req.query.kind;
  if (kind !== 'fruit' && kind !== 'seed') { res.status(400).json({ error: '请选择果实或种子' }); return; }
  res.json(await ensureWorker(acc).worker.farmSaleOptions(kind, req.query.owned === '1'));
}));

accountRoutes.get('/:id/workshop/recipes', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.workshopRecipes(req.query.refresh === '1'));
}));

accountRoutes.get('/:id/xiaotan/purchase-fruits', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.stallPurchaseFruits());
}));

accountRoutes.get('/:id/shop/seed-mix', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.seedMixCatalog());
}));

accountRoutes.post('/:id/shop/seed-mix', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const { targetId, count, useStock, purchaseLimit } = (req.body ?? {}) as Partial<SeedMixRequest>;
  if (typeof targetId !== 'number' || !Number.isSafeInteger(targetId) || targetId <= 0 ||
      typeof count !== 'number' || !Number.isSafeInteger(count) || typeof useStock !== 'boolean') {
    res.status(400).json({ error: '请选择目标种子并填写合成数量' });
    return;
  }
  res.json(await ensureWorker(acc).worker.mixSeeds({ targetId, count, useStock, purchaseLimit }));
}));

accountRoutes.get('/:id/bag', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.bagData());
}));

accountRoutes.get('/:id/storage', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const rawTab = String(req.query.tab ?? 'crop');
  const tab = (rawTab === 'fish' || rawTab === 'product' || rawTab === 'made' || rawTab === 'stone') ? rawTab : 'crop';
  const ctx = ensureWorker(acc);
  const { items, error } = req.query.refresh === '1' && tab !== 'made'
    ? await (tab === 'stone' ? ctx.worker.refreshDeepSeaStorage() : ctx.worker.refreshStorage(tab))
    : await ctx.worker.storageSnapshot(tab);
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
}));

accountRoutes.get('/:id/storage/ranch-sale-options', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const { worker } = ensureWorker(acc);
  if (req.query.opening === '1') {
    res.json(await worker.ranchProductSaleSnapshot(req.query.owned === '1'));
    return;
  }
  const { items, error } = await worker.storageData('product');
  const rows = new Map(items.map(({ id, name, level, num }) => [id, { id, name, level, extra: `库存 ${num}` }]));
  if (req.query.owned !== '1') {
    for (const animal of gamedata.animals) {
      for (const [id, name] of [[animal.id, animal.productName], [animal.id + 10_000, animal.name]] as const) {
        if (name && !rows.has(id)) rows.set(id, { id, name, level: animal.level ?? 0, extra: '库存无此项' });
      }
    }
  }
  res.json({ rows: [...rows.values()], ...(error ? { error } : {}) });
}));

accountRoutes.post('/:id/storage/workshop/refresh', asyncAccountRoute(async (req, res) => {
  const account = ownedAccount(req);
  res.json(await ensureWorker(account).worker.refreshWorkshopStorage());
}));

accountRoutes.post('/:id/storage/sell', asyncAccountRoute(async (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { tab?: string; items?: Array<{ id: number; num: number; buyway?: 1; ranchRow?: string; occurrence?: number }>; fullSelectionConfirmed?: boolean; fromRanchWindow?: boolean };
  const fromRanchWindow = body.tab === 'product' && body.fromRanchWindow === true;
  if (body.items !== undefined && (!Array.isArray(body.items) || body.items.some((item) =>
    !item || !Number.isSafeInteger(item.id) || (fromRanchWindow ? (item.id | 0) !== item.id : item.id <= 0) ||
    !Number.isSafeInteger(item.num) ||
    (fromRanchWindow ? (item.num | 0) !== item.num : item.num < 0) ||
    (item.occurrence !== undefined && (!['made', 'fish', 'crop'].includes(body.tab ?? 'crop') || !Number.isSafeInteger(item.occurrence) || item.occurrence < 0)) ||
    (item.buyway !== undefined && item.buyway !== 1) || (body.tab === 'product' && item.ranchRow !== undefined && typeof item.ranchRow !== 'string')))) {
    res.status(400).json({ error: '无效的库存选择' }); return;
  }
  const rawTab = String(body.tab ?? 'crop');
  const tab = (rawTab === 'fish' || rawTab === 'product' || rawTab === 'made' || rawTab === 'stone') ? rawTab : 'crop';
  const result = await ensureWorker(acc).worker.sellWarehouseStorage(tab, body.items, body.fullSelectionConfirmed === true, fromRanchWindow);
  res.json({ ok: true, ...result });
}));

accountRoutes.post('/:id/buy', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const { seedId, num } = (req.body ?? {}) as { seedId: number; num: number };
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.buySeed(Number(seedId), Number(num)) });
}));

accountRoutes.post('/:id/sell', asyncAccountRoute(async (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const { items } = (req.body ?? {}) as { items: Array<{ id: number; num: number }> };
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.sellSeeds(Array.isArray(items) ? items : []) });
}));

accountRoutes.post('/:id/lock', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const { kind, ids } = (req.body ?? {}) as { kind: 'plant' | 'sell'; ids: number[] };
  const ctx = ensureWorker(acc);
  if (kind !== 'plant' && kind !== 'sell') { res.status(400).json({ error: '无效的种子锁类型' }); return; }
  res.json({ message: await ctx.worker.lockSeeds(kind, Array.isArray(ids) ? ids : []) });
}));

accountRoutes.get('/:id/mc-research-options', (req, res) => {
  const acc = ownedAccount(req);
  res.json(ensureWorker(acc).worker.ranchResearchOptions());
});

/* ---- 1:1 牧场商店 / 牧场背包 / 幼崽出售与放养 / 仓库单项锁定 ---- */
accountRoutes.get('/:id/mc-shop', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const page = Math.max(0, parseInt((req.query.page as string) ?? '0', 10) || 0);
  const size = Math.max(1, Math.min(5000, parseInt((req.query.size as string) ?? '5000', 10) || 5000));
  const worker = ensureWorker(acc).worker;
  if (req.query.kind === 'decor') { res.json(await worker.shopRanchDecor()); return; }
  const animals = await worker.shopAnimals(page, size);
  if (req.query.kind === 'animal') { res.json(animals); return; }
  res.json({ ...animals, items: (await worker.shopRanchDecor()).items });
}));

accountRoutes.post('/:id/mc-buy', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const purchase = parseRanchShopPurchase(req.body);
  if (!purchase) { res.status(400).json({ error: '请先确认牧场商品、数量与报价' }); return; }
  res.json(await ensureWorker(acc).worker.buyRanchShop(purchase));
}));

accountRoutes.get('/:id/mc-bag', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  const tab = req.query.tab;
  res.json(await ctx.worker.mcBagData(tab === 'cubs' || tab === 'mctools' ? tab : 'both', req.query.opening === '1'));
}));

accountRoutes.get('/:id/mc-bag/sale-options', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  res.json(await ensureWorker(acc).worker.cubSaleOptions(req.query.owned === '1', req.query.opening === '1'));
}));

accountRoutes.post('/:id/mc-bag/lock', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { kind?: 'raise' | 'sell'; ids?: number[]; lockedIds?: number[]; rowLocks?: boolean[] };
  if ((body.kind !== 'raise' && body.kind !== 'sell') || !Array.isArray(body.ids) ||
    body.ids.some((id) => !Number.isSafeInteger(id) || id <= 0 || id > 0x7fffffff)) {
    res.status(400).json({ error: '无效的幼崽锁定选择' }); return;
  }
  const selected = new Set(body.ids);
  if (body.lockedIds !== undefined && (!Array.isArray(body.lockedIds) || body.lockedIds.some(id => !selected.has(id)))) {
    res.status(400).json({ error: '无效的幼崽锁定状态' }); return;
  }
  if (body.rowLocks !== undefined && (!Array.isArray(body.rowLocks) || body.rowLocks.length !== body.ids.length ||
    body.rowLocks.some(value => typeof value !== 'boolean') || body.lockedIds !== undefined)) {
    res.status(400).json({ error: '无效的幼崽行锁状态' }); return;
  }
  const displayedLocks = body.rowLocks ?? (body.lockedIds === undefined ? undefined : new Set(body.lockedIds));
  res.json(await ensureWorker(acc).worker.updateCubLocks(body.kind, body.ids, undefined, displayedLocks));
}));

accountRoutes.post('/:id/mc-sell-cub', asyncAccountRoute(async (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { items?: Array<{ id: number; num: number }>; saleAll?: boolean; fromRanchWindow?: boolean };
  const fromWindow = body.fromRanchWindow === true;
  if (body.items !== undefined && (!Array.isArray(body.items) || body.items.some((item) =>
    !item || !Number.isSafeInteger(item.id) || item.id <= 0 || !Number.isSafeInteger(item.num) ||
    (fromWindow ? (item.num | 0) !== item.num : item.num <= 0)))) {
    res.status(400).json({ error: '无效的幼崽出售选择' }); return;
  }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.sellCubBagSelection(body.items ?? [], body.saleAll === true, fromWindow));
}));

accountRoutes.post('/:id/mc-raise-cub', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { cId?: number; num?: number };
  const cId = Number(body.cId ?? 0);
  const num = Number(body.num ?? 1);
  if (!Number.isSafeInteger(cId) || cId <= 0 || !Number.isSafeInteger(num) || num <= 0) {
    res.status(400).json({ error: '无效的幼崽放养数量或编号' }); return;
  }
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.raiseMcCub(cId, num) });
}));

accountRoutes.post('/:id/storage/lock', asyncAccountRoute(async (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as {
    tab?: 'crop' | 'fish' | 'product' | 'made' | 'cub'; itemId?: number; lock?: boolean;
    items?: Array<{ id: number; buyway?: 1; ranchRow?: string; occurrence?: number; displayLocked?: boolean }>;
  };
  const tab = body.tab ?? 'crop';
  if (body.items !== undefined) {
    const fromRanchWindow = tab === 'product' && Array.isArray(body.items)
      && body.items.every(item => typeof item?.displayLocked === 'boolean');
    if ((tab !== 'crop' && tab !== 'fish' && tab !== 'product') || !Array.isArray(body.items) || body.items.some((item) =>
      !item || !Number.isSafeInteger(item.id) || (fromRanchWindow ? (item.id | 0) !== item.id : item.id <= 0) ||
      (item.buyway !== undefined && item.buyway !== 1) ||
      (item.occurrence !== undefined && ((tab !== 'fish' && tab !== 'crop') || !Number.isSafeInteger(item.occurrence) || item.occurrence < 0)) ||
      (tab === 'product' && item.ranchRow !== undefined && typeof item.ranchRow !== 'string') ||
      (tab === 'product' && item.displayLocked !== undefined && typeof item.displayLocked !== 'boolean'))) {
      res.status(400).json({ error: '无效的仓库选择' }); return;
    }
    res.json(await ensureWorker(acc).worker.toggleStorageSelectionChanges(tab, body.items)); return;
  }
  const itemId = Number(body.itemId ?? 0);
  if (!Number.isSafeInteger(itemId) || itemId <= 0 || typeof body.lock !== 'boolean') {
    res.status(400).json({ error: '无效的库存锁定请求' }); return;
  }
  const ctx = ensureWorker(acc);
  res.json({ message: await ctx.worker.toggleStorageLock(tab, itemId, body.lock) });
}));

accountRoutes.post('/:id/action', asyncAccountRoute(async (req, res) => {
  const id = ownedAccount(req).id;
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as Record<string, unknown>;
  const label = String(body.label ?? '');
  const channel = (body.channel as 'farm' | 'ranch' | 'system') ?? 'farm';
  const ctx = ensureWorker(acc);
  const addToWhiteList = body.menu === 'WhiteMenu' ? whiteListActions.get(label) : undefined;
  if (addToWhiteList !== undefined) {
    const qq = Number(body.targetId);
    const uid = farmFriendId(body.targetUid);
    if (!uid && (!Number.isSafeInteger(qq) || qq <= 0)) {
      res.status(400).json({ ok: false, message: '缺少好友 QQ 号或 UID' });
      return;
    }
    const lists = readFriendsLists(id);
    if (friendInWhiteList(new Set(lists.white), qq, uid ?? '') !== addToWhiteList) {
      lists.white = addToWhiteList ? [...lists.white, uid ?? qq] : lists.white.filter((item) => item !== qq && item !== uid);
      saveOptions(id, 'friends', lists);
    }
    const message = `${label} (${farmFriendId(body.targetId) ?? uid})`;
    ctx.worker.userAction(message, channel);
    res.json({ ok: true, message, lists, status: ctx.worker.snapshot() });
    return;
  }
  const result = await ctx.worker.executePopupAction(label, channel, body);
  res.json({ ok: result.ok, message: result.message, smallHandRows: result.smallHandRows, status: ctx.worker.snapshot() });
}));

const CURRENT_VERSION = '1.5.4.603';
app.get('/api/update-check', (_req, res) => {
  res.json({ current: CURRENT_VERSION, remote: null, newer: false, message: '纯本地离线版本' });
});

accountRoutes.post('/:id/system', (req, res) => {
  const acc = ownedAccount(req);
  const { action, seconds, on } = (req.body ?? {}) as { action: string; seconds?: number; on?: boolean };
  const ctx = ensureWorker(acc);
  if (action === 'clearStats') ctx.worker.clearYesterdayStats();
  else if (action === 'rest') ctx.worker.restNow(seconds ?? 300);
  else if (action === 'monitor') ctx.worker.monitor(on ?? ctx.worker.status.state !== 'monitoring');
  else ctx.worker.userAction(action, 'system');
  res.json({ ok: true, status: ctx.worker.snapshot() });
});

const whiteListActions = new Map<string, boolean>([
  ['加入白名单', true],
  ['从白名单去除', false],
]);

function readFriendsLists(accountId: number): FriendsLists {
  return loadOptions(accountId, 'friends', EMPTY_FRIEND_LISTS);
}
interface RealFriendRow {
  qq: string | number;
  uid: string;
  ranchUid?: string;
  ranchNick?: string;
  nick: string;
  farmQq?: string;
  farmPosition?: number;
  farmLevel: number;
  ranchLevel: number;
  fishLevel: number;
}
accountRoutes.get('/:id/friends', asyncAccountRoute(async (req, res) => {
  const id = ownedAccount(req).id;
  const lists = readFriendsLists(id);
  const acc = ownedAccount(req);
  let chat: unknown[] = [];
  let friends: RealFriendRow[] = [];
  if (acc) {
    const ctx = ensureWorker(acc);
    if (ctx.session.loggedIn) {
      const [farmFriends, ranchFriends] = await Promise.all([
        ctx.cgi.getFarmFriendList(true),
        ctx.cgi.getPastureFriendList(true),
      ]);
      const expired = [farmFriends, ranchFriends].find((reply) => reply.authExpired);
      if (expired) {
        ctx.worker.handleAuthExpired(expired.message);
      } else {
        const num = (v: unknown) => { const n = Number(v); return Number.isFinite(n) ? n : 0; };
        const farmRoster = farmFriends.ok ? parseFarmFriendRoster(farmFriends.data, ctx.session.uId, ctx.session.qq) : [];
        const farmRows = new Map(farmRoster.map((friend, i) => [friend.uid, { friend, position: i + 1 }]));
        const joined = new Map<string, RealFriendRow>();
        // A QQ may belong to multiple pasture UIDs. Only a unique QQ can bridge different UIDs.
        const ranchKeyByQq = new Map<string, string | null>();
        for (const reply of [ranchFriends, farmFriends]) {
          if (!reply.ok || !Array.isArray(reply.data)) continue;
          for (const row of reply.data) {
            if (!row || typeof row !== 'object') continue;
            const rec = row as Record<string, unknown>;
            const ranch = reply === ranchFriends ? parseRanchFriendRow(rec, ctx.session.uId) : undefined;
            if (reply === ranchFriends && !ranch) continue;
            const exactQq = ranch ? ranch.exactQq ?? (ranch.qq ? String(ranch.qq) : undefined) : farmFriendId(rec.uin);
            const numericQq = Number(exactQq);
            const qq = exactQq ? (Number.isSafeInteger(numericQq) ? numericQq : exactQq) : 0;
            const uid = ranch?.uid ?? farmFriendId(rec.uId);
            const farmRow = reply === farmFriends && uid ? farmRows.get(uid) : undefined;
            if (uid === ctx.session.uId) continue;
            if (!ranch && (!(exactQq || uid) || (!farmRow && exactQq === ctx.session.qq))) continue;
            const ranchKey = `ranch:${uid}`;
            let key = exactQq ? `qq:${exactQq}` : `uid:${uid}`;
            if (ranch) {
              if (joined.has(ranchKey)) continue;
              key = ranchKey;
              if (exactQq) ranchKeyByQq.set(exactQq, ranchKeyByQq.has(exactQq) ? null : ranchKey);
            } else {
              const matchingUid = joined.get(ranchKey);
              if (matchingUid && (!qq || !matchingUid.qq || String(matchingUid.qq) === exactQq)) key = ranchKey;
              else if (exactQq) key = ranchKeyByQq.get(exactQq) ?? key;
            }
            const prior = joined.get(key);
            joined.set(key, {
              qq,
              uid: uid ?? prior?.uid ?? '',
              ranchUid: ranch?.uid ?? prior?.ranchUid,
              ranchNick: ranch?.nick ?? prior?.ranchNick,
              nick: farmRow?.friend.nick ?? ranch?.nick ?? String(rec.userName || rec.nickname || prior?.nick || rec.uin || '').trim(),
              farmQq: reply === farmFriends && uid ? exactQq : prior?.farmQq,
              farmPosition: farmRow?.position ?? prior?.farmPosition,
              farmLevel: farmRow?.friend.farmLevel ?? (rec.exp === undefined ? prior?.farmLevel ?? 0 : expToLevel(num(rec.exp))),
              ranchLevel: ranch?.ranchLevel ?? prior?.ranchLevel ?? 0,
              fishLevel: rec.fishlv === undefined ? prior?.fishLevel ?? 0 : num(rec.fishlv),
            });
          }
        }
        friends = [...joined.values()].sort((a, b) => (a.farmPosition ?? Infinity) - (b.farmPosition ?? Infinity));
      }
      if (!expired) chat = ctx.worker.friendChat.snapshot().rows;
    }
  }
  res.json({ lists, friends, chat });
}));

accountRoutes.get('/:id/friend-chat', (req, res) => {
  const acc = ownedAccount(req);
  res.json(ensureWorker(acc).worker.friendChat.snapshot());
});

accountRoutes.post('/:id/friend-chat', (req, res) => {
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  if (!ctx.session.loggedIn) {
    res.status(409).json({ ok: false, code: 'QQ_AUTH_REQUIRED', message: '请登录农场后打开互加好友' });
    return;
  }
  const action = (['open', 'hide', 'receive', 'automatic', 'send', 'clear'] as const).find((key) => key === req.body?.action);
  if (!action) { res.status(400).json({ message: '未知的互加好友操作' }); return; }
  const message = ctx.worker.friendChat.act(action, req.body?.enabled);
  res.json({ ok: message === undefined, message, chat: ctx.worker.friendChat.snapshot() });
});

accountRoutes.post('/:id/friends', (req, res) => {
  const id = ownedAccount(req).id;
  const { lists } = (req.body ?? {}) as { lists: FriendsLists };
  saveOptions(id, 'friends', lists ?? EMPTY_FRIEND_LISTS);
  const label = (req.body as Record<string, unknown>)?.['label'] as string | undefined;
  if (label) workers.get(id)?.worker.userAction(label, 'farm');
  res.json({ ok: true });
});

/* ---- 好友农场/牧场查看与手动操作 ---- */
accountRoutes.get('/:id/friend-inspect', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const uid = farmFriendId(typeof req.query.uid === 'string' ? req.query.uid.trim() : undefined);
  const qq = String(req.query.qq ?? uid).trim();
  if (!uid) { res.status(400).json({ ok: false, message: '缺少好友 uid' }); return; }
  const ctx = ensureWorker(acc);
  const ranchUid = req.query.ranchUid === undefined ? uid : farmFriendId(req.query.ranchUid);
  if (!ranchUid) { res.status(400).json({ ok: false, message: '牧场好友 uid 无效' }); return; }
  res.json(await ctx.worker.inspectFriend(uid, qq, ranchUid, req.query.ranchOpening === '1'));
}));

accountRoutes.post('/:id/friend-action', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { uid?: string | number; qq?: string | number; kind?: string; target?: number };
  const uid = farmFriendId(typeof body.uid === 'string' ? body.uid.trim() : body.uid);
  const qq = String(body.qq ?? uid).trim();
  const kind = String(body.kind ?? '').trim();
  if (!uid || !kind) { res.status(400).json({ ok: false, message: '缺少好友 uid 或操作类型' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.executeFriendAction(uid, qq, kind, Number(body.target ?? 0)));
}));

/* ---- 时光小院（TimeYard）状态同步与交互 ---- */
accountRoutes.get('/:id/timeyard', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.getTimeYardData());
}));

accountRoutes.post('/:id/timeyard/action', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { action?: string; roomId?: number; npcId?: number; giftId?: number; itemId?: number; stallId?: number };
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.executeTimeYardAction(String(body.action ?? ''), body));
}));

/* ---- 原生业务子系统（矿山/魔法池扩展/灵宝/家族科技神兽/仓库批锁/节气/农场扩展/牧场家族/牧场扩展/老农梦境/精灵扩展） ---- */
const NATIVE_MODULES = new Set<NativeModuleId>([
  'mine',
  'mine_dream',
  'mine_furnace',
  'mine_coop_shop',
  'magic_ext',
  'mp_plant',
  'mp_equip',
  'mp_gem_yanling',
  'mp_arena',
  'mp_pasture',
  'mp_battles',
  'deepsea',
  'lingbao',
  'family',
  'storage_lock',
  'jieqi',
  'farm_ext',
  'ranch_family',
  'ranch_ext',
  'dreamland',
  'sprite_ext',
]);

accountRoutes.get('/:id/native/family/tech', (req, res) => {
  const acc = ownedAccount(req);
  res.json(ensureWorker(acc).worker.getFamilyTechPanel());
});

accountRoutes.get('/:id/native/mp_gem_yanling/panel', (req, res) => {
  const acc = ownedAccount(req);
  res.json(ensureWorker(acc).worker.getGemPanel());
});

accountRoutes.get('/:id/native/mp_gem_yanling/types', (req, res) => {
  const acc = ownedAccount(req);
  res.json(ensureWorker(acc).worker.getGemPanelTypes());
});

accountRoutes.get('/:id/native/:module', asyncAccountRoute(async (req, res) => {
  const mod = String(req.params.module ?? '') as NativeModuleId;
  const acc = ownedAccount(req);
  if (!NATIVE_MODULES.has(mod)) { res.status(400).json({ error: 'unknown native module' }); return; }
  const ctx = ensureWorker(acc);
  res.json(await ctx.worker.getNativeModule(mod));
}));

accountRoutes.post('/:id/native/:module/action', asyncAccountRoute(async (req, res) => {
  const mod = String(req.params.module ?? '') as NativeModuleId;
  const acc = ownedAccount(req);
  if (!NATIVE_MODULES.has(mod)) { res.status(400).json({ error: 'unknown native module' }); return; }
  const body = (req.body ?? {}) as { action?: string; payload?: Record<string, unknown>; refreshSeparately?: boolean };
  const ctx = ensureWorker(acc);
  const result = await ctx.worker.runNativeModuleAction(mod, String(body.action ?? 'run'), body.payload ?? {});
  const gemControl = mod === 'mp_gem_yanling' && String(body.action).startsWith('gem_');
  const separateRead = body.refreshSeparately === true && (
    (mod === 'deepsea' && ['skill_install', 'skill_levelup', 'skill_compose'].includes(String(body.action))) ||
    (mod === 'mp_equip' && ['guard_equip','guard_equip_one','guard_unequip_one','guard_unequip_hero','guard_unequip_all'].includes(String(body.action)))
  );
  const snapshot = mod !== 'storage_lock' && !gemControl && !separateRead ? await ctx.worker.getNativeModule(mod) : null;
  res.json({ result, snapshot, status: ctx.worker.snapshot() });
}));

accountRoutes.get('/:id/dragon-gate/help', (req, res) => {
  const acc = ownedAccount(req);
  res.json(ensureWorker(acc).worker.getDragonGateHelp());
});

accountRoutes.get('/:id/zxz', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const view = req.query.view ?? 'teams';
  if (!isZxzPanelView(view)) { res.status(400).json({ error: '未知诛仙阵面板' }); return; }
  res.json(await ensureWorker(acc).worker.getZxzPanel(view));
}));

accountRoutes.get('/:id/zxz/teams/:team', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const team = Number(req.params.team);
  const part = req.query.part ?? 'heroes';
  if (![1, 2, 3].includes(team) || (part !== 'heroes' && part !== 'outfit')) {
    res.status(400).json({ error: '未知诛仙阵队伍或配置项' }); return;
  }
  res.json(await ensureWorker(acc).worker.getZxzTeamConfig(team, part === 'outfit', req.query.onlyEquip === '1'));
}));

/* ---- 互动活动中心（农场活动 75 项 + 牧场活动 37 项独立管理与执行） ---- */
accountRoutes.get('/:id/activities', (req, res) => {
  const acc = ownedAccount(req);
  const ctx = ensureWorker(acc);
  res.json(ctx.worker.getActivitiesSnapshot());
});

accountRoutes.post('/:id/activities/run', asyncAccountRoute(async (req, res) => {
  const acc = ownedAccount(req);
  const body = (req.body ?? {}) as { domain?: unknown; activityId?: unknown };
  if ((body.domain !== undefined && typeof body.domain !== 'string')
    || (body.activityId !== undefined && typeof body.activityId !== 'string')) {
    res.status(400).json({ ok: false, message: '活动参数类型无效' });
    return;
  }
  const validated = validateActivityRunInput({ domain: body.domain, activityId: body.activityId });
  if (!validated.ok) {
    res.status(400).json({ ok: false, message: validated.message });
    return;
  }
  const ctx = ensureWorker(acc);
  const result = await ctx.worker.runActivities(validated.domain, validated.activityId, true);
  const snapshot = ctx.worker.getActivitiesSnapshot();
  res.json({ result, snapshot, status: ctx.worker.snapshot() });
}));

app.get('/api/gamedata/farm-coupon-exchange', (_req, res) => {
  res.json({ tiers: gamedata.farmCouponExchangeTiers() });
});

app.get('/api/gamedata/magic-summon-gifts', (_req, res) => {
  res.json({ gifts: gamedata.magicPoolRewards.summon?.gifts ?? [] });
});

app.get('/api/gamedata/magic-gold-shops', (_req, res) => {
  const gold = gamedata.magicPoolRewards.gold;
  res.json({ aura: gold?.aura ?? [], bullion: gold?.bullion ?? [] });
});

app.get('/api/gamedata/farm-board-prizes', (_req, res) => {
  const board = gamedata.magicPoolRewards.farmBoard;
  res.json({ prizes: board?.prizes ?? [], crystalCost: board?.crystalCost, auraCost: board?.auraCost });
});

app.get('/api/gamedata/magic-xingju-shop', (_req, res) => {
  res.json({ shop: gamedata.magicPoolRewards.xingju?.shop ?? [] });
});

/* ---- 作物、动物、鱼苗及秘方检索 ---- */
app.get('/api/gamedata/farm-helper/rule-catalog', (_req, res) => {
  const tiers = gamedata.farmOtherConfig('coupon_money_change')?.coupon_money_change;
  const plants = gamedata.farmOtherConfig('vip_plants')?.vip_plants as { tools?: unknown } | undefined;
  const tools = Array.isArray(plants?.tools) ? plants.tools : [];
  const toolChoices = (types: number[]) => tools.filter(tool => types.includes(tool.type))
    .map(tool => [tool.itemid, tool.name + ' V币:' + tool.price]);
  res.json({
    crops: gamedata.crops.map(({ id, name, seedLand }) => ({ id, name, isRed: seedLand })),
    choices: {
      money_coupon_change: [['', '关'], ...(Array.isArray(tiers) ? tiers.map(tier =>
        [tier.id + ',' + tier.money + ',' + tier.coupon, tier.money + '->' + tier.desc]) : [])],
      garden_land_tool_id: [[-1, '随机颜色 V币:200'], [-2, '顺序使用 V币:200'], ...toolChoices([121])],
      garden_leaf_tool_id: [[-2, '顺序使用 V币:200'], ...toolChoices([124, 126])],
    },
  });
});

app.get('/api/gamedata/list', (req, res) => {
  const kind = String(req.query.kind ?? 'crops');
  const q = String(req.query.q ?? '').trim().toLowerCase();
  const exactName = req.query.exactName === 'true' || req.query.exactName === '1';
  const matches = (name: string, id: number) => !q || (exactName ? name.trim().toLowerCase() === q : name.toLowerCase().includes(q) || String(id).includes(q));
  const limit = Math.min(5000, Math.max(10, parseInt(String(req.query.limit ?? '120'), 10) || 120));
  if (kind === 'animals') {
    const house = req.query.house;
    const animals = house === 'wo' || house === 'pe'
      ? gamedata.animals.filter((animal) => animal.house === house && !animal.goldDiamond) : gamedata.animals;
    const filtered = animals
      .filter((a) => matches(a.name, a.id))
      .slice(0, limit)
      .map((a) => ({ id: a.id, name: a.name, level: a.level, extra: a.house === 'pe' ? '棚' : '窝' }));
    res.json({ kind: 'animals', total: animals.length, items: filtered });
    return;
  }
  if (kind === 'recipes') {
    const recipes = gamedata.workRecipes().filter((recipe) => recipe.materials?.length);
    const items = recipes
      .filter((recipe) => matches(recipe.name, recipe.id))
      .slice(0, limit)
      .map((recipe) => ({ id: recipe.id, name: recipe.name, level: recipe.level, extra: recipe.desc }));
    res.json({ kind, total: recipes.length, items });
    return;
  }
  if (kind === 'fishes') {
    const fishes = gamedata.fishes().filter((fish) => fish.capacity > 0 && ((fish.stockVisible ?? fish.shopVisible) || fish.rare));
    const items = fishes.filter((fish) => matches(fish.name, fish.id))
      .slice(0, limit)
      .map((fish) => ({ id: fish.id, name: fish.name, level: fish.level,
        extra: fish.rare ? '稀有鱼苗' : fish.couponPrice > 0 ? `${fish.couponPrice} 点券` : `${fish.buyPrice} 金币` }));
    res.json({ kind, total: fishes.length, items });
    return;
  }
  const filtered = gamedata.crops
    .filter((c) => matches(c.name, c.id))
    .slice(0, limit)
    .map((c) => ({ id: c.id, name: c.name, level: c.level ?? 0, timeSeedMinimumBitmap: timePickedSeedMinimumBitmap(c),
      farmSeedMinimumBitmap: nativeSeedLandBitmap(c.seedLand ?? 0),
      isRed: Boolean(c.seedLand),
      extra: c.premium ? 'VIP/特殊' : `售价${c.sellPrice}` }));
  res.json({ kind: 'crops', total: gamedata.crops.length, items: filtered });
});

app.use('/api/accounts', accountRoutes);
app.use('/api', (_req, res) => {
  res.status(404).json({ ok: false, error: 'not found' });
});
const apiErrorHandler: express.ErrorRequestHandler = (error, _req, res, next) => {
  if (res.headersSent) return next(error);
  if (error instanceof WebAuthError) { sendWebError(res, error); return; }
  if (error?.type === 'entity.parse.failed') {
    sendWebError(res, new WebAuthError(400, 'INVALID_JSON', 'JSON 请求无效。'));
    return;
  }
  if (error?.type === 'entity.too.large') {
    sendWebError(res, new WebAuthError(413, 'BODY_TOO_LARGE', '请求内容过大。'));
    return;
  }
  if (error instanceof URIError) {
    sendWebError(res, new WebAuthError(404, 'ACCOUNT_NOT_FOUND', '找不到请求资源。'));
    return;
  }
  sendWebError(res, new WebAuthError(500, 'INTERNAL_ERROR', '服务暂时无法处理请求。'));
};
app.use('/api', apiErrorHandler);
app.use(express.static(FRONT));
app.get('*', (req, res) => {
  if (/\.[a-z0-9]+$/i.test(req.path)) {
    res.status(404).end();
    return;
  }
  res.sendFile(join(FRONT, 'index.html'));
});

app.listen(PORT, () => {
  console.log(`qqhelper backend on :${PORT} (data=${DATA_DIR}, front=${FRONT})`);

  // 0. 优先同步加载本地 XML 作物与动物配置，避免首个小循环缺少中文名与成长时间
  void gamedata.refresh();

  restoreOwnedWorkers();

  try { pruneOldLogs(); } catch { /* ignore */ }
  setInterval(() => { try { pruneOldLogs(); } catch { /* ignore */ } }, 60 * 60_000);

  const retryEmpty = setInterval(() => {
    if (!gamedata.crops.length || !gamedata.animals.length) void gamedata.refresh();
    else clearInterval(retryEmpty);
  }, 60_000);
  setInterval(() => { void gamedata.refresh(); }, 30 * 60_000);
});
