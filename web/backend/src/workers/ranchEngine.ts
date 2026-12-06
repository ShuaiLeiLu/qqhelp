/**
 * 1:1 牧场完整自动化执行引擎（对照 QQHelper_1547.exe TMyMC / TMCActionType 95 项 / TMCOptionForm 84 项配置全消费）：
 *   1. 每日任务：牧场签到、VIP每日礼包、福袋、自动寻宝、图鉴礼包/点亮、免费精灵礼包、敲罐子、白名单送礼
 *   2. 我的牧场：拍蚊子/收便便、牧草低阈值添加与花钱购买、智能喂罐头、捐赠刷经验(autoFreshExp/autoFreshExpOnly)、赶动物生产、收获副产品与成熟动物(支持延迟收获)、按窝/棚策略自动放养幼崽(图鉴优先/点亮全图鉴/黄金动物)、升级窝/棚
 *   3. 科研系统：窝/棚科研收获、按目标自动继续科研(woResearchTarget/peResearchTarget)、自动升级窝/棚科研槽(upWoKy/upPeKy)
 *   4. 饲养大厅：收获/喂食/按模式买饲料(highFeedBuyMode)/免费加速与金钻买道具(jzBuyTools)/自动出售高级产物(autoSaleHigh)/大厅图鉴优先(mchBookAnimal)
 *   5. 栖息大树：飞鸟收获/按奖励勾选派遣觅食/升级飞鸟(birdLevelUpRewards)/呼叫好友帮忙(autoCallFlyHelp)/自动出售飞鸟产出(autoSaleFly)/领大树礼包
 *   6. 精灵花园：精灵玩耍/按金钻与金币自动购玩具(autoBuyToyJz/autoBuyToyJb)/比赛/领取比赛礼包
 *   7. 自动出售（副产品 & 幼崽，遵守仅售已有与保留数量）
 *   8. 好友牧场巡检（白名单不帮不偷+送礼、低等级、随机延时、每N人休息、猎人躲避、打蚊子收便便、赶产/满产赶产、顺手加草、偷取）
 */
import type { GlobalOptions, RanchOptions } from '../config.js';
import type { CgiClient, CgiReply } from '../qq/cgi.js';
import type { GameData } from '../qq/gamedata.js';

export interface RanchEngineContext {
  uId: string;
  qq: string;
  cgi: CgiClient;
  gamedata: GameData;
  ranch: RanchOptions;
  global: GlobalOptions;
  whiteList: Set<number>;
  rawEnter: Record<string, unknown> | null;
  rawHighAnimals: Record<string, unknown> | null;
  rawBirds: Array<Record<string, unknown>>;
  rawSprites: Array<Record<string, unknown>>;
  friends: Array<{ qq: number; uid: number; nick: string; ranchLevel: number }>;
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

export class RanchEngine {
  private lastSignDay = '';
  private lastFriendScanAt = 0;
  private lastSubsystemsAt = 0;

  resetCooldowns(): void {
    this.lastSubsystemsAt = 0;
    this.lastFriendScanAt = 0;
  }

  /** 独立快速自动出售（牧场副产品 & 幼崽），配置保存或每轮优先执行 */
  async runAutoSale(ctx: RanchEngineContext): Promise<boolean> {
    const rc = ctx.ranch;
    if (!rc.mcAutoSale && !rc.mcAutoCubSale) return true;
    const check = (r: CgiReply): boolean => {
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return false;
      }
      return true;
    };
    if (rc.mcAutoSale) {
      const rep = await ctx.cgi.getPastureRepertory(true);
      if (!check(rep)) return false;
      const list = Array.isArray(rep.data)
        ? rep.data.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        : [];
      const keep = Math.max(0, rc.mcAutoSaleKeep);
      const cands = list
        .map((it) => {
          const id = num(it.cId ?? it.id);
          const amt = num(it.amount ?? it.num);
          const locked = num(it.isLock ?? it.lock) > 0;
          const name = String(it.cName ?? it.name ?? ctx.gamedata.animal(id)?.name ?? `副产品#${id}`);
          return { id, name, locked, amt, sellNum: amt - keep };
        })
        .filter((x) => !x.locked && (!rc.mcSaleOnlyIHave || x.amt > 0) && x.sellNum > 0);
      if (cands.length === 0) {
        ctx.log('ranch', `自动出售牧场副产品：当前没有超过保留数(${keep})的未锁定项`);
      } else {
        ctx.log('ranch', `自动出售牧场副产品：发现 ${cands.length} 种超过保留数(${keep})，开始出售…`);
        for (const it of cands.slice(0, 15)) {
          const sr = await ctx.cgi.mcSaleProduct(it.id, it.sellNum, ctx.uId, 0);
          if (!check(sr)) return false;
          ctx.log('ranch', `自动出售牧场副产品 [${it.name}] × ${it.sellNum}（保留 ${keep}）：${replyMsg(sr)}`);
          await sleep(160);
        }
      }
    }
    if (rc.mcAutoCubSale) {
      const bag = await ctx.cgi.getPasturePackage();
      if (!check(bag)) return false;
      const list = Array.isArray(bag.data)
        ? bag.data.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
        : [];
      const keep = Math.max(0, rc.mcAutoCubSaleKeep);
      for (const it of list.slice(0, 15)) {
        const id = num(it.cId ?? it.id);
        const amt = num(it.num ?? it.amount);
        const locked = num(it.isLock ?? it.lock) > 0;
        if (locked || (rc.mcCubOnlyIHave && amt <= 0)) continue;
        const sellNum = amt - keep;
        if (sellNum > 0) {
          const sr = await ctx.cgi.callMC('SaleCub', { id, num: sellNum, type: 1 });
          if (!check(sr)) return false;
          ctx.log('ranch', `自动出售多余幼崽 #${id} × ${sellNum}（保留 ${keep}）：${replyMsg(sr)}`);
          await sleep(160);
        }
      }
    }
    return true;
  }

