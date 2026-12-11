import { experienceInteger as integer, experienceReply } from '../experience.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import { LB_DATA } from './lingbao.js';

export interface ZxzHeroEquipment {
  i: number;
  e: number[];
  l: number[];
}

export interface ZxzEquipmentCache {
  owner: string;
  rows: ZxzHeroEquipment[];
}

export const EMPTY_ZXZ_EQUIPMENT: ZxzEquipmentCache = { owner: '', rows: [] };

export interface ZxzEquipmentStore {
  load: () => ZxzEquipmentCache;
  save: (value: ZxzEquipmentCache) => void;
}

type ZxzContext = Pick<NativeModuleContext, 'cgi' | 'qq' | 'uId' | 'magicRewardsActive' | 'magicZxzEquipment'>;

export async function recordZxzEquipment(ctx: ZxzContext) {
  const active = () => ctx.magicRewardsActive?.() ?? true;
  let authExpired = false;
  const failed = () => ({ ok: false, authExpired, summary: '未能完整读取当前守卫及装备，保留上次记录' });
  const read = async (act: number) => {
    if (!active()) return;
    const reply = await ctx.cgi.callShark('nc', 'magicquery', { act });
    authExpired ||= Boolean(reply.authExpired);
    if (!active() || reply.banUntil || reply.freqCooldownUntil) return;
    const data = experienceReply(reply);
    if (integer(data?.ecode) === 0) return data;
  };
  if (!ctx.qq || !ctx.uId || !ctx.magicZxzEquipment) return failed();
  let pool = await read(2010058);
  if (!pool || !Array.isArray(pool.hero) || pool.hero.length === 0) return failed();
  const equipment = await read(2010039);
  if (!equipment || !Array.isArray(equipment.equip)) return failed();

  const knownHeroes = new Set(pool.hero.map(hero => integer(hero?.heroIndex)));
  if (equipment.equip.some(item => {
    const index = integer(item?.heroIndex);
    return index !== undefined && index > 0 && !knownHeroes.has(index);
  })) {
    pool = await read(2010058);
    if (!pool || !Array.isArray(pool.hero) || pool.hero.length === 0) return failed();
  }

  const heroes = new Map<number, ZxzHeroEquipment>();
  const sortedHeroes = pool.hero.map(hero => ({
    index: integer(hero?.heroIndex),
    power: ((integer(hero?.attack) ?? 0) + (integer(hero?.defend) ?? 0)) * 4 + (integer(hero?.physical) ?? 0),
  })).sort((a, b) => b.power - a.power);
  for (const { index } of sortedHeroes) {
    if (index === undefined || index <= 0 || heroes.has(index)) return failed();
    heroes.set(index, { i: index, e: new Array(4).fill(0), l: new Array(12).fill(0) });
  }
  for (const item of equipment.equip) {
    const heroIndex = integer(item?.heroIndex);
    if (heroIndex === 0) continue;
    const hero = heroIndex === undefined ? undefined : heroes.get(heroIndex);
    const index = integer(item?.equipIndex);
    const type = integer(item?.equipType);
    if (!hero || !index || index < 0 || !type || type < 1 || type > 4) return failed();
    hero.e[type - 1] = index;
  }
  for (const item of Array.isArray(pool.lingbaos) ? pool.lingbaos : []) {
    const type = integer(item?.lingbaoId);
    const slot = type === undefined ? undefined : LB_DATA[type]?.place;
    const heroIndex = integer(item?.heroIndex);
    if (!slot || heroIndex === 0) continue;
    const hero = heroIndex === undefined ? undefined : heroes.get(heroIndex);
    const index = integer(item?.lingbaoIndex);
    if (!hero || !index || index < 0) return failed();
    hero.l[slot - 1] = index;
  }
  const rows = [...heroes.values()].filter(row => row.e.some(Boolean) || row.l.some(Boolean));
  if (!active()) return failed();
  ctx.magicZxzEquipment.save({ owner: `${ctx.qq}/${ctx.uId}`, rows });
  const count = rows.reduce((sum, row) => sum + row.e.filter(Boolean).length, 0);
  return { ok: true, authExpired: false, summary: `已记录 ${rows.length} 名守卫和 ${count} 件装备` };
}

export function zxzProtectedEquipment(ctx: Pick<ZxzContext, 'magicZxzEquipment' | 'qq' | 'uId'>): number[] {
  const saved = ctx.magicZxzEquipment?.load();
  if (!saved || saved.owner !== `${ctx.qq}/${ctx.uId}`) return [];
  return saved.rows.flatMap(row => row.e.filter(index => index > 0));
}
