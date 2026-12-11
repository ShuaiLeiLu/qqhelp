import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient, withAutomaticWork } from '../src/qq/cgi.ts';
import { parseAnimals } from '../src/qq/gamedata.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { experienceDay } from '../src/workers/experience.ts';
import { rememberRanchStageReadTimes } from '../src/workers/modules/ranchProducts.ts';
import { ranchAutomaticTrainingSerial, ranchTrainingHouse } from '../src/workers/modules/ranchTraining.ts';

const uid = '80000000000000701';
const qq = '910086';
const now = Date.parse('2026-12-06T23:59:59+08:00') / 1000;
const donate = 'cgi_donate_animal';
const raise = 'cgi_raise_cub';
const buy = 'cgi_buy_animal';
const bag = 'cgi_get_package';
const enter = 'cgi_enter';
const cub = (tId, amount) => ({ tId, amount, type: 9 });
const animal = (serial, cId) => ({ serial, cId, buyTime: now - 600, status: 3 });
const given = (money = 50) => ({ money });
const raised = (cId, serial, addExp) => ({ ecode: 0, addExp, animal: [{ cId, serial }] });

function fixture({ animals = [animal(4, 1501)], exp = 1200, ranch = {}, houses = {}, observeBag = false, observeTrainingReceipts = false, trackRevision = false } = {}) {
  const home = { ecode: 0, task: { taskId: 10 }, user: { uId: uid, exp, level: 50 }, animal: animals, ...houses };
  const calls = [];
  const table = new Map();
  let clock = now;
  const session = {
    qq, uId: uid, loggedIn: true, now: () => clock * 1000, ranchNow: () => clock * 1000,
    syncServerUnixSec() {}, authMode: () => 'oauth', gtk: () => '1234',
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(address, init) {
      const url = new URL(address);
      assert.equal(url.hostname, 'mc.qzone.qq.com');
      const route = url.pathname.split('/').at(-1);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      calls.push({ route, form });
      const value = table.get(route)?.shift() ?? (route === enter ? home : { ecode: -5 });
      const result = typeof value === 'function' ? await value() : value;
      if (result instanceof Response) return result;
      const raw = JSON.stringify(result).replace(`"uId":"${uid}"`, `"uId":${uid}`);
      return new Response(raw);
    },
  };
  const cgi = new CgiClient(session, '', {
    ranchSessionRevision: trackRevision ? () => worker.ranchSessionRevision : undefined,
    onRanchNativeReply: (action, reply) => {
      if ((observeBag && action === 'MCGetBag') || (observeTrainingReceipts && (action === 'BuyAnimal' || action === 'RaiseCub'))) {
        return worker.observeRanchNativeReply(action, reply);
      }
    },
  });
  const metadata = {
    1040: { house: 'wo', name: '肉鸡' }, 1501: { house: 'pe', name: '羊' },
    111: { house: 'wo', name: '普通窝动物', nextTimes: [20, 10, 101, 15, 5, 900] },
  };
  const worker = new AccountWorker(1, session, cgi, { animal: (id) => metadata[id] }, { push() {} },
    FARM_DEFAULTS, { ...RANCH_DEFAULTS, ...ranch }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.isCubLocked = () => false;
  const menu = (targetId, label = '捐赠刷经验', expected = {}) => worker.executePopupAction(label, 'ranch', {
    menu: 'PastureMenu', targetId, ...expected,
  });
  const routes = () => calls.map(({ route }) => route);
  const start = () => {
    worker.status.state = 'working';
    worker.manualWork = { ranch: true, farm: true };
    worker.workPhase = { ranch: { state: 'working', revision: 1 }, farm: { state: 'working', revision: 1 } };
    worker.rememberOwnPasture(home);
    worker.smallLoop = async () => {};
  };
  const tick = (elapsed) => worker.checkRanchTrainingClock(elapsed);
  return { home, worker, menu, table, calls, routes, start, tick, advance: () => { clock++; } };
}

test('牧场自动训练先选第一只肉鸡，再按原版下次阶段时间选窝动物，最后回退到首只动物', () => {
  const house = (id) => id === 1501 ? 'pe' : 'wo';
  const sheep = { ...animal(2, 1501), growTimeNext: 9000 };
  const near = { ...animal(3, 111), status: 2, growTimeNext: 181 };
  const far = { ...animal(4, 111), status: 1, growTimeNext: 81, growTime: 20 };
  assert.equal(ranchAutomaticTrainingSerial([sheep, near, far], house), 4);
  assert.equal(ranchAutomaticTrainingSerial([sheep, { ...near, growTimeNext: 182 }, far], house), 3);
  assert.equal(ranchAutomaticTrainingSerial([sheep, near, far, animal(6, 1040), animal(7, 1040)], house), 6);
  assert.equal(ranchAutomaticTrainingSerial([sheep, far, animal('+$106', '4294968336')], house), 6);
  assert.equal(ranchAutomaticTrainingSerial([sheep, animal(5, 111)], house), 2);
  assert.equal(ranchAutomaticTrainingSerial([sheep, near], house, now - 182, now), 2);
  assert.equal(ranchAutomaticTrainingSerial([sheep, near], house, now - 180, now), 3);
  assert.equal(ranchAutomaticTrainingSerial([sheep, near, { ...far, status: '4294967297', growTimeNext: '$51' }], house), 4);
  assert.equal(ranchAutomaticTrainingSerial([], house), -1);
});

test('自动训练按记录时的 Delphi 日期比较阶段时点，目录缺项结束选栏', () => {
  const at = 1_800_000_000;
  const first = { ...animal(4, 111), status: 2, growTimeNext: 2 };
  const second = { ...animal(5, 111), status: 2, growTimeNext: 1 };
  rememberRanchStageReadTimes({ animal: [first] }, at);
  rememberRanchStageReadTimes({ animal: [second] }, at + 1);
  const house = id => id === 99999 ? undefined : 'wo';
  assert.equal(ranchAutomaticTrainingSerial([first, second], house, at, at), 5);

  const unknown = animal(6, 99999);
  const chicken = animal(7, 1040);
  assert.equal(ranchAutomaticTrainingSerial([first, unknown, chicken], house, at, at), -1);
  assert.equal(ranchAutomaticTrainingSerial([chicken, unknown], house, at, at), 7);
});

test('自动选栏遇到缺目录的首栏，会从无候选训练分支开始', async () => {
  const { start, tick, routes, table } = fixture({
    animals: [animal(4, 99999), animal(7, 1040)],
    ranch: { autoFreshExp: true, woAutoStock: false, peAutoStock: false },
  });
  table.set(bag, [[cub(1040, 1)]]);
  table.set(raise, [raised(1040, 8, 0)]);
  start();
  await tick(0);
  await tick(1000);
  assert.deepEqual(routes(), [enter, bag, raise, enter]);
});

for (const mode of ['手动训练', '自动训练', '关闭喂食', '工作阶段更换']) test(`训练续轮的罐头巡检：${mode}`, async () => {
  const due = (slot, id) => ({ ...animal(slot, id), status: 2, statusNext: 3, growTimeNext: 5 });
  const { worker, start, menu, tick, calls, table, routes } = fixture({
    animals: [due(3, 1040), due(9, 111), due(14, 111)],
    ranch: { useTool: true, autoFreshExp: mode === '自动训练', woAutoStock: false, peAutoStock: false },
    houses: { serverTime: { time: now } },
  });
  start();
  const started = Promise.withResolvers();
  const resume = Promise.withResolvers();
  table.set(donate, [given(), given(), given()]);
  table.set(raise, [() => { started.resolve(); return resume.promise; }, raised(1040, 9, 0)]);
  table.set(bag, [[cub(1040, 2)], [{ type: 7, tId: 6, amount: 2 }], [cub(1040, 1)]]);
  table.set('cgi_get_toollist', [[{ type: 7, id: 6, effect: 10, name: '罐头' }]]);
  table.set('cgi_feedcan', [{ ecode: 0 }]);
  if (mode === '自动训练') await tick(0);
  const training = mode === '自动训练' ? tick(1000) : menu(3);
  await started.promise;
  await worker.checkRanchOwnClock();
  await worker.checkRanchOwnClock();
  if (mode === '关闭喂食') worker.ranch = { ...worker.ranch, useTool: false };
  if (mode === '工作阶段更换') worker.workPhase.ranch.revision++;
  assert.deepEqual(routes(), [enter, donate, bag, raise]);
  resume.resolve(raised(1040, 9, 2));
  const result = await training;
  if (mode !== '自动训练') assert.equal(result.ok, true);
  const shouldFeed = mode === '手动训练' || mode === '自动训练';
  const feedRound = shouldFeed ? ['cgi_get_toollist', bag, 'cgi_feedcan', bag, enter] : [];
  assert.deepEqual(routes(), [enter, donate, bag, raise, ...feedRound, donate, raise, enter]);
  assert.deepEqual(calls.filter(call => call.route === 'cgi_feedcan').map(call => call.form.serial),
    shouldFeed ? ['14'] : []);
});

for (const outcome of ['经验未满', '购崽刷满', '巡检后无幼崽']) test(`补买回读后、放养前的罐头巡检（${outcome}）`, async () => {
  const full = outcome === '购崽刷满';
  const depleted = outcome === '巡检后无幼崽';
  const due = (slot, id) => ({ ...animal(slot, id), status: 2, statusNext: 3, growTimeNext: 5 });
  const { worker, start, menu, calls, table, routes } = fixture({
    animals: [due(3, 1040), due(14, 111)], ranch: { useTool: true }, houses: { serverTime: { time: now } }, observeBag: true,
  });
  start();
  const buying = Promise.withResolvers();
  const receipt = Promise.withResolvers();
  const inventory = [cub(1040, 30), { type: 7, tId: 6, amount: 1 }];
  table.set(donate, [given()]);
  table.set(bag, [[], inventory, depleted ? [] : inventory, inventory]);
  table.set(buy, [() => { buying.resolve(); return receipt.promise; }, { errorCode: 0, addExp: 0 }]);
  table.set(raise, [raised(1040, 9, 0)]);
  table.set('cgi_get_toollist', [[{ type: 7, id: 6, effect: 10, name: '罐头' }]]);
  table.set('cgi_feedcan', [{ ecode: 0 }]);
  await worker.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 6, effect: 10, name: '罐头' }] });
  const training = menu(3);
  await buying.promise;
  await worker.checkRanchOwnClock();
  receipt.resolve({ errorCode: 0, addExp: full ? 0 : 3 });
  assert.equal((await training).ok, true);
  const continuation = full ? [] : ['cgi_feedcan', bag, enter, donate];
  if (!full && !depleted) continuation.push(raise);
  if (depleted) continuation.push(buy, bag);
  assert.deepEqual(routes(), [enter, donate, bag, buy, bag, ...continuation, enter]);
  assert.deepEqual(calls.filter(row => row.route === 'cgi_feedcan').map(row => row.form.serial), full ? [] : ['14']);
});

