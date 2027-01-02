/**
 * WP-C 原生牧场统一门面（ranch_ext / ranch_family / dreamland / sprite_ext）
 * 严格遵循 nativeContracts.ts 冻结签名，零外挂插件依赖，严守 INV-1（共享活动防重）与 INV-6（表演场仓库锁）。
 */
import type { RanchOptions } from '../../config.js';
import type { GameData } from '../../qq/gamedata.js';
import type {
  AtlasExchangeInput,
  Choice,
  GoldCardMatureInput,
  NativeModuleSnapshot,
  NativeWorkResult,
  RanchFamilyFields,
  RanchGroup,
  RanchNativeAction,
  RanchNativeExports,
  RanchWorkContext,
  RunReason,
} from '../nativeContracts.js';
import {
  fetchDreamlandSnapshot,
  runDreamlandActivities,
  runDreamlandArena,
  runDreamlandDailyGifts,
  runDreamlandForgeAndCamp,
  runDreamlandStudy,
  runDreamlandUpgrade,
} from './dreamland.js';
import {
  exchangeRanchAtlasBook,
  fetchRanchAtlasBook,
  fetchRanchEnhancedSnapshot,
  JINGZUAN_EXCHANGE_TYPES,
  runBirdFriendHelp,
  runFriendProduceHelp,
  runGoldCardInstantMature,
  runHallFriendHelp,
  runRanchAquaEnhanced,
  runRanchFriendInteractions,
  type RanchAtlasBookState,
  type RanchEnhancedContext,
  type RanchEnhancementsConfig,
} from './ranchEnhanced.js';
import {
  fetchRanchFamilySnapshot,
  MONTH_WELFARE_ITEMS,
  runRanchFamilyCompanionSuite,
  runRanchFamilyOpenFudai,
  runRanchFamilyShop,
  runRanchFamilySign,
  runRanchFamilySponsorAndDaily,
  runRanchFamilyTasks,
  sellPerformWarehouseItems,
  SPRITE_SHOP_ITEMS,
  type RanchFamilyContext,
  type RanchFamilyRulesConfig,
} from './ranchFamily.js';
import {
  fetchSpriteSuiteSnapshot,
  runSpriteFamilyBattle,
  runSpriteGardenGoldTree,
  runSpriteLordAndMatch,
  runSpriteNurtureAndShop,
  runSpritePerformManage,
  runSpritePerformPk,
  runSpriteSecretBox,
  type SpriteSuiteContext,
} from './spriteSuite.js';

type ExtendedRanchOptions = Readonly<RanchOptions> & {
  ranchFamilyRules?: RanchFamilyRulesConfig;
  ranchEnhancements?: RanchEnhancementsConfig;
};

const COLUMNS: Record<RanchGroup, [string, string, string, string]> = {
  ranch_ext: ['牧场增强', '状态指标', '执行范围', '状态'],
  ranch_family: ['家族任务/商店', '进度/费用', '奖励说明', '状态'],
  dreamland: ['梦境板块', '当前等级/数量', '覆盖范围', '状态'],
  sprite_ext: ['精灵板块', '关键指标', '执行范围', '状态'],
};

const atlasBookCache = new Map<number, { updatedAt: number; state: RanchAtlasBookState }>();

function num(v: unknown, def = 0): number {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
}

function beijingHour(nowSeconds: number): number {
  return new Date((nowSeconds + 8 * 3600) * 1000).getUTCHours();
}

function toModuleContext(ctx: RanchWorkContext): RanchEnhancedContext & RanchFamilyContext & SpriteSuiteContext {
  const opts = ctx.options as ExtendedRanchOptions;
  return {
    accountId: ctx.accountId,
    qq: ctx.qq,
    uId: ctx.uid,
    cgi: ctx.cgi,
    gamedata: ctx.gamedata,
    ranch: ctx.options,
    claims: ctx.claims,
    ranchFamilyRules: opts.ranchFamilyRules,
    ranchEnhancements: opts.ranchEnhancements,
    warehouseSellKeep: opts.ranchEnhancements?.warehouseSellKeep ?? 0,
    nowSec: () => ctx.nowSeconds(),
    log: (channel, text) => ctx.log(channel, text),
    noteAction: () => {},
    onAuthExpired: (reason) => ctx.onAuthExpired(reason),
  };
}

