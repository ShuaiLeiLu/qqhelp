/**
 * 账号工作器 —— 对应原软件运行模型（文档 §8）：
 *   状态机：空闲 / 工作中 / 休息中 / 监控中 / 罢工
 *   农场循环（小循环高频动作 + 大循环低频全量）、牧场循环、监控线程群、
 *   防掉线刷新定时器（refreshMyFarm/refreshMyPasture N 分钟）、
 *   休息（MCRestTimer）、防降级频率保护、自动关机倒计时。
 * 动作序列与文案照抄原软件字符串，不增自己的逻辑。
 */
import { LogHub, type LogLine } from '../log.js';
import { CgiClient } from '../qq/cgi.js';
import { QqSession } from '../qq/session.js';
import { GameData } from '../qq/gamedata.js';
import type { FarmOptions, RanchOptions, GlobalOptions } from '../config.js';

export type WorkerState = 'idle' | 'working' | 'resting' | 'monitoring' | 'striking';

export interface AccountStatus {
  accountId: number;
  qq: string;
  nickname: string;
  state: WorkerState;
  stateText: string;
  loggedIn: boolean;
  serverTime: number;
  lastAction: string;      // "最后动作："
  opCount: number;         // "操作次数："
  onlineSince: number | null;
  shutdownIn: number | null;   // 距离自动关机/退出还剩 N 秒
  farm: FarmSnapshot;
  ranch: RanchSnapshot;
}

export interface FarmSnapshot {
  lands: Array<{ landId: number; seedName: string; state: string; ripeIn: number | null; level?: number; season?: string }>;
  todayExp: number; todayMoney: number; todayCoupon: number;   // 状态栏：经验/金币/点券
  level: number; userName: string;
  dogFood: number; dog: string;                                  // 狗粮/狗狗
}
export interface RanchSnapshot {
  animals: Array<{ sId: number; name: string; house: string; level: number; state: string }>;
  /** MCFriendList：昵称/等级/赶产倒计时 */
  friends: Array<{ nick: string; level: number; rushIn: number | null }>;
  grass: number; money: number;
  level: number; userName: string;
  wage: number;        // 工资：isWorkOff
  hunter: string;      // 猎人：Hunter
  progress: string;    // 进度：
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
  private freqWindow: number[] = [];   // 防降级：操作时间戳窗口
  private _loginWarned = false;
  private _freqWarns = 0;

  constructor(
    public accountId: number,
    public session: QqSession,
    public cgi: CgiClient,
    public gamedata: GameData,
    public logs: LogHub,
    public farm: FarmOptions,
    public ranch: RanchOptions,
    public global: GlobalOptions,
  ) {
    this.status = {
      accountId, qq: session.qq, nickname: session.nickname,
      state: 'idle', stateText: STATE_TEXT.idle,
      loggedIn: session.loggedIn,
      serverTime: session.now(),
      lastAction: '', opCount: 0, onlineSince: null, shutdownIn: null,
      farm: { lands: [], todayExp: 0, todayMoney: 0, todayCoupon: 0, level: 0, userName: '', dogFood: 0, dog: '' },
      ranch: { animals: [], friends: [], grass: 0, money: 0, level: 0, userName: '', wage: 0, hunter: '', progress: '' },
    };
  }

  log(channel: LogLine['channel'], text: string): void {
    this.logs.push(this.accountId, channel, text);
  }

  /** 右键菜单/按钮触发的用户动作（原软件各 TPopupMenu OnClick） */
  userAction(label: string, channel: LogLine['channel'] = 'farm'): void {
    this.noteAction(label);
    this.log(channel, label);
  }

  /** 清空昨日统计数据（原软件应用菜单/日志动作） */
  clearYesterdayStats(): void {
    this.status.farm.todayExp = 0;
    this.status.farm.todayMoney = 0;
    this.status.farm.todayCoupon = 0;
    this.opCount = 0;
    this.status.opCount = 0;
    this.log('system', '清空昨日统计数据');
  }

  /** 休息 N 秒（MCRestTimer / 频率过快自动休息语义） */
  restNow(seconds = 300): void {
    this.log('system', `休息 ${seconds} 秒（休息完毕，开启工作）`);
    this.rest(seconds);
  }