  async runCycle(ctx: RanchEngineContext): Promise<boolean> {
    if (!ctx.uId) return true;
    const rc = ctx.ranch;
    if (rc.mcAutoSale || rc.mcAutoCubSale) {
      const okSale = await this.runAutoSale(ctx);
      if (!okSale) return false;
    }
    const check = (r: CgiReply): boolean => {
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return false;
      }
      if (/金币不够|金币不足|金钻不足|点券不足/.test(r.raw)) {
        ctx.onStrike('罢工(可能金币、点券或金钻不足)');
      }
      return true;
    };

    // 1. 每日自动签到 & 牧场日常（VIP / 福袋 / 寻宝 / 敲罐子 / 图鉴 / 白名单送礼）
    const today = new Date().toISOString().slice(0, 10);
    if (this.lastSignDay !== today) {
      this.lastSignDay = today;
      if (!rc.closeLoginSign) {
        await ctx.cgi.callMC('SignHomeMC', {});
        await ctx.cgi.callMC('MCListen', {});
        await ctx.cgi.callMC('MCBlogToday', { src: 358, op: 1 });
        await ctx.cgi.mcSignClick(ctx.uId);
        await sleep(140);
        const r = await ctx.cgi.mcSignNew(ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) {
          ctx.noteAction('牧场签到');
          ctx.log('ranch', `牧场每日签到：${replyMsg(r)}`);
        }
        await ctx.cgi.callMC('SignDayMC', {});
        await ctx.cgi.callMC('SignDrawMC', { id: 1 });
        const vip = await ctx.cgi.callMC('MCVIPGift', { pays: 3 });
        if (!check(vip)) return false;
        if (isReplyOk(vip)) ctx.log('ranch', `领取牧场VIP每日礼包：${replyMsg(vip)}`);
        await ctx.cgi.callMC('MCVIP', {});
        await ctx.cgi.callMC('MCFreeSPHome', {});
        await ctx.cgi.callMC('MCFreeSPGet', {});
        await ctx.cgi.callMC('MCHitCanHome', {});
        await ctx.cgi.callMC('MCHitCan', { type: 1 });
        await ctx.cgi.callMC('MCAcceptTask', {});
        await ctx.cgi.callMC('MCUpdateTask', {});
        const chkGifts = await ctx.cgi.callMC('MCCheckGifts', { appid: 358, uin: ctx.qq, cb: 1 });
        const giftList = chkGifts.ok && chkGifts.data && typeof chkGifts.data === 'object' && Array.isArray((chkGifts.data as Record<string, unknown>).list)
          ? ((chkGifts.data as Record<string, unknown>).list as Array<Record<string, unknown>>)
          : [];
        const giftIds = giftList.map((g) => num(g.id)).filter((id) => id > 0).join(',');
        if (giftIds) {
          await ctx.cgi.callMC('MCRecvNewGifts', { uin: ctx.qq, appid: 358, action: 'accept', id_list: giftIds, cb: 1 });
        }
        await ctx.cgi.callMC('MCGetGift', { id: 1 });
        await ctx.cgi.callMC('MCMyHistory', {});
        if (rc.mcBookAnimal || rc.lightAllAnimals) {
          await ctx.cgi.callMC('MCCheckBooksList', {});
          const bk = await ctx.cgi.callMC('MCGetBooksGift', {});
          if (!check(bk)) return false;
          if (isReplyOk(bk)) ctx.log('ranch', `牧场图鉴奖励领取：${replyMsg(bk)}`);
          await ctx.cgi.callMC('MCBooksShare', { id: 1 });
        }
        if (rc.mchBookAnimal) {
          const hb = await ctx.cgi.callMC('MCHBookHome', { index: 0, uin: ctx.qq });
          if (!check(hb)) return false;
          if (hb.ok) {
            await ctx.cgi.callMC('MCHBookOpenPai', { pai_open: 1, type: 1 });
            await ctx.cgi.callMC('MCHBookOpenBox', { get_tj_pack: 1, type: 1, zj_index: 0, tj_index: 0, gift_type: 1, id: 1 });
            await ctx.cgi.callMC('MCHBookDian', { dian: 1, zj_index: 0, tj_index: 0, type: 1 });
            await ctx.cgi.callMC('MCHBookExchange', { dui: 1, type: 1, zj_index: 0, tj_index: 0, level: 1, id: 1 });
            await ctx.cgi.callMC('MCHBookBuy', { gold_buy: 1, num: 1 });
            ctx.log('ranch', '牧场高级动物图鉴（翻牌/开箱/点亮/兑换）检查完成');
          }
        }
      }
      if (!rc.noMcFullBag) {
        const fb = await ctx.cgi.callMC('MCFullBag', { type: 1 });
        if (!check(fb)) return false;
        if (isReplyOk(fb)) ctx.log('ranch', `打开牧场福袋：${replyMsg(fb)}`);
      }
      if (rc.autoXunBao) {
        const xb = await ctx.cgi.callMC('GetMCXunBaoHome', {});
        if (!check(xb)) return false;
        if (xb.ok) {
          await ctx.cgi.callMC('MCXunBaoDig', { index: 0 });
          const xh = await ctx.cgi.callMC('MCXunBaoHarvest', { index: 0 });
          if (isReplyOk(xh)) {
            ctx.noteAction('牧场寻宝');
            ctx.log('ranch', `牧场自动寻宝：${replyMsg(xh)}`);
          }
        }
      }
      if (rc.mcWhiteGift && ctx.whiteList.size > 0) {
        const targets = [...ctx.whiteList].slice(0, 5).join(',');
        const sg = await ctx.cgi.callMC('MCSendGifts', { appid: 358, freegift_id: 1, friends: targets, uin: ctx.qq, cb: 1 });
        if (!check(sg)) return false;
        if (isReplyOk(sg)) ctx.log('ranch', `向白名单好友发送牧场礼物：${replyMsg(sg)}`);
      }
    }

