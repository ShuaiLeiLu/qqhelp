import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';

const slotRequirements = new Map([[1, 10], [2, 25], [3, 40], [4, 60]]);

interface TowerHomeContext {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  readHome: () => Promise<CgiReply>;
  initialReply?: CgiReply;
  retreatFloor?: number;
  active: () => boolean;
  onPass?: () => void;
  onUnlock: (slots: number) => void;
  onRetreat: (layer: number, home: Record<string, unknown>) => Promise<CgiReply | undefined>;
}

interface TowerHomeOutcome {
  home?: Record<string, unknown>;
  stopped?: CgiReply;
}

/** 0x732d28 opens a qualifying slot before checking whether to retreat five floors. */
export async function prepareDesktopMagicTower(ctx: TowerHomeContext): Promise<TowerHomeOutcome> {
  let previous: { action: 'NCMPTowerUnlock' | 'NCMPTowerDown'; value: number } | undefined;
  let nextReply = ctx.initialReply;
  while (ctx.active()) {
    const reply = nextReply ?? await ctx.readHome();
    nextReply = undefined;
    if (!ctx.active()) return {};
    const home = experienceReply(reply);
    if (!home || integer(home.ecode) !== 0) return { stopped: reply };
    const slots = Array.isArray(home.show) ? home.show.length : undefined;
    const layer = integer(home.layer);
    if (previous?.action === 'NCMPTowerUnlock' && (slots === undefined || slots <= previous.value)) return {};
    if (previous?.action === 'NCMPTowerDown' && (layer === undefined || layer >= previous.value)) return {};

    const nextSlotFloor = slots === undefined ? undefined : slotRequirements.get(slots);
    const maxLayer = integer(home.maxTowerLayer);
    const unlock = nextSlotFloor !== undefined && maxLayer !== undefined && maxLayer >= nextSlotFloor;
    const retreat = ctx.retreatFloor !== undefined && layer !== undefined && layer >= 6 && layer >= ctx.retreatFloor;
    if (unlock && slots !== undefined) {
      previous = { action: 'NCMPTowerUnlock', value: slots };
    } else {
      ctx.onPass?.();
      if (!retreat || layer === undefined) return { home };
      previous = { action: 'NCMPTowerDown', value: layer };
    }

    const response = await ctx.cgi.callNCOnce(previous.action, {});
    if (!ctx.active()) return {};
    if (response.authExpired || response.banUntil || response.freqCooldownUntil) return { stopped: response };
    if (integer(experienceReply(response)?.ecode) === 0) {
      if (previous.action === 'NCMPTowerUnlock') {
        ctx.onUnlock(previous.value + 1);
      } else {
        const stopped = await ctx.onRetreat(previous.value, home);
        if (stopped?.authExpired || stopped?.banUntil || stopped?.freqCooldownUntil) return { stopped };
      }
    }
  }
  return {};
}
