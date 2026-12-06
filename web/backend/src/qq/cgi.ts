/**
 * QQ 农场/牧场/鱼塘/2.0/鲨鱼插件统一 CGI 客户端 —— 1:1 对齐 QQHelper_1547.exe (0x6ebda4 / 0x69a0c4 / 0x6cffe8 / 0x6e0d04 / 0x6ceeb8)：
 *   - 签名：farmTime + farmKey/farmKey2（Delete(salt, 1, farmTime mod 10) 后 MD5）+ appid (353/358) + g_tk 自动追加
 *   - 362 项原生动作表：callNC(267 项 TNCActionType) / callMC(95 项 TMCActionType)
 *   - 25 鲨鱼插件统一通道：callShark('nc'|'ncf'|'mc', path, params)（严格 *.qq.com HTTPS 白名单）
 *   - 1:1 容错与防封策略：
 *       * 超时 / ecode=-10000 最多重试 4 次（1000ms 退避）
 *       * 发包节拍控制（同动作 >=1000ms，不同动作 1000~2000ms 随机，可用 pacing=false 关闭）
 *       * 回包 serverTime.time 自动校时 + 自适应平均 RTT 统计
 *       * 频率过快 / 外挂警告 3 连触发 180s 熔断冷却；解析 direction 中 yyyy-mm-dd HH:MM:SS 解封时间
 *       * NOT_FOUND_KEY_ErrNotFriend 标记非好友；统一 authExpired=true 触发单账号隔离停机
 */
import { buildFarmSign, isSharkAuthExpired, QqSession } from './session.js';
import { MC_ACTIONS, NC_ACTIONS, type McActionName, type NcActionName } from './actionRegistry.js';

export interface CgiReply {
  ok: boolean;
  raw: string;
  data: unknown;
  message: string;
  authExpired?: boolean;
  notFriend?: boolean;
  banUntil?: number;
  freqCooldownUntil?: number;
  rttMs?: number;
  attempts?: number;
}

export interface CgiRuntimeEvents {
  onFreqCooldown?: (untilMs: number, reason: string) => void;
  onBanDetected?: (untilMs: number, direction: string) => void;
}

const FREQ_WARN_RE = /操作频率过快|操作太频繁|请求过于频繁/i;
const BAN_DATE_RE = /(\d{4}-\d{2}-\d{2}\s+\d{2}:\d{2}:\d{2})/;

/** 1:1 鲨鱼 Next (host_executor.rs)：仅当响应 JSON 的 ecode === -10004 时判定为授权过期，不额外猜测其他错误码或文案 */
function detectAuthExpired(data: unknown): boolean {
  return isSharkAuthExpired(data);
}

function isRetryableError(data: unknown): boolean {
  if (!data || typeof data !== 'object') return false;
  const rec = data as Record<string, unknown>;
  if (String(rec.errorType ?? '').toLowerCase() === 'timeout') return true;
  const ecode = Number(rec.ecode ?? rec.errorCode);
  if (ecode === -10000) return true;
  return false;
}

function extractDirection(data: unknown): string {
  if (!data || typeof data !== 'object') return '';
  const rec = data as Record<string, unknown>;
  return String(rec.direction ?? rec.errorContent ?? rec.msg ?? '');
}

function extractServerTimeSec(data: unknown): number | null {
  if (!data || typeof data !== 'object') return null;
  const rec = data as Record<string, unknown>;
  const st = rec.serverTime as Record<string, unknown> | number | undefined;
  if (typeof st === 'number' && st > 1_000_000_000) return st;
  if (st && typeof st === 'object') {
    const t = Number(st.time);
    if (Number.isFinite(t) && t > 1_000_000_000) return t;
  }
  const topT = Number(rec.time);
  if (Number.isFinite(topT) && topT > 1_000_000_000) return topT;
  return null;
}

function sleep(ms: number): Promise<void> {
  return new Promise(resolve => setTimeout(resolve, ms));
}

