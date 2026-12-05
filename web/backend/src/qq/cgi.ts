/**
 * QQ 农场/牧场/鱼塘 CGI 客户端 —— 端点照抄原软件字符串（文档 §5.2 §5.3）。
 * farm.%s.qq.com/cgi-bin/cgi_farm_* · cgi_fish_* · mc.%s.qq.com/cgi-bin/cgi_buy_animal
 */
import { QqSession } from './session.js';

export interface CgiReply { ok: boolean; raw: string; data: unknown; message: string; }

export class CgiClient {
  constructor(private sess: QqSession, private zone = '') {}

  private async post(path: string, params: Record<string, string | number>): Promise<CgiReply> {
    const body = new URLSearchParams(
      Object.entries(params).map(([k, v]): [string, string] => [k, String(v)]),
    ).toString();
    const url = path.startsWith('http') ? path : `https://farm.${this.zone || 'qzone'}.qq.com/cgi-bin/${path}`;
    try {
      const res = await this.sess.fetch(url, {
        method: 'POST',
        headers: {
          'content-type': 'application/x-www-form-urlencoded',
          referer: 'https://qzone.qq.com/',
          'x-requested-with': 'XMLHttpRequest',
        },
        body,
      });
      const raw = await res.text();
      let data: unknown = null;
      try { data = JSON.parse(raw); } catch { data = raw; }
      const ok = res.ok && !/error|失败/i.test(typeof data === 'string' ? data : '');
      return { ok, raw, data, message: ok ? 'ok' : '发包错误' };
    } catch (e) {
      return { ok: false, raw: String(e), data: null, message: '无法连接服务器，请稍后再试' };
    }
  }

  // —— 农场（cgi_farm_*）——
  getUserSeed()      { return this.post('cgi_farm_getuserseed?mod=repertory&act=getUserSeed', {}); }
  buySeed(seed: number, num: number) { return this.post('cgi_farm_buyseed?mod=repertory&act=buySeed', { seedId: seed, num }); }
  seedList()         { return this.post('cgi_farm_seed_list', {}); }
  seedSell(seeds: Array<{ id: number; num: number }>) {
    return this.post('cgi_farm_seed_sell', { seed: seeds.map(s => `${s.id}:${s.num}`).join(',') });
  }
  getTools()         { return this.post('cgi_farm_gettools?mod=usertool&act=getTools', {}); }
  buyTools(item: string, num: number) { return this.post('cgi_farm_buy_tools', { item, num }); }
  buyItem(item: string, num: number)  { return this.post('cgi_farm_buyitem', { item, num }); }
  shop()             { return this.post('cgi_farm_shop?mod=item&act=shop', {}); }
  getUserItems()     { return this.post('cgi_farm_show_useritems?mod=item&act=getUserItems', {}); }
  getAllInfo()       { return this.post('cgi_farm_getallinfo?mod=chat&act=getAllInfo', {}); }
  getPackage()       { return this.post('cgi_farm_getpackage', {}); }
  setLock(kind: string, ids: number[]) { return this.post('cgi_farm_set_lock', { kind, ids: ids.join(',') }); }
  moneyCouponChange() { return this.post('cgi_farm_money_coupon_change', {}); }
  taskAccept(id: number) { return this.post('cgi_farm_task_accept?mod=task&act=accept', { taskId: id }); }
  taskUpdate(id: number) { return this.post('cgi_farm_task_update?mod=task&act=update', { taskId: id }); }
  upgrade(kind: string)  { return this.post(`cgi_farm_upgrade_${kind}`, {}); }   // black/gold_land/lan/zi/newblack
  reclaim()          { return this.post('cgi_farm_reclaim?mod=user&act=reclaim', {}); }
  reclaimPay()       { return this.post('cgi_farm_reclaimpay?mod=user&act=reclaimPay', {}); }

  // —— 鱼塘（cgi_fish_*）——
  fishUserRep()      { return this.post('cgi_fish_user_rep', {}); }
  fishBuy(id: number, num: number)   { return this.post('cgi_fish_buy', { fishId: id, num }); }
  fishSale(ids: number[])            { return this.post('cgi_fish_sale', { ids: ids.join(',') }); }
  fishUnlock(id: number)             { return this.post('cgi_fish_unlock', { fishId: id }); }
  fishRegister(id: number)           { return this.post('cgi_fish_register', { fishId: id }); }
  fishRepLock(id: number)            { return this.post('cgi_fish_rep_lock', { fishId: id }); }

  // —— 牧场（mc.*.qq.com）——
  async mc(path: string, params: Record<string, string | number> = {}): Promise<CgiReply> {
    const body = new URLSearchParams(
      Object.entries(params).map(([k, v]): [string, string] => [k, String(v)]),
    ).toString();
    const url = `https://mc.${this.zone || 'qzone'}.qq.com/cgi-bin/${path}`;
    try {
      const res = await this.sess.fetch(url, {
        method: 'POST',
        headers: { 'content-type': 'application/x-www-form-urlencoded', referer: 'https://qzone.qq.com/' },
        body,
      });
      const raw = await res.text();
      let data: unknown = null;
      try { data = JSON.parse(raw); } catch { data = raw; }
      return { ok: res.ok, raw, data, message: res.ok ? 'ok' : '牧场发包错误' };
    } catch (e) {
      return { ok: false, raw: String(e), data: null, message: '牧场发包错误' };
    }
  }
  buyAnimal(id: number, num: number) { return this.mc('cgi_buy_animal', { animalId: id, num }); }
}