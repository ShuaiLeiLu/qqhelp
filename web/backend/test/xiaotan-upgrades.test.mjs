import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { prepareStall } from '../src/workers/modules/xiaotanUpgrades.ts';

const ok = (data = {}) => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });
const fail = (data = null) => ({ ok: false, raw: '', message: 'unavailable', data });
const shelf = (level, quality = 0, status = 0) => ({ level, quality, status });
const home = (level, exp, ...slots) => ok({ level, exp, shelf: slots });

function fixture({ pages, coupon = 4000, overrides = {}, write = () => ok() }) {
  const calls = [];
  const context = {
    options: { ...FARM_DEFAULTS, ...overrides },
    qq: '100000002', now: () => 100_000, check: (reply) => !reply.authExpired, log() {},
    farmCoupon: () => typeof coupon === 'object' ? undefined : BigInt(coupon),
    gamedata: { stallExperienceTarget: (level) => ({ 1: 1100, 2: 2100, 9: 12600, 10: 999999 })[level] },
    cgi: {
      async getXiaotanIndex(...args) { calls.push(['home', ...args]); return pages.shift() ?? fail(); },
      async getFarmIndex() { calls.push(['farm']); return typeof coupon === 'object' ? coupon : ok({ user: { coupon } }); },
      async getUserCrop() { return ok({ crop: [] }); },
      async callNCOnce(name, payload) { calls.push([name, payload]); return write(name, payload); },
    },
  };
  return { calls, run: () => prepareStall(context) };
}

test('原版小摊经验门槛从 XML 的 coupon 字段装载，等级上限没有下一档', async () => {
  const game = new GameData();
  await game.refresh();
  assert.equal(game.stallExperienceTarget(1), 1100);
  assert.equal(game.stallExperienceTarget(9), 12600);
  assert.equal(game.stallExperienceTarget(10), 999999);
  assert.equal(game.stallExperienceTarget(11), undefined);
});

test('小摊经验达标先升小摊并重读，未达标或没有下一档时不会升级', async () => {
  const intermediate = home(2, 1110, shelf(1), shelf(1));
  const run = fixture({ pages: [home(1, 1100, shelf(1)), intermediate] });
  assert.deepEqual(await run.run(), intermediate.data);
  assert.deepEqual(run.calls, [['home', '100000002'], ['NCXTLevelUp', {}], ['home', '100000002']]);
  for (const page of [home(1, 1099, shelf(1)), home(10, 1000000, shelf(1))]) {
    const unchanged = fixture({ pages: [page] });
    assert.deepEqual(await unchanged.run(), page.data);
    assert.equal(unchanged.calls.length, 1);
  }
});

test('仅升级允许且空闲的货架，15 级普通品质先升品质，按确认金额扣减预算', async () => {
  const page = home(1, 40, shelf(15), shelf(15, 1), shelf(29), shelf(30, 1), shelf(15, 0, 1), shelf(5), shelf(6));
  const latest = home(1, 40, shelf(15, 1), shelf(16));
  const run = fixture({ pages: [page, latest], coupon: '4800', overrides: { xtLevelUpShelf: true, xtLevelUpQuality: true,
    xtShelfSales: { 6: { upgrade: false }, 7: { upgrade: false } } } });
  assert.deepEqual(await run.run(), latest.data);
  assert.deepEqual(run.calls, [
    ['home', '100000002'],
    ['NCXTLevelUpShelf', { shelf: 0, uppin: 1 }], ['NCXTLevelUpShelf', { shelf: 1, uppin: 0 }],
    ['home', '100000002'],
  ]);

  const blocked = fixture({ pages: [home(1, 0, shelf(15), shelf(15, 1))], coupon: 2399,
    overrides: { xtLevelUpShelf: true, xtShelfSales: { 1: { upgradeQuality: false } } } });
  await blocked.run();
  assert.equal(blocked.calls.filter(([name]) => name === 'NCXTLevelUpShelf').length, 0);
});

test('余额不可用、升级回包未确认和授权过期分别处理，写请求不重放', async () => {
  const pages = [home(1, 0, shelf(3), shelf(4))];
  const overrides = { xtLevelUpShelf: true };
  const balanceMissing = fixture({ pages: [...pages], coupon: fail(), overrides });
  assert.deepEqual(await balanceMissing.run(), pages[0].data);
  assert.deepEqual(balanceMissing.calls.map(([name]) => name), ['home']);

  const unknown = fixture({ pages: [...pages], overrides, write: () => fail() });
  assert.equal(await unknown.run(), undefined);
  assert.deepEqual(unknown.calls.map(([name]) => name), ['home', 'NCXTLevelUpShelf', 'home']);

  const expired = fixture({ pages: [...pages], overrides, write: () => ({ ...fail(), authExpired: true }) });
  assert.equal(await expired.run(), false);
  assert.deepEqual(expired.calls.map(([name]) => name), ['home', 'NCXTLevelUpShelf']);
});

test('自家小摊首页发送 from=0 和所登录 QQ，货架品质升级保留零基位置', async () => {
  const commands = [];
  const cgi = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
    commands.push([new URL(url).pathname, new URLSearchParams(init.body)]);
    return { ok: true, status: 200, text: async () => '{"ecode":0}' };
  } });
  await cgi.getXiaotanIndex('100000002');
  await cgi.callNCOnce('NCXTLevelUpShelf', { shelf: 0, uppin: 1 });
  const [[homePath, homeParams], [upgradePath, upgradeParams]] = commands;
  assert.equal(homePath, '/cgi-bin/cgi_farm_xiaotan_index');
  assert.equal(homeParams.get('from'), '0');
  assert.equal(homeParams.get('uin'), '100000002');
  assert.equal(homeParams.has('uId'), false);
  assert.equal(upgradePath, '/cgi-bin/cgi_farm_xiaotan_upshelf');
  assert.equal(upgradeParams.get('shelf'), '0');
  assert.equal(upgradeParams.get('uppin'), '1');
});
