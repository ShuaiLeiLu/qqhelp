import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { runDesktopMagicArena } from '../src/workers/modules/magicPoolArena.ts';
import { magicPoolCrystalOffers } from '../src/workers/modules/magicPoolCrystalShop.ts';

const at = (local) => Date.parse(`${local}+08:00`) / 1000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const denied = { ok: false, data: { ecode: -1 } };
const unknown = { ok: false, data: null };
const arenaIndex = ['NCMPPKHome', {}];
const heroesIndex = ['NCMPHero', {}];
const crystalIndex = ['NCMPPKExchangeHome', {}];
const exchange = id => ['NCMPPKExchange', { id }];
const challenge = ['NCMPPKDoPK', {}];
const match = id => ['NCMPPKMatchPK', { id }];
const put = index => ['NCMPPKPutOnHeros', { index, cmd: 'up' }];

function fixture(home, results = [], time = '2026-12-07T12:00:00', shop = {}) {
  const events = [];
  const calls = [];
  const statuses = [];
  const logs = [];
  const ctx = {
    pool: { show: [0, 17, 19, 12, 7, 6], teamshow: [17] },
    heroName: () => '',
    now: () => at(time), autoMatch: true, exchangeItems: [], active: () => true,
    onStatus: status => statuses.push(status),
    onAction: (action, detail) => events.push([action, detail]),
    onLog: message => logs.push(message),
    cgi: {
      async callNC(action, params) {
        calls.push([action, params]);
        if (action === 'NCMPPKHome') return ok({ dayGiftStamp: at(time), monthGiftStamp: at(time), ...home });
        if (action === 'NCMPPKExchangeHome') return ok(shop);
        return ok({ hero: [
          { heroIndex: 1, attack: 800 },
          { heroIndex: 12, attack: 120 },
          { heroIndex: 17, attack: 900 },
          { heroIndex: 19, attack: 120, leftPhysical: 0 },
          { heroIndex: 7, attack: 99 },
          { heroIndex: 6, attack: 115 },
        ] });
      },
      async callNCOnce(action, params) {
        calls.push([action, params]);
        assert.ok(results.length, `Unexpected action ${action}`);
        return results.shift();
      },
    },
  };
  return { calls, events, statuses, logs, ctx };
}

test('魔法池展示位同攻击按原顺序补阵，排除组队和已有守卫，匹配失败后消费免费刷新并挑战', async () => {
  const state = fixture({
    show: [12, 0, 0], vt853: '86', dayLeftPkNums: 3, dayLeftRefreshNums: 1, finduin: 0,
  }, [ok(), ok(), denied, ok({ zhanli: '500' }), ok({ isSucc: false })]);
  await runDesktopMagicArena(state.ctx);
  assert.deepEqual(state.calls, [arenaIndex, heroesIndex, put(19), put(6), match(1), match(2), challenge]);
  assert.deepEqual(state.statuses, [
    { crystals: 86, challenges: 3, refreshes: 1 },
    { crystals: 86, challenges: 3, refreshes: 0 },
    { crystals: 86, challenges: 2, refreshes: 0 },
  ]);
  assert.deepEqual(state.events.at(-1), ['魔法竞技场挑战：失败 剩余挑战次数：2', undefined]);
});

