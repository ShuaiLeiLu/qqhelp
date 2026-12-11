import type { RanchOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { ranchRosterName } from './ranchInventoryFields.js';
import { ranchSpriteTextSuccess } from './ranchSpriteGarden.js';

interface RanchSpriteDailyContext {
  cgi: CgiClient;
  check: (reply: CgiReply) => boolean;
  record: (action: string, message: string) => void;
}

/** 0x6bcad0 reads the already-claimed flag before 0x6bcca8 sends the draw. */
export async function claimFreeRanchSprite(ctx: RanchSpriteDailyContext): Promise<boolean> {
  const home = await ctx.cgi.callMC('MCFreeSPHome');
  if (!ctx.check(home)) return false;
  const body = ranchSpriteTextSuccess(home);
  if (!body || body.free) return true;
  const draw = await ctx.cgi.callMC('MCFreeSPGet', { opt: 1 });
  if (!ctx.check(draw)) return false;
  const claimed = ranchSpriteTextSuccess(draw);
  if (claimed) ctx.record('领取牧场免费精灵', `牧场免费领精灵：${ranchRosterName(claimed.s)}`);
  return true;
}

/** 0x6b7bd0 buys in currency order and refreshes the bag after both loops. */
export async function buyRanchSpriteToys(ctx: RanchSpriteDailyContext & { refreshStock: () => Promise<CgiReply> },
  options: Pick<RanchOptions, 'autoBuyToyJb' | 'autoBuyToyJz'>): Promise<boolean> {
  for (const [payid, enabled, label, cost] of [[1, options.autoBuyToyJb, '金币', 50000], [2, options.autoBuyToyJz, '金钻', 50]] as const) {
    if (!enabled) continue;
    for (let attempt = 0; attempt < 4; attempt++) {
      const reply = await ctx.cgi.callMC('MCSpriteBuyTool', { toolid: 400, payid });
      if (!ctx.check(reply)) return false;
      if (!ranchSpriteTextSuccess(reply)) break;
      ctx.record('购买精灵玩具', `购买精灵玩具（小）${label} -${cost}`);
    }
  }
  return ctx.check(await ctx.refreshStock());
}
