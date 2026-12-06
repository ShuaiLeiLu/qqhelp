/**
 * 单账号隔离工作器（参考鲨鱼 Next AccountActor 隔离语义）：
 *   - 状态机：空闲 / 工作中 / 休息中 / 监控中 / 罢工
 *   - 单账号定时循环完全独立，支持热更新授权凭据（applyAuth），不影响其余账号
 *   - 任一 CGI 检测到 authExpired 时，仅停本账号并触发 onAuthExpired 回调推送 SSE 事件
 */
import { LogHub, type LogLine } from '../log.js';
import { CgiClient } from '../qq/cgi.js';
import { QqSession } from '../qq/session.js';
import type { SharkAuthData } from '../qq/authStore.js';
import { GameData } from '../qq/gamedata.js';
import { CROP_NAMES } from '../cropNames.js';
import type { FarmOptions, RanchOptions, GlobalOptions } from '../config.js';
import { FarmEngine } from './farmEngine.js';
import { RanchEngine } from './ranchEngine.js';
import {
  executeNativeModuleAction,
  fetchNativeModuleSnapshot,
  runEnabledNativeSubsystems,
  type NativeActionResult,
  type NativeModuleId,
  type NativeModuleSnapshot,
} from './nativeSubsystems.js';
import {
  resolveSharkConfig,
  runSharkPlugin,
  type SharkAccountConfig,
  type SharkRunResult,
} from '../shark/engine.js';

/** 解析普通农地（bitmap / bitmap2 / vip）与时光农地（bitmap 2^n 位掩码）土地颜色与等级 */
function resolveFarmLandMeta(l: Record<string, unknown>, isTimeLand = false): {
  bitmap: number;
  bitmap2: number;
  landTier: number;
  landLabel: string;
  landColor: string;
} {
  const n = (v: unknown) => { const x = Number(v); return Number.isFinite(x) ? x : 0; };
  const bitmap = n(l.bitmap);
  const bitmap2 = n(l.bitmap2);
  const isVip = n(l.vip ?? l.isVip) > 0;

  if (isTimeLand) {
    // 现网实测：时光农场 bitmap 为 2^n 位掩码（0=普通, 1=1级, 2=2级, 4=3级, 8=4级）
    const bm = bitmap;
    if ((bm & 8) !== 0) return { bitmap, bitmap2, landTier: 4, landLabel: '4级时光地', landColor: 'gold' };
    if ((bm & 4) !== 0) return { bitmap, bitmap2, landTier: 3, landLabel: '3级时光地', landColor: 'purple' };
    if ((bm & 2) !== 0) return { bitmap, bitmap2, landTier: 2, landLabel: '2级时光地', landColor: 'blue' };
    if ((bm & 1) !== 0) return { bitmap, bitmap2, landTier: 1, landLabel: '1级时光地', landColor: 'red' };
    return { bitmap, bitmap2, landTier: 0, landLabel: '普通时光地', landColor: 'yellow' };
  }

  // 现网实测：普通农地 bitmap/bitmap2 为 2^n 位掩码（0黄/1红/2黑/4金/8紫晶/16蓝晶/32黑晶）
  if (isVip) return { bitmap, bitmap2, landTier: 7, landLabel: 'VIP土地', landColor: 'vip' };
  const bm = bitmap2 || bitmap;
  if ((bm & 32) !== 0) return { bitmap, bitmap2, landTier: 6, landLabel: '黑晶土地', landColor: 'blackgold' };
  if ((bm & 16) !== 0) return { bitmap, bitmap2, landTier: 5, landLabel: '蓝晶土地', landColor: 'blue' };
  if ((bm & 8) !== 0) return { bitmap, bitmap2, landTier: 4, landLabel: '紫晶土地', landColor: 'purple' };
  if ((bm & 4) !== 0) return { bitmap, bitmap2, landTier: 3, landLabel: '金土地', landColor: 'gold' };
  if ((bm & 2) !== 0) return { bitmap, bitmap2, landTier: 2, landLabel: '黑土地', landColor: 'black' };
  if ((bm & 1) !== 0) return { bitmap, bitmap2, landTier: 1, landLabel: '红土地', landColor: 'red' };
  return { bitmap, bitmap2, landTier: 0, landLabel: '普通黄土', landColor: 'yellow' };
}

/** QQ 农场/牧场经验换算等级：exp = 100 * lv * (lv + 1) */
function expToLevel(exp: number): number {
  if (!Number.isFinite(exp) || exp <= 0) return 0;
  return Math.floor((Math.sqrt(1 + (4 * exp) / 100) - 1) / 2);
}

export type WorkerState = 'idle' | 'working' | 'resting' | 'monitoring' | 'striking';

export interface AccountStatus {
  accountId: number;
  qq: string;
  nickname: string;
  state: WorkerState;
  stateText: string;
  loggedIn: boolean;
  authExpired: boolean;
  authMode: 'oauth' | 'legacy' | 'none';
  serverTime: number;
  lastAction: string;
  opCount: number;
  onlineSince: number | null;
  shutdownIn: number | null;
  farm: FarmSnapshot;
  ranch: RanchSnapshot;
}

export interface LandSnapshot {
  landId: number;
  seedName: string;
  state: string;
  ripeIn: number | null;
  level?: number;
  season?: string;
  bitmap?: number;
  bitmap2?: number;
  landTier?: number;
  landLabel?: string;
  landColor?: string;
}

export interface FarmSnapshot {
  lands: LandSnapshot[];
  timeLands: LandSnapshot[];
  fish: {
    level: number;
    pearl: number;
    musselLevel: number;
    musselState: string;
    list: Array<{ slot: number; fid: number; name: string; stage: string; ripeIn: number | null }>;
  };
  hive: {
    level: number;
    honey: number;
    fwj: number;
    freeCD: number;
    status: string;
    bees: Array<{ id: number; lv: number }>;
  };
  wish: { level: number; grow: number; costStar: number };
  work: { level: number; cdTool: number; freeCd: number; recipeCount: number };
  orders: Array<{ idx: number; level: number; status: string; needs: string; reward: string }>;
  essence: {
    num: number;
    boxes: Array<{ box: number; cid: number; name: string; state: string }>;
    compose: Array<{ cid: number; name: string; price: number }>;
  };
  xiaotan: {
    level: number;
    npcLevel: number;
    shelves: Array<{ idx: number; name: string; num: number; price: number; status: string }>;
  };
  magicPool: {
    altarLevel: number;
    towerLayer: number;
    maxTowerLayer: number;
    lands: Array<{ landId: number; level: number; cropName: string; state: string }>;
  };
  deepSea: {
    level: number;
    coin: number;
    oil: number;
    submarines: Array<{ index: number; level: number; high: number; status: string }>;
    orders: Array<{ idx: number; coin: number; exp: number; status: string }>;
  };
  todayExp: number; todayMoney: number; todayCoupon: number;
  level: number; userName: string;
  dogFood: number; dog: string;
}
export interface RanchSnapshot {
  animals: Array<{ sId: number; name: string; house: string; level: number; state: string }>;
  research: Array<{ slot: string; house: 'wo' | 'pe'; animalName: string; state: string }>;
  highAnimals: Array<{ aid: number; name: string; stars: number; status: string }>;
  birds: Array<{ id: number; name: string; lv: number; rank: number; status: string }>;
  sprites: Array<{ id: number; name: string; lv: number; star: number; mood: number; close: number; playTime: number }>;
  friends: Array<{ qq?: number; uid?: number; nick: string; level: number; rushIn: number | null }>;
  grass: number; money: number;
  level: number; userName: string;
  wage: number;
  hunter: string;
  progress: string;
}

const STATE_TEXT: Record<WorkerState, string> = {
  idle: '空闲中',
  working: '工作中……',
  resting: '休息中……',
  monitoring: '监控中……',
  striking: '罢工(可能金币或点券不足)',
};
const STRIKE_RANCH = '罢工(可能金币、点券或金钻不足)';

export class AccountWorker {
  status: AccountStatus;
  private timers: NodeJS.Timeout[] = [];
  private opCount = 0;
  private lastAction = '';
  private freqWindow: number[] = [];
  private _freqWarns = 0;
  private loopBusy = false;
  private pendingImmediateRun = false;
  private farmEngine = new FarmEngine();
  private ranchEngine = new RanchEngine();
  private lastRawFarm: Record<string, unknown> | null = null;
  private lastRawTimeLands: Array<Record<string, unknown>> = [];
  private lastRawFish: Array<Record<string, unknown>> = [];
  private lastRawMussel: Record<string, unknown> | null = null;
  private lastRawHive: Record<string, unknown> | null = null;
  private lastRawEssence: Record<string, unknown> | null = null;
  private lastRawEnter: Record<string, unknown> | null = null;
  private lastRawHighAnimals: Record<string, unknown> | null = null;
  private lastRawBirds: Array<Record<string, unknown>> = [];
  private lastRawSprites: Array<Record<string, unknown>> = [];
  private cachedFriends: Array<{ qq: number; uid: number; nick: string; farmLevel: number; ranchLevel: number }> = [];
  private cachedStorage = new Map<string, Array<{
    id: number;
    name: string;
    num: number;
    price: number;
    level: number;
    state: string;
    depth?: string;
    area?: string;
    desc?: string;
  }>>();
  private onAuthExpiredCb?: (accountId: number, qq: string, reason: string) => void;
  private whiteListProvider?: () => number[];
  private sharkConfigProvider?: () => SharkAccountConfig;
  private onSharkRunResult?: (pluginId: string, res: SharkRunResult) => void;

  constructor(
    public accountId: number,
    public session: QqSession,
    public cgi: CgiClient,
    public gamedata: GameData,
    public logs: LogHub,
    public farm: FarmOptions,
    public ranch: RanchOptions,
    public global: GlobalOptions,
    onAuthExpired?: (accountId: number, qq: string, reason: string) => void,
    whiteListProvider?: () => number[],
    sharkConfigProvider?: () => SharkAccountConfig,
    onSharkRunResult?: (pluginId: string, res: SharkRunResult) => void,
  ) {
    this.onAuthExpiredCb = onAuthExpired;
    this.whiteListProvider = whiteListProvider;
    this.sharkConfigProvider = sharkConfigProvider;
    this.onSharkRunResult = onSharkRunResult;
    this.cgi.setPacing(Boolean(global.enablePacing));
    this.status = {
      accountId, qq: session.qq, nickname: session.nickname,
      state: 'idle', stateText: STATE_TEXT.idle,
      loggedIn: session.loggedIn,
      authExpired: session.authExpired,
      authMode: session.authMode(),
      serverTime: session.now(),
      lastAction: '', opCount: 0, onlineSince: null, shutdownIn: null,
      farm: {
        lands: [],
        timeLands: [],
        fish: { level: 0, pearl: 0, musselLevel: 0, musselState: '—', list: [] },
        hive: { level: 0, honey: 0, fwj: 0, freeCD: 0, status: '—', bees: [] },
        wish: { level: 0, grow: 0, costStar: 0 },
        work: { level: 0, cdTool: 0, freeCd: 0, recipeCount: 0 },
        orders: [],
        essence: { num: 0, boxes: [], compose: [] },
        xiaotan: { level: 0, npcLevel: 0, shelves: [] },
        magicPool: { altarLevel: 0, towerLayer: 0, maxTowerLayer: 0, lands: [] },
        deepSea: { level: 0, coin: 0, oil: 0, submarines: [], orders: [] },
        todayExp: 0, todayMoney: 0, todayCoupon: 0, level: 0, userName: '', dogFood: 0, dog: '',
      },
      ranch: { animals: [], research: [], highAnimals: [], birds: [], sprites: [], friends: [], grass: 0, money: 0, level: 0, userName: '', wage: 0, hunter: '', progress: '' },
    };
  }

  log(channel: LogLine['channel'], text: string): void {
    this.logs.push(this.accountId, channel, text);
  }

  /** 热更新本账号授权（参考鲨鱼 Next：正在运行直接应用新授权数据，不影响其他账号） */
  applyAuth(auth: SharkAuthData, meta?: { qq?: string; uId?: string; nickname?: string; headsrc?: string }): void {
    this.session.applyAuth(auth, meta);
    this.status.qq = this.session.qq;
    this.status.nickname = this.session.nickname;
    this.status.loggedIn = true;
    this.status.authExpired = false;
    this.status.authMode = this.session.authMode();
    if (this.status.state === 'working') {
      this.log('system', `账号 ${this.session.qq} 正在运行，已直接应用新授权数据`);
    } else {
      this.log('system', `账号 ${this.session.qq} 授权数据已更新`);
    }
  }

