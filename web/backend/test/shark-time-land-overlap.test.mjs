import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtempSync, readFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { LandPlantSession } from '../src/shark/landPlant.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { SharkTimeFarmRunner } from '../src/shark/timeFarm.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

function functions(file, hash) {
  const bytes = readFileSync(new URL('../../../_shark/' + file, import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return readFunctions(bytes).rows;
}
const tomato = '农•时光[番茄]@0.0.1/src/';
const tomatoDig = functions(tomato + 'handle.jsc', '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161')
  .find(row => row.offset === 10514).source;
const tomatoHelpers = functions(tomato + 'plantEngine.jsc', '68675e4df0b7df0105f63a1aef5d3e28209078ba1c14fcef2110ec813ffc11e8')
  .filter(row => ['timeDig', 'timeDigBatch'].includes(row.name)).map(row => row.source).join('\n');
const ringDig = functions('农场土地种植[戒]@1.6.3/handle.jsc', '496c574b217544c8989bddd31ab8f99479947c8c24df1ea240fe8e973081ec7c')
  .find(row => row.offset === 6726).source;

async function replay(useOriginal, order, selection, landIds = [8, 25]) {
  const plots = landIds.map(landid => ({ landid, a: 6085, b: 1 }));
  const trace = [], removed = [];
  for (const plugin of order) {
    const land = selection[plugin];
    function request(fields) {
      trace.push([plugin, fields.act, fields.landid]);
      if (fields.act === 'index') return { ecode: 0, res: { farmlandstatus: structuredClone(plots) } };
      assert.equal(fields.act, 'dig');
      for (const id of String(fields.landid).split(',').map(Number)) {
        const plot = plots.find(item => Number(item.landid) === id);
        if (plot.a) removed.push(id);
        Object.assign(plot, { a: 0, b: 0 });
      }
      return { ecode: 0 };
    }
    const index = () => request({ act: 'index' });
    const path = 'cgi_farm_time_space';
    if (useOriginal) {
      if (plugin === '02') {
        await runInNewContext(tomatoHelpers + '\n(' + tomatoDig + ')()', {
          lanid: land, logger: { log() {}, error: assert.fail }, addTimeLog() {}, runTimeSync: index,
          ncApi: { timeSpaceIndex: index, timeSpaceDig: landid => request({ act: 'dig', landid }) },
        });
      } else {
        await runInNewContext('(' + ringDig + ')("sg", land)', {
          land, logger: { log() {} }, actpost(_mode, _label, url, fields) {
            assert.equal(url, '{!nc}' + path);
            return request(fields);
          },
        });
      }
      continue;
    }
    const cgi = { async callShark(channel, endpoint, fields) {
      assert.equal(channel, 'nc');
      assert.equal(endpoint, path);
      return { ok: true, data: request(fields) };
    } };
    const ctx = { cgi, qq: 'fixture', uid: 'fixture', now: () => 10000, log() {}, wait() {} };
    const result = plugin === '02'
      ? await new SharkTimeFarmRunner({ ...ctx, owner: () => ctx, cropGrowth: () => [], onHome() {}, onAction() {} }).panel('dig', {}, land)
      : await new LandPlantSession().run(ctx, {}, { action: 'dig', time: true, land });
    assert.equal(result.ok, true, result.summary);
  }
  return { trace, removed, plots };
}

for (const order of [['02', '06'], ['06', '02']]) {
  for (const [mode, selection] of [
    ['同一地块', { '02': 8, '06': 8 }], ['不同地块', { '02': 8, '06': 25 }], ['全场', {}],
  ]) {
    test(order.join('→') + ' 手动铲除时光土地：' + mode, async () => {
      const original = await replay(true, order, selection);
      assert.deepEqual(await replay(false, order, selection), original);
      const writes = original.trace.filter(([, act]) => act === 'dig').map(([, , land]) => land);
      if (mode === '同一地块') {
        assert.deepEqual(writes, [8, 8]);
        assert.deepEqual(original.removed, [8]);
      } else if (mode === '不同地块') {
        assert.deepEqual(writes, order.map(plugin => selection[plugin]));
        assert.deepEqual(original.removed, writes);
      } else {
        assert.deepEqual(writes, order[0] === '02' ? ['8,25', 8, 25] : [8, 25, '8,25']);
        assert.deepEqual(original.removed, [8, 25]);
      }
    });
  }
}

test('两包铲除按数字选择，但保留首页文本编号和批量表单中的前导零', async () => {
  const order = ['02', '06'];
  for (const [selection, expected] of [
    [{ '02': 8, '06': 8 }, ['008', '008']],
    [{}, ['008,025', '008', '025']],
  ]) {
    const original = await replay(true, order, selection, ['008', '025']);
    assert.deepEqual(await replay(false, order, selection, ['008', '025']), original);
    assert.deepEqual(original.trace.filter(([, act]) => act === 'dig').map(([, , land]) => land), expected);
  }
});

// Exercise the same manual entries as the dig replay. Both implementations get fresh,
// isolated copies of the same farm. Only the simulated server owns inventory and plots.
const tomatoRipen = functions(tomato + 'handle.jsc', '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161')
  .find(row => row.offset === 12161).source;
const ringRipen = functions('农场土地种植[戒]@1.6.3/handle.jsc', '496c574b217544c8989bddd31ab8f99479947c8c24df1ea240fe8e973081ec7c')
  .find(row => row.offset === 8255).source;
const ripenSources = {};
for (const [plugin, file, hash] of [
  ['02', tomato + 'plantEngine.jsc', '68675e4df0b7df0105f63a1aef5d3e28209078ba1c14fcef2110ec813ffc11e8'],
  ['06', '农场土地种植[戒]@1.6.3/src/logic.jsc', '0ea46f232255392e91cb1490364beebc7580eb16369c1b16ff54049cedd4a040'],
]) {
  const rows = functions(file, hash);
  ripenSources[plugin] = ['backpack', 'timeFertilizes', 'secondsRipeTime'].map(name => rows.find(r => r.name === name).source).join('\n');
}
const apiRows = functions(tomato + 'ncApi.jsc', 'fa079a4ff80aac00d59fe363838683f5574f8fc74627a9d044d31275cfdebb21');
const apiMethods = ['getUserSeed', 'timeSpaceIndex', 'timeSpaceFertilize'].map(name =>
  apiRows.find(r => r.source.startsWith('async ' + name + '(')).source).join(',\n');
const now = 1800000000;
// NCdata_zh_CN.xml, 占城籼稻 6085. At age 299 only the final pre-maturity step remains.
const growth = [101, 150, 200, 250, 300, 2000000000];
const tools = [
  { tId: 30, tName: '普通有机化肥', time: 3600, amount: 0 },
  { tId: 31, tName: '高速有机化肥', time: 9000, amount: 0 },
];

async function fertilizerReplay(original, order, scenario) {
  const amounts = [...scenario.stock];
  const plots = [8, 25].map(landid => ({ landid, a: 6085, s: 0, j: 0, b: 5, q: now - 299 }));
  if (scenario.twoStages) Object.assign(plots[0], {b:4, q:now-249});
  if (scenario.openingStage !== undefined) Object.assign(plots[0], { b: scenario.openingStage, q: now - 301 });
  const steps = [];
  for (const [index, plugin] of order.entries()) {
    const land = scenario.targets[index];
    const reads = [], writes = [];
    const rule = { time_ripen_tool: scenario.configured };
    function request(url, fields) {
      if (fields.act === 'index') {
        assert.equal(url, '{!nc}cgi_farm_time_space');
        reads.push(['home', ...plots.map(plot => plot.b)]);
        return { ecode: 0, res: { farmlandstatus: structuredClone(plots) } };
      }
      if (fields.act === 'getUserSeed') {
        assert.equal(url, '{!ncf}cgi_farm_getuserseed');
        assert.equal(fields.mod, 'repertory');
        reads.push(['bag', ...amounts]);
        return tools.map((tool,i) => ({ tId: tool.tId, tName: tool.tName, amount: amounts[i] })).filter(item => item.amount > 0);
      }
      assert.equal(url, '{!nc}cgi_farm_time_space');
      assert.equal(fields.act, 'fertilize');
      const plot = plots.find(item => item.landid === fields.landid);
      const slot = tools.findIndex(tool => tool.tId === fields.toolid);
      assert.ok(plot && slot >= 0, 'unknown land or tool');
      assert.ok(amounts[slot] > 0, 'attempted to use depleted stock');
      assert.ok(plot.b === 4 || plot.b === 5, 'already mature at selection');
      // Explicit business refusal for land 8; leave its crop and stock untouched.
      if (scenario.refuse && plot.landid === 8) {
        writes.push([plot.landid, fields.toolid, -6]);
        return { ecode: -6, direction: '施肥失败' };
      }
      amounts[slot]--;
      plot.b++;
      plot.q = now - (plot.b === 6 ? 301 : 251);
      writes.push([plot.landid, fields.toolid, 0]);
      return { ecode: 0 };
    }
    if (original) {
      const actpost = (_sec, _message, url, fields) => request(url, fields);
      const context = {
        lanid: land, player: { rule }, fertilizerTools: tools, seedList: [], sleep: [],
        logger: { log() {}, error: assert.fail }, timestamp: () => now, time: { getTime: () => now },
        utils: { getCropConfigs({id}) { assert.equal(id, 6085); return [{cropGrow:growth.join(',')}]; } },
        bizUtils: { actpost }, actpost, addTimeLog() {},
        runTimeSync: () => request('{!nc}cgi_farm_time_space', {act:'index'}),
      };
      const entry = plugin === '02' ? 'const ncApi = {' + apiMethods + '};\n(' + tomatoRipen + ')()' : '(' + ringRipen + ')(lanid)';
      await runInNewContext(ripenSources[plugin] + '\n' + entry, context);
    } else {
      const ctx = { now: () => now, uid:'offline', qq:'offline', log() {}, cgi: {
        async callShark(channel, endpoint, fields) {
          const data = request('{!' + channel + '}' + endpoint, fields);
          return {ok: data.ecode === undefined || data.ecode === 0, data, message: data.direction ?? 'ok'};
        },
      }};
      const cropGrowth = id => { assert.equal(id, 6085); return growth; };
      const result = plugin === '02'
        ? await new SharkTimeFarmRunner({...ctx, cropGrowth, onHome() {}, onAction() {}}).panel('ripen', rule, land)
        : await new LandPlantSession().run({...ctx, crop: id => ({growthStageSeconds:cropGrowth(id)})}, {}, {action:'ripe', time:true, land});
      assert.equal(result.ok, !writes.some(([, , code]) => code !== 0), result.summary);
    }
    steps.push({plugin, reads, writes, amounts:[...amounts], stages:plots.map(plot => plot.b)});
  }
  return steps;
}

for (const order of [['02','06'], ['06','02']]) {
  // 02 can explicitly select #31 even when #30 is available. 06 selects by duration and ID.
  const preferred = order.map(plugin => plugin === '02' ? 31 : 30);
  for (const scenario of [
    {name:'同地先熟后跳过', targets:[8,8], stock:[1,1], configured:31, writes:[[[8,preferred[0],0]],[]], stages:[6,5]},
    {name:'同地剩两阶段', targets:[8,8], stock:[1,1], configured:31, twoStages:true,
      writes:order[0] === '02' ? [[[8,31,0]],[[8,30,0]]] : [[[8,30,0],[8,31,0]],[]], stages:[6,5]},
    {name:'异地各用一份', targets:[8,25], stock:[1,1], configured:31, writes:[[[8,preferred[0],0]],[[25,preferred[1],0]]], stages:[6,6]},
    {name:'同地最后一份', targets:[8,8], stock:[1,0], configured:30, writes:[[[8,30,0]],[]], stages:[6,5]},
    {name:'异地最后一份', targets:[8,25], stock:[1,0], configured:30, writes:[[[8,30,0]],[]], stages:[6,5]},
    {name:'明确拒绝后下一包处理独立地块', targets:[8,25], stock:[1,0], configured:30, refuse:true, writes:[[[8,30,-6]],[[25,30,0]]], stages:[5,6]},
    {name:'全场首地明确拒绝后继续下一地', targets:[undefined,25], stock:[1,0], configured:30, refuse:true, writes:[[[8,30,-6],[25,30,0]],[]], stages:[5,6]},
  ]) {
    test(order.join('→') + ' 时光施肥：' + scenario.name, async () => {
      const baseline = await fertilizerReplay(true, order, scenario);
      const local = await fertilizerReplay(false, order, scenario);
      assert.deepEqual(local, baseline);
      const remaining = [...scenario.stock];
      for (const [i, step] of baseline.entries()) {
        assert.deepEqual(step.writes, scenario.writes[i]);
        for (const [, tool, code] of scenario.writes[i]) if (code === 0) remaining[tool-30]--;
        assert.deepEqual(step.amounts, remaining);
      }
      assert.deepEqual(baseline[1].stages, scenario.stages);
      assert.deepEqual(baseline[1].reads[0], ['home', ...baseline[0].stages]);
      const secondReadsBag = baseline[0].stages[scenario.targets[1] === 8 ? 0 : 1] !== 6;
      assert.deepEqual(baseline[1].reads.filter(([kind]) => kind === 'bag'), secondReadsBag ? [['bag', ...baseline[0].amounts]] : []);
    });
  }
}

test('两包按秒熟入口的原始类型判断成熟与枯萎阶段', async () => {
  const order = ['02', '06'];
  for (const openingStage of [6, 7, '6', '7']) {
    const scenario = { targets: [8, 8], stock: [1, 0], configured: 30, openingStage };
    const original = await fertilizerReplay(true, order, scenario);
    assert.deepEqual(await fertilizerReplay(false, order, scenario), original);
    const home = ['home', openingStage, 5];
    const reads = [home];
    if (typeof openingStage === 'string') reads.push(['bag', 1, 0]);
    for (const step of original) {
      assert.deepEqual(step.reads, step.plugin === '02' ? [...reads, home] : reads);
      assert.deepEqual(step.writes, []);
      assert.deepEqual(step.amounts, [1, 0]);
    }
  }
});

for (const order of [['02', '06'], ['06', '02']]) {
  for (const secondLand of [8, 25]) {
    test(order.join('→') + ' 同时秒熟：先写回地块，再处理地块 ' + secondLand, { timeout: 4000 }, async t => {
      const db = openDb(mkdtempSync(join(tmpdir(), 'shark-time-land-')));
      const plots = ['008', '025'].map(landid => ({ landid, a: 6085, s: 0, j: 0, b: 5, q: now - 299 }));
      const trace = [];
      let stock = 1;
      const writeStarted = Promise.withResolvers();
      const acknowledge = Promise.withResolvers();
      const session = { qq: 'offline', uId: 'time-land', loggedIn: true, now: () => now * 1000, authMode: () => 'oauth' };
      const cgi = new CgiClient(session, '');
      cgi.callShark = async (channel, endpoint, fields) => {
        switch (fields.act) {
          case 'index':
            assert.deepEqual([channel, endpoint], ['nc', 'cgi_farm_time_space']);
            trace.push(['home', ...plots.map(plot => plot.b)]);
            return { ok: true, data: { ecode: 0, res: { farmlandstatus: structuredClone(plots) } } };
          case 'getUserSeed':
            assert.deepEqual([channel, endpoint, fields.mod], ['ncf', 'cgi_farm_getuserseed', 'repertory']);
            trace.push(['bag', stock]);
            return { ok: true, data: stock ? [{ ...tools[0], amount: stock }] : [] };
          case 'fertilize':
            assert.deepEqual([channel, endpoint, fields.landid, fields.toolid], ['nc', 'cgi_farm_time_space', '008', 30]);
            assert.equal(stock, 1);
            trace.push(['fertilize', fields.landid, fields.toolid]);
            writeStarted.resolve();
            await acknowledge.promise;
            stock--;
            Object.assign(plots[0], { b: 6, q: now - 301 });
            return { ok: true, data: { ecode: 0 } };
          default: assert.fail('Unexpected act ' + fields.act);
        }
      };
      const timeFarm = sharkPluginById('农•时光[番茄]@0.0.1');
      const landPlant = sharkPluginById('农场土地种植[戒]@1.6.3');
      assert.ok(timeFarm && landPlant);
      const config = {
        [timeFarm.id]: { enabled: true, rule: { time_ripen_tool: 30 } },
        [landPlant.id]: { enabled: true, rule: { planting: false } },
      };
      const worker = new AccountWorker(1, session, cgi, { crop: () => ({ name: '占城籼稻', growthStageSeconds: growth }) },
        { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, autoWorkAfterLogin: false, enablePacing: false },
        undefined, undefined, () => config);
      t.after(() => { acknowledge.resolve(); worker.clearRanchSession(); db.close(); });
      const dispatch = (plugin, land) => plugin === '02' ? worker.runTimePanelAction('ripen', land)
        : worker.runLandPlant({}, true, { action: 'ripe', time: true, land });

      const first = dispatch(order[0], 8);
      await Promise.race([writeStarted.promise, first.then(result => assert.fail('First action finished before writing: ' + result.summary))]);
      const second = dispatch(order[1], secondLand);
      await new Promise(resolve => setImmediate(resolve));
      const opening = [['home', 5, 5], ['bag', 1], ['fertilize', '008', 30]];
      const whileWaiting = { trace: structuredClone(trace), stock };
      acknowledge.resolve();
      for (const result of await Promise.all([first, second])) assert.equal(result.ok, true, result.summary);
      assert.deepEqual(whileWaiting, { trace: opening, stock: 1 });

      const fresh = ['home', 6, 5];
      const secondBag = secondLand === 25 ? [['bag', 0]] : [];
      const afterwards = order[0] === '02' ? [fresh, fresh, ...secondBag] : [fresh, ...secondBag, fresh];
      assert.deepEqual(trace, [...opening, ...afterwards]);
      assert.equal(stock, 0);
      assert.deepEqual(plots.map(plot => plot.b), [6, 5]);
    });
  }
}
