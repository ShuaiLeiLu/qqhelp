import { experienceInteger as integer } from '../experience.js';
import { LB_DATA } from './lingbao.js';
import { zxzRecord as record } from './magicPoolZxzCombat.js';
export const EMPTY_ZXZ_OUTFIT = { owner: '', until: 0, recover: false, onlyEquip: false, rows: [], touched: [] };
const empty = (length) => Array.from({ length }, () => 0);
const same = (left, right) => Boolean(left && left.length === right.length && left.every((id, slot) => id === right[slot]));
function readWorld(pool, gear, onlyEquip) {
    if (!Array.isArray(pool?.hero) || !pool.hero.length || !Array.isArray(gear?.equip)
        || (!onlyEquip && !Array.isArray(pool.lingbaos)))
        return;
    const heroes = new Map();
    for (const raw of pool.hero) {
        const hero = record(raw);
        const id = integer(hero.heroIndex);
        if (!id || id < 0 || heroes.has(id))
            return;
        heroes.set(id, hero);
    }
    const readItems = (items, artifact) => {
        const result = new Map();
        for (const raw of items) {
            const item = record(raw);
            const id = integer(artifact ? item.lingbaoIndex : item.equipIndex);
            const hero = integer(item.heroIndex);
            const type = integer(artifact ? item.lingbaoId : item.equipType);
            const slot = artifact ? LB_DATA[type ?? 0]?.place : type;
            if (!id || id < 0 || hero === undefined || hero < 0 || (hero > 0 && !heroes.has(hero)) || result.has(id))
                return;
            if (!slot || slot < 1 || slot > (artifact ? 12 : 4)) {
                if (hero === 0)
                    continue;
                return;
            }
            result.set(id, { id, hero, slot: slot - 1 });
        }
        return result;
    };
    const e = readItems(gear.equip, false);
    const l = readItems(Array.isArray(pool.lingbaos) ? pool.lingbaos : [], true);
    if (!e || (!onlyEquip && !l))
        return;
    return { heroes, e, l: l ?? new Map() };
}
function slots(items, hero, length) {
    const indexes = empty(length);
    for (const item of items.values()) {
        if (item.hero === hero)
            indexes[item.slot] = item.id;
    }
    return indexes;
}
export function printZxzTeamOutfit(pool, gear, heroes, onlyEquip) {
    const world = readWorld(pool, gear, onlyEquip);
    if (!world || heroes.some(hero => !world.heroes.has(hero)))
        return;
    const team = new Set(heroes);
    if (![...world.e.values()].some(item => team.has(item.hero))
        || (!onlyEquip && ![...world.l.values()].some(item => team.has(item.hero))))
        return;
    return heroes.map(hero => {
        const equipment = slots(world.e, hero, 4).join(',');
        return onlyEquip ? equipment : `${equipment};${slots(world.l, hero, 12).join(',')}`;
    }).join('|');
}
function readPlan(raw, team, onlyEquip) {
    const ids = Array.isArray(team) ? team.map(integer) : [];
    const members = (raw ?? '').split('|');
    if (!ids.length || ids.length !== members.length)
        return [];
    const parseSlots = (part, length) => {
        const values = part.split(',').map(item => item.trim() === '' ? 0 : (integer(item.trim()) ?? -1));
        if (values.length === length && values.every(value => value >= 0))
            return values;
    };
    const rows = [];
    for (const [index, member] of members.entries()) {
        const i = ids[index];
        const [equipment = '', artifacts = ''] = member.split(';');
        const e = parseSlots(equipment, 4);
        const l = onlyEquip ? empty(12) : parseSlots(artifacts, 12);
        if (!i || i < 0 || !e || !l)
            return [];
        rows.push({ i, e, l });
    }
    const equipmentIds = rows.flatMap(row => row.e.filter(Boolean));
    const artifactIds = rows.flatMap(row => row.l.filter(Boolean));
    if (new Set(equipmentIds).size !== equipmentIds.length || new Set(artifactIds).size !== artifactIds.length)
        return [];
    return rows;
}
/** Serialize the containing round with the account's other equipment changes. */
export function createZxzOutfits(ctx) {
    const { farm, request, active } = ctx;
    const state = ctx.journal.load();
    let journal = state.owner === ctx.owner ? state : EMPTY_ZXZ_OUTFIT;
    let plans = [];
    const save = (value) => {
        journal = value;
        ctx.journal.save(journal);
    };
    const reload = async (onlyEquip) => {
        const pool = (await request('magicquery', { act: 2010058 }))?.data;
        const gear = pool && (await request('magicquery', { act: 2010039 }))?.data;
        return readWorld(pool, gear, onlyEquip);
    };
    const preset = async (world, hero, id, wanted) => {
        const raw = world.heroes.get(hero)?.lingbaoPreset;
        const existing = Array.isArray(raw) ? raw.map(record).find(item => integer(item.presetId) === id)?.indexs : undefined;
        if (same(Array.isArray(existing) ? existing.map(item => integer(item) ?? -1) : undefined, wanted))
            return true;
        return Boolean((await request('magicexchange?act=2010105', {
            presetid: id, presetname: `方案${id}`, lingbaoindexs: wanted.join(','), heroIndex: hero,
        }, `保存守卫 ${hero} 的灵宝方案 ${id}`))?.data);
    };
    const changeGear = async (item, hero, op) => {
        const reply = await request('magicexchange', {
            act: 2010040, type: item.slot + 1, op, equipindex: item.id, heroindex: hero,
        }, op === 1 ? `卸下守卫 ${hero} 的装备 ${item.id}` : `守卫 ${hero} 穿戴装备 ${item.id}`);
        if (!reply?.data)
            return false;
        item.hero = op === 1 ? 0 : hero;
        return true;
    };
    const artifact = async (item, hero) => {
        const fields = hero
            ? { act: 2010092, index: item.id, heroindex: hero } : { act: 2010093, index: item.id };
        if (!(await request('magicexchange', fields, `调整守卫灵宝 ${item.id}`))?.data)
            return false;
        item.hero = hero;
        return true;
    };
    const apply = async (rows, mode) => {
        const onlyEquip = journal.onlyEquip;
        let world = await reload(onlyEquip);
        if (!world)
            return false;
        const equipment = world.e;
        const artifacts = world.l;
        if (rows.some(row => !world?.heroes.has(row.i) || row.e.some((id, slot) => id && equipment.get(id)?.slot !== slot)
            || (!onlyEquip && row.l.some((id, slot) => id && artifacts.get(id)?.slot !== slot))))
            return false;
        const matches = (current) => rows.every(row => {
            if (!current.heroes.has(row.i))
                return false;
            const equipment = slots(current.e, row.i, 4);
            return row.e.every((id, slot) => (!id && mode === 2) || equipment[slot] === id)
                && (onlyEquip || same(slots(current.l, row.i, 12), row.l));
        });
        if (matches(world))
            return 'same';
        const touched = new Set(journal.touched);
        for (const row of rows) {
            if (!world.heroes.has(row.i))
                return false;
            touched.add(row.i);
            for (const id of row.e) {
                const item = world.e.get(id);
                if (item?.hero)
                    touched.add(item.hero);
            }
            if (!onlyEquip)
                for (const id of row.l) {
                    const item = world.l.get(id);
                    if (item?.hero)
                        touched.add(item.hero);
                }
        }
        if ([...touched].some(hero => !journal.rows.some(row => row.i === hero)))
            return false;
        save({ ...journal, touched: [...touched], recover: true });
        for (const row of rows) {
            if (!active())
                return false;
            for (const [slot, id] of row.e.entries()) {
                if (!id && mode === 2)
                    continue;
                const current = [...world.e.values()].find(item => item.hero === row.i && item.slot === slot);
                if (current?.id === id)
                    continue;
                const desired = world.e.get(id);
                if (id && (!desired || desired.slot !== slot))
                    return false;
                if (current && !await changeGear(current, row.i, 1))
                    return false;
                if (desired?.hero && !await changeGear(desired, desired.hero, 1))
                    return false;
                if (desired && !await changeGear(desired, row.i, 2))
                    return false;
            }
            if (onlyEquip || same(slots(world.l, row.i, 12), row.l))
                continue;
            if (!await preset(world, row.i, mode, row.l))
                return false;
            await request(`magicexchange?act=2010106&presetid=${mode}&cmd=1&heroIndex=${row.i}`, {}, `切换守卫 ${row.i} 的灵宝方案 ${mode}`);
            if (!active())
                return false;
            world = await reload(false);
            if (!world)
                return false;
            for (const [slot, id] of row.l.entries()) {
                const current = [...world.l.values()].find(item => item.hero === row.i && item.slot === slot);
                if (current?.id === id)
                    continue;
                const desired = world.l.get(id);
                if (id && (!desired || desired.slot !== slot))
                    return false;
                if (current && !await artifact(current, 0))
                    return false;
                if (desired?.hero && !await artifact(desired, 0))
                    return false;
                if (desired && !await artifact(desired, row.i))
                    return false;
            }
        }
        const verified = await reload(onlyEquip);
        if (!verified || !matches(verified))
            return false;
        save({ ...journal, recover: false });
        return 'changed';
    };
    return {
        async prepare(user, pool, gear, teamCount) {
            const saved = ctx.loadout;
            if (!farm.mpZxzOutfitEnable || saved?.owner !== ctx.owner || !saved.rows.length)
                return false;
            const onlyEquip = journal.rows.length > 0 ? journal.onlyEquip : farm.mpZxzOnlyEquip;
            const world = readWorld(pool, gear, onlyEquip);
            if (!world)
                return false;
            const configured = [farm.mpZxzOutfit1, farm.mpZxzOutfit2, farm.mpZxzOutfit3];
            plans = Array.from({ length: teamCount }, (_, index) => readPlan(configured[index], record(user[`teamData_${index + 1}`]).heroList, onlyEquip));
            if (plans.some(plan => !plan.length || plan.some(row => !world.heroes.has(row.i)
                || row.e.some((id, slot) => id && world.e.get(id)?.slot !== slot)
                || row.l.some((id, slot) => id && world.l.get(id)?.slot !== slot))))
                return false;
            if (onlyEquip)
                return true;
            const original = journal.rows.length ? journal.rows : saved.rows;
            for (const row of original) {
                if (world.heroes.has(row.i) && !await preset(world, row.i, 1, row.l.map(id => world.l.has(id) ? id : 0)))
                    return false;
            }
            for (const row of plans.flat()) {
                if (!await preset(world, row.i, 2, row.l) || !await preset(world, row.i, 3, empty(12)))
                    return false;
            }
            return true;
        },
        async start(pool, gear) {
            if (journal.rows.length)
                return true;
            const original = ctx.loadout?.rows ?? [];
            const onlyEquip = farm.mpZxzOnlyEquip;
            const world = readWorld(pool, gear, onlyEquip);
            if (!world)
                return false;
            const byHero = new Map(original.map(row => [row.i, row]));
            const rows = [...world.heroes.keys()].map(i => byHero.get(i) ?? { i, e: slots(world.e, i, 4), l: slots(world.l, i, 12) });
            save({ owner: ctx.owner, until: ctx.until, onlyEquip, rows, recover: false, touched: [] });
            return true;
        },
        battle: (team) => apply(plans[team], 2),
        undress: (team) => apply(plans[team].map(row => ({ i: row.i, e: empty(4), l: empty(12) })), 3),
        interrupt() {
            if (journal.touched.length && !journal.recover)
                save({ ...journal, recover: true });
        },
        async restore() {
            if (!journal.rows.length)
                return true;
            const rows = journal.rows.filter(row => journal.touched.includes(row.i));
            if (rows.length && !await apply(rows, 1))
                return false;
            save(EMPTY_ZXZ_OUTFIT);
            return true;
        },
    };
}
