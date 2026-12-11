import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { setImmediate } from 'node:timers/promises';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { SharkJieqiSkillRunner } from '../src/shark/jieqiSkills.ts';
import { SHARK_TIME_FARM_TICK_MS } from '../src/shark/timeFarm.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const actor = { qq: '910001', uid: '80000000000000123' };
const auth = { uinY: actor.qq, uIdx: actor.uid, pays: 0 };
const ok = (data = {}) => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });

function fixture({ query, upgrade, clock = () => 100_000 } = {}) {
  const calls = [];
  const delays = [];
  const actions = [];
  const runner = new SharkJieqiSkillRunner({
    cgi: { async callShark(channel, endpoint, body) {
      calls.push({ channel, endpoint, ...body });
      return body.act === 6 ? query?.() ?? ok() : upgrade?.(body.skillid) ?? ok();
    } },
    now: clock,
    owner: () => actor,
    async delay(ms) { delays.push(ms); },
    onAction(label) { actions.push(label); },
  });
  return { runner, calls, delays, actions };
}

test('技能分组展平后按位置应用各级上限，轮转升级并按回包或回退值扣点', async () => {
  let now = 100_000;
  const levels = Array.from({ length: 24 }, (_, index) => ({ id: index + 1, lv: 30 }));
  for (const [id, level] of [[3, 2], [13, 4], [16, 1], [22, 2], [2, 0], [7, 29]]) levels[id - 1].lv = level;
  const balances = [560, undefined, 410, undefined, 0];
  const { runner, calls, delays, actions } = fixture({ clock: () => now,
    query: () => ok({ yinyangDian: '700', skillList: structuredClone(levels) }),
    upgrade(id) { levels[id - 1].lv++; return ok({ yinyangDian: balances.shift() }); },
  });
  const rule = { keji_ids: ['3,13,16,22', '2,7'], keji_lv: '3;5;1;2;2' };
  assert.equal((await runner.check(rule)).upgraded, 5);
  assert.deepEqual(calls, [
    { channel: 'nc', endpoint: 'cgi_farm_seedhb', act: 6, ...auth },
    ...[3, 13, 2, 7, 2].map((skillid) => ({ channel: 'nc', endpoint: 'cgi_farm_seedhb', act: 7, ...auth, skillid })),
  ]);
  assert.deepEqual(delays, Array(5).fill(2000));
  assert.deepEqual(actions.map((label) => Number(label.match(/剩余节气点(\d+)/)[1])), [560, 460, 410, 310, 0]);
  now += 1799;
  assert.equal(await runner.check(rule), undefined);
  now++;
  assert.equal((await runner.check(rule)).upgraded, 0);
  assert.equal(calls.at(-1).act, 6);
});

test('技能升级回包以原函数核对余额、成功日志与等待', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const src = readFunctions(bytes).rows.find(f => f.name === 'runKeji').source;
  const rule = {keji_ids:['1,8,18,23'],keji_lv:'1;1;1;1'};
  for (const balance of [undefined, null, '0', '31.5']) {
    const page = {yinyangDian:40,skillList:Array.from({length:24},()=>({lv:0}))};
    const outcome = balance === undefined ? {} : {yinyangDian:balance};
    const ids = [], logs = [], delays = [];
    await runInNewContext(src + '\nrunKeji()', {player:{rule},ncApi:{
      kejiQuery:() => ({ecode:0,...structuredClone(page)}),
      kejiUp(id) { ids.push(id); return {ecode:0,...outcome}; },
    },addTimeLog:msg=>logs.push(msg),delay:s=>delays.push(s*1000)});
    const env = fixture({query:()=>ok(page),upgrade:()=>ok(outcome)});
    const result = await env.runner.check(rule);
    assert.equal(result.upgraded,ids.length);
    assert.deepEqual(env.calls.filter(c=>c.act===7).map(c=>c.skillid),ids);
    assert.deepEqual(env.actions,logs.filter(line=>line.includes('升到')));
    assert.deepEqual(env.delays,delays);
  }
});

test('初始点数和等级为小数字符串时，与原函数逐笔比对升级、扣点及等待', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const src = readFunctions(bytes).rows.find(f => f.name === 'runKeji').source;
  const rule = {keji_ids:['1,2'],keji_lv:'2;4'};
  const page = {skillList:[{lv:'1.5'},{lv:4}],yinyangDian:'2.5'};
  const ids=[], waits=[], logs=[];
  await runInNewContext(src+'\nrunKeji()', {player:{rule},ncApi:{
    kejiQuery:()=>({ecode:0,...structuredClone(page)}),kejiUp:id=>{ids.push(id);return {ecode:0};},
  },delay:s=>waits.push(s*1000),addTimeLog:text=>logs.push(text)});
  const env = fixture({query:()=>ok(page)});
  await env.runner.check(rule);
  assert.deepEqual(env.calls.filter(c=>c.act===7).map(c=>c.skillid),ids);
  assert.deepEqual(env.actions,logs.filter(text=>text.includes('升到')));
  assert.deepEqual(env.delays,waits);
  assert.equal(ids.length,1);
});