  /** 单账号授权过期隔离处理：仅停本账号，广播 auth_expires 事件 */
  handleAuthExpired(reason = '账号授权已过期，请重新扫码授权'): void {
    const alreadyExpired = this.session.authExpired && !this.session.loggedIn;
    this.session.markExpired();
    for (const t of this.timers) clearInterval(t);
    this.timers = [];
    this.status.state = 'idle';
    this.status.stateText = '授权已过期';
    this.status.loggedIn = false;
    this.status.authExpired = true;
    this.status.onlineSince = null;
    if (!alreadyExpired) {
      this.log('system', reason);
      try { this.onAuthExpiredCb?.(this.accountId, this.session.qq, reason); } catch { /* ignore */ }
    }
  }

  userAction(label: string, channel: LogLine['channel'] = 'farm'): void {
    this.noteAction(label);
    this.log(channel, label);
  }

  /** 1:1 执行 TMain 全部 12 个右键菜单动作（FarmMenu/PastureMenu/FishMenu/OrderMenu/QTOrderMenu/FuseMenu/XTMenu/BirdMenu/SpriteMenu/MagicPoolMenu/WhiteMenu） */
  async executePopupAction(
    label: string,
    channel: LogLine['channel'] = 'farm',
    payload: Record<string, unknown> = {},
  ): Promise<{ ok: boolean; message: string }> {
    this.userAction(label, channel);
    if (label === '刷新数据' || label === '检查小手列表') {
      if (channel === 'ranch') await this.refreshRanchData();
      else await this.refreshFarmData();
      return { ok: true, message: `${label}完成` };
    }
    if (!this.session.loggedIn) {
      return { ok: true, message: `已记录动作：${label}（未登录）` };
    }
    const uId = this.session.uId || this.session.qq;
    const targetId = Number(payload.targetId ?? payload.index ?? payload.id ?? payload.place ?? 0);
    let r = null;

    if (label.startsWith('翻地')) {
      r = await this.cgi.farmScarify(targetId, uId, 7);
    } else if (label.startsWith('收获')) {
      r = channel === 'ranch'
        ? await this.cgi.mcHarvestProduct(targetId, uId, 1)
        : await this.cgi.farmHarvest(targetId, uId);
    } else if (label.startsWith('捞取')) {
      r = await this.cgi.fishHarvest(targetId, uId);
    } else if (label.startsWith('捐赠')) {
      r = await this.cgi.callMC('MCAnimalDonate', { serial: targetId, uIdx: uId });
    } else if (label === '提交订单') {
      r = await this.cgi.orderCommit(targetId, uId);
    } else if (label === '刷新订单') {
      r = channel === 'farm' && payload.menu === 'QTOrderMenu'
        ? await this.cgi.callNC('NCQTOrderRefresh', { id: targetId })
        : await this.cgi.callNC('NCOrderCancel', { level: targetId });
    } else if (label === '使用刷新卡') {
      r = await this.cgi.callNC('NCOrderFreeCD', { level: targetId, num: 1 });
    } else if (label === '合成') {
      r = await this.cgi.callNC('NCFuseExchange', { act: 'exchange', cid: targetId });
    } else if (label === '刷新合成列表') {
      r = await this.cgi.callNC('NCFuseReFresh', {});
    } else if (label === '打广告') {
      r = await this.cgi.callNC('NCXTADGoods', { shelf: targetId, uId });
    } else if (label === '下架') {
      r = await this.cgi.callNC('NCXTOffGoods', { shelf: targetId, uId });
    } else if (label === '升级飞鸟') {
      r = await this.cgi.callMC('BirdLevelUp', { id: targetId, uId });
    } else if (label.startsWith('使用精灵药水')) {
      const m = label.match(/(\d+)/);
      const count = m ? parseInt(m[1], 10) : 10;
      r = await this.cgi.callMC('MCSpriteUseTool', { id: 1, tid: 1, num: count, spId: targetId });
    } else if (label.includes('洗练')) {
      r = await this.cgi.callNC('NCMPUseTool', { landid: targetId, type: 2, landtype: 1 });
    } else if (label === '给好友加满牧草') {
      r = await this.cgi.callMC('AddFriendFood', { uId: String(targetId || uId), foodnum: 500, type: 0, nick: String(targetId || '') });
    } else if (label === '年费黄钻|VIP领满化肥') {
      r = await this.cgi.farmVipTool(uId);
    } else if (label === '召回潜艇') {
      r = await this.cgi.callNC('NCQTCallBack', { index: targetId });
    } else if (label === '刷新燃油') {
      r = await this.cgi.callNC('NCQTOilRef', {});
    } else if (label === '升级大树') {
      r = await this.cgi.callMC('TreeLevelUp', { uId });
    } else if (label === '加好友') {
      r = await this.cgi.callNC('NCAddFri', { fuin: targetId });
    } else if (label === '删好友') {
      r = await this.cgi.callNC('NCDelFri', { fuin: targetId });
    } else if (label === '领取免费礼物') {
      r = channel === 'ranch'
        ? await this.cgi.callMC('MCRecvNewGifts', { uin: this.session.qq, appid: 358, action: 'accept', id_list: String(payload.idList ?? ''), cb: 1 })
        : await this.cgi.callNC('NCRecvNewGifts', { uin: this.session.qq, appid: 353, action: 'accept', id_list: String(payload.idList ?? ''), cb: 1 });
    } else if (label === '开启鱼塘') {
      r = await this.cgi.callNC('NCOpenPool', {});
    }

    if (r) {
      if (r.authExpired) {
        this.handleAuthExpired(r.message);
        return { ok: false, message: r.message };
      }
      this.log(channel, `${label} → ${r.message}`);
      return { ok: r.ok, message: r.message };
    }
    return { ok: true, message: `${label}已执行` };
  }

  /** 手动立即运行单个鲨鱼插件 */
  async runSharkPluginNow(pluginId: string, ruleOverride?: Record<string, unknown>): Promise<SharkRunResult> {
    if (!this.session.loggedIn) {
      return { ok: false, pluginId, pluginName: pluginId, actions: 0, summary: '账号未登录，请先扫码授权' };
    }
    const cfg = resolveSharkConfig(this.sharkConfigProvider?.());
    const rule = { ...(cfg[pluginId]?.rule ?? {}), ...(ruleOverride ?? {}) };
    const uId = this.session.uId || this.session.qq;
    const res = await runSharkPlugin(pluginId, rule, {
      uId,
      qq: this.session.qq,
      cgi: this.cgi,
      log: (ch, txt) => this.log(ch, txt),
      noteAction: (lbl) => this.noteAction(lbl),
      onAuthExpired: (reason) => this.handleAuthExpired(reason),
    });
    this.onSharkRunResult?.(res.pluginId, res);
    return res;
  }

  private nativeCtx() {
    return {
      uId: this.session.uId || this.session.qq,
      qq: this.session.qq,
      cgi: this.cgi,
      farm: this.farm,
      ranch: this.ranch,
      log: (ch: 'farm' | 'ranch' | 'system', txt: string) => this.log(ch, txt),
      noteAction: (lbl: string) => this.noteAction(lbl),
      onAuthExpired: (reason: string) => this.handleAuthExpired(reason),
    };
  }

  /** 读取原生融合板块（矿山 / 魔法池扩展 / 灵宝 / 家族 / 活动 / 牧场家族 / 老农梦境 / 精灵扩展）实时数据 */
  async getNativeModule(module: NativeModuleId): Promise<NativeModuleSnapshot> {
    if (!this.session.loggedIn) {
      return {
        ok: false,
        module,
        updatedAt: Date.now(),
        message: '账号未登录，请先扫码授权',
        metrics: [],
        rows: [],
        columns: ['项目', '数据', '详情', '状态'],
      };
    }
    return fetchNativeModuleSnapshot(module, this.nativeCtx());
  }

  /** 执行原生融合板块单项或批量动作 */
  async runNativeModuleAction(
    module: NativeModuleId,
    action: string,
    payload: Record<string, unknown> = {},
  ): Promise<NativeActionResult> {
    if (!this.session.loggedIn) {
      return {
        ok: false,
        module,
        action,
        actions: 0,
        message: '账号未登录，请先扫码授权',
      };
    }
    return executeNativeModuleAction(module, action, this.nativeCtx(), payload);
  }

  clearYesterdayStats(): void {
    this.status.farm.todayExp = 0;
    this.status.farm.todayMoney = 0;
    this.status.farm.todayCoupon = 0;
    this.opCount = 0;
    this.status.opCount = 0;
    this.log('system', '清空昨日统计数据');
  }

  restNow(seconds = 300): void {
    this.log('system', `休息 ${seconds} 秒（休息完毕，开启工作）`);
    this.rest(seconds);
  }

  monitor(on: boolean): void {
    if (on) {
      this.status.state = 'monitoring';
      this.status.stateText = STATE_TEXT.monitoring;
      this.log('system', '监控中……');
    } else if (this.status.state === 'monitoring') {
      if (!this.session.hasCredentials()) this.needLogin();
      else {
        this.status.state = 'working';
        this.status.stateText = STATE_TEXT.working;
        this.log('system', '开始工作');
      }
    }
  }

  needLogin(): void {
    this.handleAuthExpired('登录超时，请重新扫码授权');
  }

  private noteAction(what: string): void {
    this.opCount++;
    this.lastAction = what;
    this.status.opCount = this.opCount;
    this.status.lastAction = what;
    const now = Date.now();
    this.freqWindow.push(now);
    this.freqWindow = this.freqWindow.filter(t => now - t < 60_000);
    if (this.global.antiFreqGuard && this.freqWindow.length > 40) {
      this.log('system', '警告：操作频率过快，可以关闭不必要的扫描');
      this.freqWindow = this.freqWindow.slice(-10);
      this._freqWarns++;
      if (this._freqWarns >= 2) {
        this.log('system', '防降级自动退出农场');
        this._freqWarns = 0;
        this.stop();
      }
    } else if (this.freqWindow.length < 20) {
      this._freqWarns = 0;
    }
  }

  start(): void {
    if (!this.session.loggedIn || !this.session.hasCredentials()) {
      this.log('system', '账号授权已失效，请先重新扫码授权');
      return;
    }
    if (this.status.state !== 'idle' && this.status.state !== 'striking') return;
    this.status.state = 'working';
    this.status.stateText = STATE_TEXT.working;
    this.status.onlineSince = Date.now();
    this.log('system', '开始工作');
    this.scheduleLoops();
  }

  stop(): void {
    for (const t of this.timers) clearInterval(t);
    this.timers = [];
    this.status.state = 'idle';
    this.status.stateText = STATE_TEXT.idle;
    this.status.onlineSince = null;
    this.status.shutdownIn = null;
    this.log('system', '是否退出 → 已停止工作');
  }

  rest(seconds: number): void {
    this.status.state = 'resting';
    this.status.stateText = STATE_TEXT.resting;
    const t = setInterval(() => {
      seconds--;
      if (seconds <= 0) {
        clearInterval(t);
        this.status.state = 'working';
        this.status.stateText = STATE_TEXT.working;
        this.log('system', '休息完毕，开启工作');
      }
    }, 1000);
    this.timers.push(t);
  }

  strike(reason: string): void {
    this.status.state = 'striking';
    this.status.stateText = reason;
    this.log('system', reason);
  }

