import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseRanchGoldBookChapters } from '../src/qq/gamedata.ts';
import { runRanchGoldBook } from '../src/workers/modules/ranchGoldBook.ts';

const actor = '80000000000000001';
const qq = '920006';
const seconds = 1_800_000_000;
const housing = { type: '1', zj_index: '2', tj_index: '3' };
const ok = { ecode: 0 };
const agreed = { ...ok, green_mn: 30, blue_mn: 5, red_mn: 5, tj_pack_bits: [], tj_star_bits: [] };
const cub = (id) => ({ type: 9, tId: id, amount: 1 });
const route = (name) => new URL(MC_ACTIONS[name].url).pathname;
const chapter = (overrides = {}) => ({
  name: '章节', type: 1, volume: 2, chapter: 3,
  animals: Array.from({ length: 10 }, (_, index) => ({
    id: index + 101, level: index < 4 ? 4 : index < 7 ? 3 : index < 9 ? 2 : 1, green: 2, blue: 0, red: 0,
  })),
  ...overrides,
});

function fixture(overrides = {}) {
  const calls = [];
  const messages = [];
  let bagReads = 0;
  const cgi = new CgiClient({
    uId: actor, now: () => seconds * 1000, ranchNow: () => seconds * 1000, gtk: () => '', syncServerUnixSec() {},
    async fetch(url, init) {
      const request = new URL(url).pathname;
      const { farmTime, appid, uIdx, ...fields } = Object.fromEntries(new URLSearchParams(init.body));
      assert.deepEqual({ farmTime, appid, uIdx }, { farmTime: String(seconds), appid: '358', uIdx: actor });
      if (request === route('MCGetBag')) {
        calls.push({ action: 'bag' });
        return Response.json(overrides.bag?.(bagReads++) ?? []);
      }
      assert.equal(request, route('MCHBookHome'));
      const { act: action, ...payload } = fields;
      calls.push({ action, ...payload });
      return Response.json(overrides.reply?.(action, payload) ?? (action === 'index' ? agreed : ok));
    },
  });
  cgi.setPacing(false);
  const log = (action, message) => messages.push([action, message]);
  const ctx = {
    cgi, qq, chapters: [chapter()], activeAnimals: new Set(),
    progress: () => ({ lit: false, stars: 0 }),
    check: (reply) => !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil,
    record: log,
    ...overrides.ctx,
  };
  return { calls, messages, run: () => runRanchGoldBook(ctx) };
}

test('从原版 hbookCfgJSON 读取 45 个卷章及 C/B/A/S 顺序、兑换档和材料', () => {
  const xml = readFileSync(new URL('../../../xml/mcini_qzone.xml', import.meta.url), 'utf8');
  const chapters = parseRanchGoldBookChapters(xml);
  assert.equal(chapters.length, 45);
  const [first, second] = chapters;
  assert.deepEqual([first.type, first.volume, first.chapter, first.name], [1, 1, 1, '精灵王国']);
  assert.equal(second.name, '七彩萌兔');
  assert.deepEqual(first.animals.map(({ level }) => level), [4, 4, 4, 4, 3, 3, 3, 2, 2, 1]);
  assert.deepEqual(first.animals[0], { id: 1350, level: 4, green: 2, blue: 0, red: 0 });
});

test('按实时余额补绿币缺口，只兑换缺少且可兑换的幼崽，确认有免费次数才翻牌', async () => {
  const { calls, messages, run } = fixture({
    ctx: {
      chapters: [chapter({ animals: [
        ...chapter().animals.slice(0, 2),
        { ...chapter().animals[2], green: 6 },
        ...chapter().animals.slice(3),
      ] })],
      activeAnimals: new Set([102]),
      progress: (id) => ({ lit: id === 104, stars: id === 104 ? 1 : 0 }),
    },
    bag: (index) => index === 0 ? [cub(101)] : [cub(101), cub(103)],
    reply: (action) => action === 'index' ? { ...agreed, green_mn: '2' } : action === 'dui' ? { ecode: '0', free_cnt: '2' } : ok,
  });
  assert.equal(await run(), true);
  assert.deepEqual(calls, [
    { action: 'index', uin: qq }, { action: 'bag' }, { action: 'gold_buy', num: '4' },
    { action: 'dui', ...housing, level: '4', id: '103' }, { action: 'pai_open', type: '1' }, { action: 'bag' },
  ]);
  assert.ok(messages.some(([, message]) => message.includes('800 金钻')));
});

