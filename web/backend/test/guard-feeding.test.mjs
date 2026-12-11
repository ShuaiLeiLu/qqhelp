import assert from 'node:assert/strict';
import test from 'node:test';
import { NC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { feedDesktopMagicGuards } from '../src/workers/modules/guardFeeding.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const gamedata = new GameData();
await gamedata.refresh();
const catalog = gamedata.magicGuardFruitCatalog();
const animal = (heroIndex, heroLevel, heroExp, leftPhysical = 300, spriteLevel = []) => ({
  heroIndex, heroId: heroIndex + 10, heroLevel, heroExp, physical: 300, leftPhysical, spriteLevel,
});

function fixture({ heroes, stock, show, options = {}, replies = [], heroCode = 0, stockCode = 0 }) {
  const calls = [];
  const published = [];
  let enabled = true;
  const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
    const parsed = new URL(url);
    const act = parsed.searchParams.get('act');
    if (act === new URL(NC_ACTIONS.NCMPHero.url).searchParams.get('act')) return Response.json({ ecode: heroCode, hero: heroes });
    if (act === new URL(NC_ACTIONS.NCMPCrop.url).searchParams.get('act')) {
      return Response.json({ ecode: stockCode, crop: stock.map(([crop_id, crop_num]) => ({ crop_id, crop_num })) });
    }
    assert.equal(act, '2010007');
    const fields = new URLSearchParams(init.body);
    calls.push(['index', 'id', 'num'].map((key) => Number(fields.get(key))));
    assert.ok(replies.length, '喂养动作不应多发');
    return Response.json(replies.shift());
  } });
  return { calls, published, stop: () => { enabled = false; }, context: {
    cgi: client, home: { show }, catalog, active: () => enabled,
    options: { mpAddFood: true, mpUseTool: true, mpToolTarget: '最低级', ...options },
    onHeroes: (rows) => published.push(rows), log() {}, wait: async () => {},
  } };
}

test('魔法池先补体力再喂经验，按配置目录和首页出战顺序发原版表单', async () => {
  const state = fixture({
    heroes: [animal(22, 19, 75, 75), animal(41, 19, 100, 120), animal(65, 1, 0, 0)], show: [41, 22, 0],
    stock: [[4, 3], [5, 3], [6, 5], [3, 1], [7, 2], [14, 20]],
    replies: [{ ecode: 0, leftPhysical: 220 }, { ecode: 0, leftPhysical: 270 }, { ecode: 0, leftPhysical: 275 },
      { ecode: 0, level: 19, heroExp: 195 }, { ecode: 0, level: 19, heroExp: 220 }, { ecode: 0, level: 19, heroExp: 245 }],
  });
  assert.equal(catalog.get(6).gain, 500);
  assert.equal(catalog.get(7).gain, 120);
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, [[41, 5, 1], [41, 4, 1], [22, 5, 2], [22, 7, 1], [41, 7, 1], [22, 3, 1]]);
  assert.deepEqual(state.published.at(-1).map(({ index }) => index), [41, 22]);
  assert.equal(state.published.at(-1).find(({ index }) => index === 41).leftPhysical, 270);
});

test('同一守卫重复出战时按当前槽位更新体力，两行共用果实库存', async () => {
  const state = fixture({
    heroes: [animal(41, 30, 0, 200)], show: [41, 41], stock: [[5, 2]],
    replies: [{ ecode: 0, leftPhysical: 300 }, { ecode: 0, leftPhysical: 275 }],
  });
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, [[41, 5, 1], [41, 5, 1]]);
  assert.deepEqual(state.published.map(rows => rows.map(h => h.leftPhysical)), [[300, 200], [300, 275]]);
});

test('喂养库存按果实编号覆盖，最后一行数量为零时不消耗该果实', async () => {
  const state = fixture({
    heroes: [animal(41, 30, 0, 100)], show: [41], stock: [[5, 2], [4, 2], [5, 0], [4, 1]],
    replies: [{ ecode: 0, leftPhysical: 150 }],
  });
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, [[41, 4, 1]]);
});

test('同为十点的经验果按原版键顺序优先使用 13 号', async () => {
  for (const stock of [[[1, 1], [13, 1]], [[13, 1], [1, 1]]]) {
    const state = fixture({
      heroes: [animal(41, 29, 0)], show: [41], stock,
      replies: [{ ecode: 0, level: 30, heroExp: 0 }],
    });
    await feedDesktopMagicGuards(state.context);
    assert.deepEqual(state.calls, [[41, 13, 1]]);
  }
});

test('喂养更新保留完整出战名单，成功读取空名单清除旧行', async () => {
  const heroes = [{ ...animal(22, 1, 0), heroId: 0 }, animal(41, 30, 0, 200)];
  const state = fixture({ heroes, show: [22, 41], stock: [[5, 1]], replies: [{ ecode: 0, leftPhysical: 300 }] });
  let displayed;
  state.context.onRead = rows => { displayed = rows.map(row => row.index); };
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(displayed, [22, 41]);
  assert.deepEqual(state.published.at(-1).map(row => row.index), [22, 41]);
  assert.deepEqual(state.calls, [[41, 5, 1]]);
  heroes.length = 0;
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(displayed, []);
  assert.equal(state.published.length, 1);
});

test('经验果最高级策略按当前经验打破同级并列，使用精灵提高的等级上限', async () => {
  const state = fixture({
    heroes: [animal(41, 34, 200, 300, [1, -1]), animal(22, 34, 300, 300, [1]), animal(65, 35, 50, 300, [1])],
    show: [65, 41, 22], stock: [[7, 2]], options: { mpAddFood: false, mpToolTarget: '最高级' },
    replies: [{ ecode: '0', level: 35, heroExp: 420 }, { ecode: 0, level: 35, heroExp: 320 }],
  });
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, [[22, 7, 1], [41, 7, 1]]);
  assert.ok(state.published.at(-1).every(({ level }) => level === 35));
});