  private scheduleLoops(): void {
    // 单实例保护（onlyOneTime）与预设/快捷键日志记录
    if (this.timers.length > 0 && (this.farm.onlyOneTime || this.ranch.onlyOneTime)) {
      for (const t of this.timers) clearInterval(t);
      this.timers = [];
    }
    this.timers.push(setInterval(() => { void this.smallLoop(); }, 60_000));
    this.timers.push(setInterval(() => { void this.bigLoop(); }, 600_000));
    if (this.farm.refreshMyFarm) {
      this.timers.push(setInterval(() => { void this.refreshFarm(); }, Math.max(1, this.farm.refreshMyFarmMinutes) * 60_000));
    }
    if (this.ranch.refreshMyPasture) {
      this.timers.push(setInterval(() => { void this.refreshRanch(); }, Math.max(1, this.ranch.refreshMyPastureMinutes) * 60_000));
    }
    // 自动校对服务器时间（global.serverTimeSync + farm/ranch.checkServerTime）
    const syncClockOn = this.global.serverTimeSync || this.farm.checkServerTime || this.ranch.checkServerTime;
    const syncMin = Math.max(10, this.farm.checkServerTimeMinutes || this.ranch.checkServerTimeMinutes || 120);
    if (syncClockOn) {
      this.timers.push(setInterval(() => {
        void this.cgi.getFarmIndex().then(() => {
          this.status.serverTime = this.session.now();
          this.log('system', `定时校对服务器时间完成（间隔 ${syncMin} 分钟）`);
        }).catch(() => { /* ignore */ });
      }, syncMin * 60_000));
    }
    // 循环工作与定时休息（farm/ranch.restDelay / workMinutes / restDelayMinutes）
    const restOn = this.farm.restDelay || this.ranch.restDelay;
    const workMin = Math.max(15, this.farm.workMinutes || this.ranch.workMinutes || 120);
    const restMin = Math.max(1, this.farm.restDelayMinutes || this.ranch.restDelayMinutes || 30);
    if (restOn) {
      this.timers.push(setInterval(() => {
        if (this.status.state === 'working') {
          this.log('system', `连续工作满 ${workMin} 分钟，进入自动休息 ${restMin} 分钟`);
          this.rest(restMin * 60);
        }
      }, workMin * 60_000));
    }
    // 累计工作定时到达动作（farm/ranch.workUntil / workUntilMinutes / workUntilAction）
    const untilOn = this.farm.workUntil || this.ranch.workUntil;
    const untilMin = Math.max(30, this.farm.workUntilMinutes || this.ranch.workUntilMinutes || 360);
    const untilAction = this.farm.workUntilAction || this.ranch.workUntilAction || '退出程序';
    if (untilOn) {
      const startedAt = Date.now();
      this.timers.push(setInterval(() => {
        if (this.status.state !== 'working') return;
        const elapsedMin = (Date.now() - startedAt) / 60_000;
        if (elapsedMin >= untilMin) {
          this.log('system', `累计工作达到 ${untilMin} 分钟 → 执行「${untilAction}」（预设=${this.farm.oneKeyPreset || this.ranch.oneKeyPreset || '默认'}）`);
          if (untilAction.includes('休息')) this.rest(restMin * 60);
          else if (untilAction.includes('监控')) this.monitor(true);
          else this.stop();
        }
      }, 60_000));
    }
    const autoShutdown = this.global.autoShutdownSeconds ?? 0;
    if (autoShutdown > 0) {
      this.status.shutdownIn = autoShutdown;
      const shutdownTimer = setInterval(() => {
        if ((this.global.autoShutdownSeconds ?? 0) <= 0) {
          clearInterval(shutdownTimer);
          this.status.shutdownIn = null;
          return;
        }
        this.status.shutdownIn = (this.status.shutdownIn ?? autoShutdown) - 1;
        if (this.status.shutdownIn <= 0) {
          clearInterval(shutdownTimer);
          this.status.shutdownIn = null;
          this.log('system', '距离自动关机还剩 0 秒 → 自动停止工作');
          this.stop();
        }
      }, 1000);
      this.timers.push(shutdownTimer);
    }
    if (this.farm.closeIsMin || this.ranch.closeIsMin || this.global.bossKey) {
      // 保留原版界面行为配置（老板键 / 关闭最小化）供前端快捷键与状态读取
    }
    void this.smallLoop();
  }

  /** 用户保存配置后立即生效：清空子系统冷却并立刻触发执行 */
  onOptionsChanged(domainLabel = '配置'): void {
    this.farmEngine.resetCooldowns();
    this.ranchEngine.resetCooldowns();
    this.log('system', `${domainLabel}已保存，正在立即应用新策略…`);
    if (this.status.state !== 'working') return;
    if (this.loopBusy) {
      this.pendingImmediateRun = true;
      // 如果只是自动出售刚打开，不等待慢循环，立刻异步执行自动出售
      const uId = this.session.uId || String((this.lastRawFarm?.user as Record<string, unknown> | undefined)?.uId ?? '');
      if (uId && (this.farm.autoSaleCrops || this.farm.autoSaleSeeds || this.farm.autoSaleFishes)) {
        void this.farmEngine.runAutoSale({
          uId,
          qq: this.session.qq,
          cgi: this.cgi,
          gamedata: this.gamedata,
          farm: this.farm,
          global: this.global,
          whiteList: new Set<number>(this.whiteListProvider?.() ?? []),
          rawFarmIndex: this.lastRawFarm,
          rawTimeLands: this.lastRawTimeLands,
          rawFishList: this.lastRawFish,
          rawMussel: this.lastRawMussel,
          rawHive: this.lastRawHive,
          rawEssence: this.lastRawEssence,
          friends: this.cachedFriends,
          nowSec: () => Math.floor(this.session.now() / 1000),
          log: (ch, txt) => this.log(ch, txt),
          noteAction: (lbl) => this.noteAction(lbl),
          onAuthExpired: (reason) => this.handleAuthExpired(reason),
          onStrike: (reason) => this.strike(reason),
        });
      }
      if (uId && (this.ranch.mcAutoSale || this.ranch.mcAutoCubSale)) {
        void this.ranchEngine.runAutoSale({
          uId,
          qq: this.session.qq,
          cgi: this.cgi,
          gamedata: this.gamedata,
          ranch: this.ranch,
          global: this.global,
          whiteList: new Set<number>(this.whiteListProvider?.() ?? []),
          rawEnter: this.lastRawEnter,
          rawHighAnimals: this.lastRawHighAnimals,
          rawBirds: this.lastRawBirds,
          rawSprites: this.lastRawSprites,
          friends: this.cachedFriends,
          nowSec: () => Math.floor(this.session.now() / 1000),
          log: (ch, txt) => this.log(ch, txt),
          noteAction: (lbl) => this.noteAction(lbl),
          onAuthExpired: (reason) => this.handleAuthExpired(reason),
          onStrike: (reason) => this.strike(reason),
        });
      }
      return;
    }
    void this.smallLoop();
  }

  private async smallLoop(): Promise<void> {
    if (this.status.state !== 'working' || this.loopBusy) return;
    this.loopBusy = true;
    this.status.serverTime = this.session.now();
    if (!this.session.loggedIn) {
      if (this.session.hasCredentials() && !this.session.authExpired) {
        this.session.loggedIn = true;
      } else {
        this.loopBusy = false;
        this.needLogin();
        return;
      }
    }
    try {
      const okFarm = await this.refreshFarmData();
      if (!okFarm) return;
      const okRanch = await this.refreshRanchData();
      if (!okRanch) return;

      const uId = this.session.uId || String((this.lastRawFarm?.user as Record<string, unknown> | undefined)?.uId ?? '');
      const whiteList = new Set<number>(this.whiteListProvider?.() ?? []);

      if (this.global.loginFarm && this.status.state === 'working') {
        const keep = await this.farmEngine.runCycle({
          uId,
          qq: this.session.qq,
          cgi: this.cgi,
          gamedata: this.gamedata,
          farm: this.farm,
          global: this.global,
          whiteList,
          rawFarmIndex: this.lastRawFarm,
          rawTimeLands: this.lastRawTimeLands,
          rawFishList: this.lastRawFish,
          rawMussel: this.lastRawMussel,
          rawHive: this.lastRawHive,
          rawEssence: this.lastRawEssence,
          friends: this.cachedFriends,
          nowSec: () => Math.floor(this.session.now() / 1000),
          log: (ch, txt) => this.log(ch, txt),
          noteAction: (lbl) => this.noteAction(lbl),
          onAuthExpired: (reason) => this.handleAuthExpired(reason),
          onStrike: (reason) => this.strike(reason),
        });
        if (!keep) return;
      }

      if (this.global.loginRanch && this.status.state === 'working') {
        const keep = await this.ranchEngine.runCycle({
          uId,
          qq: this.session.qq,
          cgi: this.cgi,
          gamedata: this.gamedata,
          ranch: this.ranch,
          global: this.global,
          whiteList,
          rawEnter: this.lastRawEnter,
          rawHighAnimals: this.lastRawHighAnimals,
          rawBirds: this.lastRawBirds,
          rawSprites: this.lastRawSprites,
          friends: this.cachedFriends,
          nowSec: () => Math.floor(this.session.now() / 1000),
          log: (ch, txt) => this.log(ch, txt),
          noteAction: (lbl) => this.noteAction(lbl),
          onAuthExpired: (reason) => this.handleAuthExpired(reason),
          onStrike: (reason) => this.strike(reason),
        });
        if (!keep) return;
      }

      this.log('system', `小循环完成（菜地 ${this.status.farm.lands.length} 块 · 时光 ${this.status.farm.timeLands.length} 块 · 动物 ${this.status.ranch.animals.length} 只 · 好友 ${this.status.ranch.friends.length} 人）`);
    } catch (e) {
      this.log('farm', `农场发包错误: ${e}`);
    } finally {
      this.loopBusy = false;
      if (this.pendingImmediateRun && this.status.state === 'working') {
        this.pendingImmediateRun = false;
        setTimeout(() => { void this.smallLoop(); }, 500);
      }
    }
  }

  private async bigLoop(): Promise<void> {
    if (this.status.state !== 'working') return;
    try {
      const pkg = await this.cgi.getPackage();
      if (pkg.authExpired) {
        this.handleAuthExpired(pkg.message);
        return;
      }
      this.noteAction('大循环：背包/统计');
      this.log('farm', `大循环完成：${pkg.message}`);

      // 执行原生配置中启用的融合子系统（矿山/宝石/守卫装备/言灵/梦幻竞技场/牧野争霸/灵宝/家族科技与神兽/活动/牧场家族/老农梦境/精灵扩展）
      if (this.status.state === 'working') {
        const keep = await runEnabledNativeSubsystems(this.nativeCtx());
        if (!keep) return;
      }

      // 执行已启用的鲨鱼助手插件
      if (this.sharkConfigProvider && this.status.state === 'working') {
        const cfg = resolveSharkConfig(this.sharkConfigProvider());
        const enabledIds = Object.entries(cfg).filter(([, s]) => s.enabled).map(([id]) => id);
        const uId = this.session.uId || this.session.qq;
        for (const pid of enabledIds) {
          if (this.status.state !== 'working') break;
          const res = await runSharkPlugin(pid, cfg[pid].rule, {
            uId,
            qq: this.session.qq,
            cgi: this.cgi,
            log: (ch, txt) => this.log(ch, txt),
            noteAction: (lbl) => this.noteAction(lbl),
            onAuthExpired: (reason) => this.handleAuthExpired(reason),
          });
          this.onSharkRunResult?.(res.pluginId, res);
          if (res.authExpired) break;
        }
      }
    } catch (e) {
      this.log('farm', `农场发包错误: ${e}`);
    }
  }

  private async refreshFarm(): Promise<void> {
    this.noteAction('刷新我的农场（防掉线）');
    this.log('farm', `每${this.farm.refreshMyFarmMinutes}分钟刷新我的农场（防掉线）`);
    await this.refreshFarmData();
  }

  private async refreshRanch(): Promise<void> {
    this.noteAction('刷新我的牧场（防掉线）');
    this.log('ranch', `每${this.ranch.refreshMyPastureMinutes}分钟刷新我的牧场（防掉线）`);
    await this.refreshRanchData();
  }

  private dig(obj: unknown, paths: string[][]): unknown {
    const walk = (o: unknown, keys: string[]): unknown => {
      if (o == null || typeof o !== 'object') return undefined;
      if (!keys.length) return o;
      const rec = o as Record<string, unknown>;
      if (keys[0] in rec) return walk(rec[keys[0]], keys.slice(1));
      for (const v of Object.values(rec)) {
        const r = walk(v, keys);
        if (r !== undefined) return r;
      }
      return undefined;
    };
    for (const p of paths) {
      const r = walk(obj, p);
      if (r !== undefined) return r;
    }
    return undefined;
  }