test('关闭模块不检查，空技能表不发包，未配置技能的一轮仍遵守半小时间隔', async () => {
  let now = 100_000;
  const { runner, calls } = fixture({ clock: () => now, query: () => ok({ yinyangDian: 999, skillList: [] }) });
  assert.equal(await runner.check({ enable_time: false, keji_ids: ['1'] }), undefined);
  assert.equal(await runner.check({ keji_ids: ['0,25,abc'] }), undefined);
  now += 1799;
  assert.equal(await runner.check({ keji_ids: ['1'] }), undefined);
  assert.deepEqual(calls, []);
  now++;
  assert.match((await runner.check({ keji_ids: ['1'] })).summary, /列表为空/);
  assert.deepEqual(calls.map(({ act }) => act), [6]);
  runner.resetClock();
  await runner.check({ keji_ids: ['1'] });
  assert.deepEqual(calls.map(({ act }) => act), [6, 6]);
});

test('明确拒绝和未知写入均终止技能轮，已经确认的升级仍保留', async () => {
  const declined = { ...ok({ direction: '余额不足' }), data: { ecode: -8 }, message: '余额不足' };
  const unknown = { ok: false, raw: '', data: null, message: '升级响应未确认' };
  const lost = { ...unknown, authExpired: true, message: '授权已失效' };
  for (const reply of [declined, unknown, lost]) {
    const { runner, calls, actions, delays } = fixture({
      query: () => ok({ yinyangDian: 500, skillList: [{ lv: 1 }, { lv: 1 }, { lv: 1 }] }),
      upgrade: (id) => id === 1 ? ok({ yinyangDian: 400 }) : reply,
    });
    const result = await runner.check({ keji_ids: ['1,2,3'] });
    assert.equal(result.upgraded, 1);
    assert.equal(actions.length, 1);
    assert.deepEqual(calls.flatMap(({ skillid }) => skillid === undefined ? [] : [skillid]), [1, 2]);
    assert.equal(result.stopped, reply === declined ? undefined : reply);
    assert.deepEqual(delays, reply === declined ? [2000, 2000] : [2000]);
  }
});

test('真实 20 秒心跳下技能半小时独立巡检，农地未到期也检查，停工后停止', async (t) => {
  const first = new Date(2030, 0, 7, 13).getTime();
  const database = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-jieqi-skill-')));
  const { id } = sharkPluginById('农•时光[番茄]@0.0.1');
  const saved = { [id]: { enabled: true, rule: {
    enable_time: true, keji_ids: ['3'], keji_lv: '2', jq_score_enable: false, time_interval: 120,
    getJieQiSeed: false, auto_claim_task: false, auto_buy_time_seed: false, auto_reclaim_land: false,
    auto_upgrade_land: false, auto_sell_rice: false, auto_answer_npc: false,
  } } };
  const requests = [];
  const session = {
    qq: actor.qq, uId: actor.uid, nickname: '', loggedIn: true, authExpired: false,
    now: () => Date.now(), gtk: () => '', authMode: () => 'oauth', hasCredentials: () => true,
    async fetch(url, init) {
      const endpoint = new URL(url).pathname.split('/').at(-1);
      const body = Object.fromEntries(new URLSearchParams(init.body));
      requests.push({ endpoint, ...body });
      const data = endpoint === 'cgi_farm_time_space' ? { ecode: 0, res: { farmlandstatus: [] } }
        : body.act === '6' ? { ecode: 0, skillList: [{ lv: 2 }, { lv: 2 }, { lv: 2 }], yinyangDian: 100 } : { ecode: 0 };
      return new Response(JSON.stringify(data));
    },
  };
  t.mock.timers.enable({ apis: ['Date', 'setInterval', 'setTimeout'], now: first });
  const worker = new AccountWorker(1, session, new CgiClient(session), { crop: () => undefined }, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, loginFarm: true, loginRanch: false, enablePacing: false },
    undefined, undefined, () => saved);
  worker.smallLoop = async () => {};
  worker.runYardMaintenance = async () => ({ ok: true, actions: 0, summary: '庭院完成' });
  const pulse = async (ms) => { t.mock.timers.tick(ms); await setImmediate(); };
  const keyReads = () => requests.filter(({ endpoint, act }) => endpoint === 'cgi_farm_seedhb' && act === '6');
  const farmlandRounds = () => requests.filter(({ act }) => act === 'getUserSeed').length;
  try {
    worker.start('farm');
    await setImmediate();
    assert.equal(farmlandRounds(), 1);
    assert.equal(keyReads().length, 1);
    const firstRead = keyReads()[0];
    assert.deepEqual([firstRead.pays, firstRead.uinY, firstRead.uIdx], ['0', actor.qq, actor.uid]);
    await pulse(1800_000 - SHARK_TIME_FARM_TICK_MS);
    assert.equal(keyReads().length, 1);
    await pulse(SHARK_TIME_FARM_TICK_MS);
    assert.equal(keyReads().length, 2);
    assert.equal(farmlandRounds(), 1);
    worker.stop();
    await pulse(1800_000);
    assert.equal(keyReads().length, 2);
    assert.equal(farmlandRounds(), 1);
  } finally {
    worker.stop();
    database.close();
  }
});