test('当前卷章的档位和奖励位控制逐项领奖，十种奖励成功后点亮当前章', async () => {
  const { calls, run } = fixture({
    ctx: { progress: () => ({ lit: true, stars: 3 }) },
    reply: (action) => action === 'index' ? {
      ...agreed, tj_pack_bits: [
        { type: 2, zj_index: 2, tj_index: 3, bits: 7 }, { type: 1, zj_index: 2, tj_index: 3, bits: '1' },
      ], tj_star_bits: [{ type: 1, zj_index: 2, tj_index: 3, bits: 2 }],
    } : ok,
  });
  assert.equal(await run(), true);
  assert.deepEqual(calls, [
    { action: 'index', uin: qq }, { action: 'bag' },
    { action: 'get_tj_pack', ...housing, gift_type: '2', id: '2' },
    { action: 'get_tj_pack', ...housing, gift_type: '2', id: '3' },
    { action: 'dian', ...housing },
    { action: 'get_tj_pack', ...housing, gift_type: '1', id: '1' },
    { action: 'get_tj_pack', ...housing, gift_type: '1', id: '3' },
  ]);
});

test('目录缺一个物种只跳过该项，其余物种仍能达到种数和累计星数奖励', async () => {
  const { calls, run } = fixture({
    ctx: { progress: id => id === 101 ? undefined : { lit: true, stars: 2 } },
  });
  assert.equal(await run(), true);
  assert.deepEqual(calls.filter(call => call.action === 'get_tj_pack').map(({ gift_type, id }) => [gift_type, id]),
    [['2', '1'], ['2', '2'], ['1', '1']]);
  assert.ok(!calls.some(call => call.action === 'dui' || call.action === 'dian'));
});

test('确定拒绝兑换时用章号减一的原版点亮分支，结果不明时暂停金钻图鉴写入', async () => {
  const opts = {
    ctx: { chapters: [chapter({ animals: [chapter().animals[0]] })] },
    reply: (action) => action === 'dui' ? { ecode: -22 } : undefined,
  };
  const rejected = fixture(opts);
  assert.equal(await rejected.run(), true);
  const expected = [
    { action: 'index', uin: qq }, { action: 'bag' }, { action: 'dui', ...housing, level: '4', id: '101' },
  ];
  assert.deepEqual(rejected.calls, [...expected, { action: 'dian', ...housing, tj_index: '2' }]);

  const unknown = fixture({ ...opts, reply: (action) => action === 'dui' ? { code: 1 } : undefined });
  assert.equal(await unknown.run(), true);
  assert.deepEqual(unknown.calls, expected);
});

test('金钻图鉴已有 4、7、9 种时才分别进入 B、A、S 档，颜色不足时留给下一轮', async () => {
  for (const [firstMissing, result] of [[105, '3'], [108, '2'], [110, '1']]) {
    const { calls, run } = fixture({
      ctx: { progress: (id) => ({ lit: id < firstMissing, stars: 0 }) },
      bag: () => chapter().animals.filter(({ id }) => id > firstMissing).map(({ id }) => cub(id)),
    });
    assert.equal(await run(), true);
    assert.deepEqual(calls.filter(({ action }) => action === 'dui'), [
      { action: 'dui', ...housing, level: result, id: String(firstMissing) },
    ]);
    assert.equal(calls.some(({ action }) => action === 'pai_open'), false);
  }
  const { calls, run } = fixture({
    ctx: { chapters: [chapter({ animals: [{ ...chapter().animals[0], blue: 6 }] })] },
  });
  assert.equal(await run(), true);
  assert.deepEqual(calls, [{ action: 'index', uin: qq }, { action: 'bag' }]);
});

test('保留原版未完成卷章的遍历次序，切换金钻窝棚后独立检查同卷章节', async () => {
  const common = chapter().animals[0];
  const { calls, run } = fixture({
    ctx: { chapters: [
      chapter({ chapter: 1, animals: [{ ...common, id: 101 }] }),
      chapter({ chapter: 2, animals: [{ ...common, id: 102 }] }),
      chapter({ type: 2, chapter: 1, animals: [{ ...common, id: 103 }] }),
      chapter({ volume: 3, chapter: 1, animals: [{ ...common, id: 104 }] }),
    ] },
  });
  assert.equal(await run(), true);
  assert.deepEqual(calls.filter(({ action }) => action === 'dui').map(({ type, zj_index, tj_index, id }) =>
    [type, zj_index, tj_index, id]), [
    ['1', '2', '1', '101'], ['2', '2', '1', '103'],
  ]);
});