test('牧场每天训练使用已锁定肉鸡，等待普通棚补栏，鲜读主页后续刷，并且同日只执行一次', async () => {
  const { home, worker, menu, table, routes, calls, start, tick, advance } = fixture({
    animals: [animal(3, 1040)], ranch: { autoFreshExp: true }, houses: { woNum: 1, peNum: 1 },
  });
  worker.isCubLocked = (kind, id) => kind === 'raise' && id === 1040;
  start();
  await tick(0);
  await tick(1000);
  assert.equal(worker.snapshot().ranch.trainingBusy, true);
  assert.match((await menu(3)).message, /正在自动捐赠刷经验/);
  assert.deepEqual(routes(), []);
  home.animal.push(animal(4, 1501));
  let release;
  const firstDonation = new Promise((resolve) => { release = resolve; });
  let entered;
  const donationStarted = new Promise((resolve) => { entered = resolve; });
  table.set(donate, [() => { entered(); return firstDonation; }, given()]);
  table.set(bag, [[cub(1040, 2)]]);
  table.set(raise, [raised(1040, 9, 2), raised(1040, 9, 0)]);
  const run = tick(2000);
  await donationStarted;
  assert.match((await menu(3)).message, /正在自动捐赠刷经验/);
  assert.deepEqual(routes(), [enter, donate]);
  let farmRan = false;
  worker.farmEngine.runCycle = async () => { farmRan = true; return true; };
  await worker.runDomainCycle('farm');
  await tick(3000);
  assert.equal(farmRan, true);
  assert.deepEqual(routes(), [enter, donate]);
  release(given());
  await run;
  assert.equal(worker.snapshot().ranch.trainingBusy, false);
  assert.deepEqual(routes(), [enter, donate, bag, raise, donate, raise, enter]);
  assert.deepEqual(calls.filter(({ route }) => route === donate).map(({ form }) => form.serial), ['3', '9']);
  await tick(4000);
  assert.equal(routes().length, 7);
  advance();
  await tick(5000);
  table.set(donate, [given()]);
  table.set(bag, [[]]);
  table.set(buy, [{ errorCode: 0, addExp: 0 }]);
  await tick(6000);
  assert.deepEqual(routes().slice(7), [enter, donate, bag, buy, bag, enter]);
});