test('补体力明确失败后继续下一守卫，确认回包缺少体力时写零并继续经验果', async () => {
  const state = fixture({
    heroes: [animal(41, 25, 1, 125), animal(22, 1, 1, 100), animal(30, 5, 1, 50)],
    show: [41, 22, 30], stock: [[5, 2], [7, 1]],
    replies: [{ ecode: -2 }, { ecode: 0 }, { ecode: 0, level: 1, heroExp: 121 }],
  });
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, [[41, 5, 1], [22, 5, 2], [22, 7, 1]]);
  assert.equal(state.published[0].find(row => row.index === 22).leftPhysical, 0);
});

test('喂养保留库存整数和原版成功码，塔内同号槽共用第一条守卫数据', async () => {
  const first = { ...animal(41, 30, 0, '4294967496'), physical: '4294967596' };
  const state = fixture({
    heroes: [first, animal(41, 30, 0, 0)], show: [41, 41], stock: [[5, '9007199254740993'], ['05', 0]],
    heroCode: 0.5, stockCode: 0.5, replies: [{ ecode: 0.5, leftPhysical: '4294967596' }],
  });
  state.context.tower = true;
  state.context.options.mpUseTool = false;
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, [[41, 5, 1]]);
  assert.deepEqual(state.published[0].map(row => row.leftPhysical), [300, 300]);
});

test('等待发包期间停工后不再消耗守卫果实', async () => {
  const state = fixture({ heroes: [animal(41, 25, 1, 100)], show: [41], stock: [[5, 2]] });
  state.context.wait = async () => state.stop();
  await feedDesktopMagicGuards(state.context);
  assert.deepEqual(state.calls, []);
});

test('普通喂养成功后按新首页的守卫和库存继续，重复快照结束本次处理', async () => {
  const home = { ecode: 0, show: [41], land: [] };
  const snapshots = [{ stamina: 100, stock: 1 }, { stamina: 200, stock: 1 }, { stamina: 200, stock: 1 }];
  const requests = [];
  let current = snapshots.shift();
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { mpAddFood: true, mpUseTool: false, mpToolTarget: '最低级' }, gamedata,
    status: { farm: { magicPool: { heroes: [] } } }, log() {},
    ranchAuthRevision: 1, magicPoolHomeReadId: 0, magicPoolHomeAppliedId: 0,
    session: { loggedIn: true, now: () => 1_700_000_000_000 },
    cgi: {
      async callNC(action) {
        requests.push(action);
        if (action === 'NCMPXYHome') return { ok: true, data: { ecode: 0, rankaward: 1, daycount: 0 } };
        return { ok: true, data: { ecode: 0, hero: [animal(41, 25, 1, current.stamina)] } };
      },
      async getMagicCrops() {
        requests.push('NCMPCrop');
        return { ok: true, data: { ecode: 0, crop: [{ crop_id: 5, crop_num: current.stock }] } };
      },
      async callNCOnce(action, fields) {
        requests.push([action, fields]);
        return { ok: true, data: { ecode: 0, leftPhysical: current.stamina + 100 } };
      },
      async getMagicLand() {
        requests.push('NCMPHome');
        current = snapshots.shift();
        assert.ok(current);
        return { ok: true, data: home };
      },
    },
  });
  await worker.feedMagicGuardsFromHome(home, () => true);
  const feed = ['NCMPAddFood', { index: 41, id: 5, num: 1 }];
  assert.deepEqual(requests, [
    'NCMPHero', 'NCMPCrop', feed, 'NCMPXYHome', 'NCMPHome',
    'NCMPHero', 'NCMPCrop', feed, 'NCMPXYHome', 'NCMPHome', 'NCMPHero', 'NCMPCrop',
  ]);
  assert.equal(worker.status.farm.magicPool.heroes[0].leftPhysical, 200);
  assert.equal(worker.guardOperation, undefined);
});

test('只喂经验果成功也回读首页，采用新的守卫和库存', async () => {
  const heroes = [animal(41, 29, 0)];
  const stock = [[7, 1]];
  const state = fixture({
    heroes, show: [41], stock, options: { mpAddFood: false },
    replies: [{ ecode: 0.5, level: '4294967326', heroExp: '9007199254740993' }],
  });
  let reads = 0;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: state.context.options, gamedata, status: { farm: { magicPool: { heroes: [] } } }, log() {},
    cgi: state.context.cgi,
    async readMagicPoolHome() {
      reads++;
      heroes[0] = animal(41, 30, 1);
      stock.length = 0;
      return { readId: 1, reply: { ok: true, data: { ecode: 0, show: [41], land: [] } } };
    },
    hydrateMagicPoolHome: () => true,
  });
  await worker.feedMagicGuardsFromHome(state.context.home, () => true);
  assert.deepEqual(state.calls, [[41, 7, 1]]);
  assert.equal(reads, 1);
  assert.equal(worker.status.farm.magicPool.heroes[0].level, 30);
});

test('守卫、库存和喂养回包只接受原版的单字符零', async () => {
  for (const stage of ['heroCode', 'stockCode', 'feed']) {
    for (const code of ['00', '-0']) {
      const state = fixture({
        heroes: [animal(41, 30, 0, 200)], show: [41], stock: [[5, 2]],
        [stage]: code, replies: [{ ecode: code, leftPhysical: 250 }],
      });
      await feedDesktopMagicGuards(state.context);
      assert.deepEqual(state.calls, stage === 'feed' ? [[41, 5, 1]] : []);
      assert.equal(state.published.length, 0);
    }
  }
});