/** 读取并缓存牧场图鉴面板详情（供前端 RanchBookPanel 与 atlas_refresh 共用） */
export async function readRanchAtlasBook(ctx: RanchWorkContext): Promise<RanchAtlasBookState> {
  const mctx = toModuleContext(ctx);
  const state = await fetchRanchAtlasBook(mctx);
  if (state.ok) {
    atlasBookCache.set(ctx.accountId, { updatedAt: Date.now(), state });
  }
  return state;
}

/** 查询牧场四大原生子系统快照（ranch_ext / ranch_family / dreamland / sprite_ext） */
export async function readRanchNative(ctx: RanchWorkContext, module: RanchGroup): Promise<NativeModuleSnapshot> {
  const mctx = toModuleContext(ctx);
  const updatedAt = Date.now();
  const columns = COLUMNS[module];

  if (module === 'ranch_ext') {
    const snap = await fetchRanchEnhancedSnapshot(mctx);
    const cachedBook = atlasBookCache.get(ctx.accountId)?.state;
    const rows = [...snap.rows];
    if (cachedBook && cachedBook.rows.length > 0) {
      for (const b of cachedBook.rows.slice(0, 20)) {
        rows.push({
          id: `atlas-${b.itemId}`,
          name: `图鉴 · ${b.name} (${b.chapterName})`,
          col1: b.maxStar ? '满星' : b.lit ? '已点亮' : '未点亮',
          col2: `收获 ${b.harvest} · 在养 ${b.inPasture} · 背包 ${b.bagCount}`,
          status: `绿${b.green}/蓝${b.blue}/红${b.red}`,
          action: {
            label: '兑1只',
            actionId: 'atlas_exchange',
            payload: { items: [{ itemId: b.itemId, count: 1 }], confirmed: true },
          },
        });
      }
    }
    return {
      ok: snap.ok,
      module,
      updatedAt,
      message: snap.message,
      metrics: snap.metrics,
      rows,
      columns,
    };
  }

  if (module === 'ranch_family') {
    const snap = await fetchRanchFamilySnapshot(mctx);
    return {
      ok: snap.ok,
      module,
      updatedAt,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns,
    };
  }

  if (module === 'dreamland') {
    const snap = await fetchDreamlandSnapshot(mctx);
    return {
      ok: snap.ok,
      module,
      updatedAt,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns,
    };
  }

  const snap = await fetchSpriteSuiteSnapshot(mctx);
  return {
    ok: snap.ok,
    module,
    updatedAt,
    message: snap.message,
    metrics: snap.metrics,
    rows: snap.rows,
    columns,
  };
}