test('同编号守卫逐条参选，上阵被拒后下个空位仍可选他，成功后跳过同号', async () => {
  const state = fixture({ show: [0, 0, 0, 0], dayLeftPkNums: 0 }, [denied, ok(), ok()]);
  state.ctx.pool = { show: [19, 12], teamshow: [] };
  const read = state.ctx.cgi.callNC;
  state.ctx.cgi.callNC = async (action, params) => {
    if (action !== 'NCMPHero') return read(action, params);
    state.calls.push([action, params]);
    return ok({ hero: [{ heroIndex: 19, heroId: 3, nickName: '昵称甲', attack: 150 },
      { heroIndex: 12, heroId: 999999, nickName: '昵称乙', attack: 100 }, { heroIndex: 19, heroId: 1, attack: 1 }] });
  };
  const { magicHeroNames } = parseOtherXml(readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8'));
  state.ctx.heroName = id => magicHeroNames.get(id) ?? '';
  await runDesktopMagicArena(state.ctx);
  assert.deepEqual(state.calls, [arenaIndex, heroesIndex, put(19), put(19), put(12)]);
  assert.deepEqual(state.events, [['魔法竞技场上阵：大圣', undefined], ['魔法竞技场上阵：', undefined]]);
});

test('已有对手直打，明确被拒后只匹配下一位，未确认挑战或匹配停止本轮', async () => {
  const home = { show: [12], dayLeftPkNums: 1, dayLeftRefreshNums: 3, finduin: 8110007 };
  const won = fixture(home, [ok({ isSucc: true, dayLeftPkNums: 99, pkg: [{ name: '晶石', num: 10 }] })]);
  await runDesktopMagicArena(won.ctx);
  assert.deepEqual(won.events, [['魔法竞技场挑战：成功 剩余挑战次数：0', undefined]]);
  assert.equal(won.statuses.at(-1).challenges, 0);
  const refused = fixture(home, [denied, ok({ zhanli: 42 })]);
  await runDesktopMagicArena(refused.ctx);
  assert.deepEqual(refused.calls, [arenaIndex, challenge, match(1)]);

  const lost = fixture(home, [unknown]);
  assert.equal(await runDesktopMagicArena(lost.ctx), unknown);
  assert.deepEqual(lost.calls, [arenaIndex, challenge]);

  const uncertainMatch = fixture({ ...home, finduin: 0 }, [unknown]);
  assert.equal(await runDesktopMagicArena(uncertainMatch.ctx), unknown);
  assert.deepEqual(uncertainMatch.calls, [arenaIndex, match(1)]);
});

test('匹配或挑战结果未确认时不再提交战斗，晶石商店仍按回读余额处理', async () => {
  for (const finduin of [0, 8110007]) {
    const home = { show: [12], vt853: 100, dayLeftPkNums: 1, dayLeftRefreshNums: 3, finduin };
    const state = fixture(home, [unknown, ok({ vt853: 0 })], undefined, { vt853: 50, exShop: 1 });
    state.ctx.exchangeItems = ['MPExchange_Red'];
    assert.equal(await runDesktopMagicArena(state.ctx), unknown);
    assert.deepEqual(state.calls, [arenaIndex, finduin ? challenge : match(1), crystalIndex, exchange(1)]);
    assert.equal(state.statuses.at(-1).challenges, 1);
    assert.equal(state.statuses.at(-1).refreshes, 3);
    assert.equal(state.statuses.at(-1).crystals, 0);
  }
});

test('竞技场首页、挑战与奖品严格匹配成功码文本', async () => {
  const home = { show: [12], dayLeftPkNums: 1, dayLeftRefreshNums: 0, finduin: 42 };
  const unopened = fixture({ ...home, ecode: '00' });
  await runDesktopMagicArena(unopened.ctx);
  assert.deepEqual(unopened.calls, [arenaIndex]);
  assert.deepEqual(unopened.statuses, []);

  const battle = fixture({ ...home, ecode: '0' }, [ok({ ecode: '-0', isSucc: true }), denied]);
  await runDesktopMagicArena(battle.ctx);
  assert.deepEqual(battle.calls, [arenaIndex, challenge, match(1)]);
  assert.deepEqual(battle.events, []);
  assert.equal(battle.statuses.at(-1).challenges, 1);

  const pkg = [{ name: '晶石', num: 40 }];
  const gifts = fixture({ ...home, dayLeftPkNums: 0, dayGiftStamp: 0, monthGiftStamp: 0 },
    [ok({ ecode: '00', pkg }), ok({ ecode: '0', pkg })]);
  await runDesktopMagicArena(gifts.ctx);
  assert.deepEqual(gifts.events, [['魔法竞技场上月奖励：晶石×40 ', undefined]]);
});

test('只有明确拒绝且有刷新余额才发第二种匹配，战力为零直接等下次首页', async () => {
  const home = { show: [12], dayLeftPkNums: 1, finduin: 0 };
  const zeroPower = fixture({ ...home, dayLeftRefreshNums: 5 }, [ok({ zhanli: 0 })]);
  await runDesktopMagicArena(zeroPower.ctx);
  assert.deepEqual(zeroPower.calls, [arenaIndex, match(1)]);
  assert.deepEqual(zeroPower.logs, []);
  assert.equal(zeroPower.statuses.at(-1).refreshes, 5);
  const refreshed = fixture({ ...home, dayLeftRefreshNums: 5 }, [denied, ok({ zhanli: 0 })]);
  await runDesktopMagicArena(refreshed.ctx);
  assert.deepEqual(refreshed.calls, [arenaIndex, match(1), match(2)]);
  assert.equal(refreshed.statuses.at(-1).refreshes, 4);
  assert.deepEqual(refreshed.logs, ['魔法竞技场匹配失败']);
  assert.deepEqual(refreshed.events, []);
  const noRefresh = fixture({ ...home, dayLeftRefreshNums: 0 }, [denied]);
  await runDesktopMagicArena(noRefresh.ctx);
  assert.deepEqual(noRefresh.calls, [arenaIndex, match(1)]);
});

test('对手与战力保留高位，次数取低 32 位，胜负使用原版布尔读法', async () => {
  const home = { show: [12], ecode: 0.5, vt853: '$100000056', dayLeftPkNums: '$100000002', dayLeftRefreshNums: '4294967297' };
  const existing = fixture({ ...home, finduin: '4294967296' }, [ok({ ecode: 0.5, isSucc: '0' })]);
  await runDesktopMagicArena(existing.ctx);
  assert.deepEqual(existing.calls, [arenaIndex, challenge]);
  assert.deepEqual(existing.statuses, [
    { crystals: 86, challenges: 2, refreshes: 1 }, { crystals: 86, challenges: 1, refreshes: 1 },
  ]);
  assert.equal(existing.events[0][0], '魔法竞技场挑战：成功 剩余挑战次数：1');

  const searched = fixture(home, [denied, ok({ zhanli: '4294967296' }), ok({ isSucc: 0 })]);
  await runDesktopMagicArena(searched.ctx);
  assert.deepEqual(searched.calls, [arenaIndex, match(1), match(2), challenge]);
  assert.deepEqual(searched.statuses.at(-1), { crystals: 86, challenges: 1, refreshes: 0 });
  assert.equal(searched.events.at(-1)[0], '魔法竞技场挑战：失败 剩余挑战次数：1');
});

test('周四中午之前仍可领取日月奖励，中午恢复补阵，自动挑战开关只控制匹配及挑战', async () => {
  const home = {
    show: [0], dayLeftPkNums: 0, dayLeftRefreshNums: 5, finduin: 0,
    dayGiftStamp: at('2026-12-09T12:00:00'), monthGiftStamp: at('2026-11-30T12:00:00'),
  };
  const before = fixture(home, [ok({ pkg: [{ name: '晶石', num: 40 }] }), ok()], '2026-12-10T11:59:59');
  before.ctx.autoMatch = false;
  await runDesktopMagicArena(before.ctx);
  assert.deepEqual(before.calls, [arenaIndex, ['NCMPPKDayGift', {}], ['NCMPPKMonthGift', {}]]);
  assert.deepEqual(before.events[0], ['魔法竞技场每日奖励：晶石×40 ', undefined]);

  const after = fixture({ ...home, dayLeftPkNums: 2, dayGiftStamp: at('2026-12-10T00:00:00') },
    [ok()], '2026-12-10T12:00:00');
  after.ctx.autoMatch = false;
  await runDesktopMagicArena(after.ctx);
  assert.deepEqual(after.calls, [arenaIndex, heroesIndex, put(19)]);
});

test('日奖返回后跨月仍检查月奖，日奖结果未知时独立读取晶石商店', async () => {
  let seconds = at('2026-12-31T23:59:59');
  const state = fixture({ vt853: 100, dayLeftPkNums: 0, show: [], dayGiftStamp: seconds - 86400, monthGiftStamp: seconds },
    [unknown, ok({ pkg: [{ name: '晶石', num: '040' }] })], '2026-12-31T23:59:59', { vt853: 0 });
  state.ctx.now = () => seconds;
  const write = state.ctx.cgi.callNCOnce;
  state.ctx.cgi.callNCOnce = async (...args) => {
    const reply = await write(...args);
    if (args[0] === 'NCMPPKDayGift') seconds++;
    return reply;
  };
  assert.equal(await runDesktopMagicArena(state.ctx), unknown);
  assert.deepEqual(state.calls, [arenaIndex, ['NCMPPKDayGift', {}], ['NCMPPKMonthGift', {}], crystalIndex]);
  assert.deepEqual(state.events, [['魔法竞技场上月奖励：晶石×040 ', undefined]]);
});

test('日奖回包跨过周四中午时按新时刻检查补阵', async () => {
  let seconds = at('2026-12-10T11:59:59');
  const state = fixture({ dayLeftPkNums: 0, show: [0], dayGiftStamp: seconds - 86400, monthGiftStamp: seconds },
    [ok(), ok()], '2026-12-10T11:59:59');
  state.ctx.now = () => seconds;
  const write = state.ctx.cgi.callNCOnce;
  state.ctx.cgi.callNCOnce = async (...args) => {
    const reply = await write(...args);
    if (args[0] === 'NCMPPKDayGift') seconds++;
    return reply;
  };
  await runDesktopMagicArena(state.ctx);
  assert.deepEqual(state.calls, [arenaIndex, ['NCMPPKDayGift', {}], heroesIndex, put(19)]);
});

test('先收到日奖未确认再收到月奖授权失效时，中止商店并返回授权结果', async () => {
  const expired = { ok: false, authExpired: true, data: null };
  const state = fixture({ vt853: 100, dayLeftPkNums: 0, dayGiftStamp: 0, monthGiftStamp: 0 }, [unknown, expired]);
  assert.equal(await runDesktopMagicArena(state.ctx), expired);
  assert.deepEqual(state.calls, [arenaIndex, ['NCMPPKDayGift', {}], ['NCMPPKMonthGift', {}]]);
});

const bits = (first, ...ids) => ids.reduce((mask, id) => (mask | (1 << (id - first))) >>> 0, 0);

test('竞技场跨年时月奖比较月份，日奖拒绝后仍按原 URL 的 id 领取月奖', async () => {
  const now = '2027-01-01T00:00:00';
  for (const [dayStamp, monthStamp, expected] of [
    ['2026-12-31T23:59:59', '2026-12-31T23:59:59', ['1', '2']],
    ['2026-12-31T23:59:59', '2026-01-15T12:00:00', ['1']],
    ['2027-01-01T00:00:00', '2026-12-31T23:59:59', []],
  ]) {
    const state = fixture({}, [], now);
    const sent = [];
    state.ctx.cgi = new CgiClient({
      now: () => at(now) * 1000, gtk: () => '', qq: '10001', uId: '10001',
      async fetch(raw, init) {
        const url = new URL(raw);
        sent.push([url.pathname, url.searchParams.get('act'), url.searchParams.get('id')]);
        assert.equal(new URLSearchParams(init.body).has('id'), false);
        if (url.pathname === '/cgi-bin/magicquery') return Response.json({
          ecode: 0, dayLeftPkNums: 0, dayGiftStamp: at(dayStamp), monthGiftStamp: at(monthStamp),
        });
        return Response.json({ ecode: url.searchParams.get('id') === '1' ? -3 : 0 });
      },
    });
    await runDesktopMagicArena(state.ctx);
    assert.deepEqual(sent, [
      ['/cgi-bin/magicquery', '2010026', null],
      ...expected.map(id => ['/cgi-bin/magicexchange', '2010025', id]),
    ]);
    assert.deepEqual(state.events.map(([label]) => label), expected.includes('2') ? ['魔法竞技场上月奖励：'] : []);
  }
});

test('晶石标记按原版低位先行，32 号出现在两个区段，屏蔽不可兑换或已达限额的编号', () => {
  const shop = {
    exShop: -2147483647, exShopLimit: '0',
    exShop2: String(bits(32, 32, 46, 47, 49, 52, 53, 61, 62, 63)),
    exShopLimit2: bits(32, 32, 61),
  };
  const selected = ['MPExchange_Red', '暴击碎片', '46', '47', '49', '52', '53', '61', '62', '63'];
  const read = snapshot => magicPoolCrystalOffers(snapshot, selected).map(({ id, price }) => [id, price]);
  assert.deepEqual(read(shop), [[1, 50], [32, 500], [47, 1200], [62, 60000]]);
  assert.deepEqual(read({ ...shop, exShopLimit2: 0 }), [[1, 50], [32, 500], [32, 500], [47, 1200], [61, 48000], [62, 60000]]);
  assert.deepEqual(read({ ...shop, exShop: '6442450945', exShopLimit: undefined }), [[1, 50], [32, 500], [47, 1200], [62, 60000]]);
});

test('满 100 晶石进入兑换首页，周四限制期间仍按实时报价余额和限购状态逐笔兑换', async () => {
  const shop = {
    vt853: 600, exShop: bits(1, 1, 2, 17, 32), exShopLimit: bits(1, 2),
    exShop2: bits(32, 32, 33, 47, 50), exShopLimit2: bits(32, 50),
  };
  const home = { show: [0], vt853: 100, dayLeftPkNums: 6, finduin: 0 };
  const low = fixture({ ...home, vt853: 99 }, [], '2026-12-10T10:00:00', shop);
  low.ctx.exchangeItems = ['暴击碎片'];
  await runDesktopMagicArena(low.ctx);
  assert.deepEqual(low.calls, [arenaIndex]);

  const state = fixture(home, [ok({ vt853: '0500', pkg: [{ name: '暴击碎片', num: '05' }, { name: '晶石', num: 0 }] }),
    denied, ok({ vt853: 200 }), ok({ vt853: 0 })], '2026-12-10T10:00:00', shop);
  state.ctx.exchangeItems = ['暴击碎片', 'MPExchange_GBJ', '红色营养液', '黄色营养液', '47', '七彩精华'];
  await runDesktopMagicArena(state.ctx);
  assert.deepEqual(state.calls, [arenaIndex, crystalIndex, exchange(1), exchange(17), exchange(32), exchange(33)]);
  assert.deepEqual(state.statuses.map(({ crystals }) => crystals), [100, 600, 500, 200, 0]);
  assert.deepEqual(state.events, [
    ['魔法竞技场晶石兑换：暴击碎片×05 晶石×0  挑战晶石-100 剩余晶石：0500', undefined],
    ['魔法竞技场晶石兑换： 挑战晶石-300 剩余晶石：200', undefined],
    ['魔法竞技场晶石兑换： 挑战晶石-200 剩余晶石：0', undefined],
  ]);
});

test('晶石兑换结果未确认时结束该批，成功缺余额时读零，停工则不读商店', async () => {
  const shop = { vt853: 200, exShop: bits(1, 1, 2), exShopLimit: 0, exShop2: 0, exShopLimit2: 0 };
  const home = { vt853: 200, show: [], dayLeftPkNums: 0, finduin: 0 };
  for (const reply of [unknown, ok()]) {
    const state = fixture(home, [reply], undefined, shop);
    state.ctx.exchangeItems = ['暴击碎片'];
    const result = await runDesktopMagicArena(state.ctx);
    assert.deepEqual(state.calls, [arenaIndex, crystalIndex, exchange(1)]);
    assert.equal(result, reply === unknown ? unknown : undefined);
    assert.equal(state.statuses.at(-1).crystals, reply === unknown ? 200 : 0);
  }
  const paused = fixture(home, [], undefined, shop);
  paused.ctx.active = () => false;
  await runDesktopMagicArena(paused.ctx);
  assert.deepEqual(paused.calls, []);
});

test('晶石兑换用完整余额计算日志，后续选择使用账户余额低 32 位', async () => {
  const shop = { vt853: '$1000000c8', exShop: 3 };
  const state = fixture({ vt853: 200, show: [], dayLeftPkNums: 0 }, [
    ok({ vt853: '4294967396', pkg: [{ name: '暴击碎片', num: '9007199254740993' }] }), ok({ vt853: 0 }),
  ], undefined, shop);
  state.ctx.exchangeItems = ['暴击碎片'];
  await runDesktopMagicArena(state.ctx);
  assert.deepEqual(state.calls, [arenaIndex, crystalIndex, exchange(1), exchange(2)]);
  assert.deepEqual(state.statuses.map(({ crystals }) => crystals), [200, 200, 100, 0]);
  assert.equal(state.events[0][0], '魔法竞技场晶石兑换：暴击碎片×9007199254740993  挑战晶石--4294967196 剩余晶石：4294967396');
});

test('名单回包含有守卫但成功码无效时不提交上阵', async () => {
  for (const ecode of ['00', '-0', undefined]) {
    const state = fixture({ show: [0], dayLeftPkNums: 0 });
    const read = state.ctx.cgi.callNC;
    state.ctx.cgi.callNC = async (action, params) => {
      const reply = await read(action, params);
      if (action === 'NCMPHero') reply.data.ecode = ecode;
      return reply;
    };
    await runDesktopMagicArena(state.ctx);
    assert.deepEqual(state.calls, [arenaIndex, heroesIndex]);
    assert.deepEqual(state.events, []);
  }
});
