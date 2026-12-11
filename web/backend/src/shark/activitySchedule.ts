import { sharkHostRestartAt } from './hostRestart.js';
import { TOMATO_PLUGIN, tomatoRoster } from './tomatoRoster.js';
import { experienceDay } from '../workers/experience.js';
import { SharkWeeklyCommand } from './weeklyCommand.js';
import { ringRoster } from './ringRoster.js';
import { AutomaticWorkSuspended } from '../qq/cgi.js';

type Edition = 'tomato' | 'ring';
const rewardSwitches: Record<string, string[]> = {
  AppFarm30Passport: ['app_farm_passport_normal', 'app_farm_passport_master', 'app_farm_passport_normal_final', 'app_farm_passport_master_final'],
  Farm30Passport: ['farm_passport_normal', 'farm_passport_master', 'farm_passport_normal_final', 'farm_passport_master_final'],
};
// 顺序取自各包顶层 allActivitys 的构造指令。
const order = {
  tomato: tomatoRoster.map(entry => entry.module),
  ring: ringRoster.map(entry => entry.module),
};
const hour = (seconds: number) => new Date((seconds + 28800) * 1000).getUTCHours();
type Outcome = { actions: number; status: string; authExpired?: boolean; cooldown?: boolean };
const ringStatus: Record<string, string> = {
  error: '执行出错', inactive: '活动未开始', disabled: '开关未开启', claimed: '执行完毕', online: '执行完毕',
};

export class SharkActivitySchedule {
  private ruleRevision = 0;
  invalidateRules() { this.ruleRevision++; }
  currentRules() {
    const revision = this.ruleRevision;
    return () => revision === this.ruleRevision;
  }
  private tomatoRestartAt?: number;
  private lastTs = 0;
  private day = '';
  private usedSlots = new Set<number>();
  private pending?: string[];
  private retryAt = 0;
  private retry = false;
  private exchangeRound = false;
  private ringReload = 0;
  private ringDone = false;
  private busy = false;
  private readonly statuses = new Map<string, string>();
  private warning = false;

  constructor(private readonly edition: Edition, private readonly accountKey = '',
    readonly weeklyCommand = new SharkWeeklyCommand()) {}

  forAutomaticTomatoTick(wallMs: number): SharkActivitySchedule {
    if (this.tomatoRestartAt === undefined) {
      this.tomatoRestartAt = sharkHostRestartAt(this.accountKey, TOMATO_PLUGIN, 'newday', wallMs);
    }
    if (wallMs < this.tomatoRestartAt || this.busy) return this;
    // Preserve the weekly host-cache keys (including next_tuesday) across a runtime reload.
    const next = new SharkActivitySchedule('tomato', this.accountKey, this.weeklyCommand);
    next.tomatoRestartAt = sharkHostRestartAt(this.accountKey, TOMATO_PLUGIN, 'newday', wallMs);
    return next;
  }

  private tomatoHostExpired() {
    return this.tomatoRestartAt !== undefined && Date.now() >= this.tomatoRestartAt;
  }

  tomatoPanel(active: ReadonlySet<unknown>) {
    return { running: this.busy || Boolean(this.pending), lastTs: this.lastTs, activities: tomatoRoster.map(row => {
      return { ...row, status: this.statuses.get(row.module) ?? '等待执行',
        configActive: row.id ? active.has(row.id) : null };
    }) };
  }

  getShowData() {
    return { warning: this.warning, activityDatas: ringRoster.map(({ module, id, name }) =>
      ({ id, name, status: this.statuses.get(module) ?? '等待执行' })) };
  }

