import { httpReq } from '../httpx.js';
import { activityCache } from './activityCache.js';
import { TOMATO_PLUGIN } from './tomatoRoster.js';
const origin = 'https://qqnc.qq.com';
const pause = () => new Promise(resolve => setTimeout(resolve, 2000));
async function readPage(url) {
    const reply = await httpReq(url, { httpsOnly: true, allowedHosts: ['qqnc.qq.com'] });
    const charset = /charset=["']?([\w-]+)/i.exec(reply.headers.get('content-type') ?? '')?.[1]
        ?? /charset=["']?([\w-]+)/i.exec(reply.body.subarray(0, 2048).toString('latin1'))?.[1] ?? 'utf-8';
    return { status: reply.status, data: new TextDecoder(charset).decode(reply.body) };
}
export class SharkWeeklyCommand {
    get;
    constructor(get = readPage) {
        this.get = get;
    }
    async run(ctx, plugin = TOMATO_PLUGIN) {
        const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
        const cache = activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, clock);
        const done = { status: 'online', actions: 0 };
        const failed = { status: 'error', actions: 0 };
        if (cache.get('week_command_used_today'))
            return done;
        await pause();
        const list = await this.get(origin);
        if (list.status !== 200)
            return failed;
        const links = list.data.matchAll(/href="(\/webplat\/info\/news_version3\/.*?)"/g);
        for (const [, path] of links) {
            await pause();
            const page = await this.get(origin + path);
            const match = /本周.*：(.*?)<\//.exec(page.data) ?? /本周.*:(.*?)<\//.exec(page.data);
            if (!match)
                continue;
            const key = match[1].replace(/<[^>]*?>/g, '').replace(/\s*/g, '');
            if (cache.get('week_command_last_used') === key) {
                cache.set('week_command_used_today', 1, 'tomorrow');
                return done;
            }
            await pause();
            const reply = await ctx.cgi.callShark('nc', 'cgi_multipkg', { act: 'ex', key });
            if (reply.authExpired)
                return { ...failed, authExpired: true };
            if (reply.banUntil || reply.freqCooldownUntil)
                return { ...failed, cooldown: true };
            const data = reply.data;
            const already = data?.direction?.includes('已经领取') ?? false;
            const success = data?.ecode === 0 || data?.ecode === '0';
            if (!success && !already)
                return data?.direction?.includes('已达上限') ? done : failed;
            cache.set('week_command_last_used', key, 'next_tuesday', success ? 0 : 13 * 3600);
            cache.set('week_command_used_today', 1, 'tomorrow');
            return success ? { status: 'claimed', actions: 1 } : done;
        }
        return done;
    }
}