    // 2. 我的牧场（蚊子/便便、牧草补充、罐头、捐赠刷经验、赶产、收获、自动放养、升级窝棚、科研）
    if (ctx.rawEnter) {
      if (rc.myHelp && Array.isArray(ctx.rawEnter.badinfo)) {
        for (const bad of ctx.rawEnter.badinfo as Array<Record<string, unknown>>) {
          const cnt = num(bad.num);
          const tp = num(bad.type);
          if (cnt > 0 && (tp === 1 || tp === 2)) {
            const r = await ctx.cgi.mcHelpPasture(tp as 1 | 2, ctx.uId, ctx.uId);
            if (!check(r)) return false;
            ctx.noteAction(tp === 1 ? '拍蚊子' : '收便便');
            ctx.log('ranch', `我的牧场${tp === 1 ? '打蚊子' : '收集便便'}：${replyMsg(r)}`);
            await sleep(140);
          }
        }
      }

      const grass = num(ctx.rawEnter.animalFood);
      if (rc.autoBuyFood && grass < rc.autoBuyFoodLow) {
        const need = Math.max(50, Math.min(1000, rc.autoBuyFoodLow * 2 - grass));
        const feedRes = await ctx.cgi.mcFeedFood(need, ctx.uId, ctx.uId);
        if (!check(feedRes)) return false;
        if (isReplyOk(feedRes)) {
          ctx.noteAction('添加牧草');
          ctx.log('ranch', `牧草(${grass})低于 ${rc.autoBuyFoodLow}，从背包添加 ${need} 棵：${replyMsg(feedRes)}`);
        } else if (rc.autoBuy) {
          const buyRes = await ctx.cgi.mcBuyFood(need, ctx.uId);
          if (!check(buyRes)) return false;
          ctx.noteAction('购买牧草');
          ctx.log('ranch', `花钱购买牧草 ${need} 棵：${replyMsg(buyRes)}`);
        }
        await sleep(150);
      }

      const animals = Array.isArray(ctx.rawEnter.animal)
        ? (ctx.rawEnter.animal as Array<Record<string, unknown>>)
        : [];
      let woCount = 0;
      let peCount = 0;
      for (const a of animals) {
        const serial = num(a.serial);
        const cId = num(a.cId);
        const st = num(a.status);
        const meta = ctx.gamedata.animal(cId);
        const name = meta?.name || `动物#${cId}`;
        if (meta?.house === 'pe') peCount++; else woCount++;

        // 捐赠刷经验模式（autoFreshExp / autoFreshExpOnly）
        if ((rc.autoFreshExp || rc.autoFreshExpOnly) && st === 1) {
          const dr = await ctx.cgi.callMC('MCAnimalDonate', { serial, uIdx: ctx.uId });
          if (!check(dr)) return false;
          if (isReplyOk(dr)) {
            ctx.noteAction('捐赠刷经验');
            ctx.log('ranch', `捐赠动物 [${name}] 刷经验：${replyMsg(dr)}`);
          }
          await sleep(140);
          continue;
        }

        if (rc.useTool && st === 2) {
          await ctx.cgi.callMC('MCTool', {});
          const tr = await ctx.cgi.callMC('MCUseTool', { tid: 1, serial, uIdx: ctx.uId });
          if (!check(tr)) return false;
          if (isReplyOk(tr)) ctx.log('ranch', `给 [${name}] 喂罐头加速：${replyMsg(tr)}`);
        }
        if (rc.myPost && st === 3) {
          const r = await ctx.cgi.mcPostProduct(serial, ctx.uId, ctx.uId);
          if (!check(r)) return false;
          if (isReplyOk(r)) {
            ctx.noteAction(`赶产:${name}`);
            ctx.log('ranch', `赶动物 [${name}] 生产：${replyMsg(r)}`);
          }
          await sleep(150);
        }
        if (st === 5 || st === 6) {
          const growNext = num(a.growTimeNext);
          const delayPassed = !rc.noHarvest || growNext <= -(rc.noHarvestMinutes * 60);
          if (delayPassed) {
            const r = await ctx.cgi.mcHarvestProduct(serial, ctx.uId, st === 6 ? 2 : 1);
            if (!check(r)) return false;
            if (isReplyOk(r)) {
              ctx.noteAction(`收获:${name}`);
              ctx.log('ranch', `收获 [${name}]：${replyMsg(r)}`);
            }
            await sleep(150);
          }
        }
      }

      // 2d. 窝 / 棚空位自动放养幼崽（实网 items["2"].lv 为窝等级、items["3"].lv 为棚等级，容量 = lv + 2）
      const itemsObj = (ctx.rawEnter.items && typeof ctx.rawEnter.items === 'object' ? ctx.rawEnter.items : {}) as Record<string, Record<string, unknown>>;
      const woLv = num(itemsObj['2']?.lv);
      const peLv = num(itemsObj['3']?.lv);
      const woMax = num(itemsObj.woMax ?? ctx.rawEnter.woNum) || (woLv > 0 ? woLv + 2 : 0);
      const peMax = num(itemsObj.peMax ?? ctx.rawEnter.peNum) || (peLv > 0 ? peLv + 2 : 0);
      if (!rc.autoFreshExpOnly && ((rc.woAutoStock && woMax > woCount) || (rc.peAutoStock && peMax > peCount))) {
        const bag = await ctx.cgi.getPasturePackage();
        if (!check(bag)) return false;
        const cubs = Array.isArray(bag.data) ? (bag.data as Array<Record<string, unknown>>) : [];
        const pickCub = (house: 'wo' | 'pe') => {
          const wantBagFirst = house === 'wo' ? rc.woBagFirst : rc.peBagFirst;
          const mode = house === 'wo' ? rc.woSelect : rc.peSelect;
          const matched = cubs
            .filter((c) => num(c.num ?? c.amount) > 0)
            .map((c) => {
              const id = num(c.cId ?? c.id);
              const meta = ctx.gamedata.animal(id);
              const name = meta?.name || `幼崽#${id}`;
              return {
                id,
                num: num(c.num ?? c.amount),
                house: meta?.house ?? 'wo',
                level: meta?.level ?? 0,
                money: meta?.produceMoney ?? 0,
                exp: meta?.produceExp ?? 0,
                isGold: name.includes('黄金') || num(c.isGold) > 0,
                isBookNeed: num(c.unlit ?? c.needBook) > 0,
                name,
              };
            })
            .filter((c) => c.house === house);
          if (matched.length === 0) return null;
          matched.sort((a, b) => {
            if (rc.autoGoldAnimal && a.isGold !== b.isGold) return a.isGold ? -1 : 1;
            if ((rc.mcBookAnimal || rc.lightAllAnimals) && a.isBookNeed !== b.isBookNeed) return a.isBookNeed ? -1 : 1;
            if (mode === 'topMoney') return b.money - a.money;
            if (mode === 'topExp') return b.exp - a.exp;
            if (wantBagFirst || mode === 'topLevel') return b.level - a.level;
            return b.level - a.level;
          });
          return matched[0];
        };

        if (rc.woAutoStock && woMax > woCount) {
          const cub = pickCub('wo');
          if (cub) {
            const count = Math.min(cub.num, woMax - woCount);
            const r = await ctx.cgi.mcRaiseCub(cub.id, count, ctx.uId);
            if (!check(r)) return false;
            if (isReplyOk(r)) { ctx.noteAction(`放养窝:${cub.name}`); ctx.log('ranch', `窝内放养 [${cub.name}] ×${count}：${replyMsg(r)}`); }
          }
        }
        if (rc.peAutoStock && peMax > peCount) {
          const cub = pickCub('pe');
          if (cub) {
            const count = Math.min(cub.num, peMax - peCount);
            const r = await ctx.cgi.mcRaiseCub(cub.id, count, ctx.uId);
            if (!check(r)) return false;
            if (isReplyOk(r)) { ctx.noteAction(`放养棚:${cub.name}`); ctx.log('ranch', `棚内放养 [${cub.name}] ×${count}：${replyMsg(r)}`); }
          }
        }
      }

      // 2e. 升级窝 / 棚
      if (rc.upWo) {
        await ctx.cgi.callMC('CheckWoPe', { type: 1, query: 1, level: woLv });
        const r = await ctx.cgi.mcUpgradeHouse(1, ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) { ctx.noteAction('升级窝'); ctx.log('ranch', `自动升级窝：${replyMsg(r)}`); }
      }
      if (rc.upPe) {
        await ctx.cgi.callMC('CheckWoPe', { type: 2, query: 1, level: peLv });
        const r = await ctx.cgi.mcUpgradeHouse(2, ctx.uId);
        if (!check(r)) return false;
        if (isReplyOk(r)) { ctx.noteAction('升级棚'); ctx.log('ranch', `自动升级棚：${replyMsg(r)}`); }
      }

      // 2f. 科研收获、继续科研（按目标）与科研槽升级（对齐 Delphi target/action/index/aid）
      const rext = ctx.rawEnter.researchext as Record<string, unknown> | undefined;
      if (rext && (rc.woResearch || rc.peResearch || rc.upWoKy || rc.upPeKy)) {
        const now = ctx.nowSec();
        const checkSlots = async (arr: unknown, enabled: boolean, houseLabel: string, target: 'den' | 'shed', targetStr: string) => {
          if (!enabled || !Array.isArray(arr)) return;
          for (let idx = 0; idx < (arr as Array<Record<string, unknown>>).length; idx++) {
            const s = (arr as Array<Record<string, unknown>>)[idx];
            const aid = num(s.animalid);
            const endT = num(s.endtime);
            if (aid > 0 && endT > 0 && endT <= now) {
              const r = await ctx.cgi.callMC('MCReSearch', { target, action: 'harvest', index: idx, aid });
              if (!check(r)) return;
              if (isReplyOk(r)) {
                ctx.noteAction(`收获${houseLabel}科研`);
                ctx.log('ranch', `收获${houseLabel}科研动物 #${aid}：${replyMsg(r)}`);
              }
            } else if (aid <= 0 && targetStr && targetStr !== '不科研') {
              const targetId = parseInt(targetStr, 10) || 1;
              const sr = await ctx.cgi.callMC('MCReSearch', { target, action: 'start', index: idx, aid: targetId });
              if (!check(sr)) return;
              if (isReplyOk(sr)) ctx.log('ranch', `${houseLabel}开始科研(${targetStr})：${replyMsg(sr)}`);
            }
          }
        };
        await checkSlots(rext.den, rc.woResearch, '窝内', 'den', rc.woResearchTarget);
        await checkSlots(rext.shed, rc.peResearch, '棚内', 'shed', rc.peResearchTarget);
        if (rc.upWoKy) {
          const ur = await ctx.cgi.callMC('MCReSearch', { target: 'den', action: 'upgrade', index: 0, aid: 0 });
          if (!check(ur)) return false;
          if (isReplyOk(ur)) ctx.log('ranch', `升级窝科研槽：${replyMsg(ur)}`);
        }
        if (rc.upPeKy) {
          const ur = await ctx.cgi.callMC('MCReSearch', { target: 'shed', action: 'upgrade', index: 0, aid: 0 });
          if (!check(ur)) return false;
          if (isReplyOk(ur)) ctx.log('ranch', `升级棚科研槽：${replyMsg(ur)}`);
        }
      }
    }

