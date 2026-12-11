import tables from './tables.json' with { type: 'json' };
import fields from './fields.json' with { type: 'json' };

type TaskGroup = { desc: string; list: { index: number; limit: number }[] };
export interface FamilyActivities {
  available: { harvest: boolean; party: boolean; ventures: boolean };
  sgactTime: string;
  sgtaskconf: typeof tables.sgtaskconf;
  sgshopconf: typeof tables.sgshopconf;
  jllhconf: typeof tables.jllhconf;
  jlqyConfig: {
    acttime: string;
    goods: typeof tables.jlqyConfig.goods;
    reward: number[];
    task: { index: string[]; list: Record<string, TaskGroup> };
  };
  freeGift: boolean;
  giftTwoAt500: boolean;
}

export const bundledFamilyActivities: FamilyActivities = {
  available: { harvest: true, party: true, ventures: true },
  sgactTime: tables.sgactTime, sgtaskconf: tables.sgtaskconf, sgshopconf: tables.sgshopconf,
  jllhconf: tables.jllhconf, jlqyConfig: tables.jlqyConfig, freeGift: true, giftTwoAt500: true,
};

type Details = Record<string, { elements: { attributes: Record<string, string> }[] }>;
type HostRow = Record<string, any>;

export function familyActivities(details?: Details, records: HostRow[] = []): FamilyActivities | undefined {
  const find = (name: string) => records.find(row => row.activity_module === name);
  const harvestRow = find('MC_ShsgModule'), partyRow = find('MC_SpritelianhuanModule'), ventureRow = find('MC_SpriteVenturesModule');
  if (!details && !harvestRow && !partyRow && !ventureRow) return;
  const section = (name: string) => {
    const values = new Map(details?.[name]?.elements.map(({attributes}) => [attributes.name, attributes.value]));
    return (key: string) => values.get(key) ?? '';
  };
  const harvest = section('spritefengshouhaoli'), party = section('spritelianjuntiaozhan'), fallback = section('jinglingqiyu');
  const ventures = (key: string): string => ventureRow ? String(ventureRow.config?.[key]?.value ?? '') : fallback(key);
  let sgshopconf: FamilyActivities['sgshopconf'] = [];
  for (let i = 1; harvest('goods' + i); i++) {
    const pair = harvest('price' + i).split(',').map(Number);
    if (pair.length !== 2 || pair.some(v => !Number.isSafeInteger(v) || v < 0)) break;
    sgshopconf.push({ shopdesc: harvest('goods' + i).replaceAll('\\n', ','), price: pair[0], limit: pair[1] });
  }
  let sgtaskconf = harvest('limit').split(',').flatMap((n, i) => {
    const taskdesc = harvest('des' + (i + 1)), tasktype = tables.sgtaskconf[i]?.tasktype;
    return taskdesc && tasktype && /^\d+$/.test(n) ? [{ tasktype, taskdesc, tasklimit: Number(n) }] : [];
  });
  if (harvestRow) {
    sgshopconf = (harvestRow.shopData ?? []).map((r: HostRow) => ({shopdesc: String(r.tips ?? ''), price: Number(r.price), limit: Number(r.limit)}));
    sgtaskconf = (harvestRow.taskData ?? []).map((r: HostRow, i: number) => ({
      taskdesc: String(r.task), tasktype: tables.sgtaskconf[i]?.tasktype, tasklimit: Number(r.taskLimit),
    }));
  }
  const partyValue = (key: string): string => partyRow ? String(partyRow.config?.gift_info?.[key] ?? '') : party(key);
  const rows = (key: string) => ventures(key).split('|').filter(Boolean).map(x => x.split(','));
  const goods = rows('goods').filter(a => a.length >= 11).map(a => ({
    value: Number(a[0]), name: a[7] + 'x' + a[8], price: Number(a[3]), limit: Number(a[4]), type: Number(a[10]),
  })).filter(g => [g.value,g.price,g.limit,g.type].every(n => Number.isSafeInteger(n) && n >= 0));
  const task: FamilyActivities['jlqyConfig']['task'] = { index: [], list: Object.create(null) };
  for (const row of rows('task')) {
    const id = row.at(-1)!;
    if (!/^\d+$/.test(id) || !row[2]) continue;
    if (!task.list[id]) {
      task.index.push(id);
      task.list[id] = { desc: '▶' + row[2].replace(/\d+[百千万亿]?/, '多少'), list: [] };
    }
    task.list[id].list.push({index: Number(row[0]), limit: Number(row[1])});
  }
  const gifts = rows('gift');
  return {
    available: {
      harvest: Boolean(harvestRow || details?.spritefengshouhaoli),
      party: Boolean(partyRow || details?.spritelianjuntiaozhan),
      ventures: Boolean(ventureRow || details?.jinglingqiyu),
    },
    sgactTime: String(harvestRow?.time ?? harvest('time')), sgshopconf, sgtaskconf,
    jllhconf: { actTime: partyValue('activityTime'), task: partyValue('task').split(';').filter(Boolean), score: partyValue('score').split(';').filter(Boolean) },
    jlqyConfig: { acttime: String(ventureRow?.time ?? ventures('time')), task, goods, reward: ventures('rewardNum').split(',').filter(Boolean).map(Number) },
    freeGift: gifts.some(a => a[0] === '1' && a[2] === '1' && a[3] === '0'),
    giftTwoAt500: gifts.some(a => a[0] === '2' && a[2] === '3' && a[3] === '500'),
  };
}

export function familyFields(config?: FamilyActivities) {
  return fields.map(field => {
    const type = field.key === 'jlqy_qyexc' ? 1 : field.key === 'jlqy_hyexc' ? 2 : 0;
    if (!type) return field;
    const options = (config?.jlqyConfig.goods ?? []).filter(g => g.type === type).map(g => ({label: g.name, value: g.value}));
    return { ...field, options };
  });
}
