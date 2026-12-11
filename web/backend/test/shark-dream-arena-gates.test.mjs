import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkPlugin } from '../src/shark/engine.ts';

import { calculateCrystallizationProperties, estimateMineDuration } from '../src/workers/modules/dreamArena.ts';

const dir = '梦幻竞技场[戒]@1.3.2';
const file = readFileSync(new URL('../../../_shark/' + dir + '/src/logic.jsc', import.meta.url));
assert.equal(createHash('sha256').update(file).digest('hex'), '227a4666133fc3385c68128ae585ee1c80b24dcb86f8805a86b6ff8a4861b9fa');
const source = file.map(b => b ^ 123).toString();
const ctx = { cgi: { callShark: assert.fail } };

test('竞技场六项均关闭时无请求', async () => {
  const run = await runSharkPlugin(dir, {}, ctx);
  assert.equal(run.ok, true);
  assert.equal(run.actions, 0);
});

for (const [rule, name, argument] of [
  ['is_time', 'main', ''], ['specify_qq', 'getRankList', ''], ['is_rank', 'isRank', ''],
  ['is_one', 'winTheFirstPlace', ''], ['auto_team', 'automaticTeam', '1'], ['up_team', 'automaticTeam', '0'],
]) {
  test('竞技场启用 ' + rule + ' 时核对原包授权前置条件', async () => {
    const start = source.indexOf('async function ' + name + '(');
    assert.ok(start >= 0);
    const logic = '(' + source.slice(start, source.indexOf('\n}', start) + 2) + ')(' + argument + ')';
    for (const encrypted of ['', 'invalid-fixture']) {
      const logs = [], checks = [];
      const settings = { [rule]: rule === 'specify_qq' ? '10001' : true, encrypted };
      await runInNewContext(logic, { player: { rule: settings },
        checkAuth(value) { checks.push(value); return false; },
        logger: { log: msg => logs.push(msg), error: msg => logs.push(msg) },
      });
      assert.deepEqual(checks, encrypted ? [encrypted] : []);
      assert.match(logs.join(''), encrypted ? /授权无效/ : /未找到授权码/);
      const run = await runSharkPlugin(dir, settings, ctx);
      assert.equal(run.ok, false);
      assert.equal(run.authExpired, false);
      assert.equal(run.actions, 0);
    }
  });
}

const miningFile = readFileSync(new URL('../../../_shark/' + dir + '/src/miningTime.jsc', import.meta.url));
assert.equal(createHash('sha256').update(miningFile).digest('hex'), '68068a29d1567732e4b76f764a0477f50aa390d06bc3e7ecd0962eade0b690c2');
const decoded = miningFile.map(b => b ^ 123);
const miningSource = decoded.toString();

test('原面板按队型导出矿工 CSV，空结果和关闭导出时跳过下载', async () => {
  const panel = readFileSync(new URL('../../../_shark/' + dir + '/panel.vue', import.meta.url));
  assert.equal(createHash('sha256').update(panel).digest('hex'), '81353b7c1a8263241f03f7726794c8ad1876feac3190b9ba6b1d892a2abcddf2');
  const vue = panel.toString().replaceAll('\r\n', '\n');
  const start = vue.indexOf('const calculationTime = async (type) => {');
  const end = vue.indexOf('\n};', start);
  assert.ok(start >= 0 && end > start);
  const wrapper = vue.slice(start, end + 3) + '\ncalculationTime(mode)';
  const columns = ['队伍', 'id', '星级', '名称', '职级', '寻宝', '体力', '效率', '负重', '技能1', '技能2', '技能3', '技能4'];
  const row = { team: '队伍1合计', id: '矿石数[2]', pk: 0, name: '样,例', skill_3: '四级', rate: null };
  for (const [mode, suffix] of [['0', '限时'], ['1', '常驻'], ['3', '基础信息']]) {
    for (const teamList of [[], [row]]) {
      for (const enabled of [false, true]) {
        const calls = [], messages = [];
        await runInNewContext(wrapper, {
          mode, minerId: { value: 'm' }, equipmentId: { value: 'e' }, exportCSV: { value: enabled },
          shark: { invoke(...args) { calls.push(args); return { teamList, uin: 'sample' }; } },
          ElMessage: { success(message) { messages.push(message); } },
        });
        const expected = [['calculationTime', 'm', 'e', mode]];
        if (enabled && teamList.length) expected.push(['@createDownload', '矿工数据_sample_' + suffix + '.csv',
          columns.join(',') + '\n队伍1合计,矿石数[2],,样,例,0,,,,,,,,四级,\n']);
        assert.deepEqual(calls, expected);
        assert.deepEqual(messages, !enabled && teamList.length ? ['挖矿时间计算完成，数据已在控制台输出'] : []);
      }
    }
  }
});

test('挖矿估算逐式对照原包单队输出，覆盖低速、空载和女巫加成', () => {
  const at = miningSource.indexOf('async function getMiningTime(');
  assert.ok(at >= 0);
  const body = miningSource.slice(at, miningSource.indexOf('\n}', at));
  const expressions = [...body.matchAll(/skill_[0-3]: ..级\[\$\{(Math\.ceil[^}]+)\}/gu)].map(m => m[1]);
  const ore = body.match(/id: .矿石数\[\$\{([^}]+)\}/u)?.[1];
  assert.equal(expressions.length, 4);
  assert.ok(ore);
  // 模块初始化指令 544~554 构建普通系数，getMiningTime 的 type=1 分支覆盖它。
  const regular = [1, ...[3054,3063,3072].map(offset => {
    assert.equal(decoded[offset], 6);
    return decoded.readDoubleLE(offset + 1);
  })];
  const first = body.match(/xsList = (\[[\d., ]+\])/);
  assert.ok(first);
  for (const type of [0,1,2,'0','1']) {
    for (const [load,speed,bonus] of [[0,0,0],[1,0.4,0],[2,0,0],[19.75,3.2,0.25],[100,30,0]]) {
      const ctx = { type, xsList: Number(type) === 1 ? JSON.parse(first[1]) : regular,
        aSetOfAttributes: {max_load:load,v:speed}, nwxl:bonus };
      const expected = {oreCount:runInNewContext(ore,ctx), minutes:expressions.map(e => runInNewContext(e,ctx))};
      assert.deepEqual(estimateMineDuration(load,speed,type,bonus),expected);
    }
  }
});

test('结晶属性对照普通结晶及 605 号结晶的阶段边界', () => {
  const at = miningSource.indexOf('function calculateCrystallizationProperties(');
  assert.ok(at >= 0);
  const fn = runInNewContext('(' + miningSource.slice(at, miningSource.indexOf('\n}', at) + 2) + ')');
  for (const id of [601,605]) {
    for (const level of [0,1,2,3,4,5,10,16,30]) {
      for (const stage of [0,1,2,3,4,5]) assert.equal(calculateCrystallizationProperties(level,id,stage),fn(level,id,stage));
    }
  }
});