for (const label of ['捐赠', '捐赠刷经验']) {
  test(`手动${label}等待捐赠回包时重新授权，旧结果不写入新会话`, async () => {
    const { home, worker, table, start, menu, routes } = fixture();
    const started = Promise.withResolvers(), receipt = Promise.withResolvers();
    table.set(donate, [() => { started.resolve(); return receipt.promise; }]);
    start();
    const oldRun = menu(4, label);
    await started.promise;
    worker.clearRanchSession();
    worker.session.uId = '80000000000000702';
    home.user.uId = worker.session.uId;
    start();
    const messages = [];
    worker.log = (channel, message) => messages.push([channel, message]);
    receipt.resolve(given());
    assert.equal((await oldRun).ok, false);
    assert.deepEqual(messages, []);
    assert.deepEqual(routes(), [enter, donate]);
    assert.equal(worker.snapshot().ranch.trainingBusy, false);
  });
}

test('手动捐赠已确认但最后一次首页仍在途，切号后只保留新首页', async () => {
  const { home, worker, table, start, menu, routes } = fixture();
  const started = Promise.withResolvers(), receipt = Promise.withResolvers();
  const oldHome = structuredClone(home);
  table.set(enter, [oldHome, () => { started.resolve(); return receipt.promise; }]);
  table.set(donate, [given()]);
  start();
  const oldRun = menu(4, '捐赠');
  await started.promise;
  worker.clearRanchSession();
  worker.session.uId = '80000000000000702';
  home.user.uId = worker.session.uId;
  home.animal = [animal(9, 1040)];
  start();
  const messages = [];
  worker.log = (channel, message) => messages.push([channel, message]);
  receipt.resolve(oldHome);
  assert.deepEqual(await oldRun, { ok: false, message: '账号会话已变化' });
  assert.deepEqual(messages, []);
  assert.deepEqual(routes(), [enter, donate, enter]);
  assert.deepEqual(worker.lastRawEnter.animal.map(row => row.serial), [9]);
});

test('切号可登记新训练，旧捐赠返回后不会清掉新账号的忙标志', async () => {
  const { worker, home, table, routes, calls, start, tick } = fixture({
    ranch: { autoFreshExp: true, woAutoStock: false, peAutoStock: false },
  });
  const oldReply = Promise.withResolvers(), newReply = Promise.withResolvers();
  const oldStarted = Promise.withResolvers(), newStarted = Promise.withResolvers();
  table.set(donate, [
    () => { oldStarted.resolve(); return oldReply.promise; },
    () => { newStarted.resolve(); return newReply.promise; },
  ]);
  start();
  await tick(0);
  const oldRun = tick(1000);
  await oldStarted.promise;
  worker.clearRanchSession();
  const newUid = '80000000000000702';
  worker.session.uId = newUid;
  home.user.uId = newUid;
  home.animal = [animal(9, 1040)];
  start();
  await tick(2000);
  assert.equal(worker.snapshot().ranch.trainingBusy, true);
  const newRun = tick(3000);
  assert.deepEqual(routes(), [enter, donate]);
  oldReply.resolve(given());
  await oldRun;
  await newStarted.promise;
  assert.equal(worker.snapshot().ranch.trainingBusy, true);
  assert.deepEqual(calls.filter(call => call.route === donate).map(({ form }) => [form.uIdx, form.serial]),
    [[uid, '4'], [newUid, '9']]);
  table.set(bag, [[cub(1040, 1)]]);
  table.set(raise, [raised(1040, 10, 0)]);
  newReply.resolve(given());
  await newRun;
  assert.deepEqual(routes(), [enter, donate, enter, donate, bag, raise, enter]);
  assert.equal(worker.snapshot().ranch.trainingBusy, false);
});

test('自动训练等待补栏时普通捐赠可单独提交，关闭自动训练后可手动训练', async () => {
  const { worker, menu, routes, table, start, tick } = fixture({
    ranch: { autoFreshExp: true, woAutoStock: true }, houses: { woNum: 2 },
  });
  start();
  await tick(0);
  assert.equal(worker.snapshot().ranch.trainingBusy, true);
  table.set(donate, [given()]);
  assert.equal((await menu(4, '捐赠')).ok, true);
  assert.deepEqual(routes(), [enter, donate, enter]);
  worker.ranch = { ...worker.ranch, autoFreshExp: false };
  assert.equal(worker.snapshot().ranch.trainingBusy, false);
  table.set(donate, [given()]);
  table.set(bag, [[cub(1501, 1)]]);
  table.set(raise, [raised(1501, 9, 0)]);
  assert.equal((await menu(4)).ok, true);
  assert.deepEqual(routes().slice(3), [enter, donate, bag, raise, enter]);
});

test('超容棚等待期间不派发训练，缓存满栏后再按新首页核对栏数与捐赠目标', async () => {
  const sheep = [3, 4, 5, 6].map(serial => animal(serial, 1501));
  const { worker, home, start, tick, table, calls, routes } = fixture({
    animals: sheep, ranch: { autoFreshExp: true, peAutoStock: true, woAutoStock: false },
    houses: { items: { 3: { lv: 1 } } },
  });
  start();
  await tick(0);
  await tick(1000);
  assert.deepEqual(routes(), []);

  worker.rememberOwnPasture({ ...home, animal: sheep.slice(1) });
  await tick(2000);
  assert.deepEqual(routes(), [enter]);
  home.animal = sheep.slice(1);
  worker.rememberOwnPasture(home);
  table.set(donate, [given()]);
  table.set(bag, [[cub(1040, 1)]]);
  table.set(raise, [raised(1040, 9, 0)]);
  await tick(3000);
  assert.deepEqual(routes(), [enter, enter, donate, bag, raise, enter]);
  assert.equal(calls[2].form.serial, '4');
});

