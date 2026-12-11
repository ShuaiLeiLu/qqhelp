import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { readMagicRows } from './guardWash.js';

type Side = 'tower' | 'pool';
type Command = 'up' | 'down';

interface TowerRosterContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  towerHome: Record<string, unknown>;
  poolHome: Record<string, unknown>;
  mode: 'deploy' | 'restore';
  squad: string;
  active: () => boolean;
  onMove: (side: Side, command: Command, index: number) => void;
}

interface TowerRosterOutcome {
  towerHome: Record<string, unknown>;
  poolHome: Record<string, unknown>;
  stopped?: CgiReply;
}

function readRoster(value: unknown): number[] | undefined {
  if (!Array.isArray(value)) return;
  const slots = value.map(integer);
  if (slots.some((slot) => slot === undefined || slot < 0)) return;
  return slots as number[];
}

/** 0x7330ef and 0x73310d check the game clock's hour and minute before changing formation. */
export function magicTowerRestWindow(serverSeconds: number): boolean {
  const gameLocal = new Date((serverSeconds + 8 * 3600) * 1000);
  return [7, 13, 19].includes(gameLocal.getUTCHours()) && gameLocal.getUTCMinutes() >= 50;
}

/** 0x7359cc fills the permitted slots on entry and restores the pool on exit. */
export async function moveDesktopMagicTowerRoster(ctx: TowerRosterContext): Promise<TowerRosterOutcome> {
  const outcome: TowerRosterOutcome = { towerHome: ctx.towerHome, poolHome: ctx.poolHome };
  const tower = readRoster(ctx.towerHome.show);
  const pool = readRoster(ctx.poolHome.show);
  if (!tower || !pool || !ctx.active()) return outcome;
  const requested = Number.parseInt(ctx.squad, 10);
  const limit = requested > 0 && requested <= 4 ? Math.min(requested, tower.length) : tower.length;
  const deploying = ctx.mode === 'deploy';
  if (deploying ? !tower.slice(0, limit).includes(0) : !tower.some(Boolean) && !pool.includes(0)) return outcome;
  const team = new Set(readRoster(ctx.poolHome.teamshow));
  const reply = await ctx.cgi.callNC('NCMPHero', {});
  if (!ctx.active()) return outcome;
  const roster = experienceReply(reply);
  const rows = integer(roster?.ecode) === 0 ? readMagicRows(roster, 'hero') : null;
  if (!rows) return { ...outcome, stopped: reply };

  const heroes = rows.flatMap((row) => {
    const index = integer(row.heroIndex);
    const attack = integer(row.attack);
    const defend = integer(row.defend);
    const stamina = integer(row.leftPhysical);
    return index && index > 0 && attack !== undefined && defend !== undefined ? [{ index, attack, defend, stamina }] : [];
  });
  outcome.towerHome = { ...ctx.towerHome, show: tower };
  outcome.poolHome = { ...ctx.poolHome, show: pool };

  const move = async (side: Side, cmd: Command, index: number): Promise<boolean> => {
    if (!ctx.active()) return false;
    const action = side === 'tower' ? 'NCMPTowerUD' : 'NCMPUD';
    const response = await ctx.cgi.callNCOnce(action, { index, cmd });
    if (integer(experienceReply(response)?.ecode) !== 0 || response.banUntil || response.freqCooldownUntil) {
      outcome.stopped = response;
      return false;
    }
    const slots = side === 'tower' ? tower : pool;
    const position = slots.indexOf(cmd === 'up' ? 0 : index);
    if (position >= 0) slots[position] = cmd === 'up' ? index : 0;
    if (!ctx.active()) return false;
    ctx.onMove(side, cmd, index);
    return true;
  };

  if (deploying) {
    for (let slot = 0; slot < limit; slot++) {
      if (tower[slot]) continue;
      let index = 0;
      let bestDefense = 0;
      let bestAttack = 0;
      for (const hero of heroes) {
        if (team.has(hero.index) || tower.includes(hero.index) || (hero.stamina ?? 0) <= 0) continue;
        if (hero.defend > bestDefense || (hero.defend === bestDefense && hero.attack > bestAttack)) {
          index = hero.index;
          bestDefense = hero.defend;
          bestAttack = hero.attack;
        }
      }
      if (!index || (pool.includes(index) && !await move('pool', 'down', index)) || !await move('tower', 'up', index)) break;
    }
    return outcome;
  }

  for (const index of tower) {
    if (index && !await move('tower', 'down', index)) return outcome;
  }
  while (pool.includes(0)) {
    let index = 0;
    let comparison = 0;
    for (const hero of heroes) {
      if (team.has(hero.index) || pool.includes(hero.index) || hero.attack <= comparison) continue;
      index = hero.index;
      // 0x735990 compares attack and 0x7359b4 stores the chosen defender's defense.
      comparison = hero.defend;
    }
    if (!index || !await move('pool', 'up', index)) break;
  }
  return outcome;
}
