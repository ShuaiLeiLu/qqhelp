import { AsyncLocalStorage } from 'node:async_hooks';
import { AutomaticWorkSuspended } from '../../qq/cgi.js';
import { experienceInteger } from '../../workers/experience.js';
export const sharedFarmRequests = new AsyncLocalStorage();
/** The shared runners use the plugin's Number(value) rule inside its request scope. */
export function waitingForFarmScan(lastTime, now, value, fallback) {
    if (lastTime === undefined)
        return false;
    if (sharedFarmRequests.getStore())
        return !!lastTime && now - lastTime < (Number(value) || fallback) * 60;
    return now - lastTime < Math.max(1, experienceInteger(value) || fallback) * 60;
}
/** src/utils.jsc actpost. Account authorization, bans and cooldowns override the package retry loop. */
export async function retryFarmReply(request, delay, seconds, retries, requireRejectedWrite = false) {
    for (let i = 0;; i++) {
        const reply = await request();
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
            return reply;
        const data = reply.data;
        if (requireRejectedWrite) {
            const code = experienceInteger(data?.ecode);
            if (code === undefined || code === 0)
                return reply;
        }
        const retryStatus = [reply.httpStatus, data?.__status__].some(status => /^50\d$/.test(String(status)));
        if (!retryStatus && !/频繁|繁忙|异常/.test(String(data?.direction ?? ''))) {
            if (!i && seconds)
                await delay(seconds);
            return reply;
        }
        await delay(2 + i * 5);
        if (i >= retries)
            return { ...reply, ok: false, message: '重试次数已用尽', data: {} };
    }
}
/** Called by the four shared runners. Native entry points retain their own transport policy. */
export function farmPluginRequest(cgi, channel, path, params = {}, secondsOverride) {
    const ctx = sharedFarmRequests.getStore();
    if (!ctx)
        return cgi.callShark(channel, path, params);
    const retries = path === 'cgi_farm_getusercrop' || (ctx.module === 'sfm' && (path === 'query' || path === 'cgi_farm_seedhb')) ? 2
        : ctx.module === 'bee' && path === 'cgi_farm_index' ? 3 : 5;
    const seconds = secondsOverride ?? (ctx.module === 'fish' && !['cgi_farm_index', 'act_ios_dingdan'].includes(path) ? 1 : 0);
    return retryFarmReply(async () => {
        if (!ctx.active())
            throw new AutomaticWorkSuspended();
        return cgi.callShark(channel, path, params);
    }, ctx.delay, seconds, retries, ctx.module === 'sfm' && path === 'cgi_farm_essence' && ['harvest', 'plant', 'sale'].includes(String(params.act)));
}
