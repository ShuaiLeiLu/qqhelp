import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { withMusselWork } from './mussel.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

function pairResult(reply: CgiReply) {
  const data = reply.data as Record<string, unknown> | null;
  if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !data || typeof data !== 'object') return;
  return reply.ok && ranchTextIsZero(data.ecode);
}

interface DesktopFishPairRound {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  fish: readonly Record<string, unknown>[];
  rare: (fid: number) => boolean | undefined;
  fishName?: (fid: number) => string | undefined;
  now: () => number;
  random: () => number;
  active?: () => boolean;
  onAction: (label: string) => void;
}

export function fishRewardItems(reply: CgiReply, fishName?: (id: number) => string | undefined, foodName?: (id: number) => string | undefined) {
  const rewards = (reply.data as Record<string, unknown>).pkg;
  const items: string[] = [];
  if (Array.isArray(rewards)) {
    for (const row of rewards) {
      const amount = ranchRosterName(row?.num);
      switch (ranchInventoryInt32(row?.type)) {
        case 6: items.push(`金币+${amount}`); break;
        case 30: items.push(`经验+${amount}`); break;
        case 39: items.push(`点券+${amount}`); break;
        case 24: {
          const name = foodName?.(ranchInventoryInt32(row.id));
          if (name) items.push(`${name}×${amount}`);
          break;
        }
        case 89: {
          const name = fishName?.(ranchInventoryInt32(row.id));
          if (name) items.push(`[碎片]${name}×${amount}`);
          break;
        }
      }
    }
  }
  return items.join(' ');
}

function pairRewardLog(reply: CgiReply, sex: string, fishName: DesktopFishPairRound['fishName']) {
  const items = fishRewardItems(reply, fishName);
  return items ? `${sex}配对成功  获得 ${items}` : `${sex}配对成功并获得奖励`;
}

/** 0x702f9f → 0x718d50 under MustDouble. */
export function runDesktopFishPair(input: DesktopFishPairRound) {
  const { cgi, onAction, active = () => true } = input;
  return withMusselWork(cgi, async () => {
    const moved = new Set<number>();
    let refreshPond = false;
    if (!active()) return { moved, refreshPond };
    const home = await cgi.callNCOnce('NCFishPDHome', {});
    if (!active()) return { moved, refreshPond };
    if (!pairResult(home)) return { moved, refreshPond, stopped: home };
    const data = home.data as Record<string, unknown>;

    const candidates = input.fish.flatMap((row) => {
      const slot = integer(row.i);
      const fid = integer(row.fid);
      const sex = integer(row.sex);
      if (slot === undefined || slot < 0 || fid === undefined || fid <= 0 || (sex !== 1 && sex !== 2)) return [];
      return [{ slot, fid, sex, rare: input.rare(fid) === true }];
    }).sort((a, b) => Number(b.rare) - Number(a.rare));

    if (Array.isArray(data.list) && ranchInventoryInt64(data.male_stamp) <= BigInt(Math.floor(input.now()))) {
      const male = candidates.find((fish) => fish.sex === 1);
      const newMale = data.list.length === 0 ? male : undefined;
      let ready = true;
      if (newMale) {
        const put = await cgi.callNCOnce('NCFishPutIn', { type: 1, index: newMale.slot });
        if (!active()) return { moved, refreshPond };
        const result = pairResult(put);
        if (result === undefined) return { moved, refreshPond, stopped: put };
        ready = result;
        if (ready) {
          moved.add(newMale.slot);
          onAction(`开始配对 ${input.fishName?.(newMale.fid) ?? newMale.fid}(公鱼)`);
        }
      }
      if (ready && Array.isArray(data.pair_list)) {
        const choices = data.pair_list;
        if (choices.length) {
          const selected = choices[Math.floor(input.random() * choices.length)];
          if (selected !== undefined) {
            const id = ranchInventoryInt32(selected?.id);
            const paired = await cgi.callNCOnce('NCFishGet', { id });
            if (!active()) return { moved, refreshPond };
            const result = pairResult(paired);
            if (result === undefined) return { moved, refreshPond, stopped: paired };
            if (result) {
              // 0x71902c records success only on the path that put a new male into the pairing slot.
              refreshPond = Boolean(newMale);
              onAction(pairRewardLog(paired, '公鱼', input.fishName));
            }
          }
        }
      }
    }

    const slots = Array.isArray(data.fish_pair) ? data.fish_pair : [];
    for (const [index, row] of slots.entries()) {
      const box = index + 1;
      const stamp = ranchInventoryInt64(data[index === 0 ? 'fmale_stamp' : `fmale_stamp${box}`]);
      if (stamp > BigInt(Math.floor(input.now()))) continue;
      if (ranchInventoryInt64(row?.id) === 0n) {
        const female = candidates.find((fish) => fish.sex === 2);
        if (!female) continue;
        const put = await cgi.callNCOnce('NCFishPutIn', { type: 2, index: female.slot, box });
        if (!active()) return { moved, refreshPond };
        const result = pairResult(put);
        if (result === undefined) return { moved, refreshPond, stopped: put };
        if (!result) continue;
        moved.add(female.slot);
        refreshPond = true;
        onAction(`开始配对 ${input.fishName?.(female.fid) ?? female.fid}(母鱼)`);
      } else if (ranchTextIsZero(row?.stamp)) {
        const collected = await cgi.callNCOnce('NCFishGet', { type: 2, box });
        if (!active()) return { moved, refreshPond };
        const result = pairResult(collected);
        if (result === undefined) return { moved, refreshPond, stopped: collected };
        if (result) onAction(pairRewardLog(collected, '母鱼', input.fishName));
      }
    }
    return { moved, refreshPond };
  });
}
