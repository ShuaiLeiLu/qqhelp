import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseCrops } from '../src/qq/gamedata.ts';
import { ordinaryCropMaturesAt, readFarmWithOutput } from '../src/workers/modules/farmOutput.ts';

const base = { matureSeconds: 8_641, seedLand: 0 };
const crop = (id) => id === 40 ? base : undefined;
const actor = '90000000000000001';
const friend = '90000000000000002';
const now = 1_800_000_000;
const home = (farmlandStatus, userId = actor) => ({ ok: true, data: { farmlandStatus, user: { uId: userId } } });
const overdue = { a: 40, b: 5, q: now - base.matureSeconds - 1 };

test('成熟秒数取 cropGrow 的第 5 项，保留 CDATA 内的原始地型', () => {
  const xml = (filename) => readFileSync(new URL(`../../../xml/${filename}`, import.meta.url), 'utf8');
  const parsed = parseCrops(xml('crop.xml'), xml('NCdata_zh_CN.xml'));
  assert.equal(parsed.find(({ id }) => id === 40).matureSeconds, 28_800);
  assert.equal(parsed.find(({ id }) => id === 5999).matureSeconds, 122_400);
  assert.equal(parsed.find(({ id }) => id === 5999).seedLand, 6);
  assert.deepEqual(parsed.find(({ id }) => id === 5999).growthStageSeconds, [21_600, 43_200, 64_800, 93_600, 122_400, 2_000_000_000]);
  const unusual = parseCrops('<crop id="9012"/><![CDATA[{"crops":[{"id":9012,"cropGrow":"0,10,20,30,40,100"}]}]]>');
  assert.equal(unusual[0].matureSeconds, 40);
  assert.deepEqual(unusual[0].growthStageSeconds, [0, 10, 20, 30, 40, 100]);
});

test('按 bitmap2 比较原版种子地型，扣减后的时长向下取整到 600 秒', () => {
  const maturity = (bitmap2, seedLand = 0) => ordinaryCropMaturesAt({ q: '1000', bitmap2, bitmap: 32 }, { ...base, seedLand });
  assert.equal(maturity(0), 9_641);
  assert.equal(maturity(2), 7_600);
  assert.equal(maturity(4), 7_600);
  assert.equal(maturity(8), 7_000);
  assert.equal(maturity(16), 7_000);
  assert.equal(maturity(32), 7_000);
  assert.equal(maturity(32, 6), 9_641);
  assert.equal(maturity(16, 4), 7_000);
  assert.equal(maturity(4, 3), 9_641);
  assert.equal(maturity(3), 9_641);
  assert.equal(ordinaryCropMaturesAt({ q: '-1', bitmap2: 4 }, base), undefined);
});

test('只更新越过成熟点的普通地，位置按原始下标，并在确认后回读一次', async () => {
  const lands = [
    null,
    { ...overdue, b: 6 },
    { ...overdue, b: 7 },
    { ...overdue, q: now - base.matureSeconds },
    { ...overdue, a: 9999 },
    { ...overdue, landid: 99 },
    { ...overdue, q: now - 6_601, bitmap2: 2 },
    { ...overdue, q: 0 },
    { ...overdue, b: -1 },
  ];
  const before = home(lands);
  before.data.newland = [overdue];
  const after = home(lands.map((land, place) => place === 5 || place === 6 ? { ...land, b: 6 } : land));
  const inputs = [];
  let reads = 0;
  const cgi = new CgiClient({
    now: () => now * 1000,
    gtk: () => '',
    fetch: async (url, init) => {
      inputs.push({ action: new URL(url).searchParams.get('act'), form: new URLSearchParams(init.body) });
      return { ok: true, status: 200, text: async () => '{"ecode":0}' };
    },
  });
  const result = await readFarmWithOutput(cgi, async () => reads++ ? after : before, { actor, crop, nowSec: () => now });
  assert.equal(result, after);
  assert.equal(reads, 2);
  assert.deepEqual(inputs.map(({ action, form }) => [action, form.get('place'), form.get('uIdx'), form.get('ownerId')]), [
    ['getOutput', '5', actor, actor],
    ['getOutput', '6', actor, actor],
    ['getOutput', '8', actor, actor],
  ]);
});

test('好友访问使用自己的 uIdx 和好友 ownerId，授权失效时终止剩余写入', async () => {
  const inputs = [];
  const expired = { ok: false, authExpired: true, message: '授权失效' };
  const cgi = { async callNCOnce(...args) { inputs.push(args); return expired; } };
  let reads = 0;
  const read = async () => { reads++; return home([overdue, overdue], friend); };
  const context = { actor, owner: friend, crop, nowSec: () => now };
  assert.equal(await readFarmWithOutput(cgi, read, context), expired);
  assert.equal(reads, 1);
  assert.deepEqual(inputs, [['SetOutPut', { place: 0, uIdx: actor, ownerId: friend }]]);
  assert.ok((await readFarmWithOutput(cgi, read, { ...context, owner: actor })).ok);
  assert.equal(inputs.length, 1, '服务响应目标不符时不修改该农场');
});

test('失败的确认读取保留先前快照，冷却时不继续请求其他地块', async () => {
  const initial = home([overdue, overdue]);
  const context = { actor, crop, nowSec: () => now };
  let calls = 0;
  let reads = 0;
  const cgi = { async callNCOnce() { calls++; return { ok: false, freqCooldownUntil: now * 1000 + 180_000 }; } };
  assert.equal(await readFarmWithOutput(cgi, async () => { reads++; return initial; }, context), initial);
  assert.equal(calls, 1);
  assert.equal(reads, 1);

  const cgi2 = { async callNCOnce() { return { ok: true }; } };
  assert.equal(await readFarmWithOutput(cgi2, async () => reads++ === 1 ? initial : { ok: false }, context), initial);
  assert.equal(reads, 3);
});

test('VIP 地只在自己的有效会员状态下扫描所有地块，任一到期只发一笔产量请求', async () => {
  const vip = { cropId: 40, cropStatus: 5, level: 2, plantTime: now - 6_600 };
  const younger = { ...vip, level: 1 };
  const fixture = (newland, last, uid = actor) => ({
    ok: true,
    data: { user: { uId: uid, last_t: last }, newland, farmlandStatus: [] },
  });
  const input = [];
  const cgi = { async callNCOnce(...args) { input.push(args); return { ok: true }; } };
  const context = { actor, crop, nowSec: () => now };
  await readFarmWithOutput(cgi, async () => fixture([vip], now), context);
  await readFarmWithOutput(cgi, async () => fixture([vip], now + 1, friend), { ...context, owner: friend });
  await readFarmWithOutput(cgi, async () => fixture([younger], now + 1), context);
  await readFarmWithOutput(cgi, async () => fixture([{ ...vip, cropStatus: 6 }], now + 1), context);
  assert.deepEqual(input, []);
  await readFarmWithOutput(cgi, async () => fixture([younger, { ...vip, cropStatus: -1 }, { ...vip, cropStatus: -1 }], now + 1), context);
  assert.deepEqual(input, [['SetVIPOutPut', {}]]);
});