test('牧场普通窝迟迟没补齐时超过 60 秒启动，放养回包未确认时当天停止续派', async () => {
  const { table, calls, routes, start, tick } = fixture({
    animals: [{ ...animal(6, 111), status: 2, growTimeNext: 180 }],
    ranch: { autoFreshExp: true }, houses: { woNum: 2 },
  });
  start();
  await tick(0);
  await tick(60_000);
  assert.deepEqual(routes(), []);
  table.set(donate, [given()]);
  table.set(bag, [[cub(1040, 2)]]);
  table.set(raise, [{ ecode: -5 }]);
  await tick(61_000);
  assert.deepEqual(routes(), [enter, donate, bag, raise, enter]);
  assert.equal(calls[1].form.serial, '6');
  await tick(62_000);
  assert.equal(routes().length, 5);
});

test('牧场收获后模式由窝最后一空位排任务，补到肉鸡后刷满并清理相同序号', async () => {
  const { worker, home, table, routes, calls, start, tick } = fixture({
    animals: [{ ...animal(6, 111), status: 6 }, animal(7, 111)],
    ranch: { autoFreshExpOnly: true, woSelect: 'bag', woAnimalId: 111, autoBuyFood: false, myHelp: false, myPost: false }, houses: { woNum: 2 },
  });
  start();
  await tick(0);
  assert.deepEqual(routes(), []);
  worker.runCurrentRanchBirdTree = async () => true;
  worker.checkRanchAtlas = async () => true;
  worker.checkRanchGoldBook = async () => true;
  worker.ranchHelpContext = () => ({ uId: uid, nowSec: () => now });
  worker.refreshRanchData = async () => { worker.rememberOwnPasture(home); return true; };
  worker.cgi.mcHarvestAnimals = async () => {
    home.animal = [home.animal[1]];
    return { ok: true, data: [1, [6]] };
  };
  table.set(bag, [[cub(1040, 3)], [cub(1040, 2)], [cub(1040, 2)]]);
  table.set(raise, [() => { home.animal.unshift(animal(8, 1040)); return raised(1040, 8, 3); }, raised(1040, 8, 0)]);
  table.set(donate, [given(), given()]);
  await worker.runDomainCycle('ranch');
  assert.deepEqual(routes(), [bag, raise, bag]);
  const due = worker.ranchTrainingProgress.wait.nextCheck;
  await tick(due - 1);
  assert.equal(routes().length, 3);
  await tick(due);
  assert.deepEqual(routes(), [bag, raise, bag, donate, bag, raise, donate]);
  assert.deepEqual(calls.filter(({ route }) => route === donate).map(({ form }) => form.serial), ['8', '8']);
});

test('最后一个窝位可使用已锁定肉鸡，备栏未确认时回读并进入训练等待', async () => {
  for (const action of [buy, raise]) {
    const { worker, home, table, routes, start, tick } = fixture({
      animals: [animal(7, 111)], houses: { woNum: 2 },
      ranch: { autoFreshExpOnly: true, woAutoStock: true, woSelect: 'bag', woAnimalId: 111,
        autoBuyFood: false, myHelp: false, myPost: false },
    });
    worker.isCubLocked = (kind, id) => kind === 'raise' && id === 1040;
    start();
    worker.runCurrentRanchBirdTree = async () => true;
    worker.checkRanchGoldBook = async () => true;
    worker.ranchHelpContext = () => ({ uId: uid, nowSec: () => now });
    let homeReads = 0;
    worker.refreshRanchData = async () => {
      homeReads++;
      worker.rememberOwnPasture(home);
      return true;
    };
    table.set(bag, [action === raise ? [cub(1040, 1)] : [], []]);
    table.set(action, [action === raise ? { ecode: -5 } : {}]);
    await worker.runDomainCycle('ranch');
    assert.deepEqual(routes(), [bag, action, bag]);
    assert.equal(homeReads, 1);
    const progress = worker.ranchTrainingProgress;
    assert.equal(progress.wait.mode, 'stock');
    assert.equal(progress.stoppedForDay, undefined);
    await tick(progress.wait.nextCheck);
    assert.deepEqual(routes(), [bag, action, bag]);
  }
});

test('捐赠训练按任一正库存放养，递减排序后的首个同号行，服务端拒绝时停止', async () => {
  const { menu, table, routes } = fixture();
  table.set(bag, [[{ ...cub(1501, 1), lv: 1 }, { ...cub(1501, '4294967296'), lv: 9 }]]);
  table.set(donate, [given(), given()]);
  table.set(raise, [raised(1501, 7, 1), { ecode: -5 }]);
  assert.equal((await menu(4)).ok, false);
  assert.deepEqual(routes(), [enter, donate, bag, raise, donate, raise, enter]);
});

async function advanceDonationRetries(t, retries) {
  for (let attempt = 0; attempt < retries; attempt++) {
    await new Promise(setImmediate);
    t.mock.timers.tick(1000);
  }
}

test('捐赠训练收到共用发送器返回的回包后检查库存，金币决定是否记捐赠成功', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  for (const [receipt, attempts, proceed, logged] of [
    [() => ({ money: '+$10', ecode: -7 }), 1, true, true],
    [() => ({ money: 4294967296, ecode: -7 }), 1, true, false], [() => ({}), 1, true, false], [() => false, 1, true, false],
    [() => ({ money: 16, ecode: -10000 }), 4, true, true],
    [() => ({ money: 16, errorContent: '请重新登录' }), 1, false, false],
    [() => new Response('{"money":16}', { status: 206 }), 4, false, false],
  ]) {
    const { table, routes, menu, worker } = fixture();
    const actions = [];
    worker.noteAction = label => actions.push(label);
    table.set(donate, Array.from({ length: attempts }, receipt));
    table.set(bag, [[cub(1501, 1)]]);
    table.set(raise, [raised(1501, 9, 0)]);
    const pending = menu(4);
    await advanceDonationRetries(t, attempts - 1);
    const result = await pending;
    assert.equal(result.ok, proceed);
    assert.equal(actions.includes('捐赠刷经验（序号 4）'), logged);
    assert.deepEqual(routes(), [enter, ...Array(attempts).fill(donate), ...(proceed ? [bag, raise] : []), enter]);
  }
});