/** 统一分发牧场四大子系统原生动作 */
export async function actRanchNative(
  ctx: RanchWorkContext,
  ...args: RanchNativeAction
): Promise<NativeWorkResult> {
  if (!ctx.active()) {
    return { ok: false, actions: 0, summary: '账号未处于有效工作状态' };
  }
  const [module, action, payload] = args;
  const mctx = toModuleContext(ctx);
  const p = (payload && typeof payload === 'object' ? payload : {}) as Record<string, unknown>;

  if (module === 'ranch_ext') {
    if (action === 'run') {
      const r1 = await runRanchAquaEnhanced(mctx);
      if (r1.authExpired) return { ok: false, actions: r1.actions, summary: r1.summary, authExpired: true };
      if (!ctx.active()) return { ok: true, actions: r1.actions, summary: r1.summary };
      const r2 = await runRanchFriendInteractions(mctx);
      return {
        ok: r1.ok && r2.ok,
        actions: r1.actions + r2.actions,
        summary: `养殖增强:${r1.summary}；好友互动:${r2.summary}`,
        authExpired: r2.authExpired,
      };
    }
    if (action === 'aqua') {
      const r = await runRanchAquaEnhanced(mctx);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'friends') {
      const r = await runRanchFriendInteractions(mctx);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'atlas_refresh') {
      const book = await readRanchAtlasBook(ctx);
      const summary = book.ok
        ? `图鉴已同步：共 ${book.rows.length} 项 · 绿${book.green}/蓝${book.blue}/红${book.red} · 黄金卡×${book.goldCardCount}`
        : (book.message || '图鉴同步失败');
      return { ok: book.ok, actions: 5, summary, authExpired: book.authExpired };
    }
    if (action === 'atlas_exchange') {
      const r = await exchangeRanchAtlasBook(mctx, p as Partial<AtlasExchangeInput>);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'gold_card_mature') {
      const r = await runGoldCardInstantMature(mctx, p as Partial<GoldCardMatureInput>);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'hall_friend_help') {
      const r = await runHallFriendHelp(mctx, typeof p.friendUid === 'string' ? p.friendUid : undefined);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'bird_friend_help') {
      const r = await runBirdFriendHelp(mctx, typeof p.friendUid === 'string' ? p.friendUid : undefined);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'friend_produce') {
      const r = await runFriendProduceHelp(mctx, typeof p.friendUid === 'string' ? p.friendUid : undefined);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    return { ok: false, actions: 0, summary: `未知牧场扩展动作: ${String(action)}` };
  }

  if (module === 'ranch_family') {
    if (action === 'sign') {
      const r = await runRanchFamilySign(mctx, { force: true });
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'task_claim') {
      const r = await runRanchFamilyTasks(mctx, num(p.id) || undefined);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'shop_buy') {
      const r = await runRanchFamilyShop(mctx, num(p.id) || undefined);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'open_fudai') {
      const r = await runRanchFamilyOpenFudai(mctx);
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'sponsor_and_daily') {
      const sellWarehouse = typeof p.sellWarehouse === 'boolean' ? p.sellWarehouse : undefined;
      const keep = typeof p.keep === 'number' ? p.keep : undefined;
      const r = await runRanchFamilySponsorAndDaily(mctx, { sellWarehouse, keep });
      return { ok: r.ok, actions: r.actions, summary: r.summary, authExpired: r.authExpired };
    }
    if (action === 'run') {
      let actions = 0;
      const notes: string[] = [];
      const r1 = await runRanchFamilySign(mctx);
      actions += r1.actions;
      if (r1.authExpired) return { ok: false, actions, summary: r1.summary, authExpired: true };
      notes.push(`签到:${r1.summary}`);
      if (!ctx.active()) return { ok: true, actions, summary: notes.join('；') };

      if (ctx.options.mcFamilyAutoTask) {
        const r2 = await runRanchFamilyTasks(mctx);
        actions += r2.actions;
        if (r2.authExpired) return { ok: false, actions, summary: r2.summary, authExpired: true };
        notes.push(`任务:${r2.summary}`);
      }
      if (!ctx.active()) return { ok: true, actions, summary: notes.join('；') };

      if (ctx.options.mcFamilyShopItems.trim()) {
        const r3 = await runRanchFamilyShop(mctx);
        actions += r3.actions;
        if (r3.authExpired) return { ok: false, actions, summary: r3.summary, authExpired: true };
        notes.push(`商店:${r3.summary}`);
      }
      if (!ctx.active()) return { ok: true, actions, summary: notes.join('；') };

      const r4 = await runRanchFamilyCompanionSuite(mctx);
      actions += r4.actions;
      if (r4.authExpired) return { ok: false, actions, summary: r4.summary, authExpired: true };
      notes.push(`联动:${r4.summary}`);
      return { ok: r4.ok, actions, summary: notes.join('；') };
    }
    return { ok: false, actions: 0, summary: `未知牧场家族动作: ${String(action)}` };
  }

  if (module === 'dreamland') {
    const runners: Array<[string, boolean, () => ReturnType<typeof runDreamlandDailyGifts>]> = [
      ['gift', ctx.options.dreamlandAutoGift, () => runDreamlandDailyGifts(mctx)],
      ['upgrade', ctx.options.dreamlandAutoUpgrade, () => runDreamlandUpgrade(mctx)],
      ['study', ctx.options.dreamlandAutoStudy, () => runDreamlandStudy(mctx)],
      ['forge', ctx.options.dreamlandAutoForge, () => runDreamlandForgeAndCamp(mctx)],
      ['arena', ctx.options.dreamlandAutoArena, () => runDreamlandArena(mctx)],
      ['activities', ctx.options.dreamlandAutoActivities, () => runDreamlandActivities(mctx)],
    ];
    if (action !== 'run' && !runners.some(([k]) => k === action)) {
      return { ok: false, actions: 0, summary: `未知老农梦境动作: ${String(action)}` };
    }
    let actions = 0;
    const notes: string[] = [];
    for (const [key, enabled, fn] of runners) {
      if (action !== key && !(action === 'run' && enabled)) continue;
      if (!ctx.active()) break;
      const r = await fn();
      actions += r.actions;
      if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
      notes.push(`${key}:${r.summary}`);
    }
    return { ok: true, actions, summary: notes.length ? notes.join('；') : '老农梦境无需执行项' };
  }

  // sprite_ext
  if (action === 'warehouse_sell') {
    const keep = typeof p.keep === 'number' ? p.keep : mctx.warehouseSellKeep ?? 0;
    const itemIds = Array.isArray(p.itemIds) ? p.itemIds.map((v) => num(v)).filter((n) => n > 0) : undefined;
    const sold = await sellPerformWarehouseItems({
      accountKey: ctx.accountId,
      cgi: ctx.cgi,
      uIdx: ctx.qq,
      keep,
      itemIds,
      onAuthExpired: ctx.onAuthExpired,
      log: (msg) => ctx.log('ranch', msg),
    });
    return { ok: sold.ok, actions: sold.actions, summary: sold.summary, authExpired: sold.authExpired };
  }

  const spriteRunners: Array<[string, boolean, () => ReturnType<typeof runSpriteGardenGoldTree>]> = [
    ['gold_tree', ctx.options.spriteGoldTree, () => runSpriteGardenGoldTree(mctx)],
    ['lord_gift', ctx.options.spriteLordDailyGift || ctx.options.spriteAutoDailyMatch, () => runSpriteLordAndMatch(mctx)],
    ['perform_home', ctx.options.spritePerformHome || ctx.options.spritePerformAway || ctx.options.spriteAutoSellWarehouse, () => runSpritePerformManage(mctx)],
    ['perform_pk', ctx.options.spritePerformAutoPk, () => runSpritePerformPk(mctx)],
    ['secret_box', ctx.options.spriteSecretBox, () => runSpriteSecretBox(mctx)],
    ['family_battle', ctx.options.spriteFamilyBattle, () => runSpriteFamilyBattle(mctx)],
    ['nurture_shop', ctx.options.spriteNurtureEnable || ctx.options.spriteShopEnable, () => runSpriteNurtureAndShop(mctx)],
  ];
  if (action !== 'run' && !spriteRunners.some(([k]) => k === action)) {
    return { ok: false, actions: 0, summary: `未知精灵扩展动作: ${String(action)}` };
  }
  let actions = 0;
  const notes: string[] = [];
  for (const [key, enabled, fn] of spriteRunners) {
    if (action !== key && !(action === 'run' && enabled)) continue;
    if (!ctx.active()) break;
    const r = await fn();
    actions += r.actions;
    if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
    notes.push(`${key}:${r.summary}`);
  }
  return { ok: true, actions, summary: notes.length ? notes.join('；') : '精灵扩展无需执行项' };
}

/** 供后台调度器调用的牧场单轨轮询入口（ranch_ext -> ranch_family -> dreamland -> sprite_ext） */
export async function runRanchNativeRound(ctx: RanchWorkContext, reason: RunReason): Promise<NativeWorkResult> {
  if (!ctx.active()) {
    return { ok: true, actions: 0, summary: '账号未激活，跳过牧场扩展巡检' };
  }
  const opts = ctx.options as ExtendedRanchOptions;
  let actions = 0;
  const notes: string[] = [];

  const extAquaEnabled = Boolean(
    opts.mcAutoBookExchange
    || opts.mcAutoGoldCard
    || opts.mcAutoLuckyBag
    || opts.mcJingzuanExchangeTypes.trim()
    || opts.mcAutoUsePropIds.trim(),
  );
  const extFriendsEnabled = Boolean(
    opts.mcHallFriendHelp
    || opts.mcStealHelpProduce
    || opts.ranchEnhancements?.birdFriendHelp
    || opts.ranchEnhancements?.friendProduceHelp,
  );
  if (extAquaEnabled && ctx.active()) {
    const r = await actRanchNative(ctx, 'ranch_ext', 'aqua', {});
    actions += r.actions;
    if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
    notes.push(`牧场养殖:${r.summary}`);
  }
  if (extFriendsEnabled && ctx.active()) {
    const r = await actRanchNative(ctx, 'ranch_ext', 'friends', {});
    actions += r.actions;
    if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
    notes.push(`牧场好友:${r.summary}`);
  }

  const familyHours = opts.ranchFamilyRules?.hours ?? [];
  const familyHourAllowed = reason === 'manual' || familyHours.length === 0 || familyHours.includes(beijingHour(ctx.nowSeconds()));
  if (opts.mcFamilyEnable && familyHourAllowed && ctx.active()) {
    const r = await actRanchNative(ctx, 'ranch_family', 'run', {});
    actions += r.actions;
    if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
    notes.push(`牧场家族:${r.summary}`);
  }

  if (opts.dreamlandEnable && ctx.active()) {
    const r = await actRanchNative(ctx, 'dreamland', 'run', {});
    actions += r.actions;
    if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
    notes.push(`老农梦境:${r.summary}`);
  }

  const spriteEnabled = Boolean(
    opts.spriteGoldTree
    || opts.spriteLordDailyGift
    || opts.spriteAutoDailyMatch
    || opts.spritePerformHome
    || opts.spritePerformAway
    || opts.spritePerformAutoPk
    || opts.spriteSecretBox
    || opts.spriteFamilyBattle
    || opts.spriteNurtureEnable
    || opts.spriteShopEnable
    || opts.spriteAutoSellWarehouse,
  );
  if (spriteEnabled && ctx.active()) {
    const r = await actRanchNative(ctx, 'sprite_ext', 'run', {});
    actions += r.actions;
    if (r.authExpired) return { ok: false, actions, summary: r.summary, authExpired: true };
    notes.push(`精灵扩展:${r.summary}`);
  }

  return {
    ok: true,
    actions,
    summary: notes.length ? notes.join(' | ') : '牧场原生扩展无启用项',
  };
}

const SIGN_MODE_CHOICES: Choice[] = [
  { id: 0, name: '关闭' },
  { id: 1, name: '普通签到' },
  { id: 2, name: '粮票签到' },
];

const LUCKY_BAG_CHOICES: Choice[] = [
  { id: 350, name: '简单福袋' },
  { id: 351, name: '一般福袋' },
  { id: 352, name: '挑战福袋' },
  { id: 353, name: '随机福袋' },
];

const RELEASE_SPRITE_CHOICES: Choice[] = [
  { id: 9010, name: 'C 品质' },
  { id: 9009, name: 'B 品质' },
  { id: 9008, name: 'A 品质' },
  { id: 9007, name: 'A+ 品质' },
  { id: 9006, name: 'S 品质' },
  { id: 9005, name: 'S+ 品质' },
  { id: 0, name: '售出放生奖励灵果' },
];

const JINGZUAN_CHOICES: Choice[] = Object.entries(JINGZUAN_EXCHANGE_TYPES).map(([id, name]) => ({
  id: Number(id),
  name,
}));

const SPRITE_SHOP_CHOICES: Choice[] = SPRITE_SHOP_ITEMS.map((item) => ({
  id: item.value,
  name: item.label,
}));

const MONTH_WELFARE_CHOICES: Choice[] = MONTH_WELFARE_ITEMS.map((item) => ({
  id: item.value,
  name: item.label,
}));

/**
 * 返回冻结原生牧场家族配置字段（供 GET /api/gamedata/ranch-family/fields 使用）。
 * 所有 key 仅使用冻结的 mcFamily* / ranchFamilyRules.* / sprite* 命名，零插件 ID。
 */
export function ranchFamilyFields(gamedata: GameData): RanchFamilyFields {
  const spriteChoices: Choice[] = (gamedata?.animals ?? [])
    .filter((a) => a.goldDiamond)
    .slice(0, 32)
    .map((a) => ({ id: a.id, name: a.name }));

  const fields: RanchFamilyFields['fields'] = [
    { key: 'mcFamilyEnable', label: '启用牧场家族自动托管', kind: 'boolean' },
    { key: 'ranchFamilyRules.hours', label: '执行时段（北京时间整点 0–23）', kind: 'multi', options: Array.from({ length: 24 }, (_, h) => ({ id: h, name: `${h} 点` })) },
    { key: 'mcFamilySignMode', label: '牧场家族签到方式', kind: 'choice', options: SIGN_MODE_CHOICES },
    { key: 'mcFamilyAutoTask', label: '自动领取牧场家族任务奖励', kind: 'boolean' },
    { key: 'mcFamilyShopItems', label: '牧场家族商店按名称兑换（逗号分隔，保序）', kind: 'text' },
    { key: 'ranchFamilyRules.openLuckyBagIds', label: '自动开启牧场福袋', kind: 'multi', options: LUCKY_BAG_CHOICES },
    { key: 'mcFamilySponsorBox', label: '自动收取表演场赞助箱', kind: 'boolean' },
    { key: 'mcFamilyDailyMission', label: '自动领取表演场每日任务与活跃点奖励', kind: 'boolean' },
    { key: 'mcFamilyBaokuFree', label: '精灵宝库每日免费单抽', kind: 'boolean' },
    { key: 'mcFamilyQihuanFree', label: '奇幻商店每日免费单抽', kind: 'boolean' },
    { key: 'mcFamilySpriteShopIds', label: '精灵商店兑换商品（按序）', kind: 'multi', options: SPRITE_SHOP_CHOICES },
    { key: 'mcFamilyMonthTaskDraw', label: '自动领取月度福利任务奖励', kind: 'boolean' },
    { key: 'mcFamilyMonthTaskExcIds', label: '自动兑换月度福利积分奖励（按序）', kind: 'multi', options: MONTH_WELFARE_CHOICES },
    { key: 'mcFamilyShiguangEnable', label: '联动收获时光任务与领奖（共享防重）', kind: 'boolean' },
    { key: 'mcFamilyShiguangExcIds', label: '收获时光商店兑换序号（逗号分隔）', kind: 'text' },
    { key: 'mcFamilySpriteBattleEnable', label: '自动完成精灵竞技排位赛', kind: 'boolean' },
    { key: 'ranchFamilyRules.releaseSpriteIds', label: '放生低品质精灵档位', kind: 'multi', options: RELEASE_SPRITE_CHOICES },
    { key: 'ranchFamilyRules.homeSpriteIds', label: '指定花园/留家任务精灵', kind: 'multi', options: spriteChoices },
    { key: 'ranchFamilyRules.awaySpriteIds', label: '指定表演场外派精灵', kind: 'multi', options: spriteChoices },
    { key: 'ranchFamilyRules.actions.goldTree', label: '联动处理精灵花园金钻树', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.lordGift', label: '联动领取御灵领主每日礼（共享防重）', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.dailyGift', label: '联动领取表演场每日活跃礼', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.feed', label: '自动完成投喂罐头任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.levelUp', label: '自动完成精灵升级任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.train', label: '自动完成精灵训练任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.play', label: '自动完成精灵玩耍任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.culture', label: '自动完成精灵培训任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.upgradeAbility', label: '自动完成精灵能力提升任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.familyTasks', label: '自动完成家族联动任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.league', label: '自动完成精灵联赛任务', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.rankMatch', label: '自动挑战排位赛对手', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.rankRewards', label: '自动领取排位赛阶段奖励', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.familyBattle', label: '自动报名参与精灵家族战', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.battleReward', label: '自动领取精灵家族战战利品', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.battleLike', label: '排位赛荣耀殿堂自动点赞', kind: 'boolean' },
    { key: 'spriteGoldTree', label: '精灵花园金钻树收取', kind: 'boolean' },
    { key: 'spriteGoldTreeUpgrade', label: '精灵花园金钻树升级', kind: 'boolean' },
    { key: 'spriteAutoSchool', label: '精灵学堂自动进修', kind: 'boolean' },
    { key: 'spriteAutoDailyMatch', label: '精灵每日三赛场自动参赛', kind: 'boolean' },
    { key: 'spriteLordDailyGift', label: '御灵领主每日与等级礼（共享防重）', kind: 'boolean' },
    { key: 'spritePerformHome', label: '表演场留家派遣', kind: 'boolean' },
    { key: 'spritePerformAway', label: '表演场外派派遣', kind: 'boolean' },
    { key: 'spriteAutoSellWarehouse', label: '自动售出表演场富余道具（账号锁保护）', kind: 'boolean' },
    { key: 'spriteFamilyBattle', label: '精灵家族战托管', kind: 'boolean' },
  ];

  void JINGZUAN_CHOICES;
  return { fields };
}

// 编译期契约一致性校验，确保导出与 nativeContracts.ts 完全匹配
export const ranchNativeModule: RanchNativeExports = {
  runRanchNativeRound,
  readRanchNative,
  actRanchNative,
  ranchFamilyFields,
};
