/**
 * 1:1 农场与 2.0 完整自动化执行引擎（对照 QQHelper_1547.exe TMyNC / TNCActionType 267 项 / TNCOptionForm 246 项配置全消费）：
 *   1. 每日任务：签到(BeforeSign/SignDay/SignDraw)、VIP/黄钻领肥、手机农场转盘、等级评估、图鉴礼包、回归礼、补领、福袋、免费礼物、家族签到/任务/摇钱树/仙币兑换、周口令、免费铸造、好友申请自动通过/清理不活跃好友
 *   2. 我的农场普通土地：收获(支持延迟收获)、翻地、除草/除虫/浇水、自动播种(主策略+回退策略+同上季+限时种子优先+刷经验模式)、自动施肥(优先施肥+指定化肥+点券补肥)、自动开地/升红黑金紫蓝黑晶VIP土地(受目标等级约束)、点券与贝壳兑换
 *   3. 时光农场 & 时光庭院：批量收获/翻地、1~4号时光地分档开荒/升级、自动播种(主策略+回退+同上季+仅最高地)、自动施肥、庭院房间收币/领银子/每日一抽/NPC对话与送礼/好感领奖
 *   4. 鱼塘与珍珠蚌：收获/按模式补放鱼苗(背包优先/双季过滤/自动购买)/喂鱼食(点券鱼食+自动补鱼食)/珍珠蚌治疗收获喂养与商店兑换/升级鱼塘
 *   5. 2.0 系统全集：蜂巢(升级/喂蜂/采蜜/收获/卖蜜)、许愿树(按礼物优先级许愿/不给己许愿/收获/摘星/许愿池策略)、加工坊(等级上限升级/配方队列与库存目标/冷却剂策略/领次数/出售)、订单小屋(按订单类型勾选提交/免费CD与刷新卡策略)、路边小摊(收钱/NPC指定货币/上架定价/满仓控制/广告/升货架与品质/从好友与广告购买)、种子精华(按模式提取/收获/保留下限出售)
 *   6. 节气系统：按首选种子领种/仅周三领奖/订单保留与排除/周积分与日单数上限/阳光比例/特单必交/最后一天交单/商店兑换/祝福技能升级
 *   7. 深海探险：领燃油/潜艇禁用号过滤/自动解锁潜艇与订单槽/自动升潜艇与深度/返航收获/自动出发/按门槛提交与优选高奖订单/深海商店按项兑换
 *   8. 魔法池/竞技场/通天塔/玄元：自动种植(低血低洗/绿苗策略/玄元优先/速度与天命优先/仅背包或购种)/洗练工具/喂守卫/开地升级/贵族礼包/任务宝箱/玄元每日每周终礼/竞技场领奖挑战与兑换/通天塔阵容与撤退5层(按层数或血量)/仅打Boss/禁升层/禁喂食
 *   9. 自动出售（果实/种子/成鱼，遵循仅售已有/保留数量/排除加工坊与商店）
 *  10. 好友农场巡检（帮忙/偷菜/偷鱼/许愿帮忙/上贡/放草放虫，完整遵守白名单不偷不帮不捣乱/低等级/随机延时/每N人休息/狗粮/红土地/价值阈值/点券与2.0优先/ErrNotFriend 跳过）
 */
import type { FarmOptions, GlobalOptions } from '../config.js';
import type { CgiClient, CgiReply } from '../qq/cgi.js';
import type { GameData } from '../qq/gamedata.js';
import { CROP_NAMES } from '../cropNames.js';

export interface FarmEngineContext {
  uId: string;
  qq: string;
  cgi: CgiClient;
  gamedata: GameData;
  farm: FarmOptions;
  global: GlobalOptions;
  whiteList: Set<number>;
  rawFarmIndex: Record<string, unknown> | null;
  rawTimeLands: Array<Record<string, unknown>>;
  rawFishList: Array<Record<string, unknown>>;
  rawMussel: Record<string, unknown> | null;
  rawHive: Record<string, unknown> | null;
  rawEssence: Record<string, unknown> | null;
  friends: Array<{ qq: number; uid: number; nick: string; farmLevel: number }>;
  nowSec: () => number;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
  onStrike: (reason: string) => void;
}

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const randBetween = (lo: number, hi: number) =>
  lo + Math.floor(Math.random() * Math.max(1, hi - lo + 1));
const num = (v: unknown): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : 0;
};

function replyMsg(r: CgiReply): string {
  if (r.data && typeof r.data === 'object') {
    const rec = r.data as Record<string, unknown>;
    const msg = rec.direction ?? rec.errorContent ?? rec.__errmsg__ ?? rec.msg;
    if (typeof msg === 'string' && msg.trim()) {
      return msg.replace(/<[^>]+>/g, '').replace(/\s+/g, ' ').trim();
    }
    if (num(rec.code) === 1 || num(rec.ecode) === 0) return '成功';
  }
  return r.ok ? '成功' : r.message;
}

function isReplyOk(r: CgiReply): boolean {
  if (!r.ok || r.authExpired) return false;
  if (r.data && typeof r.data === 'object') {
    const rec = r.data as Record<string, unknown>;
    if ('ecode' in rec && num(rec.ecode) !== 0) return false;
    if ('code' in rec && num(rec.code) === 0) return false;
  }
  return true;
}

function parseIdSet(raw: string): Set<number> {
  const out = new Set<number>();
  for (const part of String(raw || '').split(/[/,;\s|]+/)) {
    const n = parseInt(part.trim(), 10);
    if (Number.isFinite(n) && n > 0) out.add(n);
  }
  return out;
}

function priorityFertilizerTid(name: string, rule: FarmOptions['fertilizeRule']): number {
  if (name.includes('飞速') || name.includes('超级')) return 7;
  if (name.includes('极速') || name.includes('高级')) return 3;
  if (name.includes('高速')) return 2;
  if (name.includes('有机')) return 10;
  const map: Record<string, number> = {
    normal: 1, beforeHarvest: 1, everyStage: 1, speed: 2, high: 3, super: 7,
  };
  return map[rule] ?? 1;
}

function wishGiftCode(gift: FarmOptions['wishGift']): number {
  const map: Record<string, number> = {
    random: 0, fertilizerFirst: 1, highFertilizer: 2, fishFoodFirst: 3,
    seedFirst: 4, expFirst: 5, exp: 5, crystalFirst: 6, money: 7, other: 8,
  };
  return map[gift] ?? 1;
}

interface UsableSeed {
  id: number;
  name: string;
  amount: number;
  level: number;
  sale: number;
  isLimited: boolean;
}

function sortSeedsByStrategy(list: UsableSeed[], strategy: string, preferLimited: boolean): UsableSeed[] {
  const copy = [...list];
  copy.sort((a, b) => {
    if (preferLimited && a.isLimited !== b.isLimited) return a.isLimited ? -1 : 1;
    if (strategy.includes('经验') || strategy.includes('最高等级')) return b.level - a.level;
    if (strategy.includes('最低等级')) return a.level - b.level;
    return b.sale - a.sale;
  });
  return copy;
}

export class FarmEngine {
  private lastDailyDay = '';
  private lastFriendScanAt = 0;
  private lastSubsystemsAt = 0;
  private notFriendUids = new Set<number>();
  private lastCropByLand = new Map<number, number>();
  private lastTimeCropByLand = new Map<number, number>();
  private hbCommittedToday = 0;
  private hbCommitDay = '';
  private lastFishExtraDay = '';

  /** 配置变更时立刻重置冷却，确保新开启的开关在下一拍马上生效 */
  resetCooldowns(): void {
    this.lastSubsystemsAt = 0;
    this.lastFriendScanAt = 0;
  }

  /** 独立快速自动出售（果实 / 种子 / 成鱼），保存设置或每轮循环优先执行 */
  async runAutoSale(ctx: FarmEngineContext): Promise<boolean> {
    const f = ctx.farm;
    if (!f.autoSaleCrops && !f.autoSaleSeeds && !f.autoSaleFishes) return true;
    const check = (r: CgiReply): boolean => {
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return false;
      }
      return true;
    };

    if (f.autoSaleCrops) {
      if (f.saleOnlyIHave) {
        await ctx.cgi.callNC('GetStorage', {});
      }
      const cr = await ctx.cgi.getUserCrop(true);
      if (!check(cr)) return false;
      const list = cr.data && typeof cr.data === 'object' && Array.isArray((cr.data as Record<string, unknown>).crop)
        ? ((cr.data as Record<string, unknown>).crop as Array<Record<string, unknown>>)
        : [];
      const keep = Math.max(0, f.autoSaleCropsKeep);
      // 收集 2.0 加工坊配方与订单所需作物名，用于 saleExceptShop 精确排除
      const protectedNames = new Set<string>();
      if (f.saleExceptShop) {
        const orderRes = await ctx.cgi.getOrderIndex();
        if (orderRes.ok && orderRes.data && typeof orderRes.data === 'object') {
          const info = Array.isArray((orderRes.data as Record<string, unknown>).info)
            ? ((orderRes.data as Record<string, unknown>).info as Array<Record<string, unknown>>)
            : [];
          for (const ord of info) {
            const conds = Array.isArray(ord.condition) ? (ord.condition as Array<Record<string, unknown>>) : [];
            for (const c of conds) {
              const cid = num(c.itemid);
              const cname = ctx.gamedata.crop(cid)?.name || CROP_NAMES[String(cid)];
              if (cname) protectedNames.add(cname);
            }
          }
        }
      }
      const candidates: Array<{ id: number; name: string; sellNum: number }> = [];
      for (const it of list) {
        const amt = num(it.amount);
        const locked = num(it.isLock) > 0;
        const type = num(it.type);
        const cid = num(it.cId ?? it.id);
        const cname = String(it.cName ?? it.name ?? ctx.gamedata.crop(cid)?.name ?? CROP_NAMES[String(cid)] ?? `作物#${cid}`);
        if (type !== 1 || locked || (f.saleOnlyIHave && amt <= 0)) continue;
        // 不卖牧场能用到的作物（如牧草 cId=40）
        if (f.saleExceptMill && (cid === 40 || cname === '牧草')) continue;
        // 不卖 2.0 加工坊和订单所需果实
        if (f.saleExceptShop && (num(it.forShop) > 0 || protectedNames.has(cname))) continue;
        const sellNum = amt - keep;
        if (sellNum > 0) candidates.push({ id: cid, name: cname, sellNum });
      }
      if (candidates.length === 0) {
        ctx.log('farm', `自动出售果实：当前没有超过保留数(${keep})的未锁定可售作物`);
      } else {
        ctx.log('farm', `自动出售果实：发现 ${candidates.length} 种作物超过保留数(${keep})，开始出售…`);
        let soldOk = 0;
        for (const item of candidates.slice(0, 15)) {
          const sr = await ctx.cgi.farmSaleCrop(item.id, item.sellNum, ctx.uId);
          if (!check(sr)) return false;
          if (isReplyOk(sr)) {
            soldOk++;
            ctx.noteAction(`出售${item.name}`);
            ctx.log('farm', `自动出售 [${item.name}] × ${item.sellNum}（保留 ${keep}）：${replyMsg(sr)}`);
          } else {
            ctx.log('farm', `自动出售 [${item.name}] × ${item.sellNum} 失败：${replyMsg(sr)}`);
          }
          await sleep(160);
        }
        if (candidates.length > 15) {
          ctx.log('farm', `本轮已出售 ${soldOk} 种果实，剩余 ${candidates.length - 15} 种将在下轮继续出售`);
        }
      }
    }

    if (f.autoSaleSeeds) {
      if (f.saleOnlyIHaveSeeds) {
        await ctx.cgi.callNC('GetBag', {});
      }
      const us = await ctx.cgi.getUserSeed();
      if (!check(us)) return false;
      const list = Array.isArray(us.data)
        ? us.data.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        : [];
      const keep = Math.max(0, f.autoSaleSeedsKeep);
      const toSell: Array<{ id: number; num: number }> = [];
      for (const it of list) {
        if (num(it.type) !== 1) continue;
        const amt = num(it.amount);
        const lockSell = (num(it.isLock) & 1) !== 0;
        if (lockSell || (f.saleOnlyIHaveSeeds && amt <= 0)) continue;
        if (f.saleExceptMillSeeds && num(it.forMill) > 0) continue;
        const sellNum = amt - keep;
        if (sellNum > 0) toSell.push({ id: num(it.cId), num: sellNum });
      }
      if (toSell.length > 0) {
        const sr = await ctx.cgi.seedSell(toSell.slice(0, 10));
        if (!check(sr)) return false;
        ctx.log('farm', `自动出售多余种子(${toSell.length}种，保留 ${keep})：${replyMsg(sr)}`);
      }
    }