  /** 1:1 还原原版 GetMyFarm：解析 cgi_farm_index 返回的 user / farmlandStatus / dog */
  hydrateFarmData(d: unknown): void {
    if (!d || typeof d !== 'object') return;
    const rec = d as Record<string, unknown>;
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    const user = (rec.user && typeof rec.user === 'object' ? rec.user : rec) as Record<string, unknown>;
    const exp = num(user.exp ?? rec.exp);
    const money = num(user.money ?? rec.money);
    const coupon = num(user.coupon ?? rec.coupon);
    const lv = num(user.level ?? user.ugrade) || expToLevel(exp);
    if (exp > 0 || 'exp' in user) this.status.farm.todayExp = exp;
    if (money > 0 || 'money' in user) this.status.farm.todayMoney = money;
    if (coupon > 0 || 'coupon' in user) this.status.farm.todayCoupon = coupon;
    if (lv > 0) this.status.farm.level = lv;

    const un = user.userName || user.nick || rec.nick;
    if (typeof un === 'string' && un.trim()) {
      this.status.farm.userName = un.trim();
      if (!this.status.nickname || this.status.nickname === this.status.qq) {
        this.status.nickname = un.trim();
      }
    }

    const dogRaw = rec.dog;
    if (dogRaw && typeof dogRaw === 'object') {
      const dogObj = dogRaw as Record<string, unknown>;
      const dogId = num(dogObj.dogId);
      const isHungry = num(dogObj.isHungry) === 1;
      const validTime = num(dogObj.validTime);
      this.status.farm.dogFood = num(rec.dogFood ?? dogObj.food ?? (validTime > 0 ? Math.max(0, Math.round((validTime - Math.floor(this.session.now() / 1000)) / 3600)) : 0));
      this.status.farm.dog = dogId > 0 ? (isHungry ? '饥饿' : '看门中') : '无';
    } else if (typeof dogRaw === 'string') {
      this.status.farm.dog = dogRaw;
    }

    const serverTimeSec = num(rec.serverTime) || Math.floor(this.session.now() / 1000);
    const fl = rec.farmlandStatus;
    if (Array.isArray(fl)) {
      const lands = fl.map((item, i) => {
        const l = (item && typeof item === 'object' ? item : {}) as Record<string, unknown>;
        const landMeta = resolveFarmLandMeta(l, false);
        const cropId = num(l.a);
        const stage = num(l.b);
        if (cropId <= 0 || stage <= 0) {
          return {
            landId: i + 1,
            seedName: '空地',
            state: '空地',
            ripeIn: null,
            level: 0,
            season: '空地',
            ...landMeta,
          };
        }
        const crop = this.gamedata.crop(cropId);
        const seedName = crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
        const stageText = stage === 6
          ? '已成熟'
          : stage === 7
            ? '已枯萎'
            : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
        const debuffs: string[] = [];
        if (num(l.f) > 0) debuffs.push('草');
        if (num(l.g) > 0) debuffs.push('虫');
        if (num(l.h) === 0) debuffs.push('旱');
        const seasonNo = num(l.j) + 1;
        const totalSeason = crop?.harvestNum ?? 0;
        const seasonLabel = totalSeason > 1 ? `第${seasonNo}/${totalSeason}季` : (seasonNo > 1 ? `第${seasonNo}季` : '单季');
        const stateText = debuffs.length ? `${stageText}(${debuffs.join('/')})` : stageText;
        const plantTime = num(l.q);
        const matureSec = crop?.matureSeconds ?? ((crop?.growMinutes ?? 0) * 60);
        let ripeIn: number | null = null;
        if (stage === 6) ripeIn = 0;
        else if (stage < 6 && plantTime > 0 && matureSec > 0) {
          ripeIn = Math.max(0, (plantTime + matureSec) - serverTimeSec);
        }
        return {
          landId: i + 1,
          seedName,
          state: stateText,
          ripeIn,
          level: crop?.level ?? 0,
          season: `${seasonLabel} · ${stateText}`,
          ...landMeta,
        };
      });
      this.status.farm.lands = lands;
    }
  }

  private parseFarmlandArray(fl: unknown[], serverTimeSec: number, isTimeLand = true) {
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    return fl.map((item, i) => {
      const l = (item && typeof item === 'object' ? item : {}) as Record<string, unknown>;
      const landMeta = resolveFarmLandMeta(l, isTimeLand);
      const landId = num(l.landid) || i + 1;
      const cropId = num(l.a);
      const stage = num(l.b);
      if (cropId <= 0 || stage <= 0) {
        return { landId, seedName: '空地', state: '空地', ripeIn: null, level: 0, season: '空地', ...landMeta };
      }
      const crop = this.gamedata.crop(cropId);
      const seedName = crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
      const stageText = stage === 6
        ? '已成熟'
        : stage === 7
          ? '已枯萎'
          : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
      const debuffs: string[] = [];
      if (num(l.f) > 0) debuffs.push('草');
      if (num(l.g) > 0) debuffs.push('虫');
      if (num(l.h) === 0) debuffs.push('旱');
      const seasonNo = num(l.j) + 1;
      const totalSeason = crop?.harvestNum ?? 0;
      const seasonLabel = totalSeason > 1 ? `第${seasonNo}/${totalSeason}季` : (seasonNo > 1 ? `第${seasonNo}季` : '单季');
      const stateText = debuffs.length ? `${stageText}(${debuffs.join('/')})` : stageText;
      const plantTime = num(l.q);
      const matureSec = crop?.matureSeconds ?? ((crop?.growMinutes ?? 0) * 60);
      let ripeIn: number | null = null;
      if (stage === 6) ripeIn = 0;
      else if (stage < 6 && plantTime > 0 && matureSec > 0) {
        ripeIn = Math.max(0, (plantTime + matureSec) - serverTimeSec);
      }
      return {
        landId,
        seedName,
        state: stateText,
        ripeIn,
        level: crop?.level ?? 0,
        season: `${seasonLabel} · ${stateText}`,
        ...landMeta,
      };
    });
  }

  /** 返回 false 表示本次请求发现授权过期并已停机 */
  async refreshFarmData(): Promise<boolean> {
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    try {
      const info = await this.cgi.getFarmIndex();
      if (info.authExpired) {
        this.handleAuthExpired(info.message);
        return false;
      }
      if (info.ok) {
        this.hydrateFarmData(info.data);
        if (info.data && typeof info.data === 'object') {
          this.lastRawFarm = info.data as Record<string, unknown>;
        }
      } else {
        this.log('farm', `获取我的农场数据失败：${info.message}`);
      }

      const rawIdx = (info.data && typeof info.data === 'object' ? info.data : {}) as Record<string, unknown>;
      const userObj = (rawIdx.user && typeof rawIdx.user === 'object' ? rawIdx.user : {}) as Record<string, unknown>;
      const uId = String(userObj.uId ?? this.session.uId ?? '');
      const qq = this.session.qq;
      const nowSec = Math.floor(this.session.now() / 1000);

      // 分 3 批温和拉取原版全部农场子系统，避免瞬时高并发触发腾讯 -10000 限流
      const wait = (ms: number) => new Promise((r) => setTimeout(r, ms));
      const [tsRes, fishRes, musselRes, hiveRes, wishRes] = await Promise.allSettled([
        this.cgi.getTimeSpace(),
        uId ? this.cgi.getFishIndex(uId) : Promise.resolve(null),
        uId ? this.cgi.getPearlMussels(uId) : Promise.resolve(null),
        uId ? this.cgi.getHiveIndex(uId) : Promise.resolve(null),
        uId ? this.cgi.getWishIndex(uId) : Promise.resolve(null),
      ]);
      await wait(180);
      const [workRes, orderRes, essRes, xtRes, mpLandRes] = await Promise.allSettled([
        uId ? this.cgi.getWorkIndex(uId) : Promise.resolve(null),
        this.cgi.getOrderIndex(),
        this.cgi.getEssenceIndex(),
        uId ? this.cgi.getXiaotanIndex(uId, qq) : Promise.resolve(null),
        this.cgi.getMagicLand(),
      ]);
      await wait(220);
      const mpCropRes = await this.cgi.getMagicCrops().then((v) => ({ status: 'fulfilled' as const, value: v })).catch((e) => ({ status: 'rejected' as const, reason: e }));
      await wait(260);
      const mpTowerRes = await this.cgi.getMagicTower().then((v) => ({ status: 'fulfilled' as const, value: v })).catch((e) => ({ status: 'rejected' as const, reason: e }));
      await wait(260);
      const qtRes = await this.cgi.getDeepSeaIndex().then((v) => ({ status: 'fulfilled' as const, value: v })).catch((e) => ({ status: 'rejected' as const, reason: e }));
      await wait(260);
      const qtOrderRes = await this.cgi.getDeepSeaOrders().then((v) => ({ status: 'fulfilled' as const, value: v })).catch((e) => ({ status: 'rejected' as const, reason: e }));

      // 1. 时光农场
      if (tsRes.status === 'fulfilled' && tsRes.value?.ok && tsRes.value.data && typeof tsRes.value.data === 'object') {
        const resObj = ((tsRes.value.data as Record<string, unknown>).res ?? tsRes.value.data) as Record<string, unknown>;
        if (Array.isArray(resObj.farmlandstatus)) {
          this.lastRawTimeLands = resObj.farmlandstatus.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
          this.status.farm.timeLands = this.parseFarmlandArray(resObj.farmlandstatus, nowSec);
        }
      }

      // 2. 鱼塘 & 珍珠蚌
      if (fishRes.status === 'fulfilled' && fishRes.value?.ok && fishRes.value.data && typeof fishRes.value.data === 'object') {
        const fd = fishRes.value.data as Record<string, unknown>;
        const arr = Array.isArray(fd.fish) ? fd.fish : [];
        this.lastRawFish = arr.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
        const stageNames: Record<number, string> = { 0: '空闲', 1: '鱼苗', 2: '成长期', 3: '成熟期', 4: '可收获' };
        this.status.farm.fish.level = num(fd.level ?? fd.lv ?? rawIdx.fish_lv ?? this.status.farm.fish.level);
        this.status.farm.fish.list = arr
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((rec, idx) => {
            const fid = num(rec.fid);
            const g = num(rec.g);
            return {
              slot: num(rec.i) + 1 || idx + 1,
              fid,
              name: fid > 0 ? `鱼苗#${fid}` : '空位',
              stage: stageNames[g] ?? `阶段${g}`,
              ripeIn: num(rec.o) > 0 ? Math.max(0, num(rec.o) - nowSec) : null,
            };
          });
      }
      if (musselRes.status === 'fulfilled' && musselRes.value?.ok && musselRes.value.data && typeof musselRes.value.data === 'object') {
        const md = musselRes.value.data as Record<string, unknown>;
        this.lastRawMussel = md;
        this.status.farm.fish.pearl = num(md.pearl);
        this.status.farm.fish.musselLevel = num(md.level);
        const endT = num(md.productEndTime);
        this.status.farm.fish.musselState = num(md.isSick) > 0
          ? '生病需治疗'
          : num(md.canProduct) > 0
            ? '可收获珍珠'
            : endT > nowSec
              ? `产珠中 · 剩${Math.round((endT - nowSec) / 60)}分`
              : '待喂养 / 空闲';
      }

      // 3. 蜂巢
      if (hiveRes.status === 'fulfilled' && hiveRes.value?.ok && hiveRes.value.data && typeof hiveRes.value.data === 'object') {
        const hd = hiveRes.value.data as Record<string, unknown>;
        this.lastRawHive = hd;
        const bees = Array.isArray(hd.beelevel)
          ? hd.beelevel
              .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
              .map((b) => ({ id: num(b.id), lv: num(b.lv) }))
          : [];
        this.status.farm.hive = {
          level: num(hd.level ?? rawIdx.hive_level),
          honey: num(hd.honey),
          fwj: num(hd.fwj),
          freeCD: num(hd.freeCD),
          status: num(rawIdx.hive_status) === 1 ? '采蜜中' : '就绪 / 待操作',
          bees,
        };
      }

      // 4. 许愿树
      if (wishRes.status === 'fulfilled' && wishRes.value?.ok && wishRes.value.data && typeof wishRes.value.data === 'object') {
        const wd = wishRes.value.data as Record<string, unknown>;
        this.status.farm.wish = {
          level: num(wd.lv ?? rawIdx.wish_level),
          grow: num(wd.grow),
          costStar: num(wd.cost_star),
        };
      }

      // 5. 加工坊
      if (workRes.status === 'fulfilled' && workRes.value?.ok && workRes.value.data && typeof workRes.value.data === 'object') {
        const wd = workRes.value.data as Record<string, unknown>;
        this.status.farm.work = {
          level: num(wd.level ?? rawIdx.work_level),
          cdTool: num(wd.cdtool),
          freeCd: num(wd.freeCDTimes),
          recipeCount: Array.isArray(wd.recipeList) ? wd.recipeList.length : 0,
        };
      }

      // 6. 运输机订单
      if (orderRes.status === 'fulfilled' && orderRes.value?.ok && orderRes.value.data && typeof orderRes.value.data === 'object') {
        const od = orderRes.value.data as Record<string, unknown>;
        const arr = Array.isArray(od.info) ? od.info : [];
        this.status.farm.orders = arr
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((rec, i) => {
            const conds = Array.isArray(rec.condition) ? rec.condition : [];
            const needs = conds
              .map((c) => {
                const cr = (c ?? {}) as Record<string, unknown>;
                const cid = num(cr.itemid);
                const cname = this.gamedata.crop(cid)?.name || CROP_NAMES[String(cid)] || `物品#${cid}`;
                return `${cname}×${num(cr.num)}`;
              })
              .join(' + ');
            const rews = Array.isArray(rec.reward) ? rec.reward : [];
            const reward = rews
              .map((r) => {
                const rr = (r ?? {}) as Record<string, unknown>;
                const rt = num(rr.type);
                const label = rt === 30 ? '点券' : rt === 1 ? '金币' : rt === 2 ? '经验' : `奖励`;
                return `${label}+${num(rr.num)}`;
              })
              .join(' / ');
            return {
              idx: i + 1,
              level: num(rec.level),
              status: num(rec.status) === 0 ? '可提交' : '冷却中',
              needs: needs || '—',
              reward: reward || '—',
            };
          });
      }

      // 7. 种子精华
      if (essRes.status === 'fulfilled' && essRes.value?.ok && essRes.value.data && typeof essRes.value.data === 'object') {
        const ed = essRes.value.data as Record<string, unknown>;
        this.lastRawEssence = ed;
        const boxes = Array.isArray(ed.list)
          ? ed.list
              .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
              .map((b) => {
                const cid = num(b.cid);
                const pt = num(b.plant_time);
                const name = this.gamedata.crop(cid)?.name || CROP_NAMES[String(cid)] || `种子#${cid}`;
                return {
                  box: num(b.box),
                  cid,
                  name,
                  state: pt > nowSec ? `提取中 · 剩${Math.round((pt - nowSec) / 60)}分` : '可收获',
                };
              })
          : [];
        const compose = Array.isArray(ed.crop_list)
          ? ed.crop_list
              .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
              .map((c) => {
                const cid = num(c.cid);
                return {
                  cid,
                  name: this.gamedata.crop(cid)?.name || CROP_NAMES[String(cid)] || `种子#${cid}`,
                  price: num(c.price),
                };
              })
          : [];
        this.status.farm.essence = { num: num(ed.num), boxes, compose };
      }

      // 8. 路边小摊（实网货架商品嵌套在 saleInfo 内）
      if (xtRes.status === 'fulfilled' && xtRes.value?.ok && xtRes.value.data && typeof xtRes.value.data === 'object') {
        const xd = xtRes.value.data as Record<string, unknown>;
        const shelvesRaw = Array.isArray(xd.shelf) ? xd.shelf : [];
        const shelves = shelvesRaw
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((s, i) => {
            const info = (s.saleInfo && typeof s.saleInfo === 'object' ? s.saleInfo : s) as Record<string, unknown>;
            const cid = num(info.saleItemid ?? s.cId ?? s.cid ?? s.itemid);
            const st = num(s.status);
            const name = cid > 0 ? (this.gamedata.crop(cid)?.name || CROP_NAMES[String(cid)] || `物品#${cid}`) : '空货架';
            return {
              idx: i + 1,
              name,
              num: num(info.saleItemNum ?? s.num ?? s.amount),
              price: num(info.salePerPrice ?? s.price),
              status: st === 2 ? '待收款' : (st === 1 || cid > 0) ? '在售' : '空闲',
            };
          });
        this.status.farm.xiaotan = {
          level: num(xd.level),
          npcLevel: num(xd.npclevel),
          shelves,
        };
      }

      // 9. 魔法池（土地 + 种子名 + 通天塔）
      const mpCropNames = new Map<number, string>();
      if (mpCropRes.status === 'fulfilled' && mpCropRes.value?.ok && mpCropRes.value.data && typeof mpCropRes.value.data === 'object') {
        const mc = (mpCropRes.value.data as Record<string, unknown>).crop;
        if (Array.isArray(mc)) {
          for (const item of mc) {
            if (item && typeof item === 'object') {
              const rec = item as Record<string, unknown>;
              mpCropNames.set(num(rec.crop_id), String(rec.name ?? ''));
            }
          }
        }
      }
      if (mpLandRes.status === 'fulfilled' && mpLandRes.value?.ok && mpLandRes.value.data && typeof mpLandRes.value.data === 'object') {
        const md = mpLandRes.value.data as Record<string, unknown>;
        const landsArr = Array.isArray(md.land) ? md.land : [];
        this.status.farm.magicPool.altarLevel = num(md.altarLevel);
        this.status.farm.magicPool.lands = landsArr
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((l, i) => {
            const cid = num(l.crop_id);
            const pt = num(l.plantTime);
            return {
              landId: num(l.landid) || i + 1,
              level: num(l.level),
              cropName: cid > 0 ? (mpCropNames.get(cid) || `魔法种子#${cid}`) : '空地',
              state: cid <= 0 ? '空地' : (pt > 0 ? `已种 ${Math.max(0, Math.round((nowSec - pt) / 60))} 分钟` : '生长中'),
            };
          });
      }
      if (mpTowerRes.status === 'fulfilled' && mpTowerRes.value?.ok && mpTowerRes.value.data && typeof mpTowerRes.value.data === 'object') {
        const td = mpTowerRes.value.data as Record<string, unknown>;
        this.status.farm.magicPool.towerLayer = num(td.layer);
        this.status.farm.magicPool.maxTowerLayer = num(td.maxTowerLayer);
      }

      // 10. 深海探险（潜艇 + 订单）
      if (qtRes.status === 'fulfilled' && qtRes.value?.ok && qtRes.value.data && typeof qtRes.value.data === 'object') {
        const qd = qtRes.value.data as Record<string, unknown>;
        const subs = Array.isArray(qd.vSubmarine) ? qd.vSubmarine : [];
        this.status.farm.deepSea.level = num(qd.level);
        this.status.farm.deepSea.coin = num(qd.coin);
        this.status.farm.deepSea.oil = num(qd.oil);
        this.status.farm.deepSea.submarines = subs
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((sb) => ({
            index: num(sb.index),
            level: num(sb.level),
            high: num(sb.high),
            status: num(sb.status) === 0 ? '待命' : '探险中',
          }));
      }
      if (qtOrderRes.status === 'fulfilled' && qtOrderRes.value?.ok && qtOrderRes.value.data && typeof qtOrderRes.value.data === 'object') {
        const qo = qtOrderRes.value.data as Record<string, unknown>;
        const ords = Array.isArray(qo.order) ? qo.order : [];
        this.status.farm.deepSea.orders = ords
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((o, i) => ({
            idx: i + 1,
            coin: num(o.addCoin),
            exp: num(o.addExp),
            status: num(o.status) === 1 ? '可提交 / 刷新中' : '已提交',
          }));
      }
    } catch (e) {
      this.log('farm', `获取我的农场异常：${e}`);
    }
    return true;
  }