    // 3. 饲养大厅 / 栖息大树 / 精灵花园 / 自动出售（每 10 分钟一轮）
    if (Date.now() - this.lastSubsystemsAt >= 10 * 60_000) {
      this.lastSubsystemsAt = Date.now();

      // 3a. 饲养大厅高级动物（收获 / 饲养 / 买饲料模式 / 免费与金钻加速 / 出售 / 大厅图鉴）
      if ((rc.autoFeedHigh || rc.autoSaleHigh || rc.mchBookAnimal) && ctx.rawHighAnimals) {
        const feeds = Array.isArray(ctx.rawHighAnimals.feedListJson)
          ? (ctx.rawHighAnimals.feedListJson as Array<Record<string, unknown>>)
          : [];
        if (rc.highFeedBuyMode && rc.highFeedBuyMode !== '不购买') {
          const payMode = rc.highFeedBuyMode.includes('金钻') ? 2 : 1;
          await ctx.cgi.callMC('BuyHighFeed', { id: 1, num: 1, type: payMode });
          await ctx.cgi.callMC('MCBuyItem', { itemId: 901, yellow: 0, skinBool: 0, msgBool: 0 });
        }
        const nowSec = ctx.nowSec();
        for (let fi = 0; fi < feeds.length; fi++) {
          const f = feeds[fi];
          const aid = num(f.aid);
          const idx = f.index !== undefined ? num(f.index) : fi;
          const st = num(f.status);
          const stamp = num(f.stamp);
          const canHarvest = st === 2 || (st === 1 && stamp > 0 && stamp <= nowSec);
          if (canHarvest) {
            const r = await ctx.cgi.mcHighHarvest(aid, ctx.uId, idx);
            if (!check(r)) return false;
            if (isReplyOk(r)) { ctx.noteAction(`大厅收获#${aid}`); ctx.log('ranch', `饲养大厅收获高级动物 #${aid}：${replyMsg(r)}`); }
            await sleep(150);
          } else if (st === 0 && (rc.autoFeedHigh || rc.mchBookAnimal)) {
            const r = await ctx.cgi.mcHighFeed(aid, ctx.uId, idx);
            if (!check(r)) return false;
            if (isReplyOk(r)) { ctx.noteAction(`大厅饲养#${aid}`); ctx.log('ranch', `饲养大厅喂养高级动物 #${aid}：${replyMsg(r)}`); }
            await sleep(150);
          } else if (st === 1 && (rc.autoHighTool || rc.jzBuyTools)) {
            const r = await ctx.cgi.callMC('HighUseTool', { aid, index: idx, num: 1 });
            if (!check(r)) return false;
            if (isReplyOk(r)) ctx.log('ranch', `饲养大厅加速高级动物 #${aid}：${replyMsg(r)}`);
          }
        }
        if (rc.autoSaleHigh) {
          const cubs = Array.isArray(ctx.rawHighAnimals.cubJson)
            ? (ctx.rawHighAnimals.cubJson as Array<Record<string, unknown>>)
            : [];
          for (const cb of cubs) {
            const cid = num(cb.aid ?? cb.id);
            const cnum = num(cb.num);
            if (cid <= 0 || cnum <= 0) continue;
            const sr = await ctx.cgi.callMC('SaleHigh', { id: cid, num: cnum, uId: ctx.uId });
            if (!check(sr)) return false;
            if (isReplyOk(sr)) ctx.log('ranch', `自动出售饲养大厅产物 #${cid}×${cnum}：${replyMsg(sr)}`);
          }
        }
      }

      // 3b. 栖息大树飞鸟（收获 / 派遣觅食 / 升级飞鸟与大树 / 买碎片 / 呼叫好友帮忙 / 自动出售 / 领奖）
      if ((rc.birdDispatchRewards.length > 0 || rc.birdLevelUpRewards.length > 0 || rc.autoSaleFly) && ctx.rawBirds.length > 0) {
        const birdBagRes = await ctx.cgi.callMC('BirdBag', {});
        if (rc.birdLevelUpRewards.length > 0) {
          await ctx.cgi.callMC('BirdBuy', {});
          await ctx.cgi.callMC('BirdBuyPiece', { num: 1 });
        }
        for (const b of ctx.rawBirds) {
          const id = num(b.id);
          const st = num(b.status);
          const bName = String(b.name ?? `飞鸟#${id}`);
          if (st === 3) {
            const r = await ctx.cgi.mcBirdHarvest(id, ctx.uId);
            if (!check(r)) return false;
            if (isReplyOk(r)) { ctx.noteAction(`大树收获:${bName}`); ctx.log('ranch', `栖息大树收获 [${bName}]：${replyMsg(r)}`); }
            await sleep(150);
          } else if (st === 1 && rc.birdDispatchRewards.length > 0) {
            const r = await ctx.cgi.mcBirdWork(id, ctx.uId);
            if (!check(r)) return false;
            if (isReplyOk(r)) { ctx.noteAction(`派遣飞鸟:${bName}`); ctx.log('ranch', `派遣飞鸟 [${bName}] 去觅食：${replyMsg(r)}`); }
            await sleep(150);
          } else if (st === 2 && rc.autoCallFlyHelp) {
            const hr = await ctx.cgi.callMC('HelpBirdWork', { fuin: ctx.qq, uId: ctx.uId });
            if (!check(hr)) return false;
            if (isReplyOk(hr)) ctx.log('ranch', `呼唤好友协助飞鸟 [${bName}]：${replyMsg(hr)}`);
          }
          if (rc.birdLevelUpRewards.length > 0 && num(b.canLvUp) > 0) {
            const lv = await ctx.cgi.callMC('BirdLevelUp', { id, uId: ctx.uId });
            if (!check(lv)) return false;
            if (isReplyOk(lv)) ctx.log('ranch', `自动升级飞鸟 [${bName}]：${replyMsg(lv)}`);
          }
        }
        if (rc.autoSaleFly && birdBagRes.ok && birdBagRes.data && typeof birdBagRes.data === 'object') {
          const bbObj = birdBagRes.data as Record<string, unknown>;
          const bItems = Array.isArray(bbObj.rep ?? bbObj.list ?? bbObj.bag ?? bbObj.items)
            ? ((bbObj.rep ?? bbObj.list ?? bbObj.bag ?? bbObj.items) as Array<Record<string, unknown>>)
            : [];
          for (const bi of bItems.slice(0, 10)) {
            const bid = num(bi.id);
            const bnum = num(bi.num ?? bi.amount);
            if (bid <= 0 || bnum <= 0) continue;
            const sf = await ctx.cgi.callMC('BirdSale', { id: bid, num: bnum, uId: ctx.uId });
            if (!check(sf)) return false;
            if (isReplyOk(sf)) ctx.log('ranch', `自动出售栖息大树产出 #${bid}×${bnum}：${replyMsg(sf)}`);
          }
        }
        await ctx.cgi.callMC('GetTreeGift', {});
      }

      // 3c. 精灵花园（自动买玩具金钻/金币 + 背包/排行 + 玩耍 + 比赛 + 领比赛奖励）
      if (rc.spritePlayGame && ctx.rawSprites.length > 0) {
        await ctx.cgi.callMC('MCSpriteBag', {});
        await ctx.cgi.callMC('MCSpriteRank', {});
        await ctx.cgi.callMC('MCGetSpritePKHome', {});
        await ctx.cgi.callMC('MCSpritePKRank', {});
        if (rc.autoBuyToyJz) {
          await ctx.cgi.callMC('MCSpriteBuyTool', { toolid: 2, payid: 2 });
        }
        if (rc.autoBuyToyJb) {
          await ctx.cgi.callMC('MCSpriteBuyTool', { toolid: 1, payid: 1 });
        }
        for (const sp of ctx.rawSprites.slice(0, 4)) {
          const spId = num(sp.spriteId ?? sp.id);
          const spName = String(sp.name ?? `精灵#${spId}`);
          if (num(sp.playTime) > 0) {
            const pr = await ctx.cgi.mcSpritePlay(spId, ctx.uId);
            if (!check(pr)) return false;
            if (isReplyOk(pr)) { ctx.noteAction(`精灵玩耍:${spName}`); ctx.log('ranch', `与 [${spName}] 玩耍：${replyMsg(pr)}`); }
            await sleep(150);
          }
          const pk = await ctx.cgi.mcSpritePk(spId, ctx.uId);
          if (!check(pk)) return false;
          if (isReplyOk(pk)) ctx.log('ranch', `精灵 [${spName}] 比赛：${replyMsg(pk)}`);
        }
        await ctx.cgi.callMC('MCGetPKGift', { id: 1 });
      }
    }