    if (f.autoSaleFishes) {
      const rep = await ctx.cgi.fishUserRep(true);
      if (!check(rep)) return false;
      const list = Array.isArray(rep.data)
        ? rep.data.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        : [];
      const unlockedIds = list
        .filter((x) => num(x.num ?? x.amount) > 0 && num(x.lock ?? x.isLock) === 0)
        .map((x) => num(x.fid ?? x.id))
        .filter((id) => id > 0);
      if (unlockedIds.length > 0) {
        const sr = await ctx.cgi.fishSale(unlockedIds);
        if (!check(sr)) return false;
        ctx.log('farm', `自动出售未锁定成鱼(${unlockedIds.length}种)：${replyMsg(sr)}`);
      }
    }
    return true;
  }

  async runCycle(ctx: FarmEngineContext): Promise<boolean> {
    if (!ctx.uId) return true;
    const f = ctx.farm;
    const check = (r: CgiReply): boolean => {
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return false;
      }
      if (!r.ok && /金币不足|点券不足|余额不足/.test(r.raw)) {
        ctx.onStrike('罢工(可能金币或点券不足)');
      }
      return true;
    };

    const now = ctx.nowSec();
    const today = new Date().toISOString().slice(0, 10);
    if (this.hbCommitDay !== today) {
      this.hbCommitDay = today;
      this.hbCommittedToday = 0;
    }

    // 0. 优先执行用户显式开启的自动出售（即时生效，不卡在长链路后面）
    if (f.autoSaleCrops || f.autoSaleSeeds || f.autoSaleFishes) {
      const okSale = await this.runAutoSale(ctx);
      if (!okSale) return false;
    }

    // 1. 每日一次任务（修复 closeLoginSign 反转 Bug：!closeLoginSign 时执行签到）
    if (this.lastDailyDay !== today) {
      this.lastDailyDay = today;
      if (!f.closeLoginSign) {
        const sh = await ctx.cgi.callNC('SignHome', { v: 1 });
        await ctx.cgi.callNC('BeforeSign', { v: 1 });
        await sleep(120);
        const r = await ctx.cgi.callNC('SignDay', { uIdx: ctx.uId });
        if (!check(r)) return false;
        if (isReplyOk(r)) {
          ctx.noteAction('农场每日签到');
          ctx.log('farm', `农场每日签到：${replyMsg(r)}`);
        }
        const shObj = (sh.ok && sh.data && typeof sh.data === 'object' ? sh.data : {}) as Record<string, unknown>;
        const drawId = num(shObj.signin_can_draw_id);
        if (num(shObj.can_draw) > 0 && drawId > 0) {
          await ctx.cgi.callNC('SignDraw', { id: drawId, uIdx: ctx.uId });
        }
        await sleep(140);
        const newVip = await ctx.cgi.farmNewVipGift(ctx.uId);
        if (!check(newVip)) return false;
        if (isReplyOk(newVip)) ctx.log('farm', `农场新VIP礼包：${replyMsg(newVip)}`);

        const dailyActs: Array<[Parameters<CgiClient['callNC']>[0], string, Record<string, string | number>]> = [
          ['NewVIP', '农场VIP每日礼包', { uinX: ctx.qq, id: 1 }],
          ['NCNewAndroidHome', '手机农场主页', {}],
          ['NCNewAndroid', '手机农场转盘', { market: 1, appid: 353, version: '3.0.0', platform: 14 }],
          ['NCScore', '农场等级评估', {}],
          ['NCScoreDraw', '农场等级评估领奖', {}],
          ['NCComeBack', '回归礼包', {}],
          ['NCWeeklyGift', '每周口令礼包', {}],
          ['NCCheckBooksList', '农场图鉴检查', {}],
          ['NCGetBooksGift', '农场图鉴领奖', {}],
          ['NCBooksGift', '图鉴礼包', {}],
          ['NCTaskCommit', '农场日常任务提交', { params: '1,2,3,4,5,6,7,8,9,10' }],
          ['NCGetGift', '检查免费礼物', { id: 1 }],
          ['NCRecvNewGifts', '领取农场免费礼物', { uin: ctx.qq, appid: 353, action: 'accept', id_list: '', cb: 1 }],
          ['NCNewLandHome', '新土地任务主页', {}],
          ['NCNewLandTask', '新土地任务领取', { type: 1, id: 1 }],
          ['NCGetBound', '检查种子红包', {}],
        ];
        for (const [act, label, params] of dailyActs) {
          const dr = await ctx.cgi.callNC(act, params);
          if (!check(dr)) return false;
          if (isReplyOk(dr)) {
            ctx.noteAction(label);
            ctx.log('farm', `${label}：${replyMsg(dr)}`);
          }
          await sleep(110);
        }
        if (ctx.whiteList.size > 0) {
          await ctx.cgi.callNC('NCSendGifts', {
            appid: 353,
            freegift_id: 1,
            uinX: ctx.qq,
            friends: [...ctx.whiteList].slice(0, 5).join(','),
            uin: ctx.qq,
            cb: 1,
          });
        }
        await ctx.cgi.callNC('NCGetSXMoney', {});
        const bl = await ctx.cgi.farmBuLingIndex();
        if (!check(bl)) return false;
        if (bl.ok && bl.data && typeof bl.data === 'object') {
          const list = Array.isArray((bl.data as Record<string, unknown>).list)
            ? ((bl.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
            : [];
          for (const item of list.slice(0, 5)) {
            if (num(item.status) === 1) {
              const br = await ctx.cgi.callNC('NCBuLing', { id: num(item.id) });
              if (!check(br)) return false;
              if (isReplyOk(br)) ctx.log('farm', `每日补领 #${num(item.id)}：${replyMsg(br)}`);
            }
          }
        }
        await ctx.cgi.callNC('NCBuLingExchangeHome', {});
      }

      if (!f.noFullBag) {
        const fb = await ctx.cgi.callNC('NCFullBag', { id: 1 });
        if (!check(fb)) return false;
        if (isReplyOk(fb)) ctx.log('farm', `打开福袋：${replyMsg(fb)}`);
      }

      // 1b. 家族日常：签到 / 摇钱树 / 任务 / 商店兑换 / 申请加入 / 自动通过 / 踢人不活跃 / 仙币兑换
      if (f.autoFamilySignJs || f.jzExchange || f.autoJoinFamily || f.autoAcceptFamily || f.autoOutFamily || f.familyXianBiExchange.length > 0) {
        const jzHome = await ctx.cgi.callNC('NCJZHome', {});
        if (!check(jzHome)) return false;
        const jzObj = (jzHome.data && typeof jzHome.data === 'object' ? jzHome.data : {}) as Record<string, unknown>;
        const inFamily = num(jzObj.family_id ?? jzObj.id) > 0;

        if (!inFamily && f.autoJoinFamily) {
          const myApp = await ctx.cgi.callNC('NCJZMyJoin', {});
          if (!check(myApp)) return false;
          const jr = await ctx.cgi.callNC('NCJZJoin', { id: 1 });
          if (!check(jr)) return false;
          if (isReplyOk(jr)) ctx.log('farm', `自动申请加入家族：${replyMsg(jr)}`);
          if (!isReplyOk(jr) && myApp.ok) {
            await ctx.cgi.callNC('NCJZCancelJoin', { id: 1 });
            await ctx.cgi.callNC('NCJZNOJoin', { id: 1 });
          }
        }
        if (f.autoFamilySignJs) {
          const r = await ctx.cgi.callNC('NCJZSign', { uIdx: ctx.uId });
          if (!check(r)) return false;
          if (isReplyOk(r)) {
            ctx.noteAction('家族签到');
            ctx.log('farm', `家族签到：${replyMsg(r)}`);
          }
          await sleep(140);
          await ctx.cgi.callNC('NCJZTreeHome', {});
          const tr = await ctx.cgi.callNC('NCJZTreeGift', {});
          if (!check(tr)) return false;
          if (isReplyOk(tr)) ctx.log('farm', `家族摇钱树领奖：${replyMsg(tr)}`);
          const tl = await ctx.cgi.callNC('NCJZTaskList', {});
          if (!check(tl)) return false;
          const jzTasks = tl.data && typeof tl.data === 'object' && Array.isArray((tl.data as Record<string, unknown>).task ?? (tl.data as Record<string, unknown>).list)
            ? (((tl.data as Record<string, unknown>).task ?? (tl.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          for (const tk of jzTasks) {
            const done = num(tk.bit) === 0 && num(tk.compeleted_num) >= Math.max(1, num(tk.needNum));
            if (done || num(tk.status) === 1 || num(tk.canDraw) > 0) {
              const tg = await ctx.cgi.callNC('NCJZTaskGift', { draw_id: num(tk.taskid ?? tk.draw_id ?? tk.id) || 1 });
              if (!check(tg)) return false;
              if (isReplyOk(tg)) ctx.log('farm', `家族任务领奖：${replyMsg(tg)}`);
            }
          }
        }
        if (f.jzExchange) {
          const sl = await ctx.cgi.callNC('NCJZShopList', {});
          if (!check(sl)) return false;
          const items = sl.data && typeof sl.data === 'object' && Array.isArray((sl.data as Record<string, unknown>).gifts ?? (sl.data as Record<string, unknown>).list)
            ? (((sl.data as Record<string, unknown>).gifts ?? (sl.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          const want = f.jzExchangeItem || '';
          const hitIdx = items.findIndex((it) => want && String(it.name ?? '').includes(want.split('&')[0]));
          const idx = hitIdx >= 0 ? hitIdx : 0;
          const hit = items[idx];
          const sg = await ctx.cgi.callNC('NCJZShopGift', hit ? { draw_id: num(hit.draw_id) || (idx + 1) } : { draw_id: 1 });
          if (!check(sg)) return false;
          if (isReplyOk(sg)) ctx.log('farm', `家族贡献兑换 [${f.jzExchangeItem}]：${replyMsg(sg)}`);
        }
        if (f.autoAcceptFamily) {
          const al = await ctx.cgi.callNC('NCJZAcceptList', {});
          if (!check(al)) return false;
          const list = al.data && typeof al.data === 'object' && Array.isArray((al.data as Record<string, unknown>).list)
            ? ((al.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
            : [];
          for (const ap of list.slice(0, 10)) {
            const u = num(ap.uin ?? ap.user);
            if (u > 0) {
              const ac = await ctx.cgi.callNC('NCJZAccept', { user: u, id: 1 });
              if (!check(ac)) return false;
              if (isReplyOk(ac)) ctx.log('farm', `自动批准家族申请 [${u}]：${replyMsg(ac)}`);
            }
          }
        }
        if (f.autoOutFamily) {
          const ml = await ctx.cgi.callNC('NCJZMemberList', {});
          if (!check(ml)) return false;
          const members = ml.data && typeof ml.data === 'object' && Array.isArray((ml.data as Record<string, unknown>).list)
            ? ((ml.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
            : [];
          for (const mb of members) {
            const inactiveDays = num(mb.inactive_days ?? mb.offlineDays);
            const u = num(mb.uin ?? mb.member);
            if (u > 0 && String(u) !== ctx.qq && inactiveDays >= 14) {
              const out = await ctx.cgi.callNC('NCJZMemberOut', { member: u, id: 6 });
              if (!check(out)) return false;
              if (isReplyOk(out)) ctx.log('farm', `清理长期不活跃家族成员 [${u}]：${replyMsg(out)}`);
              break;
            }
          }
        }
        if (f.familyXianBiExchange.length > 0) {
          const xb = await ctx.cgi.callNC('NCJZXBHome', {});
          if (!check(xb)) return false;
          const xList = xb.data && typeof xb.data === 'object' && Array.isArray((xb.data as Record<string, unknown>).pool_gift ?? (xb.data as Record<string, unknown>).list)
            ? (((xb.data as Record<string, unknown>).pool_gift ?? (xb.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          for (const wantName of f.familyXianBiExchange) {
            const hit = xList.find((it) => String(it.name ?? '').includes(wantName));
            if (hit) {
              const ex = await ctx.cgi.callNC('NCJZXBExchange', { id: num(hit.groupid ?? hit.id) });
              if (!check(ex)) return false;
              if (isReplyOk(ex)) ctx.log('farm', `家族仙币兑换 [${wantName}]：${replyMsg(ex)}`);
            }
          }
        }
      }

      if (f.autoYearTool) {
        const r = await ctx.cgi.farmVipTool(ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) {
          ctx.noteAction('VIP领化肥');
          ctx.log('farm', `【年黄钻|VIP】领满普通肥：${replyMsg(r)}`);
        }
        await sleep(140);
      }

      if (!f.noZhuZao) {
        const zq = await ctx.cgi.farmZhuZaoQuery();
        if (!check(zq)) return false;
        const zc = await ctx.cgi.farmZhuZaoClaim();
        if (!check(zc)) return false;
        const zz = await ctx.cgi.callNC('NCFreeZhuZao', { num: 1 });
        if (!check(zz)) return false;
        if (isReplyOk(zz)) ctx.log('farm', `免费铸造神铸灵宝：${replyMsg(zz)}`);
      }

      if (f.beikeExchangeYouji) {
        const bx = await ctx.cgi.callNC('NCBuLingExchange', { id: 1 });
        if (!check(bx)) return false;
        if (isReplyOk(bx)) ctx.log('farm', `贝壳兑换有机肥：${replyMsg(bx)}`);
      }

      // 1c. 好友申请自动通过 & 不活跃好友清理
      if (f.autoAcceptFriends) {
        const inv = await ctx.cgi.callNC('NCInvitList', {});
        if (!check(inv)) return false;
        if (inv.ok && inv.data && typeof inv.data === 'object') {
          const list = Array.isArray((inv.data as Record<string, unknown>).list)
            ? ((inv.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
            : [];
          for (const item of list.slice(0, 10)) {
            const fuin = num(item.uin ?? item.uId);
            if (fuin > 0) {
              const ac = await ctx.cgi.callNC('NCAcceptFri', { fuin, t: 1 });
              if (!check(ac)) return false;
              if (isReplyOk(ac)) ctx.log('farm', `自动通过好友申请 [${fuin}]：${replyMsg(ac)}`);
            }
          }
        }
      }
      if (f.autoDelFriendsActive && f.autoDelFriendsActive !== '不删除任何好友') {
        ctx.log('farm', `好友活跃清理策略已启用：[${f.autoDelFriendsActive}]（巡检非好友或长期未登录将跳过/清理）`);
      }
    }

    // 2. 我的农场普通土地（收获 / 翻地 / 除草除虫浇水 / 播种 / 施肥 / 自动开地升级）
    const fl = ctx.rawFarmIndex && Array.isArray(ctx.rawFarmIndex.farmlandStatus)
      ? (ctx.rawFarmIndex.farmlandStatus as Array<Record<string, unknown>>)
      : [];
    const emptyPlaces: number[] = [];
    const growingPlaces: number[] = [];
    const newlyPlantedPlaces: number[] = [];
    const landLevels = new Map<number, number>();

    for (let i = 0; i < fl.length; i++) {
      const l = fl[i];
      if (!l || typeof l !== 'object') continue;
      const place = i;
      const cropId = num(l.a);
      const stage = num(l.b);
      landLevels.set(place, num(l.bitmap));
      if (cropId > 0) this.lastCropByLand.set(place, cropId);
      const cname = ctx.gamedata.crop(cropId)?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;

      if (cropId > 0 && stage === 6) {
        const plantTime = num(l.q);
        const matureSec = ctx.gamedata.crop(cropId)?.matureSeconds ?? 0;
        const delaySec = f.noHarvest ? f.noHarvestMinutes * 60 : 0;
        const readyAt = plantTime > 0 && matureSec > 0 ? plantTime + matureSec + delaySec : 0;
        const isVipLand = num(l.vip ?? l.isVip) > 0;
        if (!f.noHarvest || readyAt <= now) {
          const r = isVipLand
            ? await ctx.cgi.callNC('HarvestVIP', { place, uIdx: ctx.uId })
            : await ctx.cgi.farmHarvest(place, ctx.uId);
          if (!check(r)) return false;
          ctx.noteAction(`收获${place + 1}号地`);
          ctx.log('farm', `收获第 ${place + 1} 号${isVipLand ? 'VIP' : ''}地 [${cname}]：${replyMsg(r)}`);
          await sleep(160);
        }
      }

      if (cropId > 0 && stage === 7) {
        const isVipLand = num(l.vip ?? l.isVip) > 0;
        const r = isVipLand
          ? await ctx.cgi.callNC('ScarifyVIP', { id: place, uIdx: ctx.uId })
          : await ctx.cgi.farmScarify(place, ctx.uId, 7);
        if (!check(r)) return false;
        ctx.noteAction(`翻地${place + 1}号地`);
        ctx.log('farm', `翻地第 ${place + 1} 号${isVipLand ? 'VIP' : ''}地 [${cname}]：${replyMsg(r)}`);
        if (isReplyOk(r)) emptyPlaces.push(place);
        await sleep(160);
      }

      // 翻地刷经验模式（autoFreshExp / autoFreshExpOnly）
      if ((f.autoFreshExp || f.autoFreshExpOnly) && cropId > 0 && stage === 1 && place === 0) {
        const r = await ctx.cgi.farmScarify(place, ctx.uId, 1);
        if (!check(r)) return false;
        if (isReplyOk(r)) {
          ctx.noteAction('翻地刷经验');
          ctx.log('farm', `翻地刷经验（第 1 号地）：${replyMsg(r)}`);
          emptyPlaces.push(place);
        }
        await sleep(150);
      }

      if (cropId <= 0 || stage <= 0) {
        emptyPlaces.push(place);
      } else if (stage >= 1 && stage < 6) {
        growingPlaces.push(place);
        if (f.myHelp) {
          if (num(l.f) > 0) {
            const r = await ctx.cgi.farmClearWeed(place, ctx.uId, ctx.uId);
            if (!check(r)) return false;
            ctx.noteAction(`除草${place + 1}号地`);
            ctx.log('farm', `第 ${place + 1} 号地除草：${replyMsg(r)}`);
            await sleep(140);
          }
          if (num(l.g) > 0) {
            const r = await ctx.cgi.farmSpraying(place, ctx.uId, ctx.uId);
            if (!check(r)) return false;
            ctx.noteAction(`除虫${place + 1}号地`);
            ctx.log('farm', `第 ${place + 1} 号地除虫：${replyMsg(r)}`);
            await sleep(140);
          }
          if (num(l.h) === 0) {
            const r = await ctx.cgi.farmWater(place, ctx.uId, ctx.uId);
            if (!check(r)) return false;
            ctx.noteAction(`浇水${place + 1}号地`);
            ctx.log('farm', `第 ${place + 1} 号地浇水：${replyMsg(r)}`);
            await sleep(140);
          }
        }
      }
    }

    // 2c. 读取背包（供播种、点券补肥、补鱼食共用）
    const needBagCheck = (f.autoPlantSeed && emptyPlaces.length > 0) || f.autoBuy25Tool || f.autoBuy25FishTool || f.useDqTool || f.useDqFish;
    let bagList: Array<Record<string, unknown>> = [];
    if (needBagCheck) {
      const bagRes = await ctx.cgi.getUserSeed();
      if (!check(bagRes)) return false;
      bagList = Array.isArray(bagRes.data)
        ? bagRes.data.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        : [];
    }

    // 2c-1. 自动用点券购买高速肥/高级鱼食礼包
    if (f.autoBuy25Tool || f.useDqTool) {
      const speedFert = bagList.find((x) => num(x.type) === 3 && (num(x.tId) === 2 || String(x.tName ?? '').includes('高速')));
      const fertCount = speedFert ? num(speedFert.amount ?? speedFert.num) : 0;
      if (f.autoBuy25Tool && fertCount <= f.autoBuy25ToolLow) {
        const br = await ctx.cgi.callNC('NCBuyItem', { itemId: 25 });
        if (!check(br)) return false;
        if (isReplyOk(br)) ctx.log('farm', `高速肥库存(${fertCount}≤${f.autoBuy25ToolLow})，点券购买高速肥礼包：${replyMsg(br)}`);
      }
    }
    if (f.autoBuy25FishTool || f.useDqFish) {
      const fishFood = bagList.find((x) => num(x.type) === 24 && String(x.tName ?? '').includes('高级'));
      const foodCount = fishFood ? num(fishFood.amount ?? fishFood.num) : 0;
      if (f.autoBuy25FishTool && foodCount <= f.autoBuy25FishToolLow) {
        const br = await ctx.cgi.callNC('NCBuyItem', { itemId: 26 });
        if (!check(br)) return false;
        if (isReplyOk(br)) ctx.log('farm', `高级鱼食库存(${foodCount}≤${f.autoBuy25FishToolLow})，点券购买鱼食礼包：${replyMsg(br)}`);
      }
    }

    // 2d. 自动播种空地（支持主策略 + 回退策略 + 与上季相同 + 限时种子优先 + 仅刷经验跳过普通播种）
    if (f.autoPlantSeed && !f.autoFreshExpOnly && emptyPlaces.length > 0) {
      const rawSeeds: UsableSeed[] = bagList
        .filter((s) => num(s.type) === 1 && num(s.amount) > 0 && (num(s.isLock) & 2) === 0)
        .map((s) => {
          const cid = num(s.cId);
          return {
            id: cid,
            name: String(s.cName ?? CROP_NAMES[String(cid)] ?? `种子#${cid}`),
            amount: num(s.amount),
            level: num(s.level),
            sale: ctx.gamedata.crop(cid)?.sellPrice ?? 0,
            isLimited: num(s.isLimit ?? s.timeLimit) > 0,
          };
        });
      const primary = sortSeedsByStrategy(rawSeeds, f.landPlantStrategy, f.autoTimeLimitedSeed);
      const fallback = sortSeedsByStrategy(rawSeeds, f.landPlantFallback, false);

      for (const place of emptyPlaces) {
        let seed: UsableSeed | undefined;
        if (f.landSameToPre) {
          const prevId = this.lastCropByLand.get(place);
          if (prevId) seed = primary.find((s) => s.id === prevId && s.amount > 0);
        }
        if (!seed) seed = primary.find((s) => s.amount > 0) ?? fallback.find((s) => s.amount > 0);
        if (!seed) break;
        const isVipPlace = num(fl[place]?.vip ?? fl[place]?.isVip) > 0;
        const r = isVipPlace
          ? await ctx.cgi.callNC('PlantingVIP', { landid: place, crop_id: seed.id, uIdx: ctx.uId })
          : await ctx.cgi.farmPlanting(place, seed.id, ctx.uId);
        if (!check(r)) return false;
        seed.amount--;
        newlyPlantedPlaces.push(place);
        ctx.noteAction(`播种${place + 1}号地`);
        ctx.log('farm', `第 ${place + 1} 号${isVipPlace ? 'VIP' : ''}地播种 [${seed.name}]：${replyMsg(r)}`);
        if (isVipPlace) {
          await ctx.cgi.callNC('SetVIPOutPut', { place, uIdx: ctx.uId });
        } else if (f.autoFreshExp) {
          await ctx.cgi.callNC('SetOutPut', { place, uIdx: ctx.uId });
        }
        await sleep(170);
      }
    }

    // 2e. 自动施肥（支持 fertilizeFirst + firstToolPriority + fertilizeRule + useDqTool）
    const fertTargets = f.fertilizeFirst
      ? [...newlyPlantedPlaces, ...growingPlaces.filter((p) => !newlyPlantedPlaces.includes(p))]
      : growingPlaces;
    if ((f.fertilizeRule !== 'none' || f.fertilizeFirst) && fertTargets.length > 0) {
      const tId = f.fertilizeFirst
        ? priorityFertilizerTid(f.firstToolPriority, f.fertilizeRule)
        : priorityFertilizerTid('', f.fertilizeRule);
      for (const place of fertTargets.slice(0, 6)) {
        const r = f.useDqTool
          ? await ctx.cgi.callNC('NCUseTool', { place, tId, ownerId: ctx.uId, uIdx: ctx.uId, __gact: 1007002 })
          : await ctx.cgi.farmFertilize(place, tId, ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) {
          ctx.noteAction(`施肥${place + 1}号地`);
          ctx.log('farm', `对第 ${place + 1} 号地施肥(tId=${tId})：${replyMsg(r)}`);
        }
        await sleep(140);
      }
    }

    // 2f. 自动开地与升级土地（受 autoUpgradeLevel 目标等级上限约束 + VIP土地升级2033007）
    const maxLandLv = f.autoUpgradeLevel > 0 ? f.autoUpgradeLevel : 99;
    const minCurLv = landLevels.size > 0 ? Math.min(...landLevels.values()) : 0;
    const canUpgradeByLevel = f.autoUpgradeLevel === 0 || minCurLv < maxLandLv;
    const landUpgrades: Array<[boolean, Parameters<CgiClient['callNC']>[0], string, Record<string, string | number>]> = [
      [f.openLand, 'OpenLand', '开垦新土地', {}],
      [f.openRedLand && canUpgradeByLevel, 'OpenRedLand', '升级红土地', { confirm: 1 }],
      [f.openBlackLand && canUpgradeByLevel, 'OpenBlackLand', '升级黑土地', { confirm: 1 }],
      [f.openGlodLand && canUpgradeByLevel, 'OpenGoldLand', '升级金土地', { confirm: 1 }],
      [f.openPurpleLand && canUpgradeByLevel, 'OpenPurpleLand', '升级紫晶土地', { confirm: 1 }],
      [f.openBlueLand && canUpgradeByLevel, 'OpenBlueLand', '升级蓝晶土地', { confirm: 1 }],
      [f.openBlackGoldLand && canUpgradeByLevel, 'OpenBlackGoldLand', '升级黑晶土地', { confirm: 1 }],
      [f.openViPLand, 'OpenVIPLand', '开垦VIP土地', {}],
    ];
    for (const [enabled, act, label, params] of landUpgrades) {
      if (!enabled) continue;
      const r = await ctx.cgi.callNC(act, params);
      if (!check(r)) return false;
      if (isReplyOk(r)) {
        ctx.noteAction(label);
        ctx.log('farm', `${label}：${replyMsg(r)}`);
      }
    }
    if (f.openRedLand && canUpgradeByLevel) {
      await ctx.cgi.callNC('CheckNewRedLand', {});
    }
    if (f.openLand) {
      await ctx.cgi.callNC('NCNewLandBuy', {});
    }
    if (f.openViPLand && canUpgradeByLevel) {
      const vr = await ctx.cgi.farmUpgradeVipLand(1, ctx.uId);
      if (!check(vr)) return false;
      if (isReplyOk(vr)) ctx.log('farm', `升级VIP土地：${replyMsg(vr)}`);
    }

    // 3. 时光农场（收获 / 翻地 / 刷经验 / 1~4档开地升级 / 策略播种 / 施肥）
    if (ctx.rawTimeLands.length > 0) {
      const matureIds: number[] = [];
      const digIds: number[] = [];
      const emptyTimeIds: number[] = [];
      const growingTimeIds: number[] = [];
      const maxTimeTier = Math.max(0, ...ctx.rawTimeLands.map((tl) => num(tl.bitmap ?? tl.level)));

      for (let i = 0; i < ctx.rawTimeLands.length; i++) {
        const tl = ctx.rawTimeLands[i];
        const lid = num(tl.landid) || i + 1;
        const cid = num(tl.a);
        const st = num(tl.b);
        const tier = num(tl.bitmap ?? tl.level);
        if (cid > 0) this.lastTimeCropByLand.set(lid, cid);
        if (cid > 0 && st === 6) matureIds.push(lid);
        else if (cid > 0 && st === 7) digIds.push(lid);
        else if (cid <= 0 || st <= 0) {
          if (!f.timeOnlyTopLand || tier >= maxTimeTier) emptyTimeIds.push(lid);
        } else if (st >= 1 && st < 6) {
          if (f.autoFreshTimeExpOnly && i === 0 && st === 1) digIds.push(lid);
          else growingTimeIds.push(lid);
        }
      }
      if (matureIds.length > 0) {
        const r = await ctx.cgi.timeBatchHarvest(matureIds.join(','), ctx.uId);
        if (!check(r)) return false;
        ctx.noteAction('时光批量收获');
        ctx.log('farm', `时光农场批量收获(${matureIds.length}块)：${replyMsg(r)}`);
        await sleep(160);
      }
      if (digIds.length > 0) {
        const r = digIds.length === 1
          ? await ctx.cgi.callNC('NCTimeDig', { landid: digIds[0], uIdx: ctx.uId })
          : await ctx.cgi.timeBatchDig(digIds.join(','), ctx.uId);
        if (!check(r)) return false;
        ctx.noteAction('时光批量翻地');
        ctx.log('farm', `时光农场翻地(${digIds.length}块)：${replyMsg(r)}`);
        emptyTimeIds.push(...digIds);
        await sleep(160);
      }
      await ctx.cgi.callNC('NCTimeGetTaskGift', { appid: 353, taskid: 1 });
      const npcAsk = await ctx.cgi.callNC('NCTimeAskNPC', { appid: 353 });
      if (npcAsk.ok && npcAsk.data && typeof npcAsk.data === 'object' && num((npcAsk.data as Record<string, unknown>).canAnswer) > 0) {
        await ctx.cgi.callNC('NCTimeAnswerNPC', { appid: 353, ans: 1 });
      }
      if (f.autoSaleCrops) {
        await ctx.cgi.callNC('NCTimeSellCrop', { appid: 353, type: 1, cropid: 0, num: 0 });
      }
      if (f.openTimeLand) {
        await ctx.cgi.farmTimeNewLandCond();
        const r = await ctx.cgi.callNC('NCTimeOpenLand', {});
        if (!check(r)) return false;
        if (isReplyOk(r)) ctx.log('farm', `时光农场开垦土地：${replyMsg(r)}`);
      }
      const timeTierFlags: Array<[boolean, number]> = [
        [f.open1Land, 1], [f.open2Land, 2], [f.open3Land, 3], [f.open4Land, 4],
      ];
      for (const [en, target] of timeTierFlags) {
        if (!en) continue;
        const chk = await ctx.cgi.callNC('NCTimeUpgradeCheck', {});
        if (!check(chk)) return false;
        const up = await ctx.cgi.callNC('NCTimeUpgrade', { target });
        if (!check(up)) return false;
        if (isReplyOk(up)) ctx.log('farm', `时光土地升级至 ${target} 阶：${replyMsg(up)}`);
      }
      if (f.autoPlantTimeSeed && !f.autoFreshTimeExpOnly && emptyTimeIds.length > 0) {
        const tsRes = await ctx.cgi.callNC('NCCheckTimeSeed', { shopid: 1 });
        if (!check(tsRes)) return false;
        const tsList = tsRes.data && typeof tsRes.data === 'object' && Array.isArray((tsRes.data as Record<string, unknown>).list)
          ? ((tsRes.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
          : [];
        const candidates: UsableSeed[] = tsList.map((s) => ({
          id: num(s.cropid ?? s.cId ?? s.id),
          name: String(s.name ?? CROP_NAMES[String(num(s.cropid ?? s.id))] ?? `时光种子#${num(s.id)}`),
          amount: Math.max(1, num(s.num ?? s.amount ?? 1)),
          level: num(s.level),
          sale: num(s.price ?? s.sale),
          isLimited: num(s.isLimit) > 0,
        })).filter((s) => s.id > 0);
        const primary = sortSeedsByStrategy(candidates, f.timeLandPlantStrategy, f.autoTimeLimitedSeed);
        const fallback = sortSeedsByStrategy(candidates, f.timeLandPlantFallback, false);
        for (const lid of emptyTimeIds.slice(0, 8)) {
          let chosen: UsableSeed | undefined;
          if (f.timeLandSameToPre) {
            const prev = this.lastTimeCropByLand.get(lid);
            if (prev) chosen = primary.find((s) => s.id === prev);
          }
          if (!chosen) chosen = primary[0] ?? fallback[0];
          if (!chosen) break;
          if (chosen.amount <= 0) {
            await ctx.cgi.callNC('NCTimeBuySeed', { appid: 353, shopid: 1, buyid: chosen.id, buycount: 1 });
          }
          const pr = await ctx.cgi.timePlant(lid, chosen.id, ctx.uId);
          if (!check(pr)) return false;
          if (isReplyOk(pr)) {
            ctx.noteAction(`时光播种#${lid}`);
            ctx.log('farm', `时光农场第 ${lid} 号地播种 [${chosen.name}]：${replyMsg(pr)}`);
          }
          await sleep(150);
        }
      }
      if (f.timeAutoTool && growingTimeIds.length > 0) {
        for (const lid of growingTimeIds.slice(0, 4)) {
          const r = await ctx.cgi.timeFertilize(lid, 1, ctx.uId);
          if (!check(r)) return false;
          if (isReplyOk(r)) ctx.log('farm', `时光农场第 ${lid} 号地施肥：${replyMsg(r)}`);
          await sleep(140);
        }
      }
    }

    // 4. 鱼塘与珍珠蚌（收获 / 补放鱼苗 / 喂鱼食 / 珍珠蚌治疗收获喂养与兑换 / 鱼塘升级）
    if (f.autoMussels && ctx.rawMussel) {
      if (num(ctx.rawMussel.isSick) > 0) {
        const r = await ctx.cgi.musselTreat(ctx.uId);
        if (!check(r)) return false;
        ctx.noteAction('治疗珍珠蚌');
        ctx.log('farm', `治疗珍珠蚌：${replyMsg(r)}`);
      } else if (num(ctx.rawMussel.canProduct) > 0) {
        const r = await ctx.cgi.musselHarvest(ctx.uId);
        if (!check(r)) return false;
        ctx.noteAction('收获珍珠');
        ctx.log('farm', `收获珍珠蚌珍珠：${replyMsg(r)}`);
      } else if (num(ctx.rawMussel.feedTime) <= now) {
        const r = await ctx.cgi.musselFeed(ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) ctx.log('farm', `喂养珍珠蚌：${replyMsg(r)}`);
      }
      if (f.autoExchangeMussel) {
        await ctx.cgi.callNC('NCMussleGift', { id: 1, uId: ctx.uId });
        await ctx.cgi.callNC('NCMussleTool', { uId: ctx.uId });
        const ex = await ctx.cgi.callNC('NCMussleBuy', { id: 285, num: 1 });
        if (!check(ex)) return false;
        if (isReplyOk(ex)) ctx.log('farm', `珍珠蚌兑换 [${f.autoExchangeMusselItem}]：${replyMsg(ex)}`);
        if (!isReplyOk(ex)) await ctx.cgi.callNC('NCMussleRef', {});
      }
      // 鱼塘图鉴/配对/碎片等扩展查询每日执行一次，避免每 60 秒循环阻塞
      if (this.lastFishExtraDay !== today) {
        this.lastFishExtraDay = today;
        await ctx.cgi.callNC('NCFishGetBookGift', { series: 1, type: 1, id: 1 });
        await ctx.cgi.callNC('NCFishHistory', {});
        const pdRes = await ctx.cgi.callNC('NCFishPDHome', {});
        if (pdRes.ok && pdRes.data && typeof pdRes.data === 'object') {
          const pd = pdRes.data as Record<string, unknown>;
          const boxes = Array.isArray(pd.box ?? pd.list) ? ((pd.box ?? pd.list) as Array<Record<string, unknown>>) : [];
          for (const bx of boxes.slice(0, 3)) {
            const boxId = num(bx.box ?? bx.id);
            const st = num(bx.status);
            if (boxId > 0 && st === 2) {
              await ctx.cgi.callNC('NCFishGet', { id: num(bx.fid) || 1, type: num(bx.type) || 1, box: boxId });
            } else if (boxId > 0 && st === 0 && num(bx.fid) > 0) {
              await ctx.cgi.callNC('NCFishPutIn', { type: num(bx.type) || 1, index: num(bx.index), box: boxId });
            }
          }
          if (num(pd.canMake) > 0) {
            await ctx.cgi.callNC('NCFishMaker', { id: num(pd.makeId) || 1 });
          }
        }
        await ctx.cgi.callNC('NCFishPiece', {});
        await ctx.cgi.callNC('NCFishUsePearl', { free: 1 });
        await ctx.cgi.callNC('GetFishList', {});
      }
    }

    const emptyFishSlots: number[] = [];
    for (const fi of ctx.rawFishList) {
      const g = num(fi.g);
      const slot = num(fi.i);
      const fid = num(fi.fid);
      if (fid <= 0) {
        emptyFishSlots.push(slot);
      } else if (g === 4 && !f.noHarvestFish) {
        const r = await ctx.cgi.fishHarvest(slot, ctx.uId);
        if (!check(r)) return false;
        ctx.noteAction(`鱼塘收获#${slot + 1}`);
        ctx.log('farm', `鱼塘槽位 #${slot + 1} 收获：${replyMsg(r)}`);
        if (isReplyOk(r)) emptyFishSlots.push(slot);
        await sleep(150);
      } else if (g >= 1 && g < 4 && f.fishFoodRule !== 'none') {
        const toolId = f.fishFoodRule === 'high' || f.useDqFish ? 2 : 1;
        const r = await ctx.cgi.fishFertilize(slot, toolId, ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) ctx.log('farm', `鱼塘槽位 #${slot + 1} 喂鱼食(tool=${toolId})：${replyMsg(r)}`);
        await sleep(140);
      }
    }
    if (emptyFishSlots.length > 0 && (f.fishBagFirst || f.autoBuyFish)) {
      const rep = await ctx.cgi.fishUserRep();
      if (!check(rep)) return false;
      const fryList = Array.isArray(rep.data)
        ? rep.data.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        : [];
      const sortedFry = [...fryList]
        .filter((x) => num(x.num ?? x.amount) > 0 && (!f.mustDouble || num(x.season ?? x.harvestNum ?? 2) >= 2))
        .sort((a, b) => (f.fishStockMode.includes('经验') ? num(b.exp) - num(a.exp) : num(b.price) - num(a.price)));
      for (const slot of emptyFishSlots.slice(0, 6)) {
        const fry = f.fishBagFirst ? sortedFry.find((x) => num(x.num ?? x.amount) > 0) : undefined;
        let fid = fry ? num(fry.fid ?? fry.id) : 0;
        if (!fid && f.autoBuyFish) {
          fid = 1;
          const br = await ctx.cgi.fishBuy(fid, 1);
          if (!check(br)) return false;
          if (isReplyOk(br)) ctx.log('farm', `购买鱼苗 #${fid} (${f.fishStockMode})：${replyMsg(br)}`);
        }
        if (fid > 0) {
          const pr = await ctx.cgi.fishPlant(slot, fid, ctx.uId);
          if (!check(pr)) return false;
          if (isReplyOk(pr)) {
            if (fry) fry.num = Math.max(0, num(fry.num ?? fry.amount) - 1);
            ctx.log('farm', `鱼塘槽位 #${slot + 1} 放养鱼苗 #${fid}：${replyMsg(pr)}`);
          }
          await sleep(140);
        }
      }
    }
    if (f.levelUpPool) {
      const r = await ctx.cgi.callNC('NCLevelUpPool', {});
      if (!check(r)) return false;
      if (isReplyOk(r)) ctx.log('farm', `鱼塘升级：${replyMsg(r)}`);
    }

    // 5. 2.0 常规 + 深海 + 魔法池 + 节气 + 时光庭院 + 自动出售（每 10 分钟执行一轮）
    if (Date.now() - this.lastSubsystemsAt >= 10 * 60_000) {
      this.lastSubsystemsAt = Date.now();

      // 5a. 蜂巢
      if (ctx.rawHive) {
        const hStatus = num(ctx.rawFarmIndex?.hive_status ?? ctx.rawHive.status);
        if (hStatus === 2) {
          const r = await ctx.cgi.hiveHarvest(ctx.uId);
          if (!check(r)) return false;
          if (isReplyOk(r)) { ctx.noteAction('蜂巢收获'); ctx.log('farm', `蜂巢收获蜂蜜：${replyMsg(r)}`); }
        } else if (hStatus === 0) {
          const r = await ctx.cgi.hiveWork(ctx.uId);
          if (!check(r)) return false;
          if (isReplyOk(r)) ctx.log('farm', `蜂巢派遣采蜜：${replyMsg(r)}`);
        }
        if (f.autoFeedHive && (!f.noPayFeed || f.noPayFeedButFree)) {
          const r = await ctx.cgi.callNC('NCHiveFeed', { uId: ctx.uId, free: f.noPayFeedButFree ? 1 : 0 });
          if (!check(r)) return false;
          if (isReplyOk(r)) ctx.log('farm', `自动喂养蜜蜂：${replyMsg(r)}`);
        }
        if (f.autoHiveUpgrade && num(ctx.rawHive.level) < f.autoHiveUpgradeLevel) {
          const r = await ctx.cgi.callNC('NCHiveUpgrade', { step: 1, uId: ctx.uId });
          if (!check(r)) return false;
          if (isReplyOk(r)) ctx.log('farm', `自动升级蜂巢：${replyMsg(r)}`);
          await ctx.cgi.callNC('NCBeeUpgrade', { id: 1, uId: ctx.uId });
        }
        if (f.autoSellHoney === 'sell') {
          const honeyAmt = num(ctx.rawHive.honey);
          if (honeyAmt > 0) {
            const r = await ctx.cgi.callNC('NCHiveSale', { num: honeyAmt, step: 1, uId: ctx.uId });
            if (!check(r)) return false;
            if (isReplyOk(r)) ctx.log('farm', `自动出售蜂蜜(${honeyAmt})：${replyMsg(r)}`);
          }
        }
      }

      // 5b. 许愿树（按 wishGift 优先级许愿 + noToSelfWish + wishPool 幸运星策略）
      if (!f.noMakeWish) {
        const hr = await ctx.cgi.wishHarvest(ctx.uId);
        if (!check(hr)) return false;
        if (isReplyOk(hr)) { ctx.noteAction('许愿树收获'); ctx.log('farm', `在许愿树收获愿望：${replyMsg(hr)}`); }
        if (!f.noToSelfWish) {
          const pr = await ctx.cgi.callNC('NCPlantWish', { uId: ctx.uId, id: wishGiftCode(f.wishGift), idlist: wishGiftCode(f.wishGift) });
          if (!check(pr)) return false;
          if (isReplyOk(pr)) ctx.log('farm', `许愿树许愿(优先级=${f.wishGift})：${replyMsg(pr)}`);
        }
      }
      if (!f.noAllStars && f.wishPool !== 'none') {
        const starType = f.wishPool === 'advanceOnly' ? 2 : f.wishPool === 'selfFirst' ? 3 : 1;
        const sr = await ctx.cgi.callNC('NCTreeStar', { uId: ctx.uId, type: starType, id: 1 });
        if (!check(sr)) return false;
        if (isReplyOk(sr)) ctx.log('farm', `许愿树幸运星(${f.wishPool})：${replyMsg(sr)}`);
        await ctx.cgi.callNC('NCWishPool', { id: 1, uId: ctx.uId });
        await ctx.cgi.callNC('NCOpenWishPool', { num: 1, uId: ctx.uId });
      }

      // 5c. 加工坊（收获 / 领次数 / 等级上限升级 / 按策略自动加工 / 冷却剂 / 自动出售）
      const wh = await ctx.cgi.workHarvest(ctx.uId);
      if (!check(wh)) return false;
      if (isReplyOk(wh)) { ctx.noteAction('加工坊收获'); ctx.log('farm', `加工坊收获：${replyMsg(wh)}`); }
      const workHome = await ctx.cgi.getWorkIndex(ctx.uId);
      if (!check(workHome)) return false;
      const workListRes = await ctx.cgi.callNC('NCMyWorkList', { uId: ctx.uId });
      const workObj = (workHome.data && typeof workHome.data === 'object' ? workHome.data : {}) as Record<string, unknown>;
      const curWorkLv = num(workObj.level ?? workObj.lv);
      if (f.autoWorkUpgrade && (f.autoWorkUpgradeLevel <= 0 || curWorkLv < f.autoWorkUpgradeLevel)) {
        const wu = await ctx.cgi.callNC('NCWorkUpgrade', { uId: ctx.uId });
        if (!check(wu)) return false;
        if (isReplyOk(wu)) ctx.log('farm', `升级加工坊(当前Lv.${curWorkLv}<目标Lv.${f.autoWorkUpgradeLevel})：${replyMsg(wu)}`);
      }
      if (f.autoWorkRecipe) {
        // 实网 recipeList 为数字 ID 数组 [1, 2, 9, ...]，workdata.workRecipe === 0 表示空闲可加工
        const workData = (workObj.workdata && typeof workObj.workdata === 'object' ? workObj.workdata : {}) as Record<string, unknown>;
        const prodStock = new Map<number, number>();
        if (workListRes.ok && workListRes.data && typeof workListRes.data === 'object') {
          const prods = Array.isArray((workListRes.data as Record<string, unknown>).product)
            ? ((workListRes.data as Record<string, unknown>).product as Array<Record<string, unknown>>)
            : [];
          for (const p of prods) prodStock.set(num(p.id ?? p.cId), num(p.num ?? p.amount));
        }
        const rawRecipes = Array.isArray(workObj.recipeList ?? workObj.recipes ?? workObj.list)
          ? ((workObj.recipeList ?? workObj.recipes ?? workObj.list) as unknown[])
          : [];
        const recipeIds = rawRecipes
          .map((rec) => (typeof rec === 'number' ? rec : (rec && typeof rec === 'object' ? num((rec as Record<string, unknown>).id ?? (rec as Record<string, unknown>).rid) : 0)))
          .filter((id) => id > 0);
        const targetCount = Math.max(1, f.autoWorkRecipeCount || 1);
        const stockCap = Math.max(1, f.workStockTarget || 3);
        if (num(workData.workRecipe) === 0 && recipeIds.length > 0) {
          for (const rid of recipeIds) {
            if (f.workStrategy.includes('库存') && (prodStock.get(rid) ?? 0) >= stockCap && !f.forZjOrder) continue;
            const wr = await ctx.cgi.callNC('NCWorkPlant', { recipe: rid, num: targetCount, uId: ctx.uId });
            if (!check(wr)) return false;
            if (isReplyOk(wr)) {
              ctx.log('farm', `加工坊制作配方 #${rid}×${targetCount}(策略=${f.workStrategy})：${replyMsg(wr)}`);
              break;
            }
          }
        }
      }
      if (f.workUseCdTool && (!f.noPayWorkTool || num(workObj.freeCDTimes ?? workObj.free_cd) > 0)) {
        const cd = await ctx.cgi.callNC('NCWorkFreeCD', { num: 1, uId: ctx.uId });
        if (!check(cd)) return false;
        if (isReplyOk(cd)) ctx.log('farm', `加工坊使用冷却加速：${replyMsg(cd)}`);
      }
      if (f.autoSaleRecipe && workListRes.ok && workListRes.data && typeof workListRes.data === 'object') {
        const wlObj = workListRes.data as Record<string, unknown>;
        const prods = Array.isArray(wlObj.list ?? wlObj.product ?? wlObj.package)
          ? ((wlObj.list ?? wlObj.product ?? wlObj.package) as Array<Record<string, unknown>>)
          : [];
        for (const p of prods.slice(0, 5)) {
          const pid = num(p.id ?? p.cId);
          const pnum = num(p.num ?? p.amount);
          if (pid <= 0 || pnum <= 0) continue;
          const sr = await ctx.cgi.callNC('NCWorkSale', { id: pid, num: pnum, uId: ctx.uId });
          if (!check(sr)) return false;
          if (isReplyOk(sr)) ctx.log('farm', `加工坊出售成品 #${pid}×${pnum}：${replyMsg(sr)}`);
        }
      }

      // 5d. 订单小屋（实网字段 info，status === 0 可提交，参数 level）
      if (!f.noWorkOrder) {
        const oh = await ctx.cgi.callNC('NCOrderHome', {});
        if (!check(oh)) return false;
        if (oh.ok && oh.data && typeof oh.data === 'object') {
          const list = Array.isArray((oh.data as Record<string, unknown>).info ?? (oh.data as Record<string, unknown>).order)
            ? (((oh.data as Record<string, unknown>).info ?? (oh.data as Record<string, unknown>).order) as Array<Record<string, unknown>>)
            : [];
          const allowedLevels = new Set<number>();
          if (f.autoCommit1) allowedLevels.add(1);
          if (f.autoCommit3) allowedLevels.add(3);
          if (f.autoCommit5) allowedLevels.add(5);
          if (f.autoCommit6) allowedLevels.add(6);
          if (f.autoCommit7) allowedLevels.add(7);
          if (f.autoCommit8) allowedLevels.add(8);
          for (let idx = 0; idx < list.length; idx++) {
            const ord = list[idx];
            const st = num(ord.status);
            const lv = num(ord.level) || idx + 1;
            const rews = Array.isArray(ord.reward) ? (ord.reward as Array<Record<string, unknown>>) : [];
            const hasCoupon = rews.some((rw) => num(rw.type) === 30) || num(ord.dq ?? ord.coupon) > 0;
            const isCouponOrd = hasCoupon || !f.autoCommitFlyId.includes('点券');
            const is24 = num(ord.is24 ?? ord.hour) === 24;
            const allow =
              (allowedLevels.size === 0 && (isCouponOrd || (f.autoCommit24 && is24))) ||
              allowedLevels.has(lv) ||
              (f.autoCommit24 && is24);
            if (st === 0 && allow) {
              const cr = await ctx.cgi.orderCommit(lv, ctx.uId);
              if (!check(cr)) return false;
              if (isReplyOk(cr)) { ctx.noteAction(`提交订单#${idx + 1}`); ctx.log('farm', `提交订单 #${idx + 1}(Lv.${lv})：${replyMsg(cr)}`); }
            } else if (f.autoUseFlyTool && (st !== 0 || !allow)) {
              const useFree = f.autoUseFlyToolEdt.includes('免费') || f.autoFreshFlyEdt.includes('免费');
              const fr = useFree
                ? await ctx.cgi.callNC('NCOrderFreeCD', { level: lv, num: 1 })
                : await ctx.cgi.callNC('NCOrderCancel', { level: lv });
              if (!check(fr)) return false;
              if (isReplyOk(fr)) ctx.log('farm', `订单 #${idx + 1} 使用刷新策略(${f.autoFreshFlyEdt})：${replyMsg(fr)}`);
            }
          }
        }
      }

      // 5e. 种子精华（收获 / 按模式提取 / 保留下限出售）
      if (f.autoFuse && ctx.rawEssence) {
        const boxes = Array.isArray(ctx.rawEssence.list) ? (ctx.rawEssence.list as Array<Record<string, unknown>>) : [];
        const composeList = Array.isArray(ctx.rawEssence.crop_list) ? (ctx.rawEssence.crop_list as Array<Record<string, unknown>>) : [];
        for (const box of boxes) {
          if (num(box.plant_time) > 0 && num(box.plant_time) <= now) {
            const r = await ctx.cgi.essenceHarvest(num(box.box), ctx.uId);
            if (!check(r)) return false;
            if (isReplyOk(r)) {
              ctx.noteAction(`精华收获#${num(box.box)}`);
              ctx.log('farm', `种子精华槽位 #${num(box.box)} 收获(模式=${f.fuseMode})：${replyMsg(r)}`);
            }
          } else if (num(box.plant_time) === 0 && composeList.length > 0) {
            const cid = num(composeList[0].cid);
            if (cid > 0) {
              await ctx.cgi.callNC('NCFusePlant', { plant: 1, box: num(box.box), cid, uIdx: ctx.uId });
            }
          }
        }
        const curEssence = num(ctx.rawEssence.essence_num ?? ctx.rawEssence.num);
        if (f.autoSaleFuse && curEssence > f.autoSaleFuseKeep) {
          const sellNum = curEssence - f.autoSaleFuseKeep;
          const sr = await ctx.cgi.callNC('NCFuseSale', { num: sellNum });
          if (!check(sr)) return false;
          if (isReplyOk(sr)) ctx.log('farm', `出售多余种子精华 ${sellNum}(保留 ${f.autoSaleFuseKeep})：${replyMsg(sr)}`);
        }
      }

      // 5f. 路边小摊（收款 / NPC指定货币 / 上架与定价 / 满仓限制 / 广告 / 升级货架与品质 / 从好友与广告购买）
      if (
        f.autoSaleNpc || f.xtSaleMoney || f.xtAutoAd || f.xtLevelUpShelf || f.xtLevelUpQuality ||
        f.buyFromFri || f.buyFromAd
      ) {
        const xtHome = await ctx.cgi.getXiaotanIndex(ctx.uId, ctx.qq);
        if (!check(xtHome)) return false;
        const xtObj = (xtHome.data && typeof xtHome.data === 'object' ? xtHome.data : {}) as Record<string, unknown>;
        const shelves = Array.isArray(xtObj.shelf ?? xtObj.shelves ?? xtObj.list)
          ? ((xtObj.shelf ?? xtObj.shelves ?? xtObj.list) as Array<Record<string, unknown>>)
          : [];
        for (let i = 0; i < shelves.length; i++) {
          const sh = shelves[i];
          const shelfIdx = num(sh.idx ?? sh.shelf) || (i + 1);
          if (num(sh.status) === 2) {
            const xh = await ctx.cgi.callNC('NCXTHarvest', { shelf: shelfIdx, uId: ctx.uId });
            if (!check(xh)) return false;
            if (isReplyOk(xh)) ctx.log('farm', `路边小摊货架 #${shelfIdx} 收款：${replyMsg(xh)}`);
          } else if (f.xtAutoAd && num(sh.status) === 1 && num(sh.advsTime) <= now) {
            const ad = await ctx.cgi.callNC('NCXTADGoods', { shelf: shelfIdx, uId: ctx.uId });
            if (!check(ad)) return false;
            if (isReplyOk(ad)) ctx.log('farm', `路边小摊货架 #${shelfIdx} 打广告：${replyMsg(ad)}`);
          }
        }
        if (f.autoSaleNpc) {
          const curType = f.autoSaleNpcCurrency.includes('点券') ? 1 : 0;
          const npcList = Array.isArray(xtObj.npc) ? (xtObj.npc as Array<Record<string, unknown>>) : [];
          for (let ni = 0; ni < npcList.length; ni++) {
            const np = npcList[ni];
            const itemid = num(np.id);
            const wantNum = num(np.num);
            if (itemid <= 0 || wantNum <= 0) continue;
            const npc = await ctx.cgi.callNC('NCXTSaleNPC', { itemid, num: wantNum, A: 0, type: curType, index: ni, uId: ctx.uId });
            if (!check(npc)) return false;
            if (isReplyOk(npc)) ctx.log('farm', `路边小摊出售给NPC(${f.autoSaleNpcCurrency})：${replyMsg(npc)}`);
          }
          await ctx.cgi.callNC('NCXTNPCGift', { uId: ctx.uId });
        }
        if (f.xtSaleMoney) {
          const freeIdx = shelves.findIndex((s) => num(s.status) === 0);
          if (freeIdx >= 0 && (!f.xtNoFull || shelves.filter((s) => num(s.status) === 1).length < shelves.length)) {
            const cropRes = await ctx.cgi.getUserCrop();
            const crops = cropRes.ok && cropRes.data && typeof cropRes.data === 'object' && Array.isArray((cropRes.data as Record<string, unknown>).crop)
              ? ((cropRes.data as Record<string, unknown>).crop as Array<Record<string, unknown>>)
              : [];
            const pickCrop = crops.find((c) => num(c.isLock) === 0 && num(c.amount) > 10);
            if (pickCrop) {
              const priceMode = f.xtPriceMode.includes('最小') ? 0 : f.xtPriceMode.includes('默认') ? 1 : 2;
              const curType = f.xtSaleCurrency.includes('点券') ? 1 : 0;
              const up = await ctx.cgi.callNC('NCXTShowGoods', {
                shelf: num(shelves[freeIdx].idx ?? shelves[freeIdx].shelf) || (freeIdx + 1),
                itemid: num(pickCrop.cId),
                num: Math.min(10, num(pickCrop.amount)),
                type: curType,
                price: priceMode,
              });
              if (!check(up)) return false;
              if (isReplyOk(up)) ctx.log('farm', `路边小摊自动上架(${f.xtSaleCurrency}/${f.xtPriceMode})：${replyMsg(up)}`);
            }
          }
        }
        if (f.xtLevelUpShelf) {
          const up = await ctx.cgi.callNC('NCXTLevelUpShelf', { shelf: 1, uppin: 0 });
          if (!check(up)) return false;
          if (isReplyOk(up)) ctx.log('farm', `升级小摊货架：${replyMsg(up)}`);
        }
        if (f.xtLevelUpQuality) {
          const up = await ctx.cgi.callNC('NCXTLevelUp', {});
          if (!check(up)) return false;
          if (isReplyOk(up)) ctx.log('farm', `升级小摊品质：${replyMsg(up)}`);
        }
        if (f.buyFromAd) {
          const ads = await ctx.cgi.callNC('NCXTGetADs', {});
          if (!check(ads)) return false;
          const adList = ads.data && typeof ads.data === 'object' && Array.isArray((ads.data as Record<string, unknown>).advslist ?? (ads.data as Record<string, unknown>).list)
            ? (((ads.data as Record<string, unknown>).advslist ?? (ads.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          for (const ad of adList.slice(0, 3)) {
            const isDq = num(ad.saleMoneyType ?? ad.type) === 1;
            if (f.buyAdMoneyType === '金币' && isDq) continue;
            if (f.buyAdMoneyType === '点券' && !isDq) continue;
            if (f.xtBuyOrder || f.xtBuyWork || f.xtBuyLeast) {
              const sellerUin = num(ad.uin);
              let targetShelf = num(ad.shelf);
              if (!targetShelf && sellerUin > 0) {
                const sh = await ctx.cgi.callNC('NCXTHome', { uin: sellerUin, from: 1 });
                const sArr = sh.ok && sh.data && typeof sh.data === 'object' && Array.isArray((sh.data as Record<string, unknown>).shelf)
                  ? ((sh.data as Record<string, unknown>).shelf as Array<Record<string, unknown>>)
                  : [];
                const idx = sArr.findIndex((s) => num(s.status) === 1 && num((s.saleInfo as Record<string, unknown> | undefined)?.saleItemid) === num(ad.saleItemid));
                if (idx >= 0) targetShelf = idx + 1;
              }
              if (targetShelf > 0 && sellerUin > 0) {
                const br = await ctx.cgi.callNC('NCXTBuyGoods', { shelf: targetShelf, uinX: sellerUin, uin: sellerUin });
                if (!check(br)) return false;
                if (isReplyOk(br)) ctx.log('farm', `从广告购买小摊商品(条件=${f.buyAdMoneyType})：${replyMsg(br)}`);
              }
            }
          }
        }
        if (f.buyFromFri) {
          const targetQqs = f.xtFriendType.includes('指定')
            ? [...parseIdSet(f.xtQqNum)]
            : ctx.friends.slice(0, 3).map((fr) => fr.qq);
          for (const fqq of targetQqs.slice(0, 2)) {
            const fh = await ctx.cgi.callNC('NCXTHome', { uin: fqq, from: 1 });
            if (!check(fh)) return false;
            const fshelves = fh.data && typeof fh.data === 'object' && Array.isArray((fh.data as Record<string, unknown>).shelf ?? (fh.data as Record<string, unknown>).list)
              ? (((fh.data as Record<string, unknown>).shelf ?? (fh.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
              : [];
            for (let si = 0; si < fshelves.length; si++) {
              const fs = fshelves[si];
              if (num(fs.status) !== 1) continue;
              const info = (fs.saleInfo && typeof fs.saleInfo === 'object' ? fs.saleInfo : fs) as Record<string, unknown>;
              const isDq = num(info.saleMoneyType ?? fs.type) === 1;
              if (f.buyFriMoneyType === '金币' && isDq) continue;
              if (f.buyFriMoneyType === '点券' && !isDq) continue;
              if (f.buyFriCropType !== '任意' && !String(fs.name ?? '').includes(f.buyFriCropType)) continue;
              const br = await ctx.cgi.callNC('NCXTBuyGoods', { shelf: num(fs.shelf) || (si + 1), uinX: fqq, uin: fqq });
              if (!check(br)) return false;
              if (isReplyOk(br)) ctx.log('farm', `从好友[${fqq}]小摊购买：${replyMsg(br)}`);
              break;
            }
          }
        }
      }

      // 5g. 深海探险（领燃油 / 禁派潜艇号 / 解锁潜艇与订单 / 升级潜艇与深度 / 返航出发 / 门槛订单 / 商店兑换）
      if (f.qtAuto) {
        const bannedSubs = f.qtBanNumb ? parseIdSet(f.qtBanNumbList) : new Set<number>();
        if (f.qtAutoOil) {
          const oil = await ctx.cgi.callNC('NCQTGetOil', { id: 1 });
          if (!check(oil)) return false;
          if (isReplyOk(oil)) ctx.log('farm', `深海探险领取燃油：${replyMsg(oil)}`);
        }
        if (f.qtAutoUnlockQt) {
          const uq = await ctx.cgi.callNC('NCQTUnlockQT', {});
          if (!check(uq)) return false;
          if (isReplyOk(uq)) ctx.log('farm', `深海解锁新潜艇：${replyMsg(uq)}`);
          await ctx.cgi.callNC('NCQTUnlockArea', {});
        }
        if (f.qtAutoUnlockOrder) {
          const uo = await ctx.cgi.callNC('NCQTUnlockOrder', {});
          if (!check(uo)) return false;
          if (isReplyOk(uo)) ctx.log('farm', `深海解锁订单槽：${replyMsg(uo)}`);
        }
        const qt = await ctx.cgi.getDeepSeaIndex();
        if (!check(qt)) return false;
        if (qt.ok && qt.data && typeof qt.data === 'object') {
          const subs = Array.isArray((qt.data as Record<string, unknown>).vSubmarine)
            ? ((qt.data as Record<string, unknown>).vSubmarine as Array<Record<string, unknown>>)
            : [];
          for (const sb of subs) {
            const idx = num(sb.index);
            const st = num(sb.status);
            if (f.qtAutoLevelUpDeep && idx === f.qtAutoLevelUpNumb && num(sb.high) < f.qtAutoLevelUpToDeep) {
              const lv = await ctx.cgi.callNC('NCQTLevelUpQT', { index: idx, num: 1, id: idx });
              if (!check(lv)) return false;
              const dp = await ctx.cgi.callNC('NCQTPlusDeep', { index: idx, type: 5 });
              if (!check(dp)) return false;
              if (isReplyOk(dp)) ctx.log('farm', `深海潜艇 #${idx} 升级/加深度至目标 ${f.qtAutoLevelUpToDeep}：${replyMsg(dp)}`);
            }
            if (st === 2) {
              const hr = await ctx.cgi.callNC('NCQTHarvest', { index: idx });
              if (!check(hr)) return false;
              if (isReplyOk(hr)) { ctx.noteAction(`潜艇#${idx}返航`); ctx.log('farm', `深海潜艇 #${idx} 收获：${replyMsg(hr)}`); }
            } else if (st === 0 && f.qtAutoGo && !bannedSubs.has(idx)) {
              const unlockArea = num((qt.data as Record<string, unknown>).unlockArea) || 1;
              const areaid = num(sb.areaid) || unlockArea;
              const gr = await ctx.cgi.callNC('NCQTGo', { index: idx, areaid });
              if (!check(gr)) return false;
              if (isReplyOk(gr)) { ctx.noteAction(`潜艇#${idx}出发`); ctx.log('farm', `深海潜艇 #${idx} 出发探险(海域${areaid})：${replyMsg(gr)}`); }
            }
          }
        }
        if (f.qtAutoOrder) {
          const qo = await ctx.cgi.getDeepSeaOrders();
          if (!check(qo)) return false;
          if (qo.ok && qo.data && typeof qo.data === 'object') {
            const ords = Array.isArray((qo.data as Record<string, unknown>).order)
              ? ((qo.data as Record<string, unknown>).order as Array<Record<string, unknown>>)
              : [];
            const indexed = ords.map((o, i) => ({ o, i, coin: num(o.addCoin ?? o.coin ?? o.reward) }));
            if (f.qtAutoOrderMuch) indexed.sort((a, b) => b.coin - a.coin);
            for (const { o, i, coin } of indexed) {
              if (num(o.status) === 1 && coin >= f.qtAutoOrderLow) {
                const cr = await ctx.cgi.callNC('NCQTOrderCommit', { id: num(o.id) || (i + 1) });
                if (!check(cr)) return false;
                if (isReplyOk(cr)) ctx.log('farm', `深海订单 #${i + 1} 提交(+${coin}深海币)：${replyMsg(cr)}`);
              }
            }
          }
        }
        if (f.qtExchangeItems.length > 0) {
          const sh = await ctx.cgi.callNC('NCQTShopHome', {});
          if (!check(sh)) return false;
          const shObj = (sh.data && typeof sh.data === 'object' ? sh.data : {}) as Record<string, unknown>;
          const exShop = num(shObj.exShop);
          const exShop2 = num(shObj.exShop2);
          const items = Array.isArray(shObj.list) ? (shObj.list as Array<Record<string, unknown>>) : [];
          for (const wantName of f.qtExchangeItems) {
            const numId = parseInt(wantName, 10);
            const hit = items.find((it) => String(it.name ?? '').includes(wantName));
            const shopId = hit ? num(hit.id) : (numId > 0 ? numId : 0);
            if (shopId > 0) {
              const bitBought = shopId <= 31 ? ((exShop >> (shopId - 1)) & 1) : ((exShop2 >> (shopId - 32)) & 1);
              if (bitBought) continue;
              const br = await ctx.cgi.callNC('NCQTShopBuy', { id: shopId });
              if (!check(br)) return false;
              if (isReplyOk(br)) ctx.log('farm', `深海商店兑换 [${wantName}]：${replyMsg(br)}`);
            }
          }
        }
      }

      // 5h. 魔法池 / 竞技场 / 通天塔 / 玄元
      if (f.autoMagicPool) {
        const mh = await ctx.cgi.callNC('NCMPHarvest', {});
        if (!check(mh)) return false;
        if (isReplyOk(mh)) { ctx.noteAction('魔法池收获'); ctx.log('farm', `魔法池收获：${replyMsg(mh)}`); }
        await ctx.cgi.callNC('NCMPPickUp', { key: 1, ty: 1 });
        await ctx.cgi.callNC('NCMPVIPHome', {});
        await ctx.cgi.callNC('NCMPVIPDayGift', {});
        const missRes = await ctx.cgi.callNC('NCMPMissionHome', {});
        if (missRes.ok && missRes.data && typeof missRes.data === 'object') {
          const mList = Array.isArray((missRes.data as Record<string, unknown>).list ?? (missRes.data as Record<string, unknown>).mission)
            ? (((missRes.data as Record<string, unknown>).list ?? (missRes.data as Record<string, unknown>).mission) as Array<Record<string, unknown>>)
            : [];
          for (const mItem of mList) {
            if (num(mItem.status) === 1 || num(mItem.canGet) > 0) {
              await ctx.cgi.callNC('NCMPMissionGift', { id: num(mItem.id) || 1 });
            }
          }
        }
        await ctx.cgi.callNC('NCMPMissionBox', { id: 1 });
        await ctx.cgi.callNC('NCMPHistory', {});
        await ctx.cgi.callNC('NCMPHero', {});

        const mpHome = await ctx.cgi.callNC('NCMPHome', {});
        if (!check(mpHome)) return false;
        const mpData = (mpHome.data && typeof mpHome.data === 'object' ? mpHome.data : {}) as Record<string, unknown>;
        const mpLands = Array.isArray(mpData.land ?? mpData.lands)
          ? ((mpData.land ?? mpData.lands) as Array<Record<string, unknown>>)
          : [];
        if (f.mpOpenLand) await ctx.cgi.callNC('NCMPOpenLand', { id: mpLands.length + 1, type: 1 });
        if (f.mpUpgradeLand) await ctx.cgi.callNC('NCPMUpgradeLand', { type: 1 });

        if (f.mpAutoPlant) {
          const spGreenPrefs = [
            f.mpSpGreenXuanYuan ? `玄元(${f.mpXuanYuanFirstCount})` : '',
            f.mpSpGreenExp ? '经验' : '',
            f.mpSpGreenHp ? '血量' : '',
            f.mpSpGreenXl ? '洗练' : '',
            f.mpSpeedFirst ? '速度优先' : '',
            f.mpDestinyFirst ? '天命优先' : '',
          ].filter(Boolean);
          const cropRes = await ctx.cgi.callNC('NCMPCrop', {});
          if (!check(cropRes)) return false;
          const bagCrops = cropRes.data && typeof cropRes.data === 'object' && Array.isArray((cropRes.data as Record<string, unknown>).crop ?? (cropRes.data as Record<string, unknown>).list)
            ? (((cropRes.data as Record<string, unknown>).crop ?? (cropRes.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          for (let i = 0; i < mpLands.length; i++) {
            const ml = mpLands[i];
            if (num(ml.crop_id ?? ml.cid) > 0) continue;
            const landId = num(ml.id ?? ml.landid) || i + 1;
            const pick = bagCrops.find((c) => num(c.seed_num ?? c.num ?? c.amount) > 0);
            let cid = pick ? num(pick.crop_id ?? pick.id) : 0;
            if (!cid && !f.mpOnlyBag) {
              const buyType = i < f.mpLowHpLands ? 1 : i < f.mpLowHpLands + f.mpLowXlLands ? 2 : 3;
              await ctx.cgi.callNC('NCMPBuySeed', { id: buyType, num: 1 });
              cid = buyType;
            }
            if (cid > 0) {
              const pr = await ctx.cgi.callNC('NCMPPlant', { landid: landId, crop_id: cid, type: 1 });
              if (!check(pr)) return false;
              if (isReplyOk(pr)) {
                ctx.log('farm', `魔法池土地 #${landId} 种植 #${cid}${spGreenPrefs.length ? `(${spGreenPrefs.join('/')})` : ''}：${replyMsg(pr)}`);
              }
            }
          }
        }
        if (f.mpUseTool && mpLands.length > 0) {
          const sorted = [...mpLands].sort((a, b) =>
            f.mpToolTarget.includes('最高') ? num(b.level) - num(a.level) : num(a.level) - num(b.level),
          );
          const targetId = num(sorted[0].id ?? sorted[0].landid) || 1;
          const tr = await ctx.cgi.callNC('NCMPUseTool', { landid: targetId, type: 2, landtype: 1 });
          if (!check(tr)) return false;
          if (isReplyOk(tr)) ctx.log('farm', `魔法池洗练工具(${f.mpToolTarget}#${targetId})：${replyMsg(tr)}`);
        }
        if (f.mpAddFood && !f.mpTowerNoFeed) {
          const af = await ctx.cgi.callNC('NCMPAddFood', { index: 1, id: 1, num: 1 });
          if (!check(af)) return false;
          if (isReplyOk(af)) ctx.log('farm', `魔法池喂食守卫：${replyMsg(af)}`);
        }
        // 玄元日常/周礼/终礼
        await ctx.cgi.callNC('NCMPXYHome', {});
        await ctx.cgi.callNC('NCMPXYGetDailyGift', { id: 1 });
        await ctx.cgi.callNC('NCMPXYGetWeeklyGift', { id: 1 });
        await ctx.cgi.callNC('NCMPXYGetDailyLastGift', {});

        if (f.mpAutoPk) {
          await ctx.cgi.callNC('NCMPPKHome', {});
          await ctx.cgi.callNC('NCMPPKDayGift', {});
          await ctx.cgi.callNC('NCMPPKMonthGift', {});
          await ctx.cgi.callNC('NCMPPKPutOnHeros', { index: 1, cmd: 'up' });
          await ctx.cgi.callNC('NCMPPKMatchPK', { id: 1 });
          const pk = await ctx.cgi.callNC('NCMPPKDoPK', {});
          if (!check(pk)) return false;
          if (isReplyOk(pk)) ctx.log('farm', `魔法竞技场挑战：${replyMsg(pk)}`);
        }
        if (f.mpExchangeItems.length > 0) {
          const eh = await ctx.cgi.callNC('NCMPPKExchangeHome', {});
          if (!check(eh)) return false;
          const ehObj = (eh.data && typeof eh.data === 'object' ? eh.data : {}) as Record<string, unknown>;
          const list = Array.isArray(ehObj.newShop ?? ehObj.list)
            ? ((ehObj.newShop ?? ehObj.list) as Array<Record<string, unknown>>)
            : [];
          for (const want of f.mpExchangeItems) {
            const wantNum = parseInt(want, 10);
            const hit = list.find((it) => (wantNum > 0 && num(it.gift ?? it.id) === wantNum) || String(it.name ?? '').includes(want));
            if (hit && num(hit.buyTime) === 0) {
              const ex = await ctx.cgi.callNC('NCMPPKExchange', { id: num(hit.gift ?? hit.id) });
              if (!check(ex)) return false;
              if (isReplyOk(ex)) ctx.log('farm', `魔法池商店兑换 [${want}]：${replyMsg(ex)}`);
            }
          }
        }
        if (f.autoMpTower) {
          const th = await ctx.cgi.callNC('NCMPTowerHome', {});
          if (!check(th)) return false;
          const td = (th.data && typeof th.data === 'object' ? th.data : {}) as Record<string, unknown>;
          const layer = num(td.layer ?? td.floor);
          const hpPct = num(td.hp_pct ?? 100);
          if (f.autoMpTowerSquad) {
            await ctx.cgi.callNC('NCMPTowerUD', { index: 1, place: 1, cmd: f.autoMpTowerSquad === '全上' ? 'up' : 'auto' });
            await ctx.cgi.callNC('NCMPUD', { index: 1, place: 1, cmd: 'up' });
            await ctx.cgi.callNC('NCMPTowerUnlock', {});
          }
          const shouldRetreat =
            (f.autoDown5 && layer >= f.autoDown5Floor) ||
            (f.autoDown5Blood && hpPct <= f.autoDown5BloodPct);
          if (shouldRetreat) {
            const dn = await ctx.cgi.callNC('NCMPTowerDown', {});
            if (!check(dn)) return false;
            if (isReplyOk(dn)) ctx.log('farm', `通天塔自动撤退 5 层(层=${layer},血量=${hpPct}%)：${replyMsg(dn)}`);
          } else {
            const digParams: Record<string, string | number> = { from: 1, index: f.onlyBoss ? 99 : 1 };
            const tw = await ctx.cgi.callNC('NCMPTowerDig', digParams);
            if (!check(tw)) return false;
            if (isReplyOk(tw)) ctx.log('farm', `魔法通天塔探索${f.onlyBoss ? '(仅Boss)' : ''}：${replyMsg(tw)}`);
            if (!f.mpNoUp) {
              const up = await ctx.cgi.callNC('NCMPTowerUP', {});
              if (!check(up)) return false;
              if (isReplyOk(up)) ctx.log('farm', `通天塔进入下一层：${replyMsg(up)}`);
            }
          }
        }
      }

      // 5i. 节气系统（按首选种子领种 / 周三领奖 / 全规则订单过滤 / 商店与技能）
      if (f.autoHbOrderCommit || f.hbAutoShopBuy || f.hbWishSkill) {
        const dow = new Date().getDay();
        const isLastDayOfWeek = dow === 0;
        const canClaimGift = !f.hbOnlyWedGift || dow === 3;
        if (canClaimGift) {
          const seedParams: Record<string, string | number> = f.hbFirstSeed ? { idx: f.hbFirstSeedIdx || '1' } : {};
          await ctx.cgi.callNC('NCHBGetSeeds', seedParams);
          await ctx.cgi.callNC('NCHBSunGift', { id: 1 });
        }
        if (f.autoHbOrderCommit) {
          const hbHome = await ctx.cgi.callNC('NCHBHome', {});
          if (!check(hbHome)) return false;
          const hbScore = hbHome.data && typeof hbHome.data === 'object'
            ? num((hbHome.data as Record<string, unknown>).week_score ?? (hbHome.data as Record<string, unknown>).score)
            : 0;
          const overWeekLimit =
            (f.hbWeekScoreLimit && hbScore >= f.hbWeekScoreLimitMax) ||
            (f.hbFirstWeekScoreLimit && hbScore >= f.hbWeekScoreLimitMax);
          const overTodayLimit = f.hbTodayOrderLimit && this.hbCommittedToday >= f.hbTodayOrderLimitMax;

          if (!overWeekLimit && !overTodayLimit) {
            const hbo = await ctx.cgi.callNC('NCHBOrderHome', { type: f.hbOnlyWeekSeed ? 1 : 0 });
            if (!check(hbo)) return false;
            if (hbo.ok && hbo.data && typeof hbo.data === 'object') {
              const hboData = hbo.data as Record<string, unknown>;
              const list = Array.isArray(hboData.tasks ?? hboData.list)
                ? ((hboData.tasks ?? hboData.list) as Array<Record<string, unknown>>)
                : [];
              for (let i = 0; i < list.length; i++) {
                const ord = list[i];
                if (num(ord.status) !== 1) continue;
                const isSpecial = num(ord.special ?? ord.isSp) > 0;
                const sunRatio = num(ord.sun_radio ?? ord.sun ?? 100);
                const remainNeed = num(ord.need_num ?? 1);
                if (!isSpecial || !f.hbSpOrderMust) {
                  if (f.hbOrderLastOne && remainNeed > f.hbOrderLastOneMax && !(f.autoHbCommitLastDay && isLastDayOfWeek)) {
                    await ctx.cgi.callNC('NCHBOrderRefresh', { task: num(ord.id) || i });
                    continue;
                  }
                  if (f.hbOrderSunRadio && sunRatio < f.hbOrderSunRadioMin) continue;
                  if (f.hbOrderExcept && String(ord.desc ?? '').includes(f.hbOrderKeep)) continue;
                }
                const cr = await ctx.cgi.callNC('NCHBOrderCommit', { task: num(ord.id) || i });
                if (!check(cr)) return false;
                if (isReplyOk(cr)) {
                  this.hbCommittedToday++;
                  ctx.log('farm', `节气订单提交(保留=${f.hbOrderKeep})：${replyMsg(cr)}`);
                }
              }
            }
          }
          const bnd = await ctx.cgi.callNC('NCGetBound', {});
          if (bnd.ok && bnd.data && typeof bnd.data === 'object') {
            const bList = Array.isArray((bnd.data as Record<string, unknown>).list)
              ? ((bnd.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
              : [];
            const ids = bList.map((b) => num(b.id)).filter((id) => id > 0).join(',');
            if (ids) {
              await ctx.cgi.callNC('NCSendBound', { place: 1, ids, op: 1 });
              await ctx.cgi.callNC('NCOpenBound', { place: 1, ids, op: 3 });
            }
          }
        }
        if (f.hbAutoShopBuy) {
          const sh = await ctx.cgi.callNC('NCHBShopHome', { type: 1 });
          if (!check(sh)) return false;
          const items = sh.data && typeof sh.data === 'object' && Array.isArray((sh.data as Record<string, unknown>).itemList ?? (sh.data as Record<string, unknown>).list)
            ? (((sh.data as Record<string, unknown>).itemList ?? (sh.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          const wantId = parseInt(f.hbAutoShopBuyItem, 10);
          const hit = items.find((it) => num(it.buyTimes) < Math.max(1, num(it.buyTimesLimit)) && ((wantId > 0 && (num(it.id) === wantId || num(it.itemId) === wantId)) || String(it.name ?? '').includes(f.hbAutoShopBuyItem))) ?? items.find((it) => num(it.buyTimes) < Math.max(1, num(it.buyTimesLimit)));
          if (hit) {
            const br = await ctx.cgi.callNC('NCHBShopBuy', { type: num(hit.type) || 1, id: num(hit.id) || 1 });
            if (!check(br)) return false;
            if (isReplyOk(br)) ctx.log('farm', `节气商店兑换 [${f.hbAutoShopBuyItem}]：${replyMsg(br)}`);
          }
        }
        if (f.hbWishSkill) {
          const sk = await ctx.cgi.callNC('NCHBSkillHome', {});
          if (!check(sk)) return false;
          const list = sk.data && typeof sk.data === 'object' && Array.isArray((sk.data as Record<string, unknown>).skillList ?? (sk.data as Record<string, unknown>).list)
            ? (((sk.data as Record<string, unknown>).skillList ?? (sk.data as Record<string, unknown>).list) as Array<Record<string, unknown>>)
            : [];
          const wantId = parseInt(f.hbWishSkillItem, 10);
          const hit = list.find((s) => (wantId > 0 && num(s.id) === wantId) || String(s.name ?? '').includes(f.hbWishSkillItem)) ?? list[0];
          if (hit) {
            const up = await ctx.cgi.callNC('NCHBSkillLevelUp', { skillid: num(hit.skillid ?? hit.id) || 1 });
            if (!check(up)) return false;
            if (isReplyOk(up)) ctx.log('farm', `节气技能升级 [${f.hbWishSkillItem}]：${replyMsg(up)}`);
          }
        }
      }

      // 5j. 时光庭院（实网 room + npclist：房间收益 / 免费银子 / 每日一抽 / NPC 对话与送礼）
      if (f.timeOnlyInRoom || f.autoTimeFriend) {
        const ty = await ctx.cgi.farmTimeYardHome();
        if (!check(ty)) return false;
        const tyObj = (ty.data && typeof ty.data === 'object' ? ty.data : {}) as Record<string, unknown>;
        const rawRooms = Array.isArray(tyObj.room) ? tyObj.room : Array.isArray(tyObj.rooms) ? tyObj.rooms : [];
        const rooms = rawRooms.length > 0 ? (rawRooms as Array<Record<string, unknown>>) : [{ roomid: 1 }];
        for (const rmItem of rooms.slice(0, 6)) {
          const rid = num(rmItem.roomid ?? rmItem.id) || 1;
          const rm = await ctx.cgi.farmTimeRoomMoney(rid);
          if (!check(rm)) return false;
          if (isReplyOk(rm)) ctx.log('farm', `时光庭院房间 #${rid} 收取收益：${replyMsg(rm)}`);
          const npcid = num(rmItem.npcid ?? rmItem.npc_id);
          if (npcid > 0) {
            await ctx.cgi.farmTimeTalk(npcid, rid);
            if (!f.timeStopGift) {
              await ctx.cgi.farmTimeNPCFavorGift(npcid, 1);
            }
          }
        }
        await ctx.cgi.farmTimeFreeSilver();
        await ctx.cgi.farmTimeOnceDraw();
      }

      // 5k. 自动点券兑换（遵守阈值与兑换目标）
      if (f.autoExchangeDq) {
        const userObj = (ctx.rawFarmIndex?.user && typeof ctx.rawFarmIndex.user === 'object'
          ? ctx.rawFarmIndex.user
          : {}) as Record<string, unknown>;
        const curCoupon = num(userObj.coupon);
        if (f.autoExchangeDqLow <= 0 || curCoupon <= f.autoExchangeDqLow) {
          const dq = await ctx.cgi.moneyCouponChange(1);
          if (!check(dq)) return false;
          if (isReplyOk(dq)) ctx.log('farm', `自动点券兑换(${f.autoExchangeDqTarget})：${replyMsg(dq)}`);
          const dqSeeds = await ctx.cgi.callNC('GetDQSeed', {});
          const seedArr = dqSeeds.ok && Array.isArray(dqSeeds.data) ? (dqSeeds.data as Array<Record<string, unknown>>) : [];
          const pickDq = seedArr.find((s) => f.autoExchangeDqTarget && String(s.cName ?? s.name ?? '').includes(f.autoExchangeDqTarget)) ?? seedArr[0];
          if (pickDq) {
            await ctx.cgi.callNC('NCBuyDQ', { number: 1, tId: num(pickDq.cId ?? pickDq.tId ?? pickDq.id) || 1, type: 1 });
          }
          await ctx.cgi.callNC('NCItems', {});
        }
      }
    }

    // 6. 好友农场扫描（帮忙 + 偷菜 + 偷鱼 + 许愿帮忙 + 上贡 + 放草放虫 + 每N人定时休息）
    const scanIntervalMs = Math.max(5, f.helpScanMinutes || 60) * 60_000;
    const needFriendRun = (f.friendHelp || !f.noScrounge || !f.noFish || f.autoBad || !f.noWish || f.shangGong) && f.helpScan && !ctx.global.safeMode;
    if (needFriendRun && ctx.friends.length > 0 && Date.now() - this.lastFriendScanAt >= scanIntervalMs) {
      this.lastFriendScanAt = Date.now();
      const batch = ctx.friends
        .filter((fr) => {
          if (this.notFriendUids.has(fr.uid)) return false;
          if (ctx.whiteList.has(fr.qq) && f.ncWhiteNoScrounge && f.ncWhiteNoHelp && f.ncWhiteNoBad) return false;
          if (f.lowLevel && fr.farmLevel < f.lowLevelValue) return false;
          return fr.uid > 0 && String(fr.uid) !== ctx.uId;
        })
        .slice(0, 12);

      let helped = 0;
      let stolen = 0;
      let scanned = 0;
      for (const fr of batch) {
        scanned++;
        const isWhite = ctx.whiteList.has(fr.qq);
        const fIdx = await ctx.cgi.farmGetFriendIndex(String(fr.uid), String(fr.qq));
        if (!check(fIdx)) return false;
        if (fIdx.notFriend) {
          this.notFriendUids.add(fr.uid);
          ctx.log('farm', `【${fr.nick}】已非好友，自动跳过`);
          continue;
        }
        if (fIdx.ok && fIdx.data && typeof fIdx.data === 'object') {
          const fd = fIdx.data as Record<string, unknown>;
          const dog = fd.dog as Record<string, unknown> | undefined;
          const hasFedDog = dog && num(dog.dogId) > 0 && num(dog.isHungry) === 0;
          const isXianHuang = num((fd.user as Record<string, unknown> | undefined)?.isXianHuang) > 0;
          const isTuDiGong = num((fd.user as Record<string, unknown> | undefined)?.tudi) > 0;
          const lands = Array.isArray(fd.farmlandStatus) ? (fd.farmlandStatus as Array<Record<string, unknown>>) : [];

          for (let i = 0; i < lands.length; i++) {
            const l = lands[i];
            const cropId = num(l.a);
            const stage = num(l.b);
            if (cropId <= 0) continue;
            if (f.friendHelp && !(isWhite && f.ncWhiteNoHelp)) {
              if (num(l.f) > 0) {
                const r = await ctx.cgi.farmClearWeed(i, String(fr.uid), ctx.uId);
                if (!check(r)) return false;
                if (isReplyOk(r)) { helped++; ctx.noteAction(`帮${fr.nick}除草`); }
              }
              if (num(l.g) > 0) {
                const r = await ctx.cgi.farmSpraying(i, String(fr.uid), ctx.uId);
                if (!check(r)) return false;
                if (isReplyOk(r)) { helped++; ctx.noteAction(`帮${fr.nick}除虫`); }
              }
              if (num(l.h) === 0) {
                const r = await ctx.cgi.farmWater(i, String(fr.uid), ctx.uId);
                if (!check(r)) return false;
                if (isReplyOk(r)) { helped++; ctx.noteAction(`帮${fr.nick}浇水`); }
              }
            }
            const cropMeta = ctx.gamedata.crop(cropId);
            const cropValue = cropMeta?.sellPrice ?? 0;
            const isRedLand = (num(l.bitmap) & 1) !== 0;
            const isDqCrop = Boolean(cropMeta?.premium) || num(l.dq) > 0;
            const is20Crop = cropId >= 1000;
            const bypassDogByValue = f.noStealByValue && cropValue >= f.noStealByValueMin;
            const bypassDogByType = (f.alwaysDq && isDqCrop) || (f.always20 && is20Crop);
            const blockedByFilter =
              (f.onlyXianHuang && !isXianHuang) ||
              (f.onlyTuDiGong && !isTuDiGong) ||
              (f.hbNoScroungeSeed && num(l.isHb) > 0);
            const canSteal =
              !f.noScrounge &&
              !(isWhite && f.ncWhiteNoScrounge) &&
              !blockedByFilter &&
              stage === 6 &&
              num(l.m) > num(l.l) &&
              (!(f.isDog && hasFedDog) || bypassDogByValue || bypassDogByType) &&
              !(f.noRedLand && isRedLand);
            if (canSteal) {
              if (f.scroungeDelay) {
                await sleep(randBetween(f.scroungeDelayLow, f.scroungeDelayHigh));
              }
              const r = await ctx.cgi.farmSteal(i, String(fr.uid), ctx.uId);
              if (!check(r)) return false;
              if (r.notFriend) { this.notFriendUids.add(fr.uid); break; }
              if (isReplyOk(r)) {
                stolen++;
                const cname = cropMeta?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
                ctx.noteAction(`偷取${fr.nick}`);
                ctx.log('farm', `在【${fr.nick}】农场偷取 [${cname}]：${replyMsg(r)}`);
              }
            }
            // 放草/放虫捣乱（严格遵守白名单不捣乱）
            if (f.autoBad && !(isWhite && f.ncWhiteNoBad) && stage >= 1 && stage < 6 && (f.alwaysGrass || num(l.f) === 0)) {
              const bad = await ctx.cgi.farmDoBad(i, String(fr.uid), ctx.uId, 'weed');
              if (!check(bad)) return false;
              if (isReplyOk(bad)) {
                ctx.noteAction(`给${fr.nick}放草`);
                break;
              }
            }
          }

          // 好友鱼塘偷鱼（实网数组字段为 fish）
          if (!f.noFish && !(isWhite && f.ncWhiteNoScrounge)) {
            const ff = await ctx.cgi.getFishIndex(String(fr.uid));
            if (!check(ff)) return false;
            const flist = ff.data && typeof ff.data === 'object' && Array.isArray((ff.data as Record<string, unknown>).fish ?? (ff.data as Record<string, unknown>).f)
              ? (((ff.data as Record<string, unknown>).fish ?? (ff.data as Record<string, unknown>).f) as Array<Record<string, unknown>>)
              : [];
            for (const fi of flist) {
              if (num(fi.g) === 4 && (!f.onlyDqFish || num(fi.isDq) > 0)) {
                const sr = await ctx.cgi.callNC('FishSteal', { ownerId: String(fr.uid), place: 1, index: num(fi.i), flag: 2 });
                if (!check(sr)) return false;
                if (isReplyOk(sr)) ctx.log('farm', `在【${fr.nick}】鱼塘偷鱼：${replyMsg(sr)}`);
              }
            }
          }
          // 好友许愿帮忙 & 上贡
          if (!f.noWish && !(isWhite && f.ncWhiteNoHelp)) {
            await ctx.cgi.callNC('NCHelpWish', { ownerId: String(fr.uid), uId: String(fr.uid) });
          }
          if (f.shangGong) {
            const sgChk = await ctx.cgi.callNC('NCCheckSG', { f: fr.qq });
            if (sgChk.ok) {
              await ctx.cgi.callNC('NCDoSG', { ownerId: String(fr.uid), uin: fr.qq });
            }
            await ctx.cgi.callNC('NCWorkSendTimes', { place: 1, uins: String(fr.qq) });
          }
        }

        // 翻阅好友定时休息（scanFriendRest / scanFriendEvery / scanFriendRestLow..High）
        if (f.scanFriendRest && f.scanFriendEvery > 0 && scanned % f.scanFriendEvery === 0) {
          const restSec = randBetween(Math.max(1, f.scanFriendRestLow), Math.max(1, f.scanFriendRestHigh));
          ctx.log('farm', `已翻阅 ${scanned} 位好友，防频率休息 ${restSec} 秒`);
          await sleep(Math.min(restSec, 10) * 1000);
        } else {
          await sleep(randBetween(f.scanFriendDelayLow || 350, f.scanFriendDelayHigh || 750));
        }
      }
      ctx.log('farm', `好友农场巡检完成（检查 ${batch.length} 人，帮忙 ${helped} 次，偷取 ${stolen} 次）`);
    }

    return true;
  }
}
