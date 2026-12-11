import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseCrops } from '../src/qq/gamedata.ts';
import { executeSeedMixPlan, parseSeedMixStock, planSeedMix, seedMixBookStars, seedMixCatalogRows, seedMixHistory } from '../src/workers/modules/seedMix.ts';

const readXml = (file) => readFileSync(new URL(`../../../xml/${file}`, import.meta.url), 'utf8');
const crops = parseCrops(readXml('crop.xml'), readXml('NCdata_zh_CN.xml'));

function captureCgi(replyFor = (action, params) => (
  action === 'NCSeedsMix' ? { code: 1, mix: params.num } : action === 'NCBuyDQ' ? { code: 1 } : { code: 1, num: params.number }
)) {
  const calls = [];
  return {
    calls,
    callNCOnce: async (action, params) => {
      calls.push([action, params]);
      return { ok: true, data: replyFor(action, params, calls.length), raw: '', message: 'ok' };
    },
  };
}

test('原版农场等级、80 个杂交目标及图鉴阈值来自游戏数据', () => {
  const seed = crops.find(({ id }) => id === 1194);
  const history = seedMixHistory({ repertory: [{ cId: 1194, harvestNumber: seed.harvestNum * seed.output * 7 }] });
  const stock = parseSeedMixStock([
    { cId: 1194, type: 24, amount: 90 },
    { cId: '1194', type: 1, amount: 3 },
    { cId: 1194, type: 1, amount: 2 },
  ]);
  const catalog = (level) => seedMixCatalogRows(crops, level, stock, history, (id) => String(id));
  assert.equal(catalog(27).some(({ id }) => id === 1194), false);
  assert.deepEqual(catalog(28).find(({ id }) => id === 1194), {
    id: 1194, name: '一星书生捧墨', level: 28, quantity: 3, sourceName: '书生捧墨', series: '69', bookStars: 2,
  });
  assert.equal(catalog(999).length, 80);
  assert.equal(catalog(999).find(({ id }) => id === 1264).sourceName, '卷丹百合');
  assert.equal(seedMixCatalogRows([{ ...seed, output: undefined }], 28, stock, history, () => undefined)[0].bookStars, null);
  const incomplete = seedMixHistory({ repertory: [{ cId: 1194 }] });
  assert.equal(seedMixCatalogRows([seed], 28, stock, incomplete, () => undefined)[0].bookStars, null);
});

test('农场图鉴从三星向下比较有符号门槛，收获数等于门槛即可升星', () => {
  const crop = { harvestNum: 2, output: 5 };
  for (const [harvested, stars] of [[0, 0], [29, 0], [30, 1], [69, 1], [70, 2], [109, 2], [110, 3]]) {
    assert.equal(seedMixBookStars(crop, harvested), stars);
  }
  assert.equal(seedMixBookStars({ harvestNum: 1, output: 200000000 }, 1), 3);
  assert.equal(seedMixBookStars({ harvestNum: 2, output: 0 }, 1), 3);
  assert.equal(seedMixBookStars({ harvestNum: 2, output: 0 }, 0), 0);
});

test('依次抵扣现有的各星级原料，保留目标数量，并要求确认不足的金币原料', async () => {
  const plan = planSeedMix(crops, 28, 1196, 2, new Map([[1193, 10], [1194, 4], [1195, 2], [1196, 10]]));
  const cgi = captureCgi();
  const quote = await executeSeedMixPlan(cgi, plan);
  assert.deepEqual(quote.purchase, { id: 1193, name: '书生捧墨', count: 70, currency: 'coins', unitPrice: 3600 });
  assert.deepEqual(cgi.calls, []);
  const unapproved = await executeSeedMixPlan(cgi, plan, { ...quote.purchase, count: 69 });
  assert.ok(unapproved.purchase);
  assert.deepEqual(cgi.calls, []);

  const result = await executeSeedMixPlan(cgi, plan, quote.purchase);
  assert.equal(result.ok, true);
  assert.equal(result.mixed, 2);
  assert.deepEqual(cgi.calls, [
    ['BuySeed', { cId: 1193, number: 70 }],
    ['NCSeedsMix', { cropid: 1193, num: 20 }],
    ['NCSeedsMix', { cropid: 1194, num: 6 }],
    ['NCSeedsMix', { cropid: 1195, num: 2 }],
  ]);
});