  /** 1:1 还原原版 GetMyPasture：调用 mc.qzone.qq.com/cgi-bin/cgi_enter */
  async refreshRanchData(): Promise<boolean> {
    try {
      const r = await this.cgi.getPastureEnter();
      if (r.authExpired) {
        this.handleAuthExpired(r.message);
        return false;
      }
      if (r.ok && r.data && typeof r.data === 'object') {
        const d = r.data as Record<string, unknown>;
        this.lastRawEnter = d;
        const num = (v: unknown): number => {
          const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
          return Number.isFinite(n) ? n : 0;
        };
        const user = (d.user && typeof d.user === 'object' ? d.user : {}) as Record<string, unknown>;
        const money = num(user.money ?? d.money);
        const exp = num(user.exp);
        const flv = num(user.flv);
        const grass = num(d.animalFood ?? d.grass);
        const goldDiamond = num(d.goldDiamond);
        const userName = String(user.userName ?? user.nick ?? d.nick ?? '').trim();

        this.status.ranch.money = money;
        this.status.ranch.grass = grass;
        this.status.ranch.level = num(user.level) || expToLevel(exp);
        if (userName) {
          this.status.ranch.userName = userName;
          if (!this.status.farm.userName) this.status.farm.userName = userName;
          if (!this.status.nickname || this.status.nickname === this.status.qq) {
            this.status.nickname = userName;
          }
        }
        if (flv > 0 && this.status.farm.level === 0) {
          this.status.farm.level = flv;
        }
        this.status.ranch.wage = goldDiamond || num(d.wage ?? d.isWorkOff);

        const rawAnimals = d.animal ?? d.animals;
        if (Array.isArray(rawAnimals)) {
          this.status.ranch.animals = rawAnimals.map((x, i) => {
            const rec = (x && typeof x === 'object' ? x : {}) as Record<string, unknown>;
            const cId = num(rec.cId ?? rec.id);
            const meta = this.gamedata.animal(cId);
            const st = num(rec.status ?? rec.state);
            const stageName = meta?.stageTexts?.[st - 1] ?? (st > 0 ? `阶段${st}` : '正常');
            const growNext = num(rec.growTimeNext);
            const hungry = num(rec.hungry) > 0;
            const parts = [stageName];
            if (hungry) parts.push('饥饿');
            if (growNext > 0) parts.push(`约${Math.max(1, Math.round(growNext / 60))}分`);
            return {
              sId: num(rec.serial ?? rec.sId ?? i + 1),
              name: meta?.name || String(rec.name ?? rec.animalName ?? `动物#${cId}`),
              house: meta?.house ?? String(rec.house ?? 'wo'),
              level: meta?.level ?? num(rec.level ?? rec.cLevel),
              state: parts.join(' · '),
            };
          });
        }

        const fr = this.dig(d, [['friends'], ['friendList']]) as unknown;
        if (Array.isArray(fr)) {
          this.status.ranch.friends = fr.map((x) => {
            const rec = (x && typeof x === 'object' ? x : {}) as Record<string, unknown>;
            return {
              nick: String(rec.nick ?? rec.nickname ?? rec.name ?? ''),
              level: num(rec.level),
              rushIn: rec.rushIn != null ? num(rec.rushIn) : null,
            };
          });
        }
        const hu = this.dig(d, [['hunter'], ['hunterName']]);
        if (typeof hu === 'string' && hu) {
          this.status.ranch.hunter = hu;
        } else if (d.parade && typeof d.parade === 'object') {
          const p = d.parade as Record<string, unknown>;
          this.status.ranch.hunter = num(p.p) > 0 ? '巡游中' : '空闲';
        }
        const pg = this.dig(d, [['progress'], ['scanProgress']]);
        if (typeof pg === 'string' && pg) this.status.ranch.progress = pg;

        // 解析科研槽（researchext.den + researchext.shed）
        const rext = d.researchext as Record<string, unknown> | undefined;
        if (rext && typeof rext === 'object') {
          const nowSec = Math.floor(this.session.now() / 1000);
          const mapSlots = (arr: unknown, house: 'wo' | 'pe') =>
            Array.isArray(arr)
              ? arr.map((item, idx) => {
                  const rec = (item && typeof item === 'object' ? item : {}) as Record<string, unknown>;
                  const aid = num(rec.animalid);
                  const endT = num(rec.endtime);
                  const meta = aid > 0 ? this.gamedata.animal(aid) : undefined;
                  const leftMin = endT > nowSec ? Math.round((endT - nowSec) / 60) : 0;
                  return {
                    slot: `${house === 'wo' ? '窝' : '棚'}科研 #${idx + 1}`,
                    house,
                    animalName: aid > 0 ? (meta?.name || `动物#${aid}`) : '空闲',
                    state: aid <= 0 ? '未科研' : (leftMin > 0 ? `进行中 · 剩${leftMin}分` : '可收获'),
                  };
                })
              : [];
          this.status.ranch.research = [
            ...mapSlots(rext.den, 'wo'),
            ...mapSlots(rext.shed, 'pe'),
          ];
        }

        const uIdStr = String(user.uId ?? this.session.uId ?? '');
        if (uIdStr) {
          // 1:1 还原原版 饲养大厅 / 栖息大树 / 精灵花园
          const [hiRes, birdRes, spRes] = await Promise.allSettled([
            this.cgi.getPastureHighAnimals(uIdStr),
            this.cgi.getPastureBirds(uIdStr),
            this.cgi.getPastureSprites(),
          ]);
          if (hiRes.status === 'fulfilled' && hiRes.value.ok && hiRes.value.data && typeof hiRes.value.data === 'object') {
            const hd = hiRes.value.data as Record<string, unknown>;
            this.lastRawHighAnimals = hd;
            const aList = Array.isArray(hd.animalJson) ? hd.animalJson : [];
            const fList = Array.isArray(hd.feedListJson) ? hd.feedListJson : [];
            const feedMap = new Map<number, Record<string, unknown>>();
            for (const f of fList) {
              if (f && typeof f === 'object') feedMap.set(num((f as Record<string, unknown>).aid), f as Record<string, unknown>);
            }
            const HIGH_NAMES: Record<number, string> = { 1: '高级动物#1', 2: '高级动物#2', 3: '高级动物#3' };
            this.status.ranch.highAnimals = aList
              .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
              .map((rec) => {
                const aid = num(rec.aid);
                const feed = feedMap.get(aid);
                const fStatus = feed ? num(feed.status) : -1;
                return {
                  aid,
                  name: this.gamedata.animal(aid)?.name || HIGH_NAMES[aid] || `高级动物#${aid}`,
                  stars: num(rec.stars),
                  status: fStatus === 0 ? '待饲养 / 空闲' : fStatus > 0 ? '饲养中' : '已解锁',
                };
              });
          }
          if (birdRes.status === 'fulfilled' && birdRes.value.ok && birdRes.value.data && typeof birdRes.value.data === 'object') {
            const bd = birdRes.value.data as Record<string, unknown>;
            const bList = Array.isArray(bd.list) ? bd.list : [];
            this.lastRawBirds = bList.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
            this.status.ranch.birds = bList
              .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
              .map((rec) => ({
                id: num(rec.id),
                name: String(rec.name ?? `飞鸟#${num(rec.id)}`),
                lv: num(rec.lv),
                rank: num(rec.rank),
                status: num(rec.status) === 1 ? '栖息中 / 可派遣' : num(rec.status) === 2 ? '觅食中' : `状态${num(rec.status)}`,
              }));
          }
          if (spRes.status === 'fulfilled' && spRes.value.ok && spRes.value.data && typeof spRes.value.data === 'object') {
            const sd = spRes.value.data as Record<string, unknown>;
            const sList = Array.isArray(sd.spriteData) ? sd.spriteData : [];
            this.lastRawSprites = sList.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
            this.status.ranch.sprites = sList
              .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
              .map((rec) => ({
                id: num(rec.spriteId ?? rec.id),
                name: String(rec.name ?? `精灵#${num(rec.spriteId)}`),
                lv: num(rec.spriteLV ?? rec.lv),
                star: num(rec.starlv),
                mood: num(rec.mood),
                close: num(rec.close),
                playTime: num(rec.playTime),
              }));
          }
        }
      } else {
        this.log('ranch', `获取我的牧场数据失败：${r.message}`);
      }

      // 1:1 还原原版牧场好友列表：mc.qzone.qq.com/cgi-bin/cgi_farm_getFriendList?mod=friend
      const fl = await this.cgi.getPastureFriendList();
      if (fl.authExpired) {
        this.handleAuthExpired(fl.message);
        return false;
      }
      if (fl.ok && Array.isArray(fl.data)) {
        const num = (v: unknown): number => {
          const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
          return Number.isFinite(n) ? n : 0;
        };
        const rawFriends = fl.data
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((rec) => {
            const pExp = num(rec.pastrueExp ?? rec.pastureExp);
            const fExp = num(rec.exp);
            const rLv = num(rec.level) || expToLevel(pExp) || expToLevel(fExp);
            const fLv = expToLevel(fExp);
            const nick = String(rec.userName || rec.nickname || rec.nick || rec.uin || '').trim();
            return {
              qq: num(rec.uin),
              uid: num(rec.uId),
              nick: nick || String(rec.uId ?? ''),
              farmLevel: fLv,
              ranchLevel: rLv,
              rushIn: rec.rushIn != null ? num(rec.rushIn) : null,
            };
          });
        this.cachedFriends = rawFriends.map(({ qq, uid, nick, farmLevel, ranchLevel }) => ({ qq, uid, nick, farmLevel, ranchLevel }));
        const friends = rawFriends
          .map(({ qq, uid, nick, ranchLevel, rushIn }) => ({ qq, uid, nick, level: ranchLevel, rushIn }))
          .sort((a, b) => b.level - a.level);
        this.status.ranch.friends = friends;
        this.status.ranch.progress = `好友 ${friends.length} 人`;
      }
    } catch (e) {
      this.log('ranch', `获取我的牧场异常：${e}`);
    }
    return true;
  }