  async run(rule: Record<string, unknown>, clock: () => number, execute: (id: string) => Promise<Outcome>,
    log?: (detail: unknown) => void):
    Promise<{ ok: boolean; actions: number; summary: string; ran: boolean; authExpired?: boolean }> {
    const idle = { ok: true, actions: 0, summary: '等待活动场次', ran: false };
    if (this.busy || this.tomatoHostExpired()) return idle;
    const now = clock();
    const tomato = this.edition === 'tomato';
    if (tomato && !this.pending && rule.enable_activity === false) return idle;
    if (tomato && !this.pending && this.day !== experienceDay(now)) {
      this.day = experienceDay(now);
      this.usedSlots.clear();
    }
    const loadedAt = Date.now();
    if (!tomato && loadedAt >= this.ringReload) {
      this.ringReload = sharkHostRestartAt(this.accountKey, '活动[戒]@2.7.1', 'random', loadedAt);
      this.statuses.clear();
      this.warning = false;
      this.ringDone = false;
      this.pending = undefined;
      this.retryAt = 0;
    }
    if (!this.pending) {
      if (tomato) {
        const slot = [6, 16].find(value => value <= hour(now) && !this.usedSlots.has(value));
        if (slot === undefined) return idle;
        this.usedSlots.add(slot);
        this.lastTs = now;
        log?.(`活动模块开始执行（${this.tomatoSlotName()}），共${order.tomato.length}个`);
      } else {
        if (this.ringDone || now < this.retryAt) return idle;
        this.exchangeRound = hour(now) >= 20;
      }
      this.retry = false;
      this.pending = [...order[this.edition]];
    }
    if (now < this.retryAt) return idle;
    this.busy = true;
    let actions = 0;
    const failed: string[] = [];
    try {
      for (const [index, id] of this.pending.entries()) {
        if (this.tomatoHostExpired()) {
          this.pending = undefined;
          return { ok: failed.length === 0, actions, ran: true, summary: '当前活动已结算，等待宿主跨日重载' };
        }
        const entry = tomato ? undefined : ringRoster.find(row => row.module === id);
        const keys = rewardSwitches[id] ?? entry?.key ?? tomatoRoster.find(row => row.module === id)!.key;
        const value = Array.isArray(keys) ? keys.some(key => rule[key]) : rule[keys];
        const enabled = !tomato && id === 'FarmPartConversion'
          ? [rule.app_farm_partConversion, rule.app_farm_partConversionExchange].some(v => v === true || (Array.isArray(v) && v.length > 0))
          : ['fsrm', 'sjms', 'yylm'].includes(String(keys)) ? (value as {enable?: boolean} | undefined)?.enable : value;
        if (!enabled) {
          if (tomato) this.statuses.set(id, id === 'FarmPartConversion' ? '成功' : '未启用');
          if (entry) this.statuses.set(id, id === 'FarmPartConversion' ? '执行完毕' : '开关未开启');
          continue;
        }
        try {
          const item = await execute(id);
          actions += item.actions;
          if (item.authExpired || item.cooldown) {
            this.pending = [...failed, ...this.pending.slice(index)];
            return { ok: false, actions, authExpired: item.authExpired, ran: true,
              summary: item.authExpired ? '账号登录失效' : '活动请求冷却中' };
          }
          if (item.status === 'error') failed.push(id);
          if (tomato) this.statuses.set(id, item.status === 'error' ? '失败' : item.status === 'inactive' ? '活动未进行'
            : item.status === 'disabled' ? '未启用' : item.status === 'idle' ? '未知状态' : '成功');
          if (entry) this.statuses.set(id, ringStatus[item.status] ?? '未知状态');
        } catch (err) {
          if (err instanceof AutomaticWorkSuspended) {
            this.pending = [...failed, ...this.pending.slice(index)];
            throw err;
          }
          if (log) {
            const activity = entry ?? tomatoRoster.find(row => row.module === id)!;
            log(activity.name + '运行出错!');
            const message = err && typeof err === 'object' && 'message' in err && err.message;
            log(tomato && message ? message : err);
          }
          failed.push(id);
          if (tomato) this.statuses.set(id, '失败');
          if (entry) this.statuses.set(id, '执行出错');
        }
      }
      if (tomato && this.retry && log) {
        for (const id of failed) {
          const activity = tomatoRoster.find(row => row.module === id)!;
          log(activity.name + '本场已失败2次，本场不再重试');
        }
      }
      const end = clock();
      if (tomato) {
        log?.(failed.length && !this.retry ? `有${failed.length}个活动执行出错, 60分钟后重新尝试`
          : this.tomatoSlotName() + '所有活动执行完毕');
      }
      if (failed.length && (tomato ? !this.retry : this.exchangeRound || hour(end) < 20)) {
        if (!tomato) {
          if (rule.earlyWarningTips) this.warning = true;
          log?.('有活动执行出错, 稍后5分钟将重新尝试');
        }
        this.pending = failed;
        this.retry = true;
        this.retryAt = end + (tomato ? 3600 : 300);
      } else {
        this.pending = undefined;
        this.retryAt = 0;
        if (!tomato) {
          if (!failed.length && (this.exchangeRound || hour(end) < 20)) {
            log?.('所有活动执行完毕');
            if (rule.earlyWarningTips) this.warning = false;
          }
          this.ringDone = this.exchangeRound;
          if (!this.ringDone) this.retryAt = Math.max(end, Date.parse(experienceDay(end) + 'T20:00:00+08:00') / 1000);
        }
      }
      const summary = failed.length ? '活动失败：' + failed.join('、') : '已检查已接入活动的独立开关';
      return { ok: failed.length === 0, actions, ran: true, summary };
    } finally {
      this.busy = false;
    }
  }

  private tomatoSlotName() {
    return this.usedSlots.has(16) ? '下午4点场' : '早上6点场';
  }
}