test('点券、金币和合成使用各自批次上限，整批无需传 0', async () => {
  const couponPlan = planSeedMix(crops, 999, 1303, 400);
  assert.equal(couponPlan.purchase.currency, 'coupons');
  const couponCgi = captureCgi();
  await executeSeedMixPlan(couponCgi, couponPlan, couponPlan.purchase);
  assert.deepEqual(couponCgi.calls, [
    ['NCBuyDQ', { type: 1, tId: 1302, number: 1000 }],
    ['NCBuyDQ', { type: 1, tId: 1302, number: 600 }],
    ['NCSeedsMix', { cropid: 1302, num: 400 }],
  ]);

  const coinPlan = planSeedMix(crops, 28, 1194, 2501);
  const coinCgi = captureCgi();
  await executeSeedMixPlan(coinCgi, coinPlan, coinPlan.purchase);
  assert.deepEqual(coinCgi.calls.map(([, params]) => params.number ?? params.num), [10000, 4, 1000, 1000, 501]);

  const exactPlan = planSeedMix(crops, 28, 1194, 2000, new Map([[1193, 8000]]));
  const exactCgi = captureCgi();
  assert.equal((await executeSeedMixPlan(exactCgi, exactPlan)).mixed, 2000);
  assert.deepEqual(exactCgi.calls, [
    ['NCSeedsMix', { cropid: 1193, num: 1000 }],
    ['NCSeedsMix', { cropid: 1193, num: 1000 }],
  ]);
});

test('已拒绝或实得数量不足时停止后续批次并返回已确认数量', async () => {
  const plan = planSeedMix(crops, 28, 1194, 1500, new Map([[1193, 6000]]));
  const rejected = captureCgi(() => ({ code: 0, direction: '没有足够的种子' }));
  const failed = await executeSeedMixPlan(rejected, plan);
  assert.equal(failed.ok, false);
  assert.match(failed.message, /没有足够的种子/);
  assert.equal(rejected.calls.length, 1);

  const partial = captureCgi(() => ({ code: 1, mix: 16 }));
  assert.equal((await executeSeedMixPlan(partial, plan)).mixed, 16);
  assert.equal(partial.calls.length, 1);
  assert.throws(() => planSeedMix(crops, 27, 1194, 1), /等级/);
  assert.throws(() => planSeedMix(crops, 28, 1194, 10001), /数量/);
});

test('金币购种需要确认成功码和实得数量，零错误码不能替代购买成功', async () => {
  const plan = planSeedMix(crops, 28, 1194, 1);
  const ambiguous = captureCgi(() => ({ ecode: 0, direction: '服务繁忙' }));
  assert.equal((await executeSeedMixPlan(ambiguous, plan, plan.purchase)).purchased, 0);
  assert.equal(ambiguous.calls.length, 1);

  const partial = captureCgi(() => ({ code: 1, num: 3 }));
  const result = await executeSeedMixPlan(partial, plan, plan.purchase);
  assert.equal(result.purchased, 3);
  assert.equal(result.ok, false);
  assert.equal(partial.calls.length, 1);
});

test('真实 CGI 调用层在不确定的应答后不会重放种子合成', async () => {
  const calls = [];
  const session = {
    now: Date.now,
    gtk: () => '',
    fetch: async (url, options) => {
      calls.push([new URL(url), new URLSearchParams(options.body)]);
      throw new Error('connection closed after request');
    },
  };
  const cgi = new CgiClient(session);
  cgi.setPacing(true);
  cgi.setMaxRetries(4);
  const reply = await cgi.callNCOnce('NCSeedsMix', { cropid: 1193, num: 3 });
  assert.equal(reply.ok, false);
  assert.equal(reply.attempts, 1);
  assert.equal(calls.length, 1);
  assert.equal(calls[0][0].pathname, '/cgi-bin/cgi_farm_judge_score_mix');
  assert.equal(calls[0][1].get('cropid'), '1193');
  assert.equal(calls[0][1].get('num'), '3');
});