test('普通捐赠等一秒重发同一栏，忽略部分 HTTP 正文，到普通业务回包停止', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { menu, calls, routes, table } = fixture();
  table.set(donate, [new Response('{"ecode":-10004}', { status: 206 }), new Response('{'),
    { ecode: '-$2710' }, { money: 16, ecode: -7 }]);
  const pending = menu(4, '捐赠');
  await new Promise(setImmediate);
  assert.deepEqual(routes(), [enter, donate]);
  t.mock.timers.tick(999);
  await new Promise(setImmediate);
  assert.deepEqual(routes(), [enter, donate]);
  t.mock.timers.tick(1);
  await advanceDonationRetries(t, 2);
  assert.equal((await pending).ok, true);
  assert.deepEqual(routes(), [enter, donate, donate, donate, donate, enter]);
  assert.deepEqual(calls.filter(({ route }) => route === donate).map(({ form }) => [form.serial, form.uIdx]),
    Array.from({ length: 4 }, () => ['4', uid]));
});

test('捐赠重试因工作许可或授权更换中断时，没有可记账的回包', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  for (const changeAuth of [false, true]) {
    const { worker, routes, table } = fixture({ trackRevision: true });
    let allowed = true;
    table.set(donate, [{ money: 99, errorType: 'timeOut' }, given()]);
    const pending = withAutomaticWork(() => allowed, () => worker.cgi.mcDonateAnimal(4, uid));
    await new Promise(setImmediate);
    if (changeAuth) worker.clearRanchSession();
    else allowed = false;
    t.mock.timers.tick(1000);
    const receipt = await pending;
    assert.equal(receipt.ranchWriteReturned, false);
    assert.deepEqual(routes(), [donate]);
  }
});

test('同栏放养到上限后清理一次，清理回执无金币仍回读首页', async () => {
  for (const [receipt, logged] of [[{}, false], [{ money: 4294967296 }, false], [{ money: '+$10', ecode: -7 }, true]]) {
    const { worker, table, calls, routes, menu } = fixture({ ranch: { autoFreshExpOnly: true, woSelect: 'topLevel' } });
    const actions = [];
    worker.noteAction = action => actions.push(action);
    table.set(donate, [given(), receipt]);
    table.set(bag, [[cub(1501, 1)]]);
    table.set(raise, [raised(1501, 4, 0)]);
    assert.equal((await menu(4)).ok, true);
    assert.equal(actions.includes('清理训练羊'), logged);
    assert.deepEqual(calls.filter(row => row.route === donate).map(row => row.form.serial), ['4', '4']);
    assert.deepEqual(routes(), [enter, donate, bag, raise, donate, enter]);
  }
});

test('训练使用当前背包并在续轮采纳新库存', async () => {
  const { worker, menu, table, routes } = fixture();
  const updateBag = () => worker.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(1501, 1)] });
  await updateBag();
  table.set(donate, [given(), async () => { await updateBag(); return given(); }]);
  table.set(raise, [raised(1501, 7, 1), raised(1501, 8, 0)]);
  assert.equal((await menu(4)).ok, true);
  assert.deepEqual(routes(), [enter, donate, raise, donate, raise, enter]);
});

test('训练首次读包返回前又收到幼崽库存，按较新的库存放养', async () => {
  const { worker, table, menu, routes } = fixture({ observeBag: true });
  table.set(donate, [given()]);
  table.set(bag, [[]]);
  table.set(raise, [raised(1501, 8, 0)]);
  const read = worker.cgi.getPasturePackage.bind(worker.cgi);
  worker.cgi.getPasturePackage = async () => {
    const earlier = await read();
    await worker.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(1501, 1)] });
    return earlier;
  };
  assert.equal((await menu(4)).ok, true);
  assert.deepEqual(routes(), [enter, donate, bag, raise, enter]);
});

test('牧场棚从选中序号开始刷羊，补 30 只，放养后以确认的序号继续', async () => {
  const { home, worker, menu, table, calls, routes } = fixture({ ranch: { autoFreshExpOnly: true } });
  table.set(donate, [given(), given(), given(), given()]);
  table.set(bag, [[cub(1040, 30)], [cub(1501, 30)]]);
  table.set(buy, [{ errorCode: 0, addExp: 3 }]);
  table.set(raise, [raised(1501, 9, 2), raised(1501, 9, 0)]);
  table.set(enter, [home, { ...home, animal: [] }]);
  assert.equal(worker.canWork('ranch'), false);
  const result = await menu(4, '捐赠刷经验', { cId: 1501, buyTime: now - 600 });
  assert.deepEqual(result, { ok: true, message: '棚捐赠刷经验完成，今日捐赠经验已刷满' });
  assert.deepEqual(routes(), [enter, donate, bag, buy, bag, donate, raise, donate, raise, donate, enter]);
  assert.deepEqual(calls.filter(row => row.route === donate).map(({ form }) => form.serial), ['4', '4', '9', '9']);
  assert.deepEqual(calls.filter(row => row.route === raise).map(({ form }) => [form.type, form.number, form.uIdx]),
    [['1501', '1', uid], ['1501', '1', uid]]);
  const params = calls.find(row => row.route === buy).form;
  assert.deepEqual([params.cId, params.cType, params.number], ['1501', '1', '30']);
  assert.deepEqual(worker.snapshot().ranch.animals, []);
});