  shopCrops(page = 0, size = 50) {
    const all = this.gamedata.crops;
    return { total: all.length, page, size, rows: all.slice(page * size, (page + 1) * size) };
  }

  /** 1:1 牧场商店（TMCShopForm：全量动物幼崽与牧场道具目录） */
  async shopAnimals(page = 0, size = 50): Promise<{
    total: number;
    page: number;
    size: number;
    rows: Array<Record<string, unknown>>;
    items: Array<{ id: number; name: string; price: number; desc: string }>;
  }> {
    const all = this.gamedata.animals;
    const rows = all.slice(page * size, (page + 1) * size).map((a) => ({
      id: a.id,
      name: a.name,
      house: a.house,
      level: a.level,
      price: a.buyPrice,
      produceMoney: a.produceMoney,
      produceExp: a.produceExp,
      growHours: Math.round((a.produceMinutes / 60) * 10) / 10,
    }));
    let items: Array<{ id: number; name: string; price: number; desc: string }> = [];
    if (this.session.loggedIn) {
      const r = await this.cgi.callMC('MCItems', {});
      if (!r.authExpired && Array.isArray(r.data)) {
        items = r.data
          .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
          .map((rec) => ({
            id: Number(rec.itemId ?? rec.id ?? 0),
            name: String(rec.itemName ?? rec.name ?? `道具#${rec.itemId ?? rec.id}`),
            price: Number(rec.price ?? rec.qd ?? 0),
            desc: String(rec.depict ?? rec.desc ?? ''),
          }))
          .filter((x) => x.id > 0);
      }
    }
    return { total: all.length, page, size, rows, items };
  }

  async buyAnimal(cId: number, num: number, cType = 1): Promise<string> {
    const r = await this.cgi.buyAnimal(cId, num, cType);
    if (r.authExpired) this.handleAuthExpired(r.message);
    if (!r.ok && /金币不够|金币不足|金钻不足|点券不足/.test(r.raw)) {
      this.strike(STRIKE_RANCH);
    }
    this.noteAction(`购买幼崽${cId}×${num}`);
    this.log('ranch', `牧场商店购买幼崽 #${cId} × ${num}：${r.message}`);
    return r.message;
  }

  async buyMcItem(itemId: number): Promise<string> {
    const r = await this.cgi.callMC('MCBuyItem', { itemId, yellow: 0, skinBool: 0, msgBool: 0 });
    if (r.authExpired) this.handleAuthExpired(r.message);
    this.noteAction(`购买牧场道具#${itemId}`);
    this.log('ranch', `牧场商店购买道具 #${itemId}：${r.message}`);
    return r.message;
  }

  /** 1:1 牧场背包（TMyMCBags：幼崽 + 牧场道具/罐头 + 飞鸟碎片） */
  async mcBagData(): Promise<{
    cubs: Array<{ id: number; name: string; house: string; level: number; num: number; lock: boolean; price: number }>;
    tools: Array<{ id: number; name: string; num: number; desc: string }>;
  }> {
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    const [pkgRes, itemRes] = await Promise.all([
      this.cgi.getPasturePackage(),
      this.cgi.callMC('MyMCItems', {}),
    ]);
    if (pkgRes.authExpired) this.handleAuthExpired(pkgRes.message);
    const rawCubs = Array.isArray(pkgRes.data) ? pkgRes.data : [];
    const cubs: Array<{ id: number; name: string; house: string; level: number; num: number; lock: boolean; price: number }> = [];
    const tools: Array<{ id: number; name: string; num: number; desc: string }> = [];
    for (const item of rawCubs) {
      if (!item || typeof item !== 'object') continue;
      const rec = item as Record<string, unknown>;
      const amount = num(rec.num ?? rec.amount ?? rec.count);
      if (amount <= 0) continue;
      const id = num(rec.cId ?? rec.id ?? rec.tId);
      const meta = this.gamedata.animal(id);
      const isCub = Boolean(meta) || ('cId' in rec && id >= 1000);
      if (!isCub) {
        tools.push({
          id,
          name: String(rec.tName ?? rec.cName ?? rec.name ?? `牧场道具#${id}`),
          num: amount,
          desc: String(rec.depict ?? rec.desc ?? ''),
        });
      } else {
        cubs.push({
          id,
          name: meta?.name || String(rec.cName ?? rec.name ?? `幼崽#${id}`),
          house: meta?.house ?? 'wo',
          level: meta?.level ?? num(rec.level),
          num: amount,
          lock: num(rec.isLock ?? rec.lock) > 0,
          price: meta?.buyPrice ?? num(rec.price),
        });
      }
    }
    if (!itemRes.authExpired && Array.isArray(itemRes.data)) {
      for (const item of itemRes.data) {
        if (!item || typeof item !== 'object') continue;
        const rec = item as Record<string, unknown>;
        const amount = num(rec.num ?? rec.amount ?? rec.count ?? 1);
        const id = num(rec.itemId ?? rec.tId ?? rec.id);
        if (id > 0 && amount > 0 && !tools.some((t) => t.id === id)) {
          tools.push({
            id,
            name: String(rec.itemName ?? rec.tName ?? rec.name ?? `牧场道具#${id}`),
            num: amount,
            desc: String(rec.depict ?? rec.desc ?? ''),
          });
        }
      }
    }
    return { cubs, tools };
  }

  async sellMcCubs(items: Array<{ id: number; num: number }>, saleAll = false): Promise<string> {
    if (saleAll) {
      const r = await this.cgi.callMC('SaleAllCub', { type: 0, uIdx: this.session.uId || this.session.qq });
      if (r.authExpired) this.handleAuthExpired(r.message);
      this.noteAction('一键出售牧场幼崽');
      this.log('ranch', `一键出售牧场未锁定幼崽：${r.message}`);
      return r.message;
    }
    let lastMsg = '未选择幼崽';
    for (const it of items) {
      const r = await this.cgi.callMC('SaleCub', { id: it.id, num: it.num, type: 1, uIdx: this.session.uId || this.session.qq });
      if (r.authExpired) { this.handleAuthExpired(r.message); return r.message; }
      lastMsg = r.message;
    }
    this.noteAction(`卖出幼崽(${items.length}种)`);
    this.log('ranch', `卖出牧场幼崽(${items.length}种)：${lastMsg}`);
    return lastMsg;
  }

  async raiseMcCub(cId: number, num = 1): Promise<string> {
    const r = await this.cgi.mcRaiseCub(cId, num, this.session.uId || this.session.qq);
    if (r.authExpired) this.handleAuthExpired(r.message);
    this.noteAction(`放养幼崽#${cId}`);
    this.log('ranch', `放养幼崽 #${cId} × ${num}：${r.message}`);
    return r.message;
  }

  async toggleStorageLock(tab: 'crop' | 'fish' | 'product' | 'made' | 'cub', itemId: number, lock: boolean): Promise<string> {
    let r;
    if (tab === 'fish') {
      r = await this.cgi.fishRepLock(itemId, lock ? 1 : 0, 1);
    } else if (tab === 'product' || tab === 'cub') {
      r = await this.cgi.callMC('LockAnimal', { target: tab === 'cub' ? 1 : 2, cId: itemId, locktype: lock ? 1 : 0 });
    } else {
      r = await this.cgi.callNC('LockCrop', { place: 1, crop: itemId, locktype: lock ? 1 : 0 });
    }
    if (r.authExpired) this.handleAuthExpired(r.message);
    const actText = `${lock ? '锁定' : '解锁'} #${itemId}`;
    this.noteAction(actText);
    this.log(tab === 'product' || tab === 'cub' ? 'ranch' : 'farm', `${actText}：${r.message}`);
    return r.message;
  }

  async bagData(): Promise<{
    seeds: Array<{ id: number; name: string; num: number; lockPlant: boolean; lockSell: boolean; level: number }>;
    tools: Array<{ id: number; name: string; num: number; desc: string }>;
    fishtools: Array<{ id: number; name: string; num: number; desc: string }>;
  }> {
    const us = await this.cgi.getUserSeed(true);
    if (us.authExpired) this.handleAuthExpired(us.message);
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    const raw = Array.isArray(us.data) ? us.data : [];
    const seeds: Array<{ id: number; name: string; num: number; lockPlant: boolean; lockSell: boolean; level: number }> = [];
    const tools: Array<{ id: number; name: string; num: number; desc: string }> = [];
    const fishtools: Array<{ id: number; name: string; num: number; desc: string }> = [];
    for (const item of raw) {
      if (!item || typeof item !== 'object') continue;
      const rec = item as Record<string, unknown>;
      const type = num(rec.type);
      const amount = num(rec.amount ?? rec.num ?? rec.count);
      if (amount <= 0) continue;
      if (type === 1 || ('cId' in rec && type !== 3 && type !== 24)) {
        const id = num(rec.cId ?? rec.id ?? rec.seedId);
        const lock = num(rec.isLock ?? rec.lock);
        seeds.push({
          id,
          name: String(rec.cName ?? rec.name ?? CROP_NAMES[String(id)] ?? `种子#${id}`),
          num: amount,
          lockSell: (lock & 1) !== 0,
          lockPlant: (lock & 2) !== 0,
          level: num(rec.level),
        });
      } else if (type === 24) {
        const id = num(rec.tId ?? rec.id ?? rec.cId);
        fishtools.push({
          id,
          name: String(rec.tName ?? rec.cName ?? rec.name ?? `鱼食#${id}`),
          num: amount,
          desc: String(rec.depict ?? rec.tDesc ?? ''),
        });
      } else {
        const id = num(rec.tId ?? rec.id ?? rec.cId);
        tools.push({
          id,
          name: String(rec.tName ?? rec.cName ?? rec.name ?? `工具#${id}`),
          num: amount,
          desc: String(rec.depict ?? rec.tDesc ?? ''),
        });
      }
    }
    seeds.sort((a, b) => (a.level - b.level) || (a.id - b.id));
    return { seeds, tools, fishtools };
  }