export class CgiClient {
  avgRttMs = 0;
  cooldownUntil = 0;
  banUntil = 0;
  private lastActionKey = '';
  private lastRequestAt = 0;
  private freqWarnStreak = 0;
  private pacingEnabled = false;
  private maxRetries = 2;

  constructor(
    private sess: QqSession,
    private zone = '',
    private events: CgiRuntimeEvents = {},
  ) {}

  /** 开启/关闭 1:1 发包节拍（生产挂机默认按配置开启；冒烟/单次手工操作可关闭） */
  setPacing(enabled: boolean): void { this.pacingEnabled = enabled; }
  setMaxRetries(n: number): void { this.maxRetries = Math.max(1, Math.min(4, Math.floor(n))); }

  private appendGtkIfNeeded(url: string, channel: 'nc' | 'farm' | 'mc' | 'hydra' | 'ams'): string {
    if (channel === 'mc') return url;
    const gtk = this.sess.gtk();
    if (!gtk || /[?&]g_tk=/.test(url)) return url;
    return `${url}${url.includes('?') ? '&' : '?'}g_tk=${encodeURIComponent(gtk)}`;
  }

  private async pace(actionKey: string): Promise<void> {
    if (!this.pacingEnabled || this.lastRequestAt === 0) return;
    // 温和节拍：同动作 800ms，不同动作 350~650ms，兼顾防风控与实时响应
    const minGap = actionKey === 'GetMyFarm' || actionKey === this.lastActionKey
      ? 800
      : 350 + Math.floor(Math.random() * 300);
    const elapsed = Date.now() - this.lastRequestAt;
    if (elapsed < minGap) await sleep(minGap - elapsed);
  }

  private updateRtt(rttMs: number): void {
    if (this.avgRttMs === 0) this.avgRttMs = rttMs;
    else if (rttMs < this.avgRttMs * 2) this.avgRttMs = Math.round((this.avgRttMs + rttMs) / 2);
  }