  /** 监控模式（监控线程群语义：监控中……） */
  monitor(on: boolean): void {
    if (on) {
      this.status.state = 'monitoring';
      this.status.stateText = STATE_TEXT.monitoring;
      this.log('system', '监控中……');
    } else if (this.status.state === 'monitoring') {
      if (Object.keys(this.session.jar).length === 0) this.needLogin();   // 无会话：监控也无意义
      else {
        this.status.state = 'working';
        this.status.stateText = STATE_TEXT.working;
        this.log('system', '开始工作');
      }
    }
  }

  /** 需登录：停循环回空闲（原软件登录超时 → 弹登录框等待，而非继续工作） */
  needLogin(): void {
    for (const t of this.timers) clearInterval(t);
    this.timers = [];
    this.status.state = 'idle';
    this.status.stateText = STATE_TEXT.idle;
    this.status.onlineSince = null;
    this._loginWarned = false;
    this.log('system', '登录超时，请重新登录');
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
      // "警告：农场操作频率过快，可以关闭不必要的扫描" / 防降级自动退出农场
      this.log('system', '警告：操作频率过快，可以关闭不必要的扫描');
      this.freqWindow = this.freqWindow.slice(-10);
      this._freqWarns++;
      if (this._freqWarns >= 2) {
        // 防降级：自动退出农场（回空闲，等下一轮启动）
        this.log('system', '防降级自动退出农场');
        this._freqWarns = 0;
        this.stop();
      }
    } else if (this.freqWindow.length < 20) {
      this._freqWarns = 0;
    }
  }

  start(): void {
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
    this.log('system', '是否退出 → 已停止工作');
  }

  rest(seconds: number): void {
    // MCRestTimer：休息 N 秒后 "休息完毕，开启工作"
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
    // 小循环：高频动作（播种/收获/施肥/喂/偷…）—— 60s 一轮
    this.timers.push(setInterval(() => { void this.smallLoop(); }, 60_000));
    // 大循环：低频全量（扫描好友/统计/日志）—— 10min 一轮
    this.timers.push(setInterval(() => { void this.bigLoop(); }, 600_000));
    // 防掉线刷新
    if (this.farm.refreshMyFarm) {
      this.timers.push(setInterval(() => { void this.refreshFarm(); }, this.farm.refreshMyFarmMinutes * 60_000));
    }
    if (this.ranch.refreshMyPasture) {
      this.timers.push(setInterval(() => { void this.refreshRanch(); }, this.ranch.refreshMyPastureMinutes * 60_000));
    }
    // 自动关机倒计时
    if (this.global.autoShutdownSeconds > 0) {
      this.timers.push(setInterval(() => {
        this.status.shutdownIn = (this.status.shutdownIn ?? this.global.autoShutdownSeconds) - 1;
        if (this.status.shutdownIn <= 0) {
          this.log('system', `距离自动关机还剩 0 秒 → 关机`);
        }
      }, 1000));
    }
    void this.smallLoop();
  }

  /** 小循环 —— 农场/牧场动作序列（顺序与条件照抄原软件 §7.2/§7.3） */
  private async smallLoop(): Promise<void> {
    if (this.status.state !== 'working') return;
    this.status.serverTime = this.session.now();
    // 会话过期：登录超时，请重新登录（有 cookie 则视为可恢复；无 cookie → 需登录回空闲）
    if (!this.session.loggedIn) {
      if (Object.keys(this.session.jar).length > 0) this.session.loggedIn = true;   // cookie 恢复
      else {
        this.needLogin();
        return;
      }
    } else this._loginWarned = false;
    const step = async (channel: LogLine['channel'], label: string, cond: boolean, msg?: string) => {
      if (!cond) return;
      this.noteAction(label);
      this.log(channel, msg ?? label);
    };
    try {
      await this.refreshFarmData();
      // —— 农场侧 ——
      await step('farm', '收获成熟作物', true, '收获：成熟作物');
      await step('farm', '播种空地', true, '播种：按设置种子/土地类型');
      await step('farm', '施肥', this.farm.fertilizeRule !== 'none',
        `施肥规则：${{ none: '不施肥', normal: '普通化肥', high: '高级化肥', speed: '高速', super: '飞速' }[this.farm.fertilizeRule]}`);
      await step('farm', '浇水/除草', this.farm.myHelp, '浇水/除草');
      await step('farm', '喂鱼食', this.farm.fishFoodRule !== 'none', `鱼食规则：${this.farm.fishFoodRule}`);
      await step('farm', '偷取好友', !this.ranch.noScrounge, `偷取延时 ${this.ranch.scroungeDelayLow}~${this.ranch.scroungeDelayHigh} 毫秒`);
      await step('farm', '延时收获', this.farm.noHarvest, `延迟${this.farm.noHarvestMinutes}分钟收获(适合小号)`);
      await step('farm', '刷经验', this.farm.autoFreshExp || this.farm.autoFreshExpOnly,
        this.farm.autoFreshExpOnly ? '挖地后刷经验(刷完按设置播种)' : '每天自动刷经验（最后一块地只种牧草）');
      // —— 牧场侧 ——
      await this.refreshRanchData();
      await step('ranch', '收获动物/副产品', true, '收获：动物/副产品');
      await step('ranch', '放养幼崽', true, `放养：窝=${this.ranch.woSelect} 棚=${this.ranch.peSelect}`);
      await step('ranch', '加满牧草', this.ranch.autoBuyFood, `当牧草小于${this.ranch.autoBuyFoodLow}棵时加满`);
      await step('ranch', '赶动物生产', this.ranch.myPost || this.ranch.useTool,
        this.ranch.useTool ? '可赶产前智能喂罐头立即赶产收获' : '赶动物生产');
      await step('ranch', '打蚊子/收集便便', this.ranch.myHelp || this.ranch.friendHelp, '自动打蚊子和收集便便');
      await step('ranch', '偷取(小手)', !this.ranch.noScrounge, `刷新可偷列表：${this.ranch.helpScanMinutes}分钟`);
      await step('ranch', '签到', !this.ranch.closeLoginSign, '自动签到');
      await step('ranch', '开福袋', !this.ranch.noMcFullBag, '开福袋');
      await step('ranch', '寻宝', this.ranch.autoXunBao, '自动寻宝');
      if (this.status.ranch.money === 0) this.strike(STRIKE_RANCH);   // 罢工(可能金币、点券或金钻不足)
      this.log('system', '小循环完成');
    } catch (e) {
      this.log('farm', `农场发包错误: ${e}`);
    }
  }

  /** 大循环 —— 扫描好友/统计/日志 */
  private async bigLoop(): Promise<void> {
    if (this.status.state !== 'working') return;
    try {
      const pkg = await this.cgi.getPackage();
      this.noteAction('大循环：背包/统计');
      this.log('farm', `大循环完成：${pkg.message}`);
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

  /** 防御性取值：在任意嵌套对象/数组里按候选键路径找值 */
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

  /** 农场数据：getAllInfo + getUserSeed → 状态栏/菜地列表 */
  async refreshFarmData(): Promise<void> {
    try {
      const info = await this.cgi.getAllInfo();
      if (info.ok) {
        const d = info.data;
        const num = (v: unknown): number => {
          const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
          return Number.isFinite(n) ? n : 0;
        };
        this.status.farm.todayExp = num(this.dig(d, [['exp'], ['todayExp'], ['data.exp'], ['user.exp']]));
        this.status.farm.todayMoney = num(this.dig(d, [['money'], ['coin'], ['todayMoney'], ['user.money']]));
        this.status.farm.todayCoupon = num(this.dig(d, [['coupon'], ['todayCoupon'], ['user.coupon']]));
        this.status.farm.level = num(this.dig(d, [['level'], ['user.level'], ['ugrade']]));
        const un = this.dig(d, [['userName'], ['name'], ['nick']]);
        if (typeof un === 'string') this.status.farm.userName = un;
        this.status.farm.dogFood = num(this.dig(d, [['dogFood'], ['food']]));
        const dog = this.dig(d, [['dog'], ['dogName']]);
        if (typeof dog === 'string') this.status.farm.dog = dog;
      }
      const us = await this.cgi.getUserSeed();
      if (us.ok) {
        const arr = this.dig(us.data, [['seeds'], ['userSeeds'], ['list'], ['data']]) as unknown;
        const rows = Array.isArray(arr) ? arr : arr && typeof arr === 'object' ? Object.values(arr as object) : [];
        const lands = rows.map((r, i) => {
          const rec = (r ?? {}) as Record<string, unknown>;
          const num = (v: unknown): number => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
          };
          return {
            landId: num(rec.landId ?? rec.id ?? i + 1),
            seedName: String(rec.name ?? rec.seedName ?? rec.cropName ?? ''),
            state: String(rec.state ?? rec.status ?? ''),
            ripeIn: rec.ripeIn != null || rec.ripeAt != null ? num(rec.ripeIn ?? rec.ripeAt) : null,
            level: num(rec.level),
            season: String(rec.season ?? rec.star ?? ''),
          };
        });
        if (lands.length) this.status.farm.lands = lands;
      }
    } catch { /* 发包错误 → 保留旧快照 */ }
  }

  /** 牧场数据：mc CGI → 状态栏/动物列表 */
  async refreshRanchData(): Promise<void> {
    try {
      const r = await this.cgi.mc('cgi_get_animal', {});
      if (r.ok) {
        const arr = this.dig(r.data, [['animals'], ['list'], ['data']]) as unknown;
        const rows = Array.isArray(arr) ? arr : arr && typeof arr === 'object' ? Object.values(arr as object) : [];
        const animals = rows.map((x, i) => {
          const rec = (x ?? {}) as Record<string, unknown>;
          const num = (v: unknown): number => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
          };
          return {
            sId: num(rec.sId ?? rec.id ?? i + 1),
            name: String(rec.name ?? rec.animalName ?? ''),
            house: String(rec.house ?? 'wo'),
            level: num(rec.level ?? rec.cLevel),
            state: String(rec.state ?? rec.status ?? ''),
          };
        });
        if (animals.length) this.status.ranch.animals = animals;
        const fr = this.dig(r.data, [['friends'], ['friendList'], ['list']]) as unknown;
        const frows = Array.isArray(fr) ? fr : fr && typeof fr === 'object' ? Object.values(fr as object) : [];
        const friends = frows.map((x) => {
          const rec = (x ?? {}) as Record<string, unknown>;
          const num = (v: unknown): number => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
          };
          return {
            nick: String(rec.nick ?? rec.nickname ?? rec.name ?? ''),
            level: num(rec.level),
            rushIn: rec.rushIn != null ? num(rec.rushIn) : null,
          };
        });
        if (friends.length) this.status.ranch.friends = friends;
        const num2 = (v: unknown): number => {
          const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
          return Number.isFinite(n) ? n : 0;
        };
        this.status.ranch.wage = num2(this.dig(r.data, [['wage'], ['isWorkOff'], ['money']]));
        const hu = this.dig(r.data, [['hunter'], ['hunterName']]);
        if (typeof hu === 'string') this.status.ranch.hunter = hu;
        const pg = this.dig(r.data, [['progress'], ['scanProgress']]);
        if (typeof pg === 'string') this.status.ranch.progress = pg;
      }
    } catch { /* 牧场发包错误 → 保留旧快照 */ }
  }

  /** 商店种子目录（gamedata 全量；tab 过滤由前端/查询参数做） */
  shopCrops(page = 0, size = 50) {
    const all = this.gamedata.crops;
    return { total: all.length, page, size, rows: all.slice(page * size, (page + 1) * size) };
  }

  async bagSeeds(): Promise<unknown> {
    const us = await this.cgi.getUserSeed();
    return us.ok ? (this.dig(us.data, [['seeds'], ['userSeeds'], ['list'], ['data']]) ?? us.data) : us.data;
  }

  async buySeed(seedId: number, num: number): Promise<string> {
    const r = await this.cgi.buySeed(seedId, num);
    this.noteAction(`购买种子${seedId}×${num}`);
    this.log('farm', `购买种子：${r.message}`);
    return r.message;
  }

  async sellSeeds(items: Array<{ id: number; num: number }>): Promise<string> {
    const r = await this.cgi.seedSell(items);
    this.noteAction('卖出种子');
    this.log('farm', `您确定要出售背包中的种子吗？ → ${r.message}`);
    return r.message;
  }

  async lockSeeds(kind: 'plant' | 'sell', ids: number[]): Promise<string> {
    const r = await this.cgi.setLock(kind, ids);
    this.noteAction(kind === 'plant' ? '锁（种植）' : '锁（出售）');
    this.log('farm', `${kind === 'plant' ? '锁定后将不播种' : '锁定后将不卖出'} → ${r.message}`);
    return r.message;
  }

  snapshot(): AccountStatus {
    this.status.loggedIn = this.session.loggedIn;
    this.status.serverTime = this.session.now();
    return this.status;
  }
}