  async storageData(tab: 'crop' | 'fish' | 'product' | 'made' | 'stone'): Promise<{
    items: Array<{
      id: number;
      name: string;
      num: number;
      price: number;
      level: number;
      state: string;
      depth?: string;
      area?: string;
      desc?: string;
    }>;
    error?: string;
  }> {
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    if (tab === 'crop') {
      const r = await this.cgi.getUserCrop(true);
      if (r.authExpired) this.handleAuthExpired(r.message);
      if (!r.ok || !r.data || typeof r.data !== 'object') {
        return { items: this.cachedStorage.get(tab) ?? [], error: r.message || '读取果实仓库失败' };
      }
      const d = r.data as Record<string, unknown>;
      const list = Array.isArray(d.crop) ? d.crop : [];
      const items = list
        .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        .filter((rec) => num(rec.amount) > 0 && num(rec.type) === 1)
        .map((rec) => {
          const id = num(rec.cId ?? rec.id);
          const locked = num(rec.isLock) > 0;
          const meta = this.gamedata.crop(id);
          return {
            id,
            name: String(rec.cName ?? rec.name ?? meta?.name ?? CROP_NAMES[String(id)] ?? `作物#${id}`),
            num: num(rec.amount),
            price: num(rec.price) || (meta?.sellPrice ?? 0),
            level: num(rec.level) || (meta?.level ?? 0),
            state: locked ? '已锁定' : '可出售',
          };
        })
        .sort((a, b) => (a.level - b.level) || (a.id - b.id));
      this.cachedStorage.set(tab, items);
      return { items };
    }
    if (tab === 'made') {
      // 1:1 原版 TMyStorage.MyRecipeView：调用 NCMyWorkList (cgi_farm_work_productList)
      const r = await this.cgi.getWorkProductList(true);
      if (r.authExpired) this.handleAuthExpired(r.message);
      if (!r.ok || !r.data || typeof r.data !== 'object') {
        return { items: this.cachedStorage.get(tab) ?? [], error: r.message || '读取加工坊成品失败' };
      }
      const d = r.data as Record<string, unknown>;
      const list = Array.isArray(d.product) ? d.product : [];
      const items = list
        .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        .filter((rec) => num(rec.num ?? rec.amount) > 0)
        .map((rec) => {
          const id = num(rec.id ?? rec.cId);
          const locked = num(rec.lock ?? rec.isLock) > 0;
          const meta = this.gamedata.recipe(id);
          return {
            id,
            name: String(rec.name ?? meta?.name ?? `成品#${id}`),
            num: num(rec.num ?? rec.amount),
            price: num(rec.price) || (meta?.sellPrice ?? 0),
            level: meta?.level ?? 0,
            state: locked ? '已锁定' : '可出售',
            desc: meta?.desc,
          };
        })
        .sort((a, b) => (a.level - b.level) || (a.id - b.id));
      this.cachedStorage.set(tab, items);
      return { items };
    }
    if (tab === 'stone') {
      // 1:1 原版 TMyStorage 深海探险矿石页签：解析 NCQTHome 返回的 vt* 矿石与道具
      const r = await this.cgi.getDeepSeaIndex(true);
      if (r.authExpired) this.handleAuthExpired(r.message);
      if (!r.ok || !r.data || typeof r.data !== 'object') {
        return { items: this.cachedStorage.get(tab) ?? [], error: r.message || '读取深海探险矿石失败' };
      }
      const d = r.data as Record<string, unknown>;
      const items: Array<{
        id: number;
        name: string;
        num: number;
        price: number;
        level: number;
        state: string;
        depth?: string;
        area?: string;
        desc?: string;
      }> = [];
      for (const [k, v] of Object.entries(d)) {
        const m = k.match(/^vt(\d+)$/);
        if (!m) continue;
        const count = num(v);
        if (count <= 0) continue;
        const id = parseInt(m[1], 10);
        const meta = this.gamedata.stone(id);
        items.push({
          id,
          name: meta?.name || `矿石#${id}`,
          num: count,
          price: 0,
          level: 0,
          state: '矿石',
          depth: meta?.depth ?? '—',
          area: meta?.area ?? '深海探险',
          desc: meta?.desc,
        });
      }
      items.sort((a, b) => (a.level - b.level) || (a.id - b.id));
      this.cachedStorage.set(tab, items);
      return { items };
    }
    if (tab === 'fish') {
      const r = await this.cgi.fishUserRep(true);
      if (r.authExpired) this.handleAuthExpired(r.message);
      if (!r.ok || !Array.isArray(r.data)) {
        return { items: this.cachedStorage.get(tab) ?? [], error: r.message || '读取成鱼仓库失败' };
      }
      const items = r.data
        .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        .filter((rec) => num(rec.num ?? rec.amount) > 0)
        .map((rec) => {
          const id = num(rec.fid ?? rec.id);
          const locked = num(rec.lock ?? rec.isLock) > 0;
          const meta = this.gamedata.fish(id);
          return {
            id,
            name: String(rec.name ?? meta?.name ?? `成鱼#${id}`),
            num: num(rec.num ?? rec.amount),
            price: num(rec.price) || (meta?.sellPrice ?? 0),
            level: num(rec.level) || (meta?.level ?? 0),
            state: locked ? '已锁定' : '可出售',
          };
        })
        .sort((a, b) => (a.level - b.level) || (a.id - b.id));
      this.cachedStorage.set(tab, items);
      return { items };
    }
    // tab === 'product'（牧场副产品）
    const r = await this.cgi.getPastureRepertory(true);
    if (r.authExpired) this.handleAuthExpired(r.message);
    if (!r.ok || !Array.isArray(r.data)) {
      return { items: this.cachedStorage.get(tab) ?? [], error: r.message || '读取牧场仓库失败' };
    }
    const items = r.data
      .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
      .filter((rec) => num(rec.amount ?? rec.num) > 0)
      .map((rec) => {
        const id = num(rec.cId ?? rec.id);
        const locked = num(rec.isLock ?? rec.lock) > 0;
        const meta = this.gamedata.animal(id);
        return {
          id,
          name: String(rec.cName ?? rec.name ?? meta?.name ?? `副产品#${id}`),
          num: num(rec.amount ?? rec.num),
          price: num(rec.price) || (meta?.produceMoney ?? 0),
          level: num(rec.lv ?? rec.level) || (meta?.level ?? 0),
          state: locked ? '已锁定' : '可出售',
        };
      })
      .sort((a, b) => (a.level - b.level) || (a.id - b.id));
    this.cachedStorage.set(tab, items);
    return { items };
  }

  async storageItems(tab: 'crop' | 'fish' | 'product' | 'made' | 'stone'): Promise<Array<{
    id: number;
    name: string;
    num: number;
    price: number;
    level: number;
    state: string;
    depth?: string;
    area?: string;
    desc?: string;
  }>> {
    const res = await this.storageData(tab);
    return res.items;
  }

  async buySeed(seedId: number, num: number): Promise<string> {
    const r = await this.cgi.buySeed(seedId, num);
    if (r.authExpired) this.handleAuthExpired(r.message);
    if (!r.ok && /金币不足|点券不足|余额不足/.test(r.raw)) {
      this.strike(STATE_TEXT.striking);
    }
    this.noteAction(`购买种子${seedId}×${num}`);
    this.log('farm', `购买种子：${r.message}`);
    return r.message;
  }

  async sellSeeds(items: Array<{ id: number; num: number }>): Promise<string> {
    const r = await this.cgi.seedSell(items);
    if (r.authExpired) this.handleAuthExpired(r.message);
    this.noteAction('卖出种子');
    this.log('farm', `您确定要出售背包中的种子吗？ → ${r.message}`);
    return r.message;
  }

  async sellStorageCategory(
    tab: 'crop' | 'fish' | 'product' | 'made' | 'stone',
    selected?: Array<{ id: number; num: number }>,
  ): Promise<string> {
    const uId = this.session.uId || String((this.lastRawFarm?.user as Record<string, unknown> | undefined)?.uId ?? '');
    if (!uId) return '账号尚未同步完成，请稍后重试';
    if (tab === 'stone') return '深海探险矿石不支持直接出售';

    // 选中单项/批量卖出（1:1 TMyStorage SaleCrop / FishSale / NCWorkSale / SaleAnimal）
    if (Array.isArray(selected) && selected.length > 0) {
      if (tab === 'fish') {
        const ids = selected.map((x) => x.id).filter((id) => id > 0);
        if (!ids.length) return '未选择有效成鱼';
        const r = await this.cgi.fishSale(ids);
        if (r.authExpired) this.handleAuthExpired(r.message);
        this.noteAction(`卖出选中成鱼(${ids.length}种)`);
        this.log('farm', `卖出选中成鱼(${ids.length}种)：${r.message}`);
        return r.message;
      }
      let okCount = 0;
      let lastMsg = '';
      for (const it of selected) {
        if (it.id <= 0 || it.num <= 0) continue;
        const r = tab === 'crop'
          ? await this.cgi.farmSaleCrop(it.id, it.num, uId)
          : tab === 'made'
            ? await this.cgi.workSale(it.id, it.num)
            : await this.cgi.mcSaleProduct(it.id, it.num, uId, 0);
        if (r.authExpired) { this.handleAuthExpired(r.message); return r.message; }
        if (r.ok) okCount++;
        lastMsg = r.data && typeof r.data === 'object'
          ? String((r.data as Record<string, unknown>).direction ?? r.message)
          : r.message;
      }
      const label = tab === 'crop' ? '果实' : tab === 'made' ? '加工坊成品' : '副产品';
      this.noteAction(`卖出选中${label}(${okCount}/${selected.length})`);
      this.log(tab === 'product' ? 'ranch' : 'farm', `卖出选中${label} ${okCount}/${selected.length} 项：${lastMsg || '完成'}`);
      return `已处理 ${okCount}/${selected.length} 项${lastMsg ? `（${lastMsg}）` : ''}`;
    }

    if (tab === 'crop') {
      const r = await this.cgi.farmSaleAllCrops(uId);
      if (r.authExpired) this.handleAuthExpired(r.message);
      this.noteAction('一键出售未锁定作物');
      const msg = r.data && typeof r.data === 'object' ? String((r.data as Record<string, unknown>).direction ?? r.message) : r.message;
      this.log('farm', `出售仓库未锁定作物：${msg}`);
      return msg;
    }
    if (tab === 'fish') {
      const items = await this.storageItems('fish');
      const unlocked = items.filter((i) => i.state !== '已锁定').map((i) => i.id);
      if (!unlocked.length) return '没有可出售的未锁定成鱼';
      const r = await this.cgi.fishSale(unlocked);
      if (r.authExpired) this.handleAuthExpired(r.message);
      this.noteAction('出售未锁定成鱼');
      this.log('farm', `出售仓库成鱼(${unlocked.length}种)：${r.message}`);
      return r.message;
    }
    if (tab === 'made') {
      const items = await this.storageItems('made');
      const unlocked = items.filter((i) => i.state !== '已锁定');
      if (!unlocked.length) return '没有可出售的未锁定加工坊成品';
      return this.sellStorageCategory('made', unlocked.map((i) => ({ id: i.id, num: i.num })));
    }
    if (tab === 'product') {
      const r = await this.cgi.mcSaleProduct(0, 0, uId, 1);
      if (r.authExpired) this.handleAuthExpired(r.message);
      this.noteAction('一键出售未锁定副产品');
      const msg = r.data && typeof r.data === 'object' ? String((r.data as Record<string, unknown>).direction ?? r.message) : r.message;
      this.log('ranch', `出售牧场仓库副产品：${msg}`);
      return msg;
    }
    return '当前分类暂无可一键出售项';
  }

  async lockSeeds(kind: 'plant' | 'sell', ids: number[]): Promise<string> {
    const r = await this.cgi.setLock(kind, ids);
    if (r.authExpired) this.handleAuthExpired(r.message);
    this.noteAction(kind === 'plant' ? '锁（种植）' : '锁（出售）');
    this.log('farm', `${kind === 'plant' ? '锁定后将不播种' : '锁定后将不卖出'} → ${r.message}`);
    return r.message;
  }