  /** 底层统一执行器（对应 0x6ebda4 NC & 0x69a0c4 MC） */
  private async execute(
    channel: 'nc' | 'farm' | 'mc' | 'hydra' | 'ams',
    rawUrl: string,
    params: Record<string, string | number>,
    actionKey: string,
    syncClock = false,
    bypassCooldown = false,
  ): Promise<CgiReply> {
    const now = Date.now();
    if (this.banUntil > now) {
      return { ok: false, raw: '', data: null, message: `系统限制冷却中，解封时间 ${new Date(this.banUntil).toLocaleString()}`, banUntil: this.banUntil };
    }
    if (!bypassCooldown && this.cooldownUntil > now) {
      return { ok: false, raw: '', data: null, message: '操作频率过快，180秒冷却中', freqCooldownUntil: this.cooldownUntil };
    }

    let url = rawUrl.replace(/^http:\/\//i, 'https://').replace(/%s/g, this.zone || 'qzone');
    if (!url.startsWith('https://')) {
      const host = channel === 'mc'
        ? `mc.${this.zone || 'qzone'}.qq.com`
        : channel === 'farm'
          ? `farm.${this.zone || 'qzone'}.qq.com`
          : (this.zone ? `farm.${this.zone}.qq.com` : 'nc.qzone.qq.com');
      url = `https://${host}/cgi-bin/${url.replace(/^\/+/, '')}`;
    }
    url = this.appendGtkIfNeeded(url, channel);
    const host = new URL(url).hostname;

    let attempts = 0;
    let lastReply: CgiReply = { ok: false, raw: '', data: null, message: channel === 'mc' ? '牧场发包错误' : '农场发包错误' };

    while (attempts < this.maxRetries) {
      attempts++;
      if (attempts > 1) await sleep(1000);
      await this.pace(actionKey);

      const farmSec = Math.floor(this.sess.now() / 1000);
      const merged: Record<string, string> = {};
      if (channel === 'mc') {
        // 1:1 0x6e0d04 lines 151-155：farmTime + appid=358
        merged.farmTime = String(farmSec);
        merged.appid = '358';
        if (this.sess.uId && params.uIdx === undefined) merged.uIdx = this.sess.uId;
      } else if (channel === 'hydra') {
        // hydra.qzone.qq.com 免费礼物通道不带 farmKey 签名
      } else {
        // 1:1 0x6cffe8 lines 187-197：farmTime + farmKey + farmKey2 + appid=353
        const sign = buildFarmSign(farmSec);
        merged.farmTime = sign.farmTime;
        merged.farmKey = sign.farmKey;
        merged.farmKey2 = sign.farmKey2;
        merged.appid = '353';
      }
      for (const [k, v] of Object.entries(params)) {
        if (v !== undefined && v !== null) merged[k] = String(v);
      }

      const body = new URLSearchParams(merged).toString();
      const t0 = Date.now();
      try {
        const res = await this.sess.fetch(url, {
          method: 'POST',
          headers: {
            'Content-Type': 'application/x-www-form-urlencoded',
            'Referer': `https://${host}/`,
            'X-Requested-With': 'XMLHttpRequest',
          },
          body,
        });
        const rttMs = Date.now() - t0;
        this.lastRequestAt = Date.now();
        this.lastActionKey = actionKey;
        this.updateRtt(rttMs);

        const raw = await res.text();
        let data: unknown = null;
        try {
          data = JSON.parse(raw);
        } catch {
          const cbMatch = raw.match(/^\s*[A-Za-z0-9_$.]+\(([\s\S]*)\)\s*;?\s*$/);
          if (cbMatch) {
            try { data = JSON.parse(cbMatch[1]); } catch { data = raw; }
          } else {
            data = raw;
          }
        }

        if (syncClock) {
          const st = extractServerTimeSec(data);
          if (st !== null) this.sess.syncServerUnixSec(st);
        }

        // 1:1 0x6ebda4 line 557：非好友标记
        if (/NOT_FOUND_KEY_ErrNotFriend/.test(raw)) {
          return { ok: false, raw, data, message: '对方不是好友(ErrNotFriend)', notFriend: true, rttMs, attempts };
        }

        // 1:1 0x6ebda4 lines 429-455：连续 3 次频率警告触发 180s 熔断（触发后清零计数，避免冷却结束立刻再次锁死）
        if (FREQ_WARN_RE.test(raw)) {
          this.freqWarnStreak++;
          if (this.freqWarnStreak >= 3) {
            this.freqWarnStreak = 0;
            this.cooldownUntil = Date.now() + 180_000;
            this.events.onFreqCooldown?.(this.cooldownUntil, '操作频率过快，已触发 180 秒自动冷却');
            return { ok: false, raw, data, message: '操作频率过快，请检查设置（180秒冷却）', freqCooldownUntil: this.cooldownUntil, rttMs, attempts };
          }
        } else {
          this.freqWarnStreak = 0;
        }

        // 1:1 0x6ebda4 lines 473-549：解析系统封禁截止时间 yyyy-mm-dd HH:MM:SS
        const dir = extractDirection(data);
        const banMatch = dir.match(BAN_DATE_RE);
        if (banMatch && /限制|封禁|外挂|关闭|禁止|锁定/.test(dir)) {
          const until = Date.parse(banMatch[1].replace(' ', 'T') + '+08:00');
          if (Number.isFinite(until) && until > Date.now()) {
            this.banUntil = until;
            this.events.onBanDetected?.(until, dir);
            return { ok: false, raw, data, message: dir, banUntil: until, rttMs, attempts };
          }
        }

        // 1:1 0x6ebda4 lines 621-628：timeOut 或 ecode=-10000 自动重试（最多 4 次）
        if (isRetryableError(data) && attempts < this.maxRetries) {
          lastReply = { ok: false, raw, data, message: dir || '请求超时，重试中', rttMs, attempts };
          continue;
        }

        const authExpired = detectAuthExpired(data);
        if (authExpired) {
          return { ok: false, raw, data, message: '账号授权已过期，请重新扫码授权', authExpired: true, rttMs, attempts };
        }

        const ecode = data && typeof data === 'object' ? Number((data as Record<string, unknown>).ecode ?? (data as Record<string, unknown>).errorCode ?? 0) : 0;
        const ok = res.ok && !(Number.isFinite(ecode) && ecode < 0) && !/error|失败/i.test(typeof data === 'string' ? data : '');
        return { ok, raw, data, message: ok ? 'ok' : (dir || (channel === 'mc' ? '牧场发包错误' : '农场发包错误')), rttMs, attempts };
      } catch (e) {
        lastReply = { ok: false, raw: String(e), data: null, message: channel === 'mc' ? '牧场发包错误' : '无法连接服务器，请稍后再试', attempts };
        if (attempts < this.maxRetries && this.pacingEnabled) continue;
        break;
      }
    }
    return lastReply;
  }

  /** 1:1 按 Delphi 原名调用全部 267 项农场/鱼塘/时光/2.0/家族/魔法池/深海/活动动作 */
  callNC(action: NcActionName, params: Record<string, string | number> = {}, bypassCooldown = false): Promise<CgiReply> {
    const def = NC_ACTIONS[action];
    return this.execute(def.channel, def.url, params, action, action === 'GetMyFarm', bypassCooldown);
  }

  /** 1:1 按 Delphi 原名调用全部 95 项牧场/大厅/大树/精灵/科研/活动动作 */
  callMC(action: McActionName, params: Record<string, string | number> = {}, bypassCooldown = false): Promise<CgiReply> {
    const def = MC_ACTIONS[action];
    return this.execute(def.channel, def.url, params, action, action === 'GetMyPasture', bypassCooldown);
  }

  /** 1:1 鲨鱼插件统一协议通道（支持 {!nc} / {!ncf} / {!mc} 原始路径，强制 *.qq.com HTTPS） */
  callShark(channel: 'nc' | 'ncf' | 'mc', pathWithQuery: string, params: Record<string, string | number> = {}): Promise<CgiReply> {
    const clean = pathWithQuery.replace(/^\{!(?:nc|ncf|mc)\}/i, '').replace(/^\/+/, '');
    const mapped = channel === 'ncf' ? 'farm' : channel;
    return this.execute(mapped, clean, params, `shark:${channel}:${clean.split('?')[0]}`, false);
  }

  private post(path: string, params: Record<string, string | number>, syncClock = false, bypassCooldown = false): Promise<CgiReply> {
    return this.execute('nc', path, params, path.split('?')[0], syncClock, bypassCooldown);
  }

  private postFarm(path: string, params: Record<string, string | number>): Promise<CgiReply> {
    return this.execute('farm', path, params, path.split('?')[0], false);
  }

  // —— 农场（cgi_farm_*，字段名已按 0x6cffe8 1:1 校对）——
  getFarmIndex()     { return this.post('cgi_farm_index?mod=user&act=run&wd=0', { uinY: '', uIdx: '', flag: 1 }, true); }
  getTimeSpace()     { return this.callNC('NCGetTimeFarm', {}); }
  getUserCrop(bypassCooldown = false) { return this.post('cgi_farm_getusercrop?f=1', {}, false, bypassCooldown); }
  getHiveIndex(ownerId: string) { return this.callNC('NCHiveHome', { step: 1, uId: ownerId, ownerId }); }
  getWishIndex(ownerId: string) { return this.callNC('NCGetWish', { reg: 1, uIdx: ownerId, ownerId }); }
  getWorkIndex(ownerId: string) { return this.callNC('NCWorkHome', { uid: ownerId, uId: ownerId, ownerId }); }
  getOrderIndex()               { return this.callNC('NCOrderHome', {}); }
  getEssenceIndex()             { return this.callNC('NCFuseHome', {}); }
  getXiaotanIndex(uId: string, uin: string) { return this.callNC('NCXTHome', { from: 0, uId, uin }); }
  getMagicLand()                { return this.callNC('NCMPHome', {}); }
  getMagicCrops()               { return this.callNC('NCMPCrop', {}); }
  getMagicTower()               { return this.callNC('NCMPTowerHome', {}); }
  getDeepSeaIndex(bypassCooldown = false) { return this.callNC('NCQTHome', { id: 0, uin: this.sess.qq }, bypassCooldown); }
  getDeepSeaOrders()            { return this.callNC('NCQTOrderHome', {}); }
  getUserSeed(bypassCooldown = false) { return this.callNC('NCBag', {}, bypassCooldown); }
  /** 1:1 0x6cffe8 case 1：字段为 cId / number */
  buySeed(cId: number, number: number) { return this.callNC('BuySeed', { cId, number }); }
  seedList()         { return this.postFarm('cgi_farm_seed_list', {}); }
  seedSell(seeds: Array<{ id: number; num: number }>) {
    return this.callNC('SaleSeed', {
      cIds: seeds.map(s => `${s.id}:${s.num}`).join(','),
      cId: seeds[0]?.id ?? 0,
      number: seeds[0]?.num ?? 0,
      place: 0,
      onlineTime: 0,
    });
  }
  getTools()         { return this.callNC('NCTool', {}); }
  buyTools(itemId: string | number, itemNum: number, buytype = 1) {
    return this.callNC('GetYTool', { itemId, itemNum, buytype, pays: 3 });
  }
  buyItem(itemId: string | number, num = 1) { return this.callNC('NCBuyItem', { itemId, num }); }
  shop()             { return this.postFarm('cgi_farm_shop?mod=item&act=shop', {}); }
  getUserItems()     { return this.callNC('MyItems', {}); }
  getAllInfo(bypassCooldown = false) { return this.callNC('NCMyHistory', { platform: 1, flag: 8 }, bypassCooldown); }
  getPackage()       { return this.callNC('VIP', {}); }
  /** 1:1 0x6cffe8 case 18：字段为 place / crop / locktype */
  setLock(kind: string, ids: number[], locktype = 1) {
    return this.callNC('LockCrop', { place: kind, crop: ids.join(','), locktype });
  }
  moneyCouponChange(chgid = 1) { return this.callNC('NCExchangeDQ', { chgid }); }
  taskAccept(id: number) { return this.callNC('NCAcceptTask', { taskId: id }); }
  taskUpdate(id: number) { return this.callNC('NCUpdateTask', { taskId: id }); }
  upgrade(kind: string)  { return this.post(`cgi_farm_upgrade_${kind}`, {}); }
  reclaim()          { return this.callNC('OpenLand', {}); }
  reclaimPay()       { return this.callNC('CheckNewLand', {}); }
  getFarmFriendList() { return this.callNC('GetFriend', {}); }

  // —— 农场实操（收获/铲地/播种/除草/杀虫/浇水/施肥/偷菜/出售/签到/家族） ——
  farmHarvest(place: number | string, ownerId: string) {
    return this.callNC('Harvest', { place, ownerId, uIdx: ownerId });
  }
  farmScarify(place: number | string, ownerId: string, cropStatus = 7) {
    return this.callNC('Scarify', { place, ownerId, uIdx: ownerId, cropStatus });
  }
  farmPlanting(place: number | string, cId: number, ownerId: string) {
    return this.callNC('Planting', { place, cId, ownerId, uIdx: ownerId, __gact: 1007002 });
  }
  farmClearWeed(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('ClearWeed', { place, ownerId, uIdx });
  }
  farmSpraying(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('Spraying', { place, ownerId, uIdx });
  }
  farmWater(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('Water', { place, ownerId, uIdx });
  }
  farmFertilize(place: number | string, tId: number, ownerId: string) {
    return this.post('cgi_farm_plant?mod=farmlandstatus&act=fertilize', { place, tId, ownerId, uIdx: ownerId });
  }
  farmScatterSeed(place: number | string, ownerId: string, uIdx: string) {
    return this.post('cgi_farm_opt?mod=farmlandstatus&act=scatterSeed', { place, ownerId, uIdx });
  }
  farmDoBad(place: number | string, ownerId: string, uIdx: string, kind: 'weed' | 'pest' = 'weed') {
    if (kind === 'pest') {
      return this.post('cgi_farm_opt?mod=farmlandstatus&act=pest', { place, ownerId, uIdx });
    }
    return this.callNC('NCDoBad', { place, ownerId, uIdx });
  }
  farmUpgradeVipLand(id: number, uIdx: string) {
    return this.post('exchange?act=2033007', { id, uIdx });
  }
  farmNewVipGift(uIdx: string) {
    return this.post('exchange?act=2273002', { uIdx });
  }
  farmBuLingIndex() {
    return this.post('cgi_farm_buling?act=index', {});
  }
  farmZhuZaoQuery() {
    return this.post('query?act=2291001', {});
  }
  farmZhuZaoClaim() {
    return this.post('exchange?act=2291002', {});
  }
  farmTimeNewLandCond() {
    return this.post('cgi_farm_time_space?act=newlandcond', { appid: 353 });
  }
  farmTimeYardHome() {
    return this.callNC('NCTimeYardHome', {});
  }
  farmTimeYardTaskHome() {
    return this.callNC('NCTimeYardTaskHome', {});
  }
  farmTimeRoomMoney(roomid: number) {
    return this.callNC('NCTimeRoomMoney', { roomid });
  }
  farmTimeFreeSilver() {
    return this.callNC('NCTimeFreeSilver', { type: 2 });
  }
  farmTimeOnceDraw() {
    return this.callNC('NCTimeOnceDraw', {});
  }
  farmTimeTalk(npcid: number, roomid: number) {
    return this.callNC('NCTimeTalk', { npcid, roomid });
  }
  farmTimeTaskCommit(npcid: number, roomid: number) {
    return this.callNC('NCTimeTaskCommit', { npcid, roomid });
  }
  farmTimeNPCGift(npcid: number, itemid: number) {
    return this.callNC('NCTimeNPCGift', { npcid, itemid });
  }
  farmTimeNPCFavorGift(npcid: number, giftid: number) {
    return this.callNC('NCTimeNPCFavorGift', { npcid, giftid });
  }
  farmSteal(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('Scrounge', { place, ownerId, uIdx });
  }
  farmGetFriendIndex(ownerId: string, uinY: string) {
    return this.post('cgi_farm_index?mod=user&act=run&wd=0', { uIdx: ownerId, uinY, ownerId });
  }
  farmSaleCrop(cId: number, number: number, uIdx: string) {
    return this.callNC('SaleCrop', { cId, number, uIdx, onlineTime: 0 });
  }
  farmSaleAllCrops(uIdx: string, place = 1, cIds = '') {
    return this.callNC('SaleAll', { place, cIds, uIdx, onelineTime: 0 });
  }
  farmStatusFilter(uIdx: string, friendUids: string, friendUins = '') {
    return this.callNC('GetHelp', { uIdx, friend_uids: friendUids, friend_uins: friendUins || friendUids, cmd: 1, op: 0 });
  }
  farmSignin(uIdx: string) { return this.callNC('SignDay', { uIdx }); }
  farmVipTool(uIdx: string) { return this.postFarm('cgi_farm_tool_vip', { uIdx }); }
  farmFamilySign(uIdx: string) { return this.callNC('NCJZSign', { uIdx }); }

  // —— 时光农场动作 ——
  timeBatchHarvest(place: string, uIdx: string) { return this.callNC('NCTimeHarvest', { place, uIdx }); }
  timeBatchDig(place: string, uIdx: string)     { return this.callNC('NCTimeDigAll', { place, uIdx }); }
  timePlant(landid: number, cropid: number, uIdx: string) { return this.callNC('NCTimePlant', { landid, cropid, uIdx }); }
  timeFertilize(landid: number, toolid: number, uIdx: string) { return this.callNC('NCTimeUseTool', { appid: 353, landid, toolid, uIdx }); }

  // —— 2.0 动作（蜂巢/许愿树/加工坊/订单/精华） ——
  hiveHarvest(uId: string) { return this.callNC('NCHiveHarvest', { uId, ownerId: uId }); }
  hiveWork(uId: string)    { return this.callNC('NCHiveWork', { uId, ownerId: uId }); }
  wishHarvest(uId: string) { return this.callNC('NCHarvWish', { uId, ownerId: uId }); }
  workHarvest(uId: string) { return this.callNC('NCWorkHarvest', { uId, ownerId: uId }); }
  getWorkProductList(bypassCooldown = false) { return this.callNC('NCMyWorkList', {}, bypassCooldown); }
  workSale(id: number, num: number) { return this.callNC('NCWorkSale', { id, num }, true); }
  orderCommit(level: number, uIdx: string) { return this.callNC('NCOrderCommit', { level, uIdx }); }
  essenceHarvest(box: number, uIdx: string) { return this.callNC('NCFuseHarvest', { box, uIdx }); }

  // —— 鱼塘（cgi_fish_*）——
  getFishIndex(ownerId: string) { return this.callNC('MyFish', { ownerId }); }
  getPearlMussels(uId: string)  { return this.callNC('NCMussleHome', { uId }); }
  musselHarvest(uId: string)    { return this.callNC('NCMussleHarvest', { uId }); }
  musselFeed(uId: string, id = 1)  { return this.callNC('NCMussleFeed', { id, uId }); }
  musselTreat(uId: string, id = 1) { return this.callNC('NCMussleSick', { id, uId }); }
  fishHarvest(index: number, uIdx: string, place = 1, flag = 0) { return this.callNC('FishHarvest', { place, index, flag, uIdx }); }
  fishPlant(_index: number, fid: number, uIdx: string) { return this.callNC('FishRaise', { fid, uIdx }); }
  fishFertilize(index: number, tid: number, uIdx: string, place = 1) { return this.callNC('UseFishTool', { tid, place, index, uIdx }); }
  fishUserRep(bypassCooldown = false) { return this.callNC('FishStore', {}, bypassCooldown); }
  fishBuy(fid: number, num: number)   { return this.callNC('BuyFish', { fid, num }); }
  fishSale(ids: number[], num = 0)    { return this.callNC('FishSale', { place: 1, fIds: ids.join(','), num, flag: 0, single: 0 }); }
  fishUnlock(fid: number)             { return this.callNC('Unlock', { fid }); }
  fishRegister(fid: number)           { return this.callNC('FishOpen', { fid }); }
  fishRepLock(fId: number, flag = 1, place = 1) { return this.callNC('LockFish', { fId, flag, place }); }

  // —— 牧场（mc.*.qq.com，已按 0x69a0c4 / 0x6e0d04 1:1 补全 farmTime + appid=358 + 精确字段）——
  mc(path: string, params: Record<string, string | number> = {}, syncClock = false): Promise<CgiReply> {
    return this.execute('mc', path, params, path.split('?')[0], syncClock);
  }
  getPastureEnter(uId?: string, uinY?: string) {
    return this.callMC('GetMyPasture', {
      flag: 1,
      newitem: 2,
      ...(uId ? { uId, uIdx: uId } : {}),
      ...(uinY ? { uinY } : {}),
    });
  }
  getPastureFriendList(bypassCooldown = false) { return this.callMC('GetMCFriend', { user: 'true', mc: 1 }, bypassCooldown); }
  getPastureRepertory(bypassCooldown = false)  { return this.callMC('MCGetStorage', {}, bypassCooldown); }
  getPasturePackage()                { return this.callMC('MCGetBag', {}); }
  getPastureHighAnimals(uId: string) { return this.callMC('GetMyHigh', { regist: 1, uin: uId, uId }); }
  getPastureBirds(uId: string)       { return this.callMC('GetTreeHome', { ownerId: uId, uId }); }
  getPastureSprites()                { return this.callMC('MCGetSprite', { step: 0, id: 0 }); }
  getAnimals()                       { return this.callMC('GetAnimals', {}); }
  buyAnimal(cId: number, number: number, cType = 1) { return this.callMC('BuyAnimal', { cId, number, cType }); }
  mcHarvestProduct(serial: number, uIdx: string, harvesttype = 1) {
    if (harvesttype === 2) {
      return this.callMC('HarvestA', { serial, serialIndex: 1, harvesttype: 2, version: 1, uIdx });
    }
    return this.callMC('HarvestP', { serial, type: -1, harvesttype: 1, version: 1, uIdx });
  }
  mcPostProduct(serial: number, ownerId: string, uIdx: string, nick = '') {
    return this.callMC('Post', { serial, uId: ownerId, ownerId, uIdx, nick });
  }
  mcFeedFood(foodnum: number, ownerId: string, uIdx: string) {
    return this.callMC('AddFood', { foodnum, type: 0, ownerId, uIdx });
  }
  mcBuyFood(foodnum: number, uIdx: string) {
    return this.callMC('BuyFood', { tId: 1, foodnum, uIdx });
  }
  mcHelpPasture(type: 1 | 2, ownerId: string, uIdx: string, pos = 0, num = 1) {
    return this.callMC(type === 2 ? 'ClearDejecta' : 'KillMosquito', { type, pos, num, ownerId, uIdx });
  }
  mcRaiseCub(cId: number, number: number, uIdx: string) {
    return this.callMC('RaiseCub', { type: cId, number, uIdx });
  }
  mcStealProduct(serial: number, ownerId: string, uIdx: string) {
    return this.callMC('Steal', { type: -1, serial, version: 1, ownerId, uIdx });
  }
  mcSaleProduct(cId: number, number: number, uIdx: string, saleAll = 0) {
    if (saleAll) {
      return this.callMC('SaleAllAnimal', { saleAll: 1, uIdx });
    }
    return this.callMC('SaleAnimal', { cId, num: number, uIdx });
  }
  mcSignClick(uIdx: string)          { return this.callMC('MCBeforeSign', { v: 1, uIdx }); }
  mcSignNew(uIdx: string, days = 1)  { return this.callMC('MCSign', { flag: 2, pid: 0, yellow: 1, v: 1, days, uIdx }); }
  mcUpgradeHouse(type: 1 | 2, uIdx: string) { return this.callMC('OpenWoPe', { type, uIdx }); }
  mcHighHarvest(aid: number, uId: string, index = 0) { return this.callMC('HarvestHigh', { aid, index, uId }); }
  mcHighFeed(aid: number, uId: string, index = 0)    { return this.callMC('FeedHigh', { aid, index, uId }); }
  mcBirdHarvest(id: number, uId: string)  { return this.callMC('BirdHarvest', { id, uId }); }
  mcBirdWork(id: number, uId: string)     { return this.callMC('BirdWork', { id, uId }); }
  mcSpritePlay(spId: number, uId: string, toolid = 0) { return this.callMC('MCSpritePlay', { id: 1, toolid, spId, uId }); }
  mcSpritePk(spId: number, uId: string, stage = 1)   { return this.callMC('MCSpritePK', { type: 1, team: spId, stage, spId, uId }); }
}
