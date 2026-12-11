import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { QqSession } from '../src/qq/session.ts';
import { writeAccountAuthFiles } from '../src/qq/authStore.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { ringRoster, RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { tomatoRoster, TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const exe = process.env.SHARK_627_PLAYER_SAMPLE;
test('6.2.7 公开渠道选项、空白编辑模型和冻结前的 onInit 映射', { skip: !exe }, () => {
  const image = readFileSync(exe);
  const ui = readFileSync(join(dirname(exe), 'remote-ui/assets/index-B5g4yNgN.js'));
  assert.equal(createHash('sha256').update(image).digest('hex'), '3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  assert.equal(createHash('sha256').update(ui).digest('hex'), '564dc10351631193f205e1dc998c890b0ff62b8af3adca49a5dac94e682cb936');
  const page = ui.toString();
  assert.match(page, /手农渠道:.{0,100}modelValue:Gn\.platform.{0,220}label:"苹果",value:13.{0,45}label:"安卓",value:14/);
  assert.match(page, /function CT\(\).{0,100}platform:14,version:""/);
  const script = image.subarray(40713006, 40713910).map(byte => byte ^ 123).toString();
  const body = script.slice(0, script.indexOf('\r\n}') + 3);
  for (const data of [{ platform: 13, version: '06.12.07' }, { platform: 14, version: 'v2+ beta' }, {}]) {
    const player = {};
    runInNewContext(body + '\nonInit(input)', { input: JSON.stringify(data), player, global: {}, shark: { deepFreeze: v => v } });
    assert.equal(player.platform, data.platform);
    assert.equal(player.version, data.version);
    assert.ok(Object.isFrozen(player));
  }
});

const now = Date.parse('2030-01-07T20:00:00+08:00') / 1000;
const modules = ['AppFarm30XingKongQiYuan', 'AppFarm30LiBaoTeMai', 'ActivitySheJianMeiShi',
  'Farm30MoTianLun', 'Farm30BuyuBuLing', 'AppFarm14QianDao', 'AppFarm30FanLiGou', 'AppFarm30JingJiChangGift',
  'AppFarm30KuangGongHeCheng', 'AppFarm30Passport', 'AppFarm30QiRiQiYuanLi', 'AppFarm30UpdateGift', 'AppFarm30XingJue',
  'AppFarm30XinNianKuangGong', 'AppFarm30ZhouLiBao', 'AppFarmBoJinMine', 'AppFarmDaFuWeng', 'AppFarmGoldVeinRank',
  'AppFarmJingDing', 'AppFarmNewYear', 'Farm30JiangLiBuLing', 'Farm30JingZuanYueKa', 'Farm30ZhouYiFanPai',
  'Farm7QianDao', 'FarmJingZuanMiJing', 'FarmLingShi', 'PastureHuaLingMiJing', 'MineBaoShiChouJiang'];
const ringSpecial = ['Farm30XingJuBianLiang', 'FarmMoFaChi', 'FarmMuGuang', 'FarmPartConversion'];
let nextAccount = 803011;
const period = { start: now - 60, end: now + 60 };
function reply(path, act) {
  if (['2318001', '2319001'].includes(act)) return { ecode: 0, day: 1, reward: 0 };
  if (act === '2085001') return { ecode: 0, vt2053: 1, l_limit: 0, l_limit_ts: 0 };
  if (act === 'day7Login_index') return { ecode: 0, days: 1, flag: 0 };
  if (act === 'nylitter_index') return { ecode: 0, reward: 0 };
  if (act === 'weekgift_index') return { ecode: 0, l: 0 };
  if (act === 'dfw_index') return { ecode: 0, dice: 1 };
  if (act === '2410001') return { ecode: 0, wshare: 1 };
  if (act === '2237001') return { ecode: 0, l_gift: 0 };
  if (['2423001', '2403001', '3002001'].includes(act)) return { ecode: 0, maxReward: 2, alreadyGot: 0 };
  if (act === '2423003') return { ecode: 0, pkg: [] };
  if (path === 'act_ios_bs' && act === 'index') return { ecode: 0, draw: 0, s: 0 };
  if (path === 'act_ios_allmoneyback' && act === 'index') return { ecode: 0 };
  if (['act_ios_121', 'act_ios_12'].includes(path)) {
    if (act === 'index') return { ecode: 0, limit_pk: 1, limit: 0, limit_ex: 0 };
    if (act === 'get') return { ecode: 0, pkg: [] };
  }
  if (path === 'act_ios_aersi' && (act === 'index' || act === 'sign')) return { ecode: 0, l_login_ts: 0, l_login: 7, pkg: [] };
  if (act === 'minevip_index') return { ecode: 0, lv: 1, dayts: 0 };
  if (path === 'act_ios_passport' && act === 'index') return { ecode: 0, l_old_jy: 600, l_new_jy: 0, l_draw_normal: 0 };
  if (path === 'cgi_ios_mine') return { ecode: 0, baoshi: 200, d_lingqi: 2999, equipRep: [{id: 5, num: 1}] };
  if (path === 'cgi_farm_buling' && act === 'index') return { ecode: 0, gift: [{ 1: [{ num: 1 }] }] };
  if (path === 'cgi_farm_ios_zhuanpan_index') return { ecode: 0, free_num: 1 };
  if (path === 'cgi_farm_ios_zhuanpan_gift') return { ecode: 0, free_num: 0, gift: [] };
  if (act === 'fishIdx') return { ecode: 0, isget: 0, pkg: [{}] };
  if (act === 'getGift') return { ecode: 0, pkg: [] };
  return { ecode: -33 };
}
for (const [dir, folder, roster] of [[TOMATO_PLUGIN, 'src/activities', tomatoRoster], [RING_PLUGIN, 'src', ringRoster]]) {
  const plugin = sharkPluginById(dir);
  const selected = roster.filter(row => modules.includes(row.module) || dir === RING_PLUGIN && ringSpecial.includes(row.module));
  const rules = { ...Object.fromEntries(Object.keys(plugin.defaultRule).map(key => [key, false])),
    enable_activity: true, app_farm_xingkongqiyuan: true, app_farm_libaotemai: true, sjms: { enable: true },
    ...Object.fromEntries(selected.filter(row => row.key !== 'sjms').map(row => [row.key, true])),
    kaikaile_method: '1,1', kaikaile_open_count: 1, app_farm_partConversion: ['0'],
    app_farm_dafuweng_exchange: true, farm_jingzuanmijing_exchange: true };
  for (const [label, stored, platform, version] of [
    ['苹果', { platform: 13, version: '06.12.07' }, 13, '06.12.07'],
    ['安卓', { platform: 14, version: 'v2+ beta' }, 14, 'v2+ beta'],
    ['本地数字字符串', { platform: '13' }, 13, ''],
    ['旧渠道占位', { platform: 'qq', version: '01' }, 14, '01'],
    ['显式空版本', { platform: 13, version: '' }, 13, ''],
    ['越界渠道与非字符串版本', { platform: '2147483648', version: 1 }, 14, ''],
    ['缺渠道和版本', {}, 14, ''],
  ]) test(dir + ' · ' + label + ' · 账号调度与原包表单', async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const root = mkdtempSync(join(tmpdir(), 'shark-activity-client-'));
    t.after(() => rmSync(root, { recursive: true, force: true }));
    const qq = String(nextAccount++);
    const folderPath = join(root, 'accounts', qq);
    mkdirSync(folderPath, { recursive: true });
    writeFileSync(join(folderPath, 'account.json'), JSON.stringify({ account: qq, ...stored }));
    writeAccountAuthFiles(root, qq, { appid: 'fixture', openid: 'fixture', token: 'fixture' }, { nickname: 'fixture' });
    const expected = [], actual = [];
    for (const row of selected) {
      const file = new URL('../../../_shark/' + dir + '/' + folder + '/' + row.module + '.jsc', import.meta.url);
      const functions = readFunctions(readFileSync(file)).rows.map(r => r.source).filter(s => /^(?:async )?function /.test(s));
      const source = functions.filter(f => !functions.some(other => other !== f && other.includes(f))).join('\n');
      const start = expected.length;
      function request({ url, data }) {
        expected.push([url.slice(5), data.act == null ? null : String(data.act),
          data.platform == null ? null : String(data.platform), data.version ?? null]);
        return reply(url.slice(5), data.act);
      }
      await runInNewContext(source + '\nactivityLogic()', { player: { platform, version, rule: rules }, activityName: row.name,
        activityType: 'farm', activityId: row.id, activityData: {}, cache: new Map(), delay() {}, timestamp: () => now,
        time: { isToday: () => false, getDayOfWeek: () => 1 }, logger: { log() {}, error() {}, warn() {}, info() {} },
        utils: { isActivityInPogress: () => true, getFarmActivityInfo: () => ({items:[{name:'模拟',desc:''}]}), convertPkgToStr() {} },
        ErrCode: { FAILED: 'error', SUCCESSED: 'ok' }, delayRequest: request, request });
      assert.ok(expected.length > start, row.module);
    }
    const session = new QqSession(null, root);
    Object.assign(session, { qq, uId: '80001', loggedIn: true });
    t.mock.method(session, 'now', () => now * 1000);
    t.mock.method(session, 'farmNow', () => now * 1000);
    t.mock.method(session, 'fetch', async (url, init) => {
      const form = new URLSearchParams(init.body);
      const path = new URL(url).pathname.split('/').at(-1);
      actual.push([path, form.get('act'), form.get('platform'), form.get('version')]);
      return Response.json(reply(path, form.get('act')));
    });
    const cgi = new CgiClient(session);
    cgi.setPacing(false);
    const activityWindows = Object.fromEntries(selected.map(row => [row.id, { start: now - 60, end: now + 60 }]));
    const rewards = { activityWindows, mobileGiftWindows: { ...activityWindows, activitynewyearletter: period }, sevenDaySignin: period, fourteenDaySignin: period,
      mineFurnaceEvent: period, crystalMonthlyCard: period, replacementGifts: { ...period, items: [{name:'模拟',desc:''}] },
      xingju: { ...period, shop: [], cumulative: [] }, muguang: period, partConversion: { ...period, left: [], right: [] } };
    const worker = new AccountWorker(1, session, cgi, { magicPoolRewards: rewards }, { push() {} },
      FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false }, undefined, undefined,
      () => ({ [plugin.id]: { enabled: true, rule: rules } }));
    await worker.runSharkPluginNow(plugin.id, { platform: 999, version: 'rule override' });
    assert.ok(expected.some(([path, act]) => path === 'act_ios_passport' && act === 'ex'));
    assert.ok(expected.some(([, act]) => act === 'minevip_get'));
    assert.deepEqual(actual, expected);
  });
}

test('独立 native 星爵沿用数值 14/1', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const calls = [];
  await runSharkActivity({ readActivityPlayerClient: () => assert.fail('native 读取了插件账号渠道'),
    farmNowSeconds: () => now, cgi: { callShark(_domain, path, fields) {
      calls.push([fields.platform, fields.version]);
      return { data: reply(path, fields.act) };
    } } }, 'AppFarm30XingJue');
  assert.deepEqual(calls, [[14, 1], [14, 1]]);
});