test('训练按目录原文区分普通窝和金钻窝，四种建筑按原版选择幼崽', async () => {
  const catalog = parseAnimals(readFileSync(new URL('../../../xml/animal.xml', import.meta.url), 'utf8'));
  const lookup = id => catalog.find(row => row.id === id);
  assert.deepEqual([1040, 1501, 2002, 2001].map(id => lookup(id).houseLabel), ['窝', '棚', '金钻窝', '金钻棚']);
  for (const [id, expected] of [[1040,1040], [1501,1501], [2002,1501], [2001,1501]]) {
    const { menu, table, worker, calls } = fixture({ animals: [animal(14, id)] });
    worker.gamedata.animal = lookup;
    table.set(donate, [given()]);
    table.set(bag, [[cub(1040, 1), cub(1501, 1)]]);
    table.set(raise, [raised(expected, 9, 0)]);
    assert.equal((await menu(14)).ok, true);
    assert.deepEqual(calls.filter(call => call.route === raise).map(call => call.form.type), [String(expected)]);
  }
  const regular = catalog.find(row => row.houseLabel === '窝' && row.id !== 1040);
  const growing = (serial, id, time) => ({ ...animal(serial, id), status: 2, growTimeNext: time });
  assert.equal(ranchAutomaticTrainingSerial([growing(14, 2002, 999), growing(6, regular.id, 10)],
    id => ranchTrainingHouse(lookup(id))), 6);
});

test('训练刷满按窝设置决定保留，清理使用本轮原栏号', async () => {
  for (const [serial, ranch, cleanup] of [
    [6, { autoFreshExpOnly: true, woSelect: 'bag', woAnimalId: 1040 }, false],
    [7, { autoFreshExpOnly: true, woSelect: 'bagFirst' }, true],
  ]) {
    const { menu, table, routes, calls } = fixture({ animals: [animal(6, 111)], ranch });
    table.set(donate, [given(), given()]);
    table.set(bag, [[cub(1040, 1)]]);
    table.set(raise, [raised(1040, serial, 0)]);
    assert.equal((await menu(6)).ok, true);
    assert.deepEqual(routes(), [enter, donate, bag, raise, ...(cleanup ? [donate] : []), enter]);
    assert.deepEqual(calls.filter(row => row.route === donate).map(row => row.form.serial), cleanup ? ['6', '6'] : ['6']);
    assert.equal(calls[3].form.type, '1040');
  }
});

test('训练达到上限后清理结果未确认，仍读回首页并报告当天训练完成', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { worker, menu, table, routes } = fixture({
    animals: [animal(6, 111)], ranch: { autoFreshExpOnly: true, woSelect: 'topLevel' },
  });
  table.set(donate, [given(), ...Array.from({ length: 4 }, () => ({ ecode: -10000 }))]);
  table.set(bag, [[cub(1040, 1)]]);
  table.set(raise, [raised(1040, 7, 0)]);
  const pending = menu(6);
  await advanceDonationRetries(t, 3);
  const result = await pending;
  assert.equal(result.ok, true);
  assert.match(result.message, /今日捐赠经验已刷满.*清理未确认/);
  assert.equal(worker.experienceLimits.isFull('ranch', experienceDay(now)), true);
  assert.deepEqual(routes(), [enter, donate, bag, raise, donate, donate, donate, donate, enter]);
});

test('训练放养收到普通负码但经验上限已写入，按到限结束且不记放养成功', async () => {
  const { worker, menu, table, routes } = fixture({ observeTrainingReceipts: true });
  const actions = [];
  worker.noteAction = label => actions.push(label);
  table.set(donate, [given()]);
  table.set(bag, [[cub(1501, 1)]]);
  table.set(raise, [{ ecode: -7, addExp: '0' }]);
  const result = await menu(4);
  assert.equal(result.ok, true);
  assert.match(result.message, /今日捐赠经验已刷满/);
  assert.equal(actions.includes('放养羊刷经验'), false);
  assert.deepEqual(routes(), [enter, donate, bag, raise, enter]);
});

test('牧场整批购崽被明确拒绝后买一只，购买确认到限时重读库存再清原栏', async () => {
  const { menu, table, calls, routes } = fixture({ animals: [animal(4, 111)],
    ranch: { autoFreshExpOnly: true, woSelect: 'topLevel' } });
  table.set(donate, [given(), given()]);
  table.set(bag, [[], [cub(1040, 1)]]);
  table.set(buy, [{ errorCode: -5 }, { errorCode: 0, addExp: 0 }]);
  assert.equal((await menu(4)).ok, true);
  assert.deepEqual(routes(), [enter, donate, bag, buy, buy, bag, donate, enter]);
  assert.deepEqual(calls.filter(row => row.route === donate).map(row => row.form.serial), ['4', '4']);
  assert.deepEqual(calls.filter(row => row.route === buy).map(({ form }) => [form.cId, form.cType, form.number]),
    [['1040', '4', '30'], ['1040', '4', '1']]);
});

test('购崽回读期间变更当日上限，按回读结束时的标志收尾或续训', async () => {
  for (const changedToFull of [true, false]) {
    const { worker, menu, table, routes, calls } = fixture();
    table.set(donate, [given(), given()]);
    table.set(buy, [{ errorCode: 0, addExp: changedToFull ? 1 : 0 }]);
    table.set(bag, [[], () => {
      worker.experienceLimits.set('ranch', experienceDay(now), changedToFull);
      return [cub(1501, 2)];
    }]);
    table.set(raise, [raised(1501, 8, 0)]);
    assert.equal((await menu(4)).ok, true);
    assert.deepEqual(routes(), [enter, donate, bag, buy, bag, ...(changedToFull ? [] : [donate, raise]), enter]);
    assert.deepEqual(calls.filter(row => row.route === donate).map(row => row.form.serial), changedToFull ? ['4'] : ['4', '4']);
  }
});

test('放养回执扣经验后降到二级，下一轮不捐赠新栏位', async () => {
  const { worker, menu, table, routes } = fixture({ exp: 1200 });
  table.set(donate, [given()]);
  table.set(bag, [[cub(1501, 2)]]);
  table.set(raise, [async () => {
    const receipt = raised(1501, 8, -1);
    await worker.observeRanchNativeReply('RaiseCub', { ok: true, data: receipt });
    return receipt;
  }]);
  assert.match((await menu(4)).message, /3 级/);
  assert.deepEqual(routes(), [enter, donate, bag, raise, enter]);
});

