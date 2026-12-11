import { setImmediate as yieldToEventLoop } from 'node:timers/promises';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchTextIsZero } from './ranchInventoryFields.js';
const farmBags = [[245, '铜福袋'], [246, '银福袋'], [247, '金福袋']];
const ranchBags = [[0, '简单福袋'], [1, '一般福袋'], [2, '挑战福袋'], [3, '随机福袋']];
function farmRewards(data, fishName) {
    if (!Array.isArray(data.list))
        return;
    const fragments = data.list.flatMap((item) => {
        if (integer(item?.type) !== 89)
            return [];
        const id = integer(item?.id);
        const amount = integer(item?.num);
        const name = id === undefined ? undefined : fishName(id);
        return name && amount !== undefined ? [`[碎片]${name}×${amount}`] : [];
    });
    return fragments.length ? fragments.join(' ') : undefined;
}
/** 0x724ce8 / 0x6b80e0 open each kind to exhaustion before trying the next. */
export async function openDesktopLuckyBags(domain, context) {
    const { cgi, active, check, note, fishName, animalName } = context;
    const farm = domain === 'farm';
    for (const [kind, name] of farm ? farmBags : ranchBags) {
        while (active()) {
            const reply = await (farm ? cgi.callNCOnce('NCFullBag', { id: kind }) : cgi.callMCOnce('MCFullBag', { type: kind }));
            if (!check(reply))
                return false;
            const data = reply.data;
            if (!reply.ok || !data || !(farm ? data.ecode === 0 || data.ecode === '0' : ranchTextIsZero(data.ecode)))
                break;
            const reward = farm ? farmRewards(data, fishName) : animalName(ranchInventoryInt32(data.id));
            if (farm)
                note(`打开${name}`, reward ? `获得 ${reward}` : undefined);
            else
                note(`打开${name}`, undefined, reward ? `打开${name}  获得 ${reward}` : `打开 ${name} 成功`);
            // The desktop task runs on a separate worker. Let the other jobs and stop controls run even with synchronous replies.
            await yieldToEventLoop();
        }
    }
    return true;
}
