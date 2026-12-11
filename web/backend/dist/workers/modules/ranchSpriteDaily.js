import { ranchSpriteSuccess } from './ranchSpriteGarden.js';
/** 0x6bcad0 reads the already-claimed flag before 0x6bcca8 sends the draw. */
export async function claimFreeRanchSprite(ctx) {
    const home = await ctx.cgi.callMC('MCFreeSPHome');
    if (!ctx.check(home))
        return false;
    const body = ranchSpriteSuccess(home);
    if (!body || body.free)
        return true;
    const draw = await ctx.cgi.callMCOnce('MCFreeSPGet', { opt: 1 });
    if (!ctx.check(draw))
        return false;
    const claimed = ranchSpriteSuccess(draw);
    if (claimed) {
        const name = typeof claimed.s === 'string' ? claimed.s.replace(/<[^>]+>/g, '').trim() : '';
        ctx.record('领取牧场免费精灵', name ? `牧场免费领精灵：${name}` : '领取牧场免费精灵');
    }
    return true;
}
/** 0x6b7bd0 buys in currency order and refreshes the bag after both loops. */
export async function buyRanchSpriteToys(ctx, options) {
    for (const [payid, enabled, label, cost] of [[1, options.autoBuyToyJb, '金币', 50000], [2, options.autoBuyToyJz, '金钻', 50]]) {
        if (!enabled)
            continue;
        for (let attempt = 0; attempt < 4; attempt++) {
            const reply = await ctx.cgi.callMCOnce('MCSpriteBuyTool', { toolid: 400, payid });
            if (!ctx.check(reply))
                return false;
            if (!ranchSpriteSuccess(reply))
                break;
            ctx.record('购买精灵玩具', `购买精灵玩具（小）${label} -${cost}`);
        }
    }
    return ctx.check(await ctx.refreshStock());
}