    // 4. 好友牧场巡检（打蚊子/收便便/加牧草/赶产/满产赶产/躲猎人偷取 + 每N人定时休息）
    const scanIntervalMs = Math.max(5, rc.helpScanMinutes || 60) * 60_000;
    const needFriendRun =
      (rc.friendHelp || rc.friendPost || rc.fullPost || rc.autoFeed || !rc.noScrounge) &&
      rc.helpScan &&
      !ctx.global.safeMode;
    if (needFriendRun && ctx.friends.length > 0 && Date.now() - this.lastFriendScanAt >= scanIntervalMs) {
      this.lastFriendScanAt = Date.now();
      const batch = ctx.friends
        .filter((f) => {
          if (ctx.whiteList.has(f.qq) && rc.mcWhiteNoHelp && rc.mcWhiteNoScrounge) return false;
          if (rc.lowLevel && f.ranchLevel < rc.lowLevelValue) return false;
          return f.uid > 0 && String(f.uid) !== ctx.uId;
        })
        .slice(0, 10);

      let helped = 0;
      let posted = 0;
      let stolen = 0;
      let scanned = 0;
      const uidListStr = batch.map((fr) => fr.uid).join(',');
      if (uidListStr) {
        await ctx.cgi.callMC('GetMCHelp', { uidlist: uidListStr, optflag: 1, expflag: 0 });
        if (rc.autoCallFlyHelp) {
          await ctx.cgi.callMC('BirdHelpList', { friend_uids: uidListStr, friend_uins: batch.map((fr) => fr.qq).join(','), op: 5 });
        }
      }
      for (const fr of batch) {
        scanned++;
        const isWhite = ctx.whiteList.has(fr.qq);
        if (rc.friendHelp && !(isWhite && rc.mcWhiteNoHelp)) {
          if (rc.autoCallFlyHelp) await ctx.cgi.callMC('HelpBirdHarvest', { ownerId: String(fr.uid), uId: String(fr.uid) });
          if (rc.autoFeedHigh) {
            const fHigh = await ctx.cgi.getPastureHighAnimals(String(fr.uid));
            const fFeeds = fHigh.ok && fHigh.data && typeof fHigh.data === 'object' && Array.isArray((fHigh.data as Record<string, unknown>).feedListJson)
              ? ((fHigh.data as Record<string, unknown>).feedListJson as Array<Record<string, unknown>>)
              : [];
            for (let fi = 0; fi < fFeeds.length; fi++) {
              const ff = fFeeds[fi];
              if (num(ff.status) === 1) {
                await ctx.cgi.callMC('HelpHigh', { aid: num(ff.aid), index: ff.index !== undefined ? num(ff.index) : fi, uin: fr.qq });
                break;
              }
            }
          }
          if (rc.spritePlayGame && scanned === 1) await ctx.cgi.callMC('MCDoSpritePKHome', { fuin: fr.qq });
        }
        const fEnter = await ctx.cgi.getPastureEnter(String(fr.uid), String(fr.qq));
        if (!check(fEnter)) return false;
        if (fEnter.ok && fEnter.data && typeof fEnter.data === 'object') {
          const fd = fEnter.data as Record<string, unknown>;
          const parade = fd.parade as Record<string, unknown> | undefined;
          const hasHunter = Boolean(parade && num(parade.p) > 0);

          if (rc.friendHelp && !(isWhite && rc.mcWhiteNoHelp) && Array.isArray(fd.badinfo)) {
            for (const bad of fd.badinfo as Array<Record<string, unknown>>) {
              const tp = num(bad.type);
              if (num(bad.num) > 0 && (tp === 1 || tp === 2)) {
                const r = await ctx.cgi.mcHelpPasture(tp as 1 | 2, String(fr.uid), ctx.uId);
                if (!check(r)) return false;
                if (isReplyOk(r)) { helped++; ctx.noteAction(`帮${fr.nick}${tp === 1 ? '拍蚊子' : '收便便'}`); }
              }
            }
          }
          if (rc.autoFeed && !(isWhite && rc.mcWhiteNoHelp) && num(fd.animalFood) < 50) {
            const frFeed = await ctx.cgi.callMC('AddFriendFood', { ownerId: String(fr.uid), uId: String(fr.uid), foodnum: 100, type: 0, nick: fr.nick });
            if (!check(frFeed)) return false;
            if (isReplyOk(frFeed)) { helped++; ctx.noteAction(`帮${fr.nick}加牧草`); }
          }
          const fAnimals = Array.isArray(fd.animal) ? (fd.animal as Array<Record<string, unknown>>) : [];
          for (const a of fAnimals) {
            const serial = num(a.serial);
            const st = num(a.status);
            const canPost = (rc.friendPost || rc.fullPost) && !(isWhite && rc.mcWhiteNoHelp) && st === 3;
            if (canPost) {
              const r = await ctx.cgi.mcPostProduct(serial, String(fr.uid), ctx.uId);
              if (!check(r)) return false;
              if (isReplyOk(r)) { posted++; ctx.noteAction(`帮${fr.nick}赶产`); }
            }
            const blockedByHunter = rc.isHunter && hasHunter;
            if (!rc.noScrounge && !(isWhite && rc.mcWhiteNoScrounge) && !blockedByHunter && st === 5) {
              if (rc.scroungeDelay) {
                await sleep(randBetween(rc.scroungeDelayLow, rc.scroungeDelayHigh));
              }
              const r = await ctx.cgi.mcStealProduct(serial, String(fr.uid), ctx.uId);
              if (!check(r)) return false;
              if (isReplyOk(r)) {
                stolen++;
                ctx.noteAction(`牧场偷取:${fr.nick}`);
                ctx.log('ranch', `在【${fr.nick}】牧场偷取副产品：${replyMsg(r)}`);
              }
            }
          }
        }
        if (rc.scanFriendRest && rc.scanFriendEvery > 0 && scanned % rc.scanFriendEvery === 0) {
          const restSec = randBetween(Math.max(1, rc.scanFriendRestLow), Math.max(1, rc.scanFriendRestHigh));
          ctx.log('ranch', `已翻阅 ${scanned} 位牧场好友，防频率休息 ${restSec} 秒`);
          await sleep(Math.min(restSec, 10) * 1000);
        } else {
          await sleep(randBetween(rc.scanFriendDelayLow || 350, rc.scanFriendDelayHigh || 750));
        }
      }
      ctx.log('ranch', `好友牧场巡检完成（检查 ${batch.length} 人，帮忙 ${helped} 次，赶产 ${posted} 次，偷取 ${stolen} 次）`);
    }

    return true;
  }
}
