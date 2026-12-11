import { isRetryableError } from '../../qq/cgi.js';
import { desktopEcode, experienceInteger as integer, experienceReply } from '../experience.js';
/** 0x72abf4–0x72acb3 checks the four desktop switches against planted crops. */
export function magicPoolGreenTargets(fields, options, now) {
    const eligible = new Set();
    if (options.mpSpGreenExp)
        eligible.add(7);
    if (options.mpSpGreenHp)
        eligible.add(8);
    if (options.mpSpGreenXl)
        eligible.add(11);
    if (options.mpSpGreenXuanYuan) {
        eligible.add(15);
        eligible.add(16);
    }
    return fields.filter((field) => field.matureAt >= now && eligible.has(field.cropId));
}
/** 0x7300f8 updates its inventory from the write response before trying the next plot. */
export async function applyDesktopMagicGreen(ctx) {
    let stock = ctx.stock | 0;
    let needsHome = false;
    for (const field of ctx.targets) {
        if (stock <= 0 || !ctx.active())
            break;
        const last = ctx.attempts.get(field.landId);
        if (last?.cropId === field.cropId && last.plantTime === field.plantTime)
            continue;
        const response = await ctx.cgi.callNCOnce('NCMPUseTool', {
            landid: field.landId, type: 2, landtype: field.landId > 18 ? 2 : 1,
        });
        needsHome = true;
        if (response.authExpired || response.banUntil || response.freqCooldownUntil)
            return { needsHome, stopped: response };
        const data = experienceReply(response);
        const code = desktopEcode(response);
        const retryable = isRetryableError(response.data);
        if (!retryable && code !== undefined && code !== '0')
            continue;
        ctx.attempts.set(field.landId, field);
        const raw = data?.vt2537;
        const remaining = integer(raw ?? 0);
        if (retryable || !data || code !== '0' || remaining === undefined)
            return { needsHome, stopped: response };
        const used = BigInt(stock) - BigInt(remaining);
        stock = remaining | 0;
        ctx.onUse(field, stock, `在魔法池对第 [${field.landId}] 块土地使用 神奇绿液-${used} 剩余神奇绿液：${raw ?? ''}`);
    }
    return { needsHome };
}