test('同种动物重占同栏时按完整购买时间复核菜单目标', async () => {
  const { home, worker, menu, routes, table } = fixture({ animals: [
    { ...animal('+$104', 1501), buyTime: '9007199254740993' }, { ...animal(5, 111), buyTime: 0 },
  ] });
  await worker.refreshRanchData(true, true);
  const selected = worker.snapshot().ranch.animals[0];
  assert.equal(worker.snapshot().ranch.animals.length, 1);
  assert.equal(selected.sId, 4);
  assert.equal(selected.buyTime, '9007199254740993');
  home.animal[0].buyTime = '9007199254740992';
  assert.match((await menu(4, '捐赠', { cId: selected.cId, buyTime: selected.buyTime })).message, /动物已变化/);
  assert.deepEqual(routes(), [enter, enter]);
  table.set(donate, [given()]);
  assert.equal((await menu(4, '捐赠', { cId: selected.cId, buyTime: home.animal[0].buyTime })).ok, true);
  assert.deepEqual(routes(), [enter, enter, enter, donate, enter]);
  home.animal.push(animal(260, 111));
  assert.match((await menu(4, '捐赠', { cId: selected.cId, buyTime: home.animal[0].buyTime })).message, /动物已变化/);
  assert.deepEqual(routes().slice(5), [enter]);
});

test('普通动物列表以目录周期显示生产次数，区分下一阶段、饥饿和收获时点', async () => {
  const { worker } = fixture({ houses: { serverTime: { time: now } }, animals: [
    { ...animal(14, 111), status: 5, statusNext: 6, growTime: 71, growTimeNext: 8, hungry: true, totalCome: 987 },
    { ...animal(6, 111), status: 1, statusNext: 2, growTime: 71, growTimeNext: 8 },
    { ...animal(9, 111), status: 3, statusNext: 4, growTime: 71, growTimeNext: 8 },
    { ...animal(4, 111), status: 2, statusNext: 3, growTime: 70, growTimeNext: 0, hungry: true },
  ] });
  await worker.refreshRanchData(true, true);
  const rows = worker.snapshot().ranch.animals;
  assert.ok(rows.every(row => row.listHouse === 'wo'));
  assert.deepEqual(rows.map(row => [row.production, row.timing]), [
    ['3/6', { at: now + 8, suffix: '→饥饿→收获期', whenDue: '收获期' }],
    ['1/6', { at: now + 87, suffix: '', whenDue: '成长期' }],
    ['1/6', { at: now, suffix: '', whenDue: '生产中' }],
    ['2/6', { at: now, suffix: '→饥饿', whenDue: '生产期→饥饿' }],
  ]);
});

test('窝棚颜色只在原版记录日期的开区间内启用', async () => {
  const { worker, home } = fixture({ animals: [animal(3, 111), animal(8, 1501)] });
  for (const [day, offset, colored] of [[40000, 0, false], [40000, 1, true], [60000, -1, true], [60000, 0, false]]) {
    home.serverTime = { time: (day - 25569) * 86400 - 28800 + offset };
    await worker.refreshRanchData(true, true);
    assert.deepEqual(worker.snapshot().ranch.animals.map(row => row.listHouse), colored ? ['wo', 'pe'] : [undefined, undefined]);
  }
});

test('牧场手动训练复核等级和所选动物，手动普通捐赠只执行一次', async () => {
  const low = fixture({ exp: 1199 });
  assert.match((await low.menu(4)).message, /3 级/);
  assert.deepEqual(low.routes(), [enter]);
  const stale = fixture();
  assert.match((await stale.menu(4, '捐赠刷经验', { buyTime: now - 601 })).message, /已变化/);
  assert.deepEqual(stale.routes(), [enter]);
  stale.table.set(donate, [given()]);
  assert.equal((await stale.menu(4, '捐赠')).ok, true);
  assert.deepEqual(stale.routes().slice(1), [enter, donate, enter]);
});

test('手动训练使用已锁定的肉鸡或羊，背包的普通放养仍受本机锁限制', async () => {
  for (const [id, inStock] of [[1040, false], [1501, true]]) {
    const { worker, table, menu, routes, calls } = fixture({ animals: [animal(4, id)] });
    worker.isCubLocked = (kind, species) => kind === 'raise' && species === id;
    assert.match(await worker.raiseMcCub(id), /已锁定放养/);
    assert.deepEqual(routes(), []);

    table.set(donate, [given(), given()]);
    table.set(bag, inStock ? [[cub(id, 1)]] : [[], [cub(id, 30)]]);
    table.set(buy, [{ errorCode: 0, addExp: 1 }]);
    table.set(raise, [raised(id, 5, 0)]);
    assert.equal((await menu(4)).ok, true);
    assert.deepEqual(routes(), inStock ? [enter, donate, bag, raise, enter] : [enter, donate, bag, buy, bag, donate, raise, enter]);
    assert.equal(calls.find(row => row.route === raise)?.form.type, String(id));
  }
});

test('棚捐赠训练改购一只后用已读目录的羊价检查余额', async () => {
  const { home, worker, menu, table, calls } = fixture();
  home.user.money = 199;
  home.serverTime = { time: now };
  const reasons = [];
  worker.handleRanchFundsShortage = reason => reasons.push(reason);
  const price = value => worker.observeRanchNativeReply('GetAnimals', { ok: true, data: [{ cId: '4294968797', price: value }], raw: '', message: '' });
  await price(199);
  table.set(donate, [given()]);
  table.set(bag, [[]]);
  table.set(buy, [{ errorCode: -9 }, async () => {
    await price('9007199254741192');
    return { errorCode: -9, direction: '等级不符' };
  }]);
  assert.equal((await menu(4)).ok, false);
  assert.deepEqual(calls.filter(row => row.route === buy).map(({ form }) => form.number), ['30', '1']);
  assert.equal(reasons.length, 2);
  assert.match(reasons[0], /金币不足/);
  assert.match(reasons[1], /回包/);
});

test('训练续轮取放养回执首只动物的有符号栏号，完整保留大于 255 的有效值', async () => {
  for (const [serial, next] of [['9007199254741251', 259], ['"+$109"', 265], ['4294967295', -1],
    ['4294967296', 0], ['""', 4]]) {
    const { menu, calls, table } = fixture();
    table.set(donate, [given(), given()]);
    table.set(bag, [[cub(1501, 2)]]);
    table.set(raise, [new Response(`{"ecode":0,"addExp":2,"animal":[{"cId":9007199254742493,"serial":${serial}},{"cId":1501,"serial":7}]}`),
      raised(1501, 9, 0)]);
    assert.equal((await menu(4)).ok, true);
    assert.equal(calls.filter(call => call.route === raise).length, 2);
    assert.deepEqual(calls.filter(call => call.route === donate).map(call => call.form.serial),
      next <= 0 ? ['4'] : ['4', String(next)]);
  }
});

