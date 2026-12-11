/**
 * HTTP 服务 —— 1:1 对齐鲨鱼 Next 登录模块与账号隔离设计：
 *   - QQ 互联 OAuth2 扫码登录（/api/qr/start · /api/qr/poll · /api/qr/cancel）
 *   - 兼容导入鲨鱼 Next authdata.txt 或三元组凭据（/api/accounts/import-auth）
 *   - 账号目录 data/accounts/<qq>/{authdata.txt, account.json, auto.run} 1:1 原子落盘
 *   - 全接口脱敏（绝不返回 cookie/token 原文或密文）
 *   - 单账号隔离工作器、热更新授权、独立授权过期 SSE 广播（auth_expires / auth_success）
 *   - 浏览器客户端不透明 owner Cookie 隔离扫码会话归属
 */
import express from 'express';
import { EMPTY_FRIEND_LISTS, friendInWhiteList } from './friendLists.js';
import { randomBytes } from 'node:crypto';
import { basename, join } from 'node:path';
import { openDb, listAccounts, getAccount, getAccountById, upsertAccount, clearAccountCookie, deleteAccount, loadAllOptions, loadOptions, saveOptions, saveWindowCloseOptions, validSharkTimeDelta, appendLog, getDb, readLogs, toPublicAccount, farmFriendObservationStore, accountExperienceLimits, } from './db.js';
import { LogHub } from './log.js';
import { readDesktopLogs } from './desktopLogs.js';
import { QqSession, QrAuthManager, verifyFarmAuth } from './qq/session.js';
import { clearAccountAuthFile, decryptSharkAuth, readAccountAuthFile, scanDiskAccounts, trashAccountDir, validateAuthData, writeAccountAuthFiles, writeAutoRunFlag, } from './qq/authStore.js';
import { CgiClient } from './qq/cgi.js';
import { ACTION_REGISTRY_STATS } from './qq/actionRegistry.js';
import { GameData } from './qq/gamedata.js';
import { pastureConfig } from './shark/pasture/config.js';
import { queryActivityRows } from './shark/activityConfig.js';
import { attachActivityCache } from './shark/activityCache.js';
import { TOMATO_PLUGIN, tomatoRoster } from './shark/tomatoRoster.js';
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
import { saveTimeLandInheritance, timePickedSeedMinimumBitmap } from './workers/modules/timePlanting.js';
import { nativeSeedLandBitmap } from './workers/modules/farmOutput.js';
import { saveFarmPlotInheritance } from './workers/modules/desktopFarmPlanting.js';
import { discoverDesktopPlantingSettings } from './desktopPlantingImport.js';
import { discoverDesktopDaily } from './desktopDailyImport.js';
import { GLOBAL_DEFAULTS, nativeOptionRangeError } from './config.js';
import { restoreDesktopFarmOptions, restoreDesktopRanchOptions } from './desktopOptionDefaults.js';
import { httpGetBuffer } from './httpx.js';
import { familyFields } from './shark/ranchFamily/activities.js';
import { SHARK_DOMAINS, SHARK_PLUGINS, sharkPluginById, sharkPluginsOf, sharkStats } from './shark/catalog.js';
import { resolveSharkConfig, resolveStoredSharkRule } from './shark/engine.js';
import { arenaDonationImage } from './shark/dreamArenaPackage.js';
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
    try {
        appendLog(line.accountId, line.channel, `[${line.ts}] ${line.text}`);
    }
    catch { /* ignore */ }
});
const gamedata = new GameData();
const qrAuth = new QrAuthManager();
const eventListeners = new Set();
function emitAccountEvent(ev) {
    for (const fn of eventListeners) {
        try {
            fn(ev);
        }
        catch { /* ignore */ }
    }
}
const workers = new Map();
const farmWeeklyGiftKeys = new FarmWeeklyGiftKeys(undefined, publicSite);
function loadSharkAccountConfig(accountId) {
    try {
        const row = getDb().prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?').get(accountId, 'shark');
        if (row)
            return resolveSharkConfig(JSON.parse(row.value));
    }
    catch { /* ignore */ }
    return resolveSharkConfig(null);
}
function makeCtx(acc) {
    // 优先读取 1:1 鲨鱼 Next 磁盘 authdata.txt，其次回退 SQLite cookie 列
    const diskAuth = readAccountAuthFile(DATA_DIR, acc.qq);
    const session = new QqSession(diskAuth ?? acc.cookie, DATA_DIR);
    session.qq = acc.qq;
    session.uId = acc.uid ?? '';
    session.nickname = acc.nickname;
    session.headsrc = acc.avatar ?? '';
    const cgi = new CgiClient(session, '', {
        ranchSessionRevision: () => worker.ranchSessionRevision,
        onDesktopAuthExpired: reason => worker.handleAuthExpired(reason),
        onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply),
        onFarmNativeReply: (action, reply, params) => worker.observeFarmNativeReply(action, reply, params),
    });
    const ranchDaily = new RanchDailyLedger(acc.id, () => ({ uid: session.uId || session.qq, now: Math.floor(session.ranchNow() / 1000) }));
    const opts = loadAllOptions(acc.id);
    attachActivityCache(cgi, acc.id);
    const worker = new AccountWorker(acc.id, session, cgi, gamedata, logs, opts.farm, opts.ranch, opts.global, (accountId, qq, reason) => {
        emitAccountEvent({ type: 'auth_expires', accountId, qq, reason, loggedIn: false, state: 'idle', stateText: '授权已过期' });
    }, () => readFriendsLists(acc.id), () => loadSharkAccountConfig(acc.id), (pluginId, res) => {
        const cfg = loadSharkAccountConfig(acc.id);
        if (cfg[pluginId]) {
            cfg[pluginId].lastRunAt = Date.now();
            cfg[pluginId].lastResult = res.summary;
            saveOptions(acc.id, 'shark', cfg);
        }
    }, ranchDaily, () => farmWeeklyGiftKeys.read(), (level, experience) => emitAccountEvent({ type: 'ranch_experience', accountId: acc.id,
        qq: session.qq, ranchExperience: { level, ...experience } }), accountExperienceLimits(acc.id, () => session.uId || session.qq), new FarmDailyLedger({
        identity: () => ({ uid: session.uId || session.qq, qq: session.qq, now: Math.floor(session.farmNow() / 1000) }),
        catalog: gamedata,
        transportEventActive: (now) => gamedata.transportRefreshEventActive(now),
        load: () => loadOptions(acc.id, 'farmDaily', { ...FARM_DAILY_TOTALS, exact: {}, uid: '', day: '' }),
        save: (state) => { if (getAccountById(acc.id))
            saveOptions(acc.id, 'farmDaily', state); },
    }), farmFriendObservationStore(acc.id));
    return { worker, session, cgi };
}
function ensureWorker(acc) {
    let ctx = workers.get(acc.id);
    if (!ctx) {
        ctx = makeCtx(acc);
        workers.set(acc.id, ctx);
    }
    return ctx;
}
function readLoginOptions(value) {
    if (value === undefined)
        return;
    const input = value && typeof value === 'object' && !Array.isArray(value) ? value : {};
    const { loginFarm, loginRanch, autoWorkAfterLogin } = input;
    if (typeof loginFarm !== 'boolean' || typeof loginRanch !== 'boolean' || typeof autoWorkAfterLogin !== 'boolean') {
        return '登录选项格式无效';
    }
    if (!loginFarm && !loginRanch)
        return '请至少选择一个登录选项';
    return { loginFarm, loginRanch, autoWorkAfterLogin };
}
/** 0x6c75cc writes per-account NC/MC. The AutoWork checkbox controls the current login. */
function applyLoginOptions(acc, ctx, options) {
    if (!options)
        return ctx.worker.global.autoWorkAfterLogin;
    const { loginFarm, loginRanch } = options;
    const global = ctx.worker.global;
    if (global.loginFarm !== loginFarm || global.loginRanch !== loginRanch) {
        const updated = { ...global, loginFarm, loginRanch };
        saveOptions(acc.id, 'global', updated);
        ctx.worker.global = updated;
    }
    if (ctx.worker.status.state !== 'idle')
        ctx.worker.stop();
    return options.autoWorkAfterLogin;
}
function presentAccount(acc) {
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
/** 从请求 Cookie 中提取/签发不透明浏览器会话标识，用于隔离 QR 扫码归属 */
const OWNER_COOKIE = 'qqhelper_owner';
function getOrAssignOwnerId(req, res) {
    const raw = req.headers.cookie ?? '';
    for (const part of raw.split(';')) {
        const [k, ...rest] = part.trim().split('=');
        if (k === OWNER_COOKIE) {
            const val = rest.join('=').trim();
            if (/^[0-9a-f]{32}$/i.test(val))
                return val;
        }
    }
    const fresh = randomBytes(16).toString('hex');
    res.setHeader('Set-Cookie', `${OWNER_COOKIE}=${fresh}; Path=/; HttpOnly; SameSite=Lax; Max-Age=86400`);
    return fresh;
}
function registerAccount(qq, nickname, remember, encryptedAuth, uid, avatar) {
    const isNew = !getAccount(qq);
    let desktop;
    const daily = [];
    let desktopReadFailed = false;
    if (isNew && DESKTOP_ROOT) {
        try {
            desktop = discoverDesktopPlantingSettings(DESKTOP_ROOT, qq);
        }
        catch {
            desktopReadFailed = true;
        }
        if (uid) {
            const day = experienceDay(Date.now() / 1000);
            for (const domain of ['farm', 'ranch']) {
                try {
                    const found = discoverDesktopDaily(DESKTOP_ROOT, qq, domain);
                    if (found?.daily.day === day)
                        daily.push(found);
                }
                catch {
                    // An unreadable snapshot in either domain should not prevent account enrollment.
                }
            }
        }
    }
    const acc = upsertAccount(qq, nickname, remember, encryptedAuth, uid, avatar, desktop?.settings, daily.map((item) => item.daily));
    if (desktop) {
        const source = /\.bak$/i.test(desktop.source) ? '原版设置备份' : '原版设置';
        logs.push(acc.id, 'system', `已从${source}加载本账号的作业设置、播种规则和种子锁。`);
    }
    else if (desktopReadFailed) {
        logs.push(acc.id, 'system', '原版 setting.dat 和可用备份均无法读取，已加载网页默认设置。');
    }
    for (const item of daily) {
        const domain = item.daily.domain === 'farm' ? '农场' : '牧场';
        logs.push(acc.id, 'system', `已从原版 ${basename(item.source)} 恢复今日${domain}统计。`);
    }
    return { acc, isNew };
}
/** 原子保存授权凭据到 data/accounts/<qq>/{authdata.txt,account.json} + SQLite，并热更新运行中账号 */
function persistAndActivateAccount(auth, meta, loginOptions) {
    const { encryptedAuth } = writeAccountAuthFiles(DATA_DIR, meta.qq, auth, {
        uid: meta.uId,
        nickname: meta.nickname,
        headsrc: meta.headsrc,
    });
    const { acc, isNew } = registerAccount(meta.qq, meta.nickname || meta.qq, 1, encryptedAuth, meta.uId, meta.headsrc);
    const ctx = ensureWorker(acc);
    ctx.worker.applyAuth(auth, meta);
    const autoWork = applyLoginOptions(acc, ctx, loginOptions);
    ctx.worker.enableWarehouseStartup();
    void ctx.session.syncServerTime();
    if (meta.raw && ctx.worker.global.loginFarm) {
        ctx.worker.hydrateFarmData(meta.raw);
        void ctx.worker.initializeDesktopFarmLogin(meta.raw, autoWork);
    }
    if (ctx.worker.global.loginRanch)
        void ctx.worker.initializeRanchLogin();
    writeAutoRunFlag(DATA_DIR, acc.qq, Boolean(ctx.worker.global.autoWorkAfterLogin));
    if (autoWork && ctx.worker.status.state === 'idle') {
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
app.get('/api/shark/ranch-family/fields', (_req, res) => res.json(familyFields(gamedata.familyActivities)));
app.get('/api/shark', (_req, res) => {
    res.json({ domains: SHARK_DOMAINS, plugins: SHARK_PLUGINS, stats: sharkStats() });
});
app.get('/api/shark/domain/:domain', (req, res) => {
    const d = req.params.domain === 'ranch' ? 'ranch' : 'farm';
    res.json({ domain: d, plugins: sharkPluginsOf(d) });
});
app.get('/api/accounts/:id/farm-plugin', (req, res) => {
    const id = Number(req.params.id);
    if (!getAccountById(id)) {
        res.sendStatus(404);
        return;
    }
    const plugin = sharkPluginById('农•功能[番茄]@0.0.1');
    const labels = Object.fromEntries(plugin.modules.flatMap(m => m.features.flatMap(f => f.keys.map(k => [k.key, k.desc]))));
    res.json({ labels, ...loadSharkAccountConfig(id)[plugin.id], pluginId: plugin.id, defaults: plugin.defaultRule });
});
app.post('/api/accounts/:id/farm-plugin/action', async (req, res) => {
    const account = getAccountById(Number(req.params.id));
    if (!account) {
        res.sendStatus(404);
        return;
    }
    const action = req.body?.action === 'run' && req.body?.startOnly === true ? 'start' : req.body?.action;
    try {
        res.json(await ensureWorker(account).worker.farmPluginAction(action, req.body?.key));
    }
    catch (error) {
        res.status(409).json({ message: String(error) });
    }
});
app.post('/api/accounts/:id/farm-helper/panel', async (req, res, next) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.sendStatus(404);
        return;
    }
    try {
        res.json(await ensureWorker(acc).worker.farmHelperPanelAction(req.body?.view, req.body?.input));
    }
    catch (error) {
        next(error);
    }
});
app.get('/api/accounts/:id/time-plugin', (req, res) => {
    const id = Number(req.params.id);
    if (!getAccountById(id)) {
        res.sendStatus(404);
        return;
    }
    const plugin = sharkPluginById('农•时光[番茄]@0.0.1');
    res.json({ ...loadSharkAccountConfig(id)[plugin.id], pluginId: plugin.id, defaults: plugin.defaultRule });
});
app.get('/api/accounts/:id/time-plugin/status', (req, res) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.sendStatus(404);
        return;
    }
    res.set('Cache-Control', 'no-store');
    res.json(workers.get(acc.id)?.worker.getTimePluginState() ?? { running: false, logs: [] });
});
app.post('/api/accounts/:id/time-plugin/action', async (req, res, next) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.sendStatus(404);
        return;
    }
    try {
        const { worker } = ensureWorker(acc);
        const result = await worker.runTimePanelAction(req.body?.action, req.body?.landid, req.body?.acknowledgeStart === true);
        res.json({ result, status: worker.snapshot() });
    }
    catch (error) {
        next(error);
    }
});
app.get('/api/accounts/:id/lingbao/panel', async (req, res) => {
    const account = getAccountById(Number(req.params.id));
    if (!account) {
        res.sendStatus(404);
        return;
    }
    try {
        res.json(await ensureWorker(account).worker.lingbaoPanel(Number(req.query.since), req.query.check === '1'));
    }
    catch (error) {
        res.status(409).json({ message: String(error) });
    }
});
app.post('/api/accounts/:id/lingbao/organize', async (req, res) => {
    const account = getAccountById(Number(req.params.id));
    if (!account) {
        res.sendStatus(404);
        return;
    }
    try {
        res.json(await ensureWorker(account).worker.organizeLingbao());
    }
    catch (error) {
        res.status(409).json({ message: String(error) });
    }
});
app.get('/api/accounts/:id/shark', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json({ config: loadSharkAccountConfig(id) });
});
app.get('/api/accounts/:id/shark-tomato', (req, res) => {
    const id = Number(req.params.id);
    if (!getAccountById(id)) {
        res.sendStatus(404);
        return;
    }
    const plugin = sharkPluginById(TOMATO_PLUGIN);
    const saved = loadSharkAccountConfig(id)[plugin.id];
    const records = gamedata.magicPoolRewards.activityData;
    const worker = workers.get(id)?.worker;
    const infos = (records?.farm ?? []).filter(row => row && Array.isArray(row.left_item) && Array.isArray(row.right_item));
    const converters = infos.length && infos.every(r => !r.left_item.includes(null) && !r.right_item.includes(null))
        ? infos.map(row => ({ tools: row.left_item.map((v) => String(v.tips || '')), prizes: row.right_item.map((v) => String(v.tips || '')) }))
        : worker?.getCachedTomatoConverterNames() ?? [];
    res.json({ pluginId: plugin.id, enabled: Boolean(saved?.enabled), rule: { ...plugin.defaultRule, ...saved?.rule }, converters,
        panel: workers.get(id)?.worker.getTomatoActivityPanel() ?? { running: false, lastTs: 0,
            activities: tomatoRoster.map(row => ({ ...row, status: '等待执行', configActive: null })) } });
});
app.get('/api/gamedata/activity-configs', (req, res) => {
    try {
        const rows = gamedata.readActivityRows(req.query.refresh === 'true');
        res.json(queryActivityRows(rows, req.query, Date.now() / 1000));
    }
    catch (error) {
        const msg = error instanceof Error ? error.message : String(error);
        console.warn('queryActivityConfig 出错: ' + msg);
        res.json({ isok: false, msg });
    }
});
app.get('/api/accounts/:id/shark-ring', (req, res) => {
    const id = Number(req.params.id);
    if (!getAccountById(id)) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const plugin = sharkPluginById('活动[戒]@2.7.1');
    const saved = loadSharkAccountConfig(id)[plugin.id];
    res.json({ enabled: Boolean(saved?.enabled), rule: { ...plugin.defaultRule, ...saved?.rule },
        panel: workers.get(id)?.worker.getRingActivityPanel() ?? null });
});
app.put('/api/accounts/:id/shark/:pluginId', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const plugin = sharkPluginById(req.params.pluginId);
    if (!plugin) {
        res.status(404).json({ error: 'no plugin' });
        return;
    }
    const body = (req.body ?? {});
    const cfg = loadSharkAccountConfig(id);
    const cur = cfg[plugin.id] ?? { enabled: false, rule: { ...plugin.defaultRule } };
    cfg[plugin.id] = {
        ...cur,
        enabled: body.enabled !== undefined ? Boolean(body.enabled) : cur.enabled,
        rule: body.rule && typeof body.rule === 'object' ? { ...cur.rule, ...body.rule } : cur.rule,
    };
    if (plugin.plugin === '牧场家族任务与商店') {
        cfg[plugin.id].rule = resolveStoredSharkRule(plugin, cfg[plugin.id]);
    }
    saveOptions(id, 'shark', cfg);
    workers.get(id)?.worker.onSharkConfigChanged(plugin.id, cur.enabled !== cfg[plugin.id].enabled);
    logs.push(id, plugin.domain === 'ranch' ? 'ranch' : 'farm', `[鲨鱼·${plugin.plugin}] 已${cfg[plugin.id].enabled ? '启用' : '停用'}并保存规则`);
    res.json({ ok: true, state: cfg[plugin.id] });
});
app.get('/api/accounts/:id/shark/:pluginId/show-data', (req, res) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc || sharkPluginById(req.params.pluginId)?.plugin !== '家族科技升级') {
        res.sendStatus(404);
        return;
    }
    res.json(ensureWorker(acc).worker.getFamilyTechShowData());
});
app.post('/api/accounts/:id/shark/:pluginId/run', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const plugin = sharkPluginById(req.params.pluginId);
    if (!plugin) {
        res.status(404).json({ error: 'no plugin' });
        return;
    }
    const ctx = ensureWorker(acc);
    const body = (req.body ?? {});
    const result = await ctx.worker.runSharkPluginNow(plugin.id, body.rule);
    res.json({ result, status: ctx.worker.snapshot() });
});
app.post('/api/accounts/:id/land-plant/panel', async (req, res) => {
    const account = getAccountById(Number(req.params.id));
    if (!account) {
        res.status(404).json({ error: '账号不存在' });
        return;
    }
    const { action, time, land, confirmed } = req.body ?? {};
    if (!['show', 'dig', 'ripe'].includes(action) || (action !== 'show' && confirmed !== true)
        || (time !== undefined && typeof time !== 'boolean')
        || (land !== undefined && (!Number.isSafeInteger(land) || land < 1 || (time && land > 30)))) {
        res.status(400).json({ error: '请确认操作并选择有效的地块' });
        return;
    }
    res.json(await ensureWorker(account).worker.runLandPlant({}, true, { action, time, land }));
});
app.get('/api/gamedata/pasture/animal-id', (req, res) => {
    const row = pastureConfig.getXmlConfigElement('config_mc_animal_info', 'main', 'animals', { name: String(req.query.name ?? '') });
    res.json({ found: Boolean(row), id: row && 'id' in row.attributes ? row.attributes.id : null });
});
app.post('/api/accounts/:id/pasture/:action', async (req, res, next) => {
    const account = getAccountById(Number(req.params.id));
    if (!account) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    try {
        res.json(await ensureWorker(account).worker.pasturePanel(req.params.action, req.body ?? {}));
    }
    catch (error) {
        next(error);
    }
});
app.get('/api/dream-arena/donation.png', (_req, res) => {
    try {
        res.type('png').send(arenaDonationImage());
    }
    catch {
        res.status(404).end();
    }
});
app.post('/api/accounts/:id/dream-arena/:action', async (req, res) => {
    const account = getAccountById(Number(req.params.id));
    if (!account) {
        res.status(404).json({ error: '账号不存在' });
        return;
    }
    try {
        res.json(await ensureWorker(account).worker.dreamArenaPanel(req.params.action, req.body ?? {}));
    }
    catch (err) {
        res.status(400).json({ message: err instanceof Error ? err.message : '竞技场操作失败' });
    }
});
app.get('/api/accounts', (_req, res) => {
    res.json(listAccounts().map(presentAccount));
});
/* ---- 兼容导入鲨鱼 Next authdata.txt 密文或三元组 {appid, openid, token} ---- */
app.post('/api/accounts/import-auth', async (req, res) => {
    try {
        const body = (req.body ?? {});
        const loginOptions = readLoginOptions(body.loginOptions);
        if (typeof loginOptions === 'string') {
            res.status(400).json({ ok: false, account: null, message: loginOptions });
            return;
        }
        let auth;
        if (typeof body.authdata === 'string' && body.authdata.trim()) {
            auth = decryptSharkAuth(body.authdata.trim());
        }
        else {
            auth = validateAuthData({
                appid: body.appid || '101880988',
                openid: body.openid,
                token: body.token,
            });
        }
        const verified = await verifyFarmAuth(auth, true);
        const { acc } = persistAndActivateAccount(auth, verified, loginOptions);
        res.json({ ok: true, account: presentAccount(acc), message: `账号 ${acc.qq} 授权导入成功` });
    }
    catch (e) {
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
    }
    catch (e) {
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
    const body = (req.body ?? {});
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
    try {
        const r = await qrAuth.poll(sessionId, ownerId);
        if (r.qrCodeState > 0 && r.auth && r.verified) {
            const { acc } = persistAndActivateAccount(r.auth, r.verified, loginOptions);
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
    }
    catch (e) {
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
    const body = (req.body ?? {});
    const sessionId = String(body.sessionId ?? body.token ?? '').trim();
    const cancelled = sessionId ? qrAuth.cancel(sessionId, ownerId) : false;
    res.json({ ok: true, cancelled });
});
app.get('/api/accounts/:id', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json({ account: presentAccount(acc), options: loadAllOptions(id), status: ctx.worker.snapshot() });
});
app.put('/api/accounts/:id/options', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = req.body ?? {};
    const hasHostSettings = Object.hasOwn(body, 'sharkHost');
    const timeDelta = body.sharkHost?.time_delta;
    if (hasHostSettings && !validSharkTimeDelta(timeDelta)) {
        res.status(400).json({ message: '鲨鱼时间校准必须是 −5000 至 5000 毫秒的整数' });
        return;
    }
    if (hasHostSettings && Object.keys(body).length === 1) {
        saveOptions(0, 'sharkHost', { time_delta: timeDelta });
        res.json({ options: loadAllOptions(id) });
        return;
    }
    const previous = loadAllOptions(id);
    const rangeError = (body.farm && nativeOptionRangeError('farm', body.farm, previous.farm))
        || (body.ranch && nativeOptionRangeError('ranch', body.ranch, previous.ranch));
    if (rangeError) {
        res.status(400).json({ message: rangeError });
        return;
    }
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
            if (farmPlotsChanged)
                farm.farmPlotRules = saveFarmPlotInheritance(lands.map((land) => ({
                    slot: land.vipSlot ?? land.landId, vip: land.vipSlot !== undefined,
                })), farm);
            if (timePlotsChanged)
                farm.timeLandRules = saveTimeLandInheritance(timeLands.map((land) => ({ id: land.landId })), farm);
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
    }
    else {
        if (body.farm)
            saveOptions(id, 'farm', nextFarm);
        if (body.ranch)
            saveOptions(id, 'ranch', nextRanch);
    }
    if (body.global) {
        const mergedGlobal = Object.keys(body.global).length ? { ...previous.global, ...body.global } : GLOBAL_DEFAULTS;
        saveOptions(id, 'global', mergedGlobal);
        writeAutoRunFlag(DATA_DIR, acc.qq, Boolean(mergedGlobal.autoWorkAfterLogin));
    }
    if (hasHostSettings)
        saveOptions(0, 'sharkHost', { time_delta: timeDelta });
    const o = loadAllOptions(id);
    ctx.worker.farm = o.farm;
    ctx.worker.ranch = o.ranch;
    ctx.worker.global = o.global;
    ctx.cgi.setPacing(Boolean(o.global.enablePacing));
    const changed = [body.farm || body.applyFarmOptions === true ? '农场设置' : '',
        body.ranch || body.applyRanchOptions === true ? '牧场设置' : '', body.global ? '全局设置' : ''].filter(Boolean).join(' / ') || '设置';
    const timedKeys = ['workUntil', 'workUntilMinutes', 'workUntilAction', 'onlyOneTime'];
    const exitChanges = ['farm', 'ranch'].filter((domain) => {
        const options = body[domain];
        return options && timedKeys.some((key) => Object.hasOwn(options, key) || previous[domain][key] !== o[domain][key]);
    });
    const jieqiStealChanged = ['jqStealEnable', 'jqStealFriends', 'jqStealOtherHour']
        .some((key) => previous.farm[key] !== o.farm[key]);
    const desktopJieqiChanged = ['hbAutoShopBuy', 'hbAutoShopBuyItem', 'hbWishSkill', 'hbWishSkillItem', 'hbOnlyWedGift',
        'jieqiScoreReward', 'jieqiSkillUpgrade', 'jieqiToolExchange', 'autoHbOrderCommit', 'autoHbCommitLastDay', 'hbOrderKeep',
        'hbOrderLastOne', 'hbOrderLastOneMax', 'hbOrderSunRadio', 'hbOrderSunRadioMin', 'hbSpOrderMust', 'hbOrderExcept',
        'hbWeekScoreLimit', 'hbWeekScoreLimitMax', 'hbFirstWeekScoreLimit', 'hbTodayOrderLimit', 'hbTodayOrderLimitMax']
        .some((key) => previous.farm[key] !== o.farm[key]);
    const nutrientsChanged = previous.farm.yingyangyeTask !== o.farm.yingyangyeTask || previous.farm.yingyangyeFreeBuy !== o.farm.yingyangyeFreeBuy;
    ctx.worker.onOptionsChanged(changed, exitChanges, jieqiStealChanged, desktopJieqiChanged, nutrientsChanged);
    if ((body.ranch || body.applyRanchOptions === true) && body.confirmRanchOptions === true)
        void ctx.worker.confirmRanchOptions();
    res.json({ options: o });
});
app.post('/api/accounts/:id/start', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const domain = req.body?.domain;
    if (domain !== undefined && domain !== 'farm' && domain !== 'ranch') {
        res.status(400).json({ message: '请选择农场或牧场' });
        return;
    }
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
app.post('/api/accounts/:id/stop', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const domain = req.body?.domain;
    if (domain !== undefined && domain !== 'farm' && domain !== 'ranch') {
        res.status(400).json({ message: '请选择农场或牧场' });
        return;
    }
    const acc = getAccountById(id);
    const ctx = workers.get(id);
    if (ctx)
        ctx.worker.stop(domain);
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
        ctx.worker.clearRanchSession();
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
        ctx.worker.clearRanchSession();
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
    const after = parseInt(req.query.after ?? '0', 10);
    const channel = req.query.channel || null;
    const rows = logs.since(id, after, 500).filter(l => !channel || l.channel === channel);
    res.json({ lines: rows, lastId: rows.length ? rows[rows.length - 1].id : after });
});
app.get('/api/accounts/:id/log/history', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const channel = req.query.channel || null;
    const limit = parseInt(req.query.limit ?? '200', 10);
    res.json({ rows: readLogs(id, channel, 0, limit) });
});
app.get('/api/accounts/:id/log/desktop', async (req, res) => {
    const id = Number(req.params.id);
    const account = Number.isSafeInteger(id) && id > 0 ? getAccountById(id) : undefined;
    if (!account)
        return res.status(404).json({ message: '找不到该 QQ 账号。' });
    const { channel, version, format = 'txt' } = req.query;
    if (channel !== 'farm' && channel !== 'ranch')
        return res.status(400).json({ message: '请选择农场或牧场日志。' });
    if (format !== 'txt' && format !== 'rtf')
        return res.status(400).json({ message: '请选择文本或富文本日志。' });
    const offset = req.query.offset === undefined ? 0
        : typeof req.query.offset === 'string' && /^\d+$/.test(req.query.offset) ? Number(req.query.offset) : NaN;
    if (!Number.isSafeInteger(offset))
        return res.status(400).json({ message: '日志页码无效。' });
    if (!DESKTOP_ROOT)
        return res.status(404).json({ message: '后端尚未配置原版数据目录。' });
    try {
        const page = await readDesktopLogs(DESKTOP_ROOT, account.qq, channel, offset, format);
        if (!page)
            return res.status(404).json({ message: '原版数据目录下找不到该账号的日志文件。' });
        if (version !== undefined && version !== page.version) {
            return res.status(409).json({ message: '原版日志已更新，请返回最新记录。' });
        }
        return res.json(page);
    }
    catch {
        return res.status(422).json({ message: '无法读取或解码该账号的原版日志。' });
    }
});
/** SSE 实时流：按 accountId 隔离推送日志与账号事件。 */
app.get('/api/events', (req, res) => {
    const accountId = parseInt(req.query.account ?? '0', 10);
    res.writeHead(200, { 'content-type': 'text/event-stream', 'cache-control': 'no-cache', connection: 'keep-alive' });
    const unsubLog = logs.subscribe(line => {
        if (!accountId || line.accountId === accountId) {
            res.write(`data: ${JSON.stringify(line)}\n\n`);
        }
    });
    const unsubEv = (ev) => {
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
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const loginOptions = readLoginOptions(req.body?.loginOptions);
    if (typeof loginOptions === 'string') {
        res.status(400).json({ ok: false, message: loginOptions });
        return;
    }
    const ctx = ensureWorker(acc);
    // 若内存未加载但磁盘 authdata.txt 存在，尝试重新加载
    if (!ctx.session.hasCredentials()) {
        const diskAuth = readAccountAuthFile(DATA_DIR, acc.qq);
        if (diskAuth)
            ctx.session.applyAuth(diskAuth, { qq: acc.qq, uId: acc.uid, nickname: acc.nickname, headsrc: acc.avatar });
    }
    if (!ctx.session.hasCredentials()) {
        ctx.session.loggedIn = false;
        res.json({ ok: false, message: '该账号尚未授权或授权已清除，请使用手机 QQ 扫码登录', account: presentAccount(acc), status: ctx.worker.snapshot() });
        return;
    }
    // 1:1 鲨鱼 Next：仅当农场接口返回 ecode === -10004 时判过期；临时网络波动继续使用本地缓存凭据
    let verifiedHome;
    if (ctx.session.auth && req.body?.verify !== false) {
        const check = await ctx.session.verify();
        if (check.expired) {
            ctx.worker.handleAuthExpired(check.error || '账号授权已过期，请重新扫码授权');
            res.json({ ok: false, message: '账号授权已过期，请重新扫码授权', account: presentAccount(acc), status: ctx.worker.snapshot() });
            return;
        }
        if (check.ok && check.verified?.raw) {
            verifiedHome = check.verified.raw;
        }
        else if (!check.ok) {
            ctx.session.loggedIn = true;
            ctx.session.authExpired = false;
            logs.push(id, 'system', `刷新失败，继续使用本地缓存：${check.error || '网络异常'}`);
        }
    }
    else {
        ctx.session.loggedIn = true;
        ctx.session.authExpired = false;
    }
    const autoWork = applyLoginOptions(acc, ctx, loginOptions);
    ctx.worker.enableWarehouseStartup();
    if (verifiedHome && ctx.worker.global.loginFarm) {
        ctx.worker.hydrateFarmData(verifiedHome);
        void ctx.worker.initializeDesktopFarmLogin(verifiedHome, autoWork);
    }
    if (ctx.worker.global.loginRanch)
        void ctx.worker.initializeRanchLogin();
    if (autoWork)
        ctx.worker.start();
    logs.push(id, 'system', `恢复授权会话：${acc.qq}`);
    res.json({ ok: true, account: presentAccount(acc), status: ctx.worker.snapshot() });
});
/* ---- 商店 / 背包 / 仓库 ---- */
app.get('/api/accounts/:id/shop', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const page = parseInt(req.query.page ?? '0', 10);
    const size = parseInt(req.query.size ?? '50', 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(ctx.worker.shopCrops(page, size));
});
app.get('/api/accounts/:id/shop/catalog', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const worker = ensureWorker(acc).worker;
    if (req.query.kind === 'seed') {
        res.json(await worker.shopFarmSeeds());
        return;
    }
    if (req.query.kind === 'fish') {
        res.json(await worker.shopFarmFish());
        return;
    }
    if (req.query.kind === 'decor') {
        res.json(await worker.shopFarmDecor());
        return;
    }
    res.status(400).json({ error: '未知农场商店分类' });
});
app.post('/api/accounts/:id/shop/purchase', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const { kind, id, count, currency, maxUnitPrice, ids, maxPrice, confirmedUnlock, occurrences } = (req.body ?? {});
    const worker = ensureWorker(acc).worker;
    if (kind === 'decor' && Array.isArray(ids) && ids.length > 0 && ids.every((id) => Number.isSafeInteger(id) && id > 0) &&
        typeof maxPrice === 'number' && Number.isSafeInteger(maxPrice) && maxPrice > 0) {
        if (occurrences !== undefined && (!Array.isArray(occurrences) || occurrences.length !== ids.length ||
            !occurrences.every(n => Number.isSafeInteger(n) && n >= 0))) {
            res.status(400).json({ error: '装饰行号无效' });
            return;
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
});
app.get('/api/accounts/:id/seed-essence/inventory', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.seedEssenceInventory());
});
app.get('/api/accounts/:id/fish-stock/choices', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.fishStockChoices());
});
app.get('/api/accounts/:id/farm-fertilizer/choices', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.farmFertilizerChoices());
});
app.get('/api/accounts/:id/farm-sale/options', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const kind = req.query.kind;
    if (kind !== 'fruit' && kind !== 'seed') {
        res.status(400).json({ error: '请选择果实或种子' });
        return;
    }
    res.json(await ensureWorker(acc).worker.farmSaleOptions(kind, req.query.owned === '1'));
});
app.get('/api/accounts/:id/workshop/recipes', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.workshopRecipes(req.query.refresh === '1'));
});
app.get('/api/accounts/:id/xiaotan/purchase-fruits', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.stallPurchaseFruits());
});
app.get('/api/accounts/:id/shop/seed-mix', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.seedMixCatalog());
});
app.post('/api/accounts/:id/shop/seed-mix', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const { targetId, count, useStock, purchaseLimit } = (req.body ?? {});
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
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(await ctx.worker.bagData());
});
app.get('/api/accounts/:id/storage', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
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
});
app.get('/api/accounts/:id/storage/ranch-sale-options', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const { worker } = ensureWorker(acc);
    if (req.query.opening === '1') {
        res.json(await worker.ranchProductSaleSnapshot(req.query.owned === '1'));
        return;
    }
    const { items, error } = await worker.storageData('product');
    const rows = new Map(items.map(({ id, name, level, num }) => [id, { id, name, level, extra: `库存 ${num}` }]));
    if (req.query.owned !== '1') {
        for (const animal of gamedata.animals) {
            for (const [id, name] of [[animal.id, animal.productName], [animal.id + 10_000, animal.name]]) {
                if (name && !rows.has(id))
                    rows.set(id, { id, name, level: animal.level ?? 0, extra: '库存无此项' });
            }
        }
    }
    res.json({ rows: [...rows.values()], ...(error ? { error } : {}) });
});
app.post('/api/accounts/:id/storage/workshop/refresh', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const account = getAccountById(id);
    if (!account) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(account).worker.refreshWorkshopStorage());
});
app.post('/api/accounts/:id/storage/sell', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const fromRanchWindow = body.tab === 'product' && body.fromRanchWindow === true;
    if (body.items !== undefined && (!Array.isArray(body.items) || body.items.some((item) => !item || !Number.isSafeInteger(item.id) || item.id <= 0 || !Number.isSafeInteger(item.num) ||
        (fromRanchWindow ? (item.num | 0) !== item.num : item.num < 0) ||
        (item.occurrence !== undefined && (!['made', 'fish', 'crop'].includes(body.tab ?? 'crop') || !Number.isSafeInteger(item.occurrence) || item.occurrence < 0)) ||
        (item.buyway !== undefined && item.buyway !== 1) || (body.tab === 'product' && item.ranchRow !== undefined && typeof item.ranchRow !== 'string')))) {
        res.status(400).json({ error: '无效的库存选择' });
        return;
    }
    const rawTab = String(body.tab ?? 'crop');
    const tab = (rawTab === 'fish' || rawTab === 'product' || rawTab === 'made' || rawTab === 'stone') ? rawTab : 'crop';
    const result = await ensureWorker(acc).worker.sellWarehouseStorage(tab, body.items, body.fullSelectionConfirmed === true, fromRanchWindow);
    res.json({ ok: true, ...result });
});
app.post('/api/accounts/:id/buy', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    const { seedId, num } = (req.body ?? {});
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json({ message: await ctx.worker.buySeed(Number(seedId), Number(num)) });
});
app.post('/api/accounts/:id/sell', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    const { items } = (req.body ?? {});
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json({ message: await ctx.worker.sellSeeds(Array.isArray(items) ? items : []) });
});
app.post('/api/accounts/:id/lock', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    const { kind, ids } = (req.body ?? {});
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    if (kind !== 'plant' && kind !== 'sell') {
        res.status(400).json({ error: '无效的种子锁类型' });
        return;
    }
    res.json({ message: await ctx.worker.lockSeeds(kind, Array.isArray(ids) ? ids : []) });
});
app.get('/api/accounts/:id/mc-research-options', (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(ensureWorker(acc).worker.ranchResearchOptions());
});
/* ---- 1:1 牧场商店 / 牧场背包 / 幼崽出售与放养 / 仓库单项锁定 ---- */
app.get('/api/accounts/:id/mc-shop', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const page = Math.max(0, parseInt(req.query.page ?? '0', 10) || 0);
    const size = Math.max(1, Math.min(5000, parseInt(req.query.size ?? '5000', 10) || 5000));
    const worker = ensureWorker(acc).worker;
    if (req.query.kind === 'decor') {
        res.json(await worker.shopRanchDecor());
        return;
    }
    const animals = await worker.shopAnimals(page, size);
    if (req.query.kind === 'animal') {
        res.json(animals);
        return;
    }
    res.json({ ...animals, items: (await worker.shopRanchDecor()).items });
});
app.post('/api/accounts/:id/mc-buy', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const purchase = parseRanchShopPurchase(req.body);
    if (!purchase) {
        res.status(400).json({ error: '请先确认牧场商品、数量与报价' });
        return;
    }
    res.json(await ensureWorker(acc).worker.buyRanchShop(purchase));
});
app.get('/api/accounts/:id/mc-bag', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    const tab = req.query.tab;
    res.json(await ctx.worker.mcBagData(tab === 'cubs' || tab === 'mctools' ? tab : 'both', req.query.opening === '1'));
});
app.get('/api/accounts/:id/mc-bag/sale-options', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(await ensureWorker(acc).worker.cubSaleOptions(req.query.owned === '1', req.query.opening === '1'));
});
app.post('/api/accounts/:id/mc-bag/lock', async (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    if ((body.kind !== 'raise' && body.kind !== 'sell') || !Array.isArray(body.ids) ||
        body.ids.some((id) => !Number.isSafeInteger(id) || id <= 0 || id > 0x7fffffff)) {
        res.status(400).json({ error: '无效的幼崽锁定选择' });
        return;
    }
    const selected = new Set(body.ids);
    if (body.lockedIds !== undefined && (!Array.isArray(body.lockedIds) || body.lockedIds.some(id => !selected.has(id)))) {
        res.status(400).json({ error: '无效的幼崽锁定状态' });
        return;
    }
    if (body.rowLocks !== undefined && (!Array.isArray(body.rowLocks) || body.rowLocks.length !== body.ids.length ||
        body.rowLocks.some(value => typeof value !== 'boolean') || body.lockedIds !== undefined)) {
        res.status(400).json({ error: '无效的幼崽行锁状态' });
        return;
    }
    const displayedLocks = body.rowLocks ?? (body.lockedIds === undefined ? undefined : new Set(body.lockedIds));
    res.json(await ensureWorker(acc).worker.updateCubLocks(body.kind, body.ids, undefined, displayedLocks));
});
app.post('/api/accounts/:id/mc-sell-cub', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const fromWindow = body.fromRanchWindow === true;
    if (body.items !== undefined && (!Array.isArray(body.items) || body.items.some((item) => !item || !Number.isSafeInteger(item.id) || item.id <= 0 || !Number.isSafeInteger(item.num) ||
        (fromWindow ? (item.num | 0) !== item.num : item.num <= 0)))) {
        res.status(400).json({ error: '无效的幼崽出售选择' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(await ctx.worker.sellCubBagSelection(body.items ?? [], body.saleAll === true, fromWindow));
});
app.post('/api/accounts/:id/mc-raise-cub', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const cId = Number(body.cId ?? 0);
    const num = Number(body.num ?? 1);
    if (!Number.isSafeInteger(cId) || cId <= 0 || !Number.isSafeInteger(num) || num <= 0) {
        res.status(400).json({ error: '无效的幼崽放养数量或编号' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json({ message: await ctx.worker.raiseMcCub(cId, num) });
});
app.post('/api/accounts/:id/storage/lock', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const tab = body.tab ?? 'crop';
    if (body.items !== undefined) {
        if ((tab !== 'crop' && tab !== 'fish' && tab !== 'product') || !Array.isArray(body.items) || body.items.some((item) => !item || !Number.isSafeInteger(item.id) || item.id <= 0 || (item.buyway !== undefined && item.buyway !== 1) ||
            (item.occurrence !== undefined && ((tab !== 'fish' && tab !== 'crop') || !Number.isSafeInteger(item.occurrence) || item.occurrence < 0)) ||
            (tab === 'product' && item.ranchRow !== undefined && typeof item.ranchRow !== 'string') ||
            (tab === 'product' && item.displayLocked !== undefined && typeof item.displayLocked !== 'boolean'))) {
            res.status(400).json({ error: '无效的仓库选择' });
            return;
        }
        res.json(await ensureWorker(acc).worker.toggleStorageSelectionChanges(tab, body.items));
        return;
    }
    const itemId = Number(body.itemId ?? 0);
    if (!Number.isSafeInteger(itemId) || itemId <= 0 || typeof body.lock !== 'boolean') {
        res.status(400).json({ error: '无效的库存锁定请求' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json({ message: await ctx.worker.toggleStorageLock(tab, itemId, body.lock) });
});
app.post('/api/accounts/:id/action', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    const body = (req.body ?? {});
    const label = String(body.label ?? '');
    const channel = body.channel ?? 'farm';
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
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
    }
    catch (e) {
        res.json({ current: CURRENT_VERSION, remote: null, newer: false, message: `更新检查失败: ${e}`, faq: 'http://www.qqhelper.net/faq.html', bbs: 'http://bbs.qqhelper.net' });
    }
});
app.post('/api/accounts/:id/system', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    const { action, seconds, on } = (req.body ?? {});
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    if (action === 'clearStats')
        ctx.worker.clearYesterdayStats();
    else if (action === 'rest')
        ctx.worker.restNow(seconds ?? 300);
    else if (action === 'monitor')
        ctx.worker.monitor(on ?? ctx.worker.status.state !== 'monitoring');
    else
        ctx.worker.userAction(action, 'system');
    res.json({ ok: true, status: ctx.worker.snapshot() });
});
const whiteListActions = new Map([
    ['加入白名单', true],
    ['从白名单去除', false],
]);
function readFriendsLists(accountId) {
    return loadOptions(accountId, 'friends', EMPTY_FRIEND_LISTS);
}
app.get('/api/accounts/:id/friends', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const lists = readFriendsLists(id);
    const acc = getAccountById(id);
    let chat = [];
    let friends = [];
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
            }
            else {
                const num = (v) => { const n = Number(v); return Number.isFinite(n) ? n : 0; };
                const farmRoster = farmFriends.ok ? parseFarmFriendRoster(farmFriends.data, ctx.session.uId, ctx.session.qq) : [];
                const farmRows = new Map(farmRoster.map((friend, i) => [friend.uid, { friend, position: i + 1 }]));
                const joined = new Map();
                // A QQ may belong to multiple pasture UIDs. Only a unique QQ can bridge different UIDs.
                const ranchKeyByQq = new Map();
                for (const reply of [ranchFriends, farmFriends]) {
                    if (!reply.ok || !Array.isArray(reply.data))
                        continue;
                    for (const row of reply.data) {
                        if (!row || typeof row !== 'object')
                            continue;
                        const rec = row;
                        const ranch = reply === ranchFriends ? parseRanchFriendRow(rec, ctx.session.uId) : undefined;
                        if (reply === ranchFriends && !ranch)
                            continue;
                        const exactQq = ranch ? ranch.exactQq ?? (ranch.qq ? String(ranch.qq) : undefined) : farmFriendId(rec.uin);
                        const numericQq = Number(exactQq);
                        const qq = exactQq ? (Number.isSafeInteger(numericQq) ? numericQq : exactQq) : 0;
                        const uid = ranch?.uid ?? farmFriendId(rec.uId);
                        const farmRow = reply === farmFriends && uid ? farmRows.get(uid) : undefined;
                        if (uid === ctx.session.uId)
                            continue;
                        if (!ranch && (!(exactQq || uid) || (!farmRow && exactQq === ctx.session.qq)))
                            continue;
                        const ranchKey = `ranch:${uid}`;
                        let key = exactQq ? `qq:${exactQq}` : `uid:${uid}`;
                        if (ranch) {
                            if (joined.has(ranchKey))
                                continue;
                            key = ranchKey;
                            if (exactQq)
                                ranchKeyByQq.set(exactQq, ranchKeyByQq.has(exactQq) ? null : ranchKey);
                        }
                        else {
                            const matchingUid = joined.get(ranchKey);
                            if (matchingUid && (!qq || !matchingUid.qq || String(matchingUid.qq) === exactQq))
                                key = ranchKey;
                            else if (exactQq)
                                key = ranchKeyByQq.get(exactQq) ?? key;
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
            if (!expired)
                chat = ctx.worker.friendChat.snapshot().rows;
        }
    }
    res.json({ lists, friends, chat });
});
app.get('/api/accounts/:id/friend-chat', (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ message: '未找到账号' });
        return;
    }
    res.json(ensureWorker(acc).worker.friendChat.snapshot());
});
app.post('/api/accounts/:id/friend-chat', (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ message: '未找到账号' });
        return;
    }
    const ctx = ensureWorker(acc);
    if (!ctx.session.loggedIn) {
        res.status(401).json({ message: '请登录农场后打开互加好友' });
        return;
    }
    const action = ['open', 'hide', 'receive', 'automatic', 'send', 'clear'].find((key) => key === req.body?.action);
    if (!action) {
        res.status(400).json({ message: '未知的互加好友操作' });
        return;
    }
    const message = ctx.worker.friendChat.act(action, req.body?.enabled);
    res.json({ ok: message === undefined, message, chat: ctx.worker.friendChat.snapshot() });
});
app.post('/api/accounts/:id/friends', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const { lists } = (req.body ?? {});
    saveOptions(id, 'friends', lists ?? EMPTY_FRIEND_LISTS);
    const label = req.body?.['label'];
    if (label)
        workers.get(id)?.worker.userAction(label, 'farm');
    res.json({ ok: true });
});
/* ---- 好友农场/牧场查看与手动操作 ---- */
app.get('/api/accounts/:id/friend-inspect', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const uid = farmFriendId(typeof req.query.uid === 'string' ? req.query.uid.trim() : undefined);
    const qq = String(req.query.qq ?? uid).trim();
    if (!uid) {
        res.status(400).json({ ok: false, message: '缺少好友 uid' });
        return;
    }
    const ctx = ensureWorker(acc);
    const ranchUid = req.query.ranchUid === undefined ? uid : farmFriendId(req.query.ranchUid);
    if (!ranchUid) {
        res.status(400).json({ ok: false, message: '牧场好友 uid 无效' });
        return;
    }
    res.json(await ctx.worker.inspectFriend(uid, qq, ranchUid, req.query.ranchOpening === '1'));
});
app.post('/api/accounts/:id/friend-action', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const uid = farmFriendId(typeof body.uid === 'string' ? body.uid.trim() : body.uid);
    const qq = String(body.qq ?? uid).trim();
    const kind = String(body.kind ?? '').trim();
    if (!uid || !kind) {
        res.status(400).json({ ok: false, message: '缺少好友 uid 或操作类型' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(await ctx.worker.executeFriendAction(uid, qq, kind, Number(body.target ?? 0)));
});
/* ---- 时光小院（TimeYard）状态同步与交互 ---- */
app.get('/api/accounts/:id/timeyard', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(await ctx.worker.getTimeYardData());
});
app.post('/api/accounts/:id/timeyard/action', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const ctx = ensureWorker(acc);
    res.json(await ctx.worker.executeTimeYardAction(String(body.action ?? ''), body));
});
/* ---- 原生业务子系统（矿山/魔法池扩展/灵宝/家族科技神兽/限时活动/仓库批锁/牧场家族/老农梦境/精灵扩展） ---- */
const NATIVE_MODULES = new Set([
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
    'activities',
    'storage_lock',
    'jieqi',
    'farm_ext',
    'ranch_family',
    'ranch_ext',
    'dreamland',
    'sprite_ext',
]);
app.get('/api/accounts/:id/native/mp_gem_yanling/panel', (req, res) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(ensureWorker(acc).worker.getGemPanel());
});
app.get('/api/accounts/:id/native/mp_gem_yanling/types', (req, res) => {
    const acc = getAccountById(parseInt(req.params.id, 10));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(ensureWorker(acc).worker.getGemPanelTypes());
});
app.get('/api/accounts/:id/native/:module', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const mod = String(req.params.module ?? '');
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    if (!NATIVE_MODULES.has(mod)) {
        res.status(400).json({ error: 'unknown native module' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(await ctx.worker.getNativeModule(mod));
});
app.post('/api/accounts/:id/native/:module/action', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const mod = String(req.params.module ?? '');
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    if (!NATIVE_MODULES.has(mod)) {
        res.status(400).json({ error: 'unknown native module' });
        return;
    }
    const body = (req.body ?? {});
    const ctx = ensureWorker(acc);
    const result = await ctx.worker.runNativeModuleAction(mod, String(body.action ?? 'run'), body.payload ?? {});
    const gemControl = mod === 'mp_gem_yanling' && String(body.action).startsWith('gem_');
    const separateRead = body.refreshSeparately === true && ((mod === 'deepsea' && ['skill_install', 'skill_levelup', 'skill_compose'].includes(String(body.action))) ||
        (mod === 'mp_equip' && ['guard_equip', 'guard_equip_one', 'guard_unequip_one', 'guard_unequip_hero', 'guard_unequip_all'].includes(String(body.action))));
    const snapshot = mod !== 'storage_lock' && !gemControl && !separateRead ? await ctx.worker.getNativeModule(mod) : null;
    res.json({ result, snapshot, status: ctx.worker.snapshot() });
});
app.get('/api/accounts/:id/dragon-gate/help', (req, res) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    res.json(ensureWorker(acc).worker.getDragonGateHelp());
});
app.get('/api/accounts/:id/zxz', async (req, res) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const view = req.query.view ?? 'teams';
    if (!isZxzPanelView(view)) {
        res.status(400).json({ error: '未知诛仙阵面板' });
        return;
    }
    res.json(await ensureWorker(acc).worker.getZxzPanel(view));
});
app.get('/api/accounts/:id/zxz/teams/:team', async (req, res) => {
    const acc = getAccountById(Number(req.params.id));
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const team = Number(req.params.team);
    const part = req.query.part ?? 'heroes';
    if (![1, 2, 3].includes(team) || (part !== 'heroes' && part !== 'outfit')) {
        res.status(400).json({ error: '未知诛仙阵队伍或配置项' });
        return;
    }
    res.json(await ensureWorker(acc).worker.getZxzTeamConfig(team, part === 'outfit', req.query.onlyEquip === '1'));
});
/* ---- 互动活动中心（农场活动 75 项 + 牧场活动 37 项独立管理与执行） ---- */
app.get('/api/accounts/:id/activities', (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const ctx = ensureWorker(acc);
    res.json(ctx.worker.getActivitiesSnapshot());
});
app.post('/api/accounts/:id/activities/run', async (req, res) => {
    const id = parseInt(req.params.id, 10);
    const acc = getAccountById(id);
    if (!acc) {
        res.status(404).json({ error: 'no account' });
        return;
    }
    const body = (req.body ?? {});
    const domain = body.domain === 'farm' || body.domain === 'ranch' ? body.domain : 'all';
    const activityId = typeof body.activityId === 'string' && body.activityId ? body.activityId : undefined;
    const ctx = ensureWorker(acc);
    const result = await ctx.worker.runActivities(domain, activityId);
    const snapshot = ctx.worker.getActivitiesSnapshot();
    res.json({ result, snapshot, status: ctx.worker.snapshot() });
});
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
    const tiers = gamedata.farmPluginConfig('coupon_money_change')?.coupon_money_change;
    const plants = gamedata.farmPluginConfig('vip_plants')?.vip_plants;
    const tools = Array.isArray(plants?.tools) ? plants.tools : [];
    const toolChoices = (types) => tools.filter(tool => types.includes(tool.type))
        .map(tool => [tool.itemid, tool.name + ' V币:' + tool.price]);
    res.json({
        crops: gamedata.crops.map(({ id, name, seedLand }) => ({ id, name, isRed: seedLand })),
        choices: {
            money_coupon_change: [['', '关'], ...(Array.isArray(tiers) ? tiers.map(tier => [tier.id + ',' + tier.money + ',' + tier.coupon, tier.money + '->' + tier.desc]) : [])],
            garden_land_tool_id: [[-1, '随机颜色 V币:200'], [-2, '顺序使用 V币:200'], ...toolChoices([121])],
            garden_leaf_tool_id: [[-2, '顺序使用 V币:200'], ...toolChoices([124, 126])],
        },
    });
});
app.get('/api/gamedata/time-plugin/crops', (req, res) => {
    const name = String(req.query.q ?? '').trim();
    const items = name ? gamedata.crops.filter(crop => crop.name.includes(name)).slice(0, 20)
        .map(({ id, name }) => ({ id, name })) : [];
    res.json({ items });
});
app.get('/api/gamedata/land-plugin/crops', (req, res) => {
    const keyword = String(req.query.q ?? '');
    const items = keyword ? gamedata.crops.filter(crop => crop.name.includes(keyword))
        .map(crop => ({ id: crop.id, name: crop.name, isRed: Boolean(crop.seedLand) })) : [];
    res.json({ items });
});
app.get('/api/gamedata/list', (req, res) => {
    const kind = String(req.query.kind ?? 'crops');
    const q = String(req.query.q ?? '').trim().toLowerCase();
    const limit = Math.min(5000, Math.max(10, parseInt(String(req.query.limit ?? '120'), 10) || 120));
    if (kind === 'animals') {
        const house = req.query.house;
        const animals = house === 'wo' || house === 'pe'
            ? gamedata.animals.filter((animal) => animal.house === house && !animal.goldDiamond) : gamedata.animals;
        const filtered = animals
            .filter((a) => !q || a.name.toLowerCase().includes(q) || String(a.id).includes(q))
            .slice(0, limit)
            .map((a) => ({ id: a.id, name: a.name, level: a.level, extra: a.house === 'pe' ? '棚' : '窝' }));
        res.json({ kind: 'animals', total: animals.length, items: filtered });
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
    if (kind === 'fishes') {
        const fishes = gamedata.fishes().filter((fish) => fish.capacity > 0 && ((fish.stockVisible ?? fish.shopVisible) || fish.rare));
        const items = fishes.filter((fish) => !q || fish.name.toLowerCase().includes(q) || String(fish.id).includes(q))
            .slice(0, limit)
            .map((fish) => ({ id: fish.id, name: fish.name, level: fish.level,
            extra: fish.rare ? '稀有鱼苗' : fish.couponPrice > 0 ? `${fish.couponPrice} 点券` : `${fish.buyPrice} 金币` }));
        res.json({ kind, total: fishes.length, items });
        return;
    }
    const filtered = gamedata.crops
        .filter((c) => !q || c.name.toLowerCase().includes(q) || String(c.id).includes(q))
        .slice(0, limit)
        .map((c) => ({ id: c.id, name: c.name, level: c.level ?? 0, timeSeedMinimumBitmap: timePickedSeedMinimumBitmap(c),
        farmSeedMinimumBitmap: nativeSeedLandBitmap(c.seedLand ?? 0),
        extra: c.premium ? 'VIP/特殊' : `售价${c.sellPrice}` }));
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
        registerAccount(disk.qq, disk.account.nickname || disk.qq, disk.autoRun ? 1 : 0, encrypted, disk.account.uid, disk.account.headsrc);
    }
    // 2. 恢复所有独立账号运行时上下文
    for (const a of listAccounts()) {
        const ctx = ensureWorker(a);
        void ctx.session.syncServerTime();
        const g = loadAllOptions(a.id);
        if (g.global.autoWorkAfterLogin && a.remember && ctx.session.hasCredentials()) {
            ctx.worker.enableWarehouseStartup();
            ctx.worker.start();
        }
    }
    const retryEmpty = setInterval(() => {
        if (!gamedata.crops.length || !gamedata.animals.length)
            void gamedata.refresh();
        else
            clearInterval(retryEmpty);
    }, 60_000);
    setInterval(() => { void gamedata.refresh(); }, 30 * 60_000);
});