  /** 1:1 好友农场与牧场实地查看（双击好友进入对方农牧场） */
  async inspectFriend(uid: string, qq: string): Promise<{
    ok: boolean;
    message?: string;
    farm: {
      userName: string;
      level: number;
      dog: string;
      lands: Array<{ landId: number; place: number; cropId: number; seedName: string; stage: number; state: string; weed: number; pest: number; dry: boolean; canSteal: boolean; landLabel?: string; landColor?: string; landTier?: number }>;
    };
    ranch: {
      userName: string;
      level: number;
      grass: number;
      hunter: string;
      mosquito: number;
      poop: number;
      animals: Array<{ serial: number; cId: number; name: string; house: string; stage: number; state: string; canPost: boolean; canSteal: boolean }>;
    };
  }> {
    const emptyRes = {
      ok: false,
      message: '账号尚未登录',
      farm: { userName: '', level: 0, dog: '—', lands: [] },
      ranch: { userName: '', level: 0, grass: 0, hunter: '—', mosquito: 0, poop: 0, animals: [] },
    };
    if (!this.session.loggedIn) return emptyRes;
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    const [fRes, rRes] = await Promise.all([
      this.cgi.farmGetFriendIndex(uid, qq),
      this.cgi.getPastureEnter(uid, qq),
    ]);
    if (fRes.authExpired || rRes.authExpired) {
      this.handleAuthExpired(fRes.authExpired ? fRes.message : rRes.message);
      return { ...emptyRes, message: '授权已过期' };
    }
    const farmData = (fRes.data && typeof fRes.data === 'object' ? fRes.data : {}) as Record<string, unknown>;
    const fUser = (farmData.user && typeof farmData.user === 'object' ? farmData.user : farmData) as Record<string, unknown>;
    const dogObj = (farmData.dog && typeof farmData.dog === 'object' ? farmData.dog : {}) as Record<string, unknown>;
    const dogId = num(dogObj.dogId);
    const dog = dogId > 0 ? (num(dogObj.isHungry) === 1 ? '饥饿' : '看门中') : '无狗';
    const rawLands = Array.isArray(farmData.farmlandStatus) ? (farmData.farmlandStatus as Array<Record<string, unknown>>) : [];
    const lands = rawLands.map((l, i) => {
      const landMeta = resolveFarmLandMeta(l, false);
      const cropId = num(l.a);
      const stage = num(l.b);
      const crop = cropId > 0 ? this.gamedata.crop(cropId) : undefined;
      const seedName = cropId > 0 ? (crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`) : '空地';
      const weed = num(l.f);
      const pest = num(l.g);
      const dry = cropId > 0 && stage >= 1 && stage < 6 && num(l.h) === 0;
      const canSteal = cropId > 0 && stage === 6 && num(l.m) > num(l.l);
      const state = cropId <= 0 ? '空地' : stage === 6 ? (canSteal ? '可偷取' : '已成熟') : stage === 7 ? '已枯萎' : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
      return { landId: i + 1, place: i, cropId, seedName, stage, state, weed, pest, dry, canSteal, landLabel: landMeta.landLabel, landColor: landMeta.landColor, landTier: landMeta.landTier };
    });

    const rData = (rRes.data && typeof rRes.data === 'object' ? rRes.data : {}) as Record<string, unknown>;
    const rUser = (rData.user && typeof rData.user === 'object' ? rData.user : rData) as Record<string, unknown>;
    const bads = Array.isArray(rData.badinfo) ? (rData.badinfo as Array<Record<string, unknown>>) : [];
    let mosquito = 0;
    let poop = 0;
    for (const b of bads) {
      if (num(b.type) === 1) mosquito += num(b.num);
      if (num(b.type) === 2) poop += num(b.num);
    }
    const parade = rData.parade as Record<string, unknown> | undefined;
    const hunter = parade && num(parade.p) > 0 ? '巡游中' : '空闲';
    const rawAnimals = Array.isArray(rData.animal) ? (rData.animal as Array<Record<string, unknown>>) : [];
    const animals = rawAnimals.map((a, i) => {
      const cId = num(a.cId ?? a.id);
      const st = num(a.status ?? a.state);
      const meta = this.gamedata.animal(cId);
      return {
        serial: num(a.serial ?? a.sId ?? i + 1),
        cId,
        name: meta?.name || `动物#${cId}`,
        house: meta?.house ?? 'wo',
        stage: st,
        state: meta?.stageTexts?.[st - 1] ?? (st === 3 ? '可赶产' : st === 5 ? '可偷取' : `阶段${st}`),
        canPost: st === 3,
        canSteal: st === 5,
      };
    });

    return {
      ok: true,
      farm: {
        userName: String(fUser.userName || fUser.nick || qq),
        level: num(fUser.level) || expToLevel(num(fUser.exp)),
        dog,
        lands,
      },
      ranch: {
        userName: String(rUser.userName || rUser.nick || qq),
        level: num(rUser.level) || expToLevel(num(rUser.pastrueExp ?? rUser.exp)),
        grass: num(rData.animalFood),
        hunter,
        mosquito,
        poop,
        animals,
      },
    };
  }

  /** 对单个好友执行手动农牧操作 */
  async executeFriendAction(
    uid: string,
    qq: string,
    kind: string,
    placeOrSerial = 0,
  ): Promise<{ ok: boolean; message: string }> {
    if (!this.session.loggedIn) return { ok: false, message: '账号未登录' };
    const uId = this.session.uId || this.session.qq;
    let r = null;
    let ch: 'farm' | 'ranch' = 'farm';
    if (kind === 'steal') r = await this.cgi.farmSteal(placeOrSerial, uid, uId);
    else if (kind === 'weed') r = await this.cgi.farmClearWeed(placeOrSerial, uid, uId);
    else if (kind === 'pest') r = await this.cgi.farmSpraying(placeOrSerial, uid, uId);
    else if (kind === 'water') r = await this.cgi.farmWater(placeOrSerial, uid, uId);
    else if (kind === 'doBadWeed') r = await this.cgi.farmDoBad(placeOrSerial, uid, uId, 'weed');
    else if (kind === 'doBadPest') r = await this.cgi.farmDoBad(placeOrSerial, uid, uId, 'pest');
    else if (kind === 'wishHelp') r = await this.cgi.callNC('NCHelpWish', { ownerId: uid, uId: uid });
    else if (kind === 'mcSteal') { ch = 'ranch'; r = await this.cgi.mcStealProduct(placeOrSerial, uid, uId); }
    else if (kind === 'mcPost') { ch = 'ranch'; r = await this.cgi.mcPostProduct(placeOrSerial, uid, uId); }
    else if (kind === 'mcMosquito') { ch = 'ranch'; r = await this.cgi.mcHelpPasture(1, uid, uId); }
    else if (kind === 'mcPoop') { ch = 'ranch'; r = await this.cgi.mcHelpPasture(2, uid, uId); }
    else if (kind === 'mcFeed') { ch = 'ranch'; r = await this.cgi.callMC('AddFriendFood', { ownerId: uid, uId: uid, foodnum: 100, type: 0, nick: qq }); }
    if (!r) return { ok: false, message: `未知好友操作: ${kind}` };
    if (r.authExpired) {
      this.handleAuthExpired(r.message);
      return { ok: false, message: r.message };
    }
    this.noteAction(`好友操作:${kind}`);
    this.log(ch, `手动好友操作 [${qq}/${kind}]：${r.message}`);
    return { ok: r.ok, message: r.message };
  }

  /** 1:1 时光小院（TimeYard）状态同步与操作 */
  async getTimeYardData(): Promise<{
    ok: boolean;
    message?: string;
    silver: number;
    level: number;
    rooms: Array<{ roomId: number; name: string; npcId: number; npcName: string; money: number; status: string }>;
    tasks: Array<{ taskId: number; npcId: number; roomId: number; title: string; reward: string; status: string }>;
  }> {
    if (!this.session.loggedIn) return { ok: false, message: '未登录', silver: 0, level: 0, rooms: [], tasks: [] };
    const num = (v: unknown): number => {
      const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
      return Number.isFinite(n) ? n : 0;
    };
    const [homeRes, taskRes] = await Promise.all([
      this.cgi.farmTimeYardHome(),
      this.cgi.farmTimeYardTaskHome(),
    ]);
    if (homeRes.authExpired || taskRes.authExpired) {
      this.handleAuthExpired(homeRes.authExpired ? homeRes.message : taskRes.message);
      return { ok: false, message: '授权已过期', silver: 0, level: 0, rooms: [], tasks: [] };
    }
    const hd = (homeRes.data && typeof homeRes.data === 'object' ? homeRes.data : {}) as Record<string, unknown>;
    const td = (taskRes.data && typeof taskRes.data === 'object' ? taskRes.data : {}) as Record<string, unknown>;
    const toList = (v: unknown): Array<Record<string, unknown>> => {
      if (Array.isArray(v)) return v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
      if (v && typeof v === 'object') {
        return Object.entries(v as Record<string, unknown>)
          .filter(([, val]) => Boolean(val && typeof val === 'object'))
          .map(([k, val]) => ({ _key: k, ...(val as Record<string, unknown>) }));
      }
      return [];
    };
    const npcList = toList(hd.npclist);
    const npcByRoom = new Map<number, Record<string, unknown>>();
    for (const n of npcList) {
      const rId = num(n.roomid ?? n.room ?? n.id ?? n._key);
      if (rId > 0) npcByRoom.set(rId, n);
    }
    const rawRooms = toList(hd.room ?? hd.rooms ?? hd.list);
    const rooms = (rawRooms.length ? rawRooms : npcList).map((rm, i) => {
      const rId = num(rm.roomid ?? rm.id ?? rm._key) || i + 1;
      const npc = npcByRoom.get(rId) ?? rm;
      const npcId = num(npc.npcid ?? npc.id);
      return {
        roomId: rId,
        name: String(rm.name ?? `房间 #${rId}`),
        npcId,
        npcName: String(npc.npcname ?? npc.name ?? (npcId > 0 ? `NPC#${npcId}` : '空闲')),
        money: num(rm.money ?? rm.silver ?? rm.coin ?? rm.output),
        status: num(rm.status ?? rm.state) > 0 ? '可收取/互动' : '正常',
      };
    });
    const formatTyReward = (raw: unknown, silverFallback: number): string => {
      const s = String(raw ?? '').trim();
      if (!s) return silverFallback ? `银子 ${silverFallback}` : '奖励';
      if (s.includes('_')) {
        return s.split(',').map((seg) => seg.split('_').pop()?.trim() || seg).filter(Boolean).join(' · ');
      }
      return s;
    };
    const rawTasks = toList(td.tasklist ?? td.tasks ?? td.task ?? td.list);
    const tasks = rawTasks.map((tk, i) => ({
      taskId: num(tk.id ?? tk.taskid ?? tk._key) || i + 1,
      npcId: num(tk.npcid),
      roomId: num(tk.roomid) || 1,
      title: String(tk.title ?? tk.desc ?? tk.name ?? `小院任务 #${i + 1}`),
      reward: formatTyReward(tk.reward, num(tk.silver)),
      status: num(tk.status) === 1 ? '可交付' : num(tk.status) === 2 ? '已完成' : '进行中',
    }));
    return {
      ok: true,
      silver: num(hd.silver ?? hd.money ?? hd.coin),
      level: num(hd.level ?? hd.lv ?? hd.yard_lv),
      rooms,
      tasks,
    };
  }

  async executeTimeYardAction(
    action: string,
    payload: { roomId?: number; npcId?: number; giftId?: number; itemId?: number } = {},
  ): Promise<{ ok: boolean; message: string }> {
    if (!this.session.loggedIn) return { ok: false, message: '未登录' };
    let r = null;
    if (action === 'roomMoney') r = await this.cgi.farmTimeRoomMoney(payload.roomId ?? 1);
    else if (action === 'freeSilver') r = await this.cgi.farmTimeFreeSilver();
    else if (action === 'onceDraw') r = await this.cgi.farmTimeOnceDraw();
    else if (action === 'talk') r = await this.cgi.farmTimeTalk(payload.npcId ?? 1, payload.roomId ?? 1);
    else if (action === 'taskCommit') r = await this.cgi.farmTimeTaskCommit(payload.npcId ?? 1, payload.roomId ?? 1);
    else if (action === 'favorGift') r = await this.cgi.farmTimeNPCFavorGift(payload.npcId ?? 1, payload.giftId ?? 1);
    else if (action === 'taskCancel') r = await this.cgi.callNC('NCTimeTaskCancel', { npcid: payload.npcId ?? 1, roomid: payload.roomId ?? 1 });
    else if (action === 'exCrop') r = await this.cgi.callNC('NCTimeExCrop', { itemid: payload.itemId ?? 1 });
    else if (action === 'xtUp') r = await this.cgi.callNC('NCTimeXTUp', { xtid: 1, itemid: payload.itemId ?? 1, itemnum: 1, needtype: 1, type: 1 });
    else if (action === 'xtDown') r = await this.cgi.callNC('NCTimeXTDown', { xtid: 1, type: 2 });
    if (!r) return { ok: false, message: `未知时光小院操作: ${action}` };
    if (r.authExpired) {
      this.handleAuthExpired(r.message);
      return { ok: false, message: r.message };
    }
    this.noteAction(`时光小院:${action}`);
    this.log('farm', `时光小院 [${action}]：${r.message}`);
    return { ok: r.ok, message: r.message };
  }

  snapshot(): AccountStatus {
    this.status.loggedIn = this.session.loggedIn;
    this.status.authExpired = this.session.authExpired;
    this.status.authMode = this.session.authMode();
    this.status.serverTime = this.session.now();
    return this.status;
  }
}