test('训练按经验文本结束，购崽和放养的 0.5 到限，文本 00 可续轮', async () => {
  for (const source of ['买', '养']) {
    for (const [value, full] of [[0.5, true], ['00', false]]) {
      const { menu, calls, table } = fixture();
      table.set(donate, [given(), given()]);
      table.set(bag, source === '买' ? [[], [cub(1501, 2)]] : [[cub(1501, 2)]]);
      table.set(buy, [{ errorCode: 0, addExp: value }]);
      table.set(raise, source === '买' ? [raised(1501, 9, 0)]
        : [raised(1501, 9, value), raised(1501, 10, 0)]);
      assert.equal((await menu(4)).ok, true);
      const count = calls.filter(call => call.route === raise).length;
      assert.equal(count, (source === '养' ? 1 : 0) + (full ? 0 : 1));
    }
  }
});

test('训练购崽先重试原数量，只按移交购买函数的负业务码改单；放养缺序号时沿用原栏', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  for (const [receipt, attempts, changeToOne] of [
    [{ ecode: -10000 }, 4, false], [{ errorCode: -5, ecode: -10000 }, 4, true],
    [{ errorCode: -5, errorType: 'timeout' }, 1, true],
  ]) {
    const { menu, table, routes, calls } = fixture();
    table.set(donate, [given()]);
    table.set(bag, [[], []]);
    table.set(buy, [...Array(attempts).fill(receipt), { errorCode: -8 }]);
    const pending = menu(4);
    await advanceDonationRetries(t, attempts - 1);
    assert.equal((await pending).ok, false);
    assert.deepEqual(routes(), [enter, donate, bag, ...Array(attempts + Number(changeToOne)).fill(buy), bag, enter]);
    assert.deepEqual(calls.filter(row => row.route === buy).map(row => row.form.number),
      [...Array(attempts).fill('30'), ...(changeToOne ? ['1'] : [])]);
  }
  const unknownSerial = fixture();
  unknownSerial.table.set(donate, [given(), given()]);
  unknownSerial.table.set(bag, [[cub(1501, 2)]]);
  unknownSerial.table.set(raise, [{ ecode: 0, addExp: 3, animal: [] }, raised(1501, 8, 0)]);
  assert.equal((await unknownSerial.menu(4)).ok, true);
  assert.deepEqual(unknownSerial.routes(), [enter, donate, bag, raise, donate, raise, enter]);
  assert.deepEqual(unknownSerial.calls.filter(row => row.route === donate).map(row => row.form.serial), ['4', '4']);
});

test('训练购崽重试未确认，回读有货后续轮且不计购崽成功', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { worker, menu, table, routes, calls } = fixture();
  const actions = [];
  worker.noteAction = label => actions.push(label);
  table.set(donate, [given(), given()]);
  table.set(bag, [[], [cub(1501, 1)]]);
  table.set(buy, Array.from({ length: 4 }, () => ({ ecode: -10000 })));
  table.set(raise, [raised(1501, 8, 0)]);

  const pending = menu(4);
  await advanceDonationRetries(t, 3);
  assert.equal((await pending).ok, true);
  assert.deepEqual(routes(), [enter, donate, bag, buy, buy, buy, buy, bag, donate, raise, enter]);
  assert.deepEqual(calls.filter(call => call.route === buy).map(call => call.form.number), ['30', '30', '30', '30']);
  assert.equal(actions.includes('补买羊刷经验'), false);
  assert.equal(actions.includes('放养羊刷经验'), true);
});

test('牧场训练在账号动物队列内执行，跨日时不再捐赠已放养个体', async () => {
  const { worker, menu, routes, table, advance } = fixture();
  let release;
  const background = worker.withRanchAnimals(() => new Promise(resolve => { release = resolve; }));
  const pending = menu(4);
  assert.match((await menu(4, '捐赠')).message, /正在操作/);
  assert.deepEqual(routes(), []);
  table.set(donate, [given()]);
  table.set(bag, [[cub(1501, 2)]]);
  table.set(raise, [() => { advance(); return raised(1501, 9, 2); }]);
  release();
  await background;
  assert.match((await pending).message, /已停止/);
  assert.deepEqual(routes(), [enter, donate, bag, raise, enter]);
});

test('手动训练时仅接受带个体身份的普通捐赠，出队时重新核对被选动物', async () => {
  for (const replaced of [false, true]) {
    const target = animal(14, 111);
    const { home, worker, menu, routes, table, calls } = fixture({ animals: [animal(4, 1501), target] });
    const started = Promise.withResolvers();
    const resume = Promise.withResolvers();
    table.set(donate, [given(), given()]);
    table.set(bag, [[cub(1501, 1)]]);
    table.set(raise, [() => { started.resolve(); return resume.promise; }]);
    const training = menu(4);
    await started.promise;
    assert.equal(worker.snapshot().ranch.trainingBusy, true);
    assert.equal(worker.snapshot().ranch.animalMenuBusy, false);
    const pending = menu(14, '捐赠', { cId: target.cId, buyTime: target.buyTime });
    assert.equal(worker.snapshot().ranch.animalMenuBusy, true);
    assert.equal((await menu(4)).ok, false);
    assert.deepEqual(routes(), [enter, donate, bag, raise]);
    if (replaced) home.animal[1] = { ...target, buyTime: target.buyTime + 1 };
    resume.resolve(raised(1501, 9, 0));
    assert.equal((await training).ok, true);
    assert.equal((await pending).ok, !replaced);
    assert.deepEqual(calls.filter(call => call.route === donate).map(call => call.form.serial), replaced ? ['4'] : ['4', '14']);
    assert.equal(worker.snapshot().ranch.trainingBusy, false);
    assert.equal(worker.snapshot().ranch.animalMenuBusy, false);
  }
});
