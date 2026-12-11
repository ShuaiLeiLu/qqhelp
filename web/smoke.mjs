/**
 * 端到端冒烟（web/smoke.mjs）—— 起服务后逐个打端点断言（纯原生架构 + 404 负向守卫）。
 * 用法：node smoke.mjs [baseUrl]   默认 http://localhost:8080
 */
const BASE = process.argv[2] ?? 'http://localhost:8080';
let pass = 0, fail = 0;
const ok = (name, cond, extra = '') => {
  if (cond) { pass++; console.log(`  ok  ${name}`); }
  else { fail++; console.log(`  FAIL ${name} ${extra}`); }
};
const jget = async (p) => (await fetch(BASE + p)).json();
const jpost = async (p, body) => (await fetch(BASE + p, {
  method: 'POST', headers: { 'content-type': 'application/json' }, body: JSON.stringify(body ?? {}),
})).json();
const jput = async (p, body) => (await fetch(BASE + p, {
  method: 'PUT', headers: { 'content-type': 'application/json' }, body: JSON.stringify(body ?? {}),
})).json();
const assertNotFound = async (name, p, method = 'GET') => {
  const r = await fetch(BASE + p, { method });
  const ct = (r.headers.get('content-type') || '').toLowerCase();
  ok(name, r.status === 404 && !ct.includes('text/html'), `status=${r.status} ct=${ct}`);
};

console.log('smoke against', BASE);
const health = await jget('/api/health');
ok('health', health.ok === true, JSON.stringify(health));

// 1. 废弃插件路由与赞赏码静态图严格 404（非 text/html SPA 兜底）
await assertNotFound('404 GET /api/shark', '/api/shark');
await assertNotFound('404 GET /api/shark/domain/ranch', '/api/shark/domain/ranch');
await assertNotFound('404 GET /api/shark/ranch-family/fields', '/api/shark/ranch-family/fields');
await assertNotFound('404 GET /api/dream-arena/donation.png', '/api/dream-arena/donation.png');
await assertNotFound('404 GET /api/gamedata/time-plugin/crops', '/api/gamedata/time-plugin/crops?q=a');
await assertNotFound('404 GET /api/gamedata/land-plugin/crops', '/api/gamedata/land-plugin/crops?q=a');
await assertNotFound('404 GET /api/gamedata/pasture/animal-id', '/api/gamedata/pasture/animal-id?name=a');
await assertNotFound('404 static /shark-land-plant-author.png', '/shark-land-plant-author.png');
await assertNotFound('404 static /shark-ring-support.png', '/shark-ring-support.png');

// 2. 逆向覆盖率：保留 362 原生动作，彻底移除 cov.shark
const cov = await jget('/api/rea/coverage');
ok(
  'rea coverage 362 actions',
  cov.qqhelper?.actions?.ncCount === 267 && cov.qqhelper?.actions?.mcCount === 95 && cov.qqhelper?.actions?.total === 362,
  JSON.stringify(cov.qqhelper?.actions ?? {}),
);
ok('rea coverage has no shark field', cov.shark === undefined, JSON.stringify(cov.shark));

// 3. 原生 gamedata 路由
const rfFields = await jget('/api/gamedata/ranch-family/fields');
ok('gamedata ranch-family fields', Array.isArray(rfFields?.fields) && rfFields.fields.length > 0, JSON.stringify(rfFields).slice(0, 80));
const cropSearch = await jget('/api/gamedata/list?kind=crops&q=&limit=5');
ok('gamedata crops list with isRed', Array.isArray(cropSearch.items) && cropSearch.items.length > 0 && typeof cropSearch.items[0].isRed === 'boolean', JSON.stringify(cropSearch.items?.[0]));

// 4. 账号接口与纯原生模块/活动中心/废弃账号插件路由 404
const accounts = await jget('/api/accounts');
ok('accounts list', Array.isArray(accounts), JSON.stringify(accounts).slice(0, 80));
const id = accounts[0]?.id;
if (id != null) {
  await assertNotFound(`404 GET /api/accounts/${id}/shark`, `/api/accounts/${id}/shark`);
  await assertNotFound(`404 GET /api/accounts/${id}/shark-tomato`, `/api/accounts/${id}/shark-tomato`);
  await assertNotFound(`404 GET /api/accounts/${id}/shark-ring`, `/api/accounts/${id}/shark-ring`);
  await assertNotFound(`404 GET /api/accounts/${id}/farm-plugin`, `/api/accounts/${id}/farm-plugin`);
  await assertNotFound(`404 GET /api/accounts/${id}/time-plugin`, `/api/accounts/${id}/time-plugin`);
  await assertNotFound(`404 GET /api/accounts/${id}/time-plugin/status`, `/api/accounts/${id}/time-plugin/status`);
  await assertNotFound(`404 POST /api/accounts/${id}/pasture/test`, `/api/accounts/${id}/pasture/test`, 'POST');
  const actModRes = await fetch(BASE + `/api/accounts/${id}/native/activities`);
  const actModCt = (actModRes.headers.get('content-type') || '').toLowerCase();
  ok('removed native module activities rejected (400/404)', (actModRes.status === 400 || actModRes.status === 404) && !actModCt.includes('text/html'), `status=${actModRes.status} ct=${actModCt}`);

  const det = await jget(`/api/accounts/${id}`);
  ok('account detail', det.account && det.options && det.status, '');
  ok('options has no sharkHost', det.options.sharkHost === undefined, JSON.stringify(det.options.sharkHost));
  ok('options defaults', det.options.farm.refreshMyFarmMinutes === 30 && [100, 500].includes(det.options.ranch.autoBuyFoodLow) && det.options.farm.activityScheduleHours === '6,16', JSON.stringify({ farm: det.options.farm.refreshMyFarmMinutes, ranch: det.options.ranch.autoBuyFoodLow, hours: det.options.farm.activityScheduleHours }));

  const acts = await jget(`/api/accounts/${id}/activities`);
  const actIds = new Set((acts.items ?? []).map((i) => i.id));
  ok(
    'native 112-item activities center',
    acts.ok === true && Array.isArray(acts.items) && acts.items.length === 112 && Array.isArray(acts.converters),
    `ok=${acts.ok} len=${acts.items?.length}`,
  );
  ok(
    'activities includes 6 unique merged ids',
    ['FarmBackGift', 'MineBaoShiChouJiang', 'PastureBingXueDiaoYu', 'PastureYellowGift', 'Farm30XingJuBianLiang', 'FarmMoFaChi'].every((k) => actIds.has(k)),
    '',
  );

  const tfStatus = await jget(`/api/accounts/${id}/time-farm/status`);
  ok('native time-farm status', tfStatus && typeof tfStatus.running === 'boolean' && Array.isArray(tfStatus.lands), JSON.stringify(tfStatus).slice(0, 80));

  const famTech = await jget(`/api/accounts/${id}/native/family/tech`);
  ok('native family tech panel', famTech && typeof famTech.status === 'string', JSON.stringify(famTech).slice(0, 80));

  const shop = await jget(`/api/accounts/${id}/shop?page=0&size=5`);
  ok('shop crops', shop.total > 1000 && shop.rows.length === 5, JSON.stringify(shop).slice(0, 80));
  ok('shop names', shop.rows.some(r => r.name), JSON.stringify(shop.rows.slice(0, 2)));
  const bag = await jget(`/api/accounts/${id}/bag`);
  ok('bag endpoint', bag !== undefined, '');
  const friends = await jget(`/api/accounts/${id}/friends`);
  ok('friends endpoint', friends.lists && Array.isArray(friends.lists.white), '');
  const sys = await jpost(`/api/accounts/${id}/system`, { action: 'clearStats' });
  ok('system clearStats', sys.ok === true, '');
  const sys2 = await jpost(`/api/accounts/${id}/system`, { action: 'monitor', on: true });
  ok('system monitor', sys2.ok === true && sys2.status.state === 'monitoring', JSON.stringify(sys2).slice(0, 90));
  await jpost(`/api/accounts/${id}/system`, { action: 'monitor', on: false });

  const prevFarmMin = det.options.farm.refreshMyFarmMinutes;
  const prevGlobal = { ...det.options.global };
  const st = await jput(`/api/accounts/${id}/options`, { farm: { refreshMyFarmMinutes: 45 }, global: { enablePacing: true, bossKey: 'Ctrl+Alt+H', autoShutdownSeconds: 60 } });
  ok('options save + global 1:1 fields', st.options.farm.refreshMyFarmMinutes === 45 && st.options.global.enablePacing === true && st.options.global.bossKey === 'Ctrl+Alt+H' && st.options.global.autoShutdownSeconds === 60 && st.options.sharkHost === undefined, '');
  await jput(`/api/accounts/${id}/options`, { farm: { refreshMyFarmMinutes: prevFarmMin }, global: prevGlobal });

  for (const mod of ['mine', 'magic_ext', 'lingbao', 'family', 'ranch_family', 'dreamland', 'sprite_ext', 'farm_ext', 'jieqi', 'storage_lock', 'ranch_ext']) {
    const nm = await jget(`/api/accounts/${id}/native/${mod}`);
    ok(`native module GET ${mod}`, nm && nm.module === mod && Array.isArray(nm.rows), JSON.stringify(nm).slice(0, 80));
  }
  const nAct = await jpost(`/api/accounts/${id}/native/mine/action`, { action: 'egg' });
  ok('native module POST mine/action', Boolean(nAct.result && nAct.result.module === 'mine'), JSON.stringify(nAct.result ?? {}));

  const optExt = await jput(`/api/accounts/${id}/options`, {
    farm: { mineAutoEnable: true, mpAutoGemSynth: true, lingbaoAutoEnable: true, familyTechAutoUpgrade: true, activityAutoEnable: true, activityEveningEnabled: true, activityRetryMinutes: 5 },
    ranch: { mcFamilyEnable: true, dreamlandEnable: true, spritePerformHome: true },
  });
  ok(
    'native fused options persistence',
    optExt.options?.farm?.mineAutoEnable === true &&
      optExt.options?.farm?.mpAutoGemSynth === true &&
      optExt.options?.farm?.lingbaoAutoEnable === true &&
      optExt.options?.farm?.activityEveningEnabled === true &&
      optExt.options?.farm?.activityRetryMinutes === 5 &&
      optExt.options?.ranch?.dreamlandEnable === true,
    '',
  );
  await jput(`/api/accounts/${id}/options`, {
    farm: {
      mineAutoEnable: Boolean(det.options.farm.mineAutoEnable),
      mpAutoGemSynth: Boolean(det.options.farm.mpAutoGemSynth),
      lingbaoAutoEnable: Boolean(det.options.farm.lingbaoAutoEnable),
      familyTechAutoUpgrade: Boolean(det.options.farm.familyTechAutoUpgrade),
      activityAutoEnable: Boolean(det.options.farm.activityAutoEnable),
      activityEveningEnabled: Boolean(det.options.farm.activityEveningEnabled),
      activityRetryMinutes: det.options.farm.activityRetryMinutes === 5 ? 5 : 60,
    },
    ranch: {
      mcFamilyEnable: Boolean(det.options.ranch.mcFamilyEnable),
      dreamlandEnable: Boolean(det.options.ranch.dreamlandEnable),
      spritePerformHome: Boolean(det.options.ranch.spritePerformHome),
    },
  });
  const actRes = await jpost(`/api/accounts/${id}/action`, { label: '翻地', channel: 'farm', targetId: 0 });
  ok('popup action endpoint', actRes.ok === true || (actRes.ok === false && typeof actRes.message === 'string' && actRes.status?.accountId === id), JSON.stringify(actRes).slice(0, 80));
  const log = await jget(`/api/accounts/${id}/log?after=0`);
  ok('log endpoint', Array.isArray(log.lines), '');
} else {
  // 无账号时也对账号级废弃路径执行严格 404 检查
  await assertNotFound('404 GET /api/accounts/1/shark', '/api/accounts/1/shark');
  await assertNotFound('404 GET /api/accounts/1/farm-plugin', '/api/accounts/1/farm-plugin');
  await assertNotFound('404 GET /api/accounts/1/time-plugin', '/api/accounts/1/time-plugin');
  await assertNotFound('404 POST /api/accounts/1/pasture/test', '/api/accounts/1/pasture/test', 'POST');
  console.log('  (no account; skipped per-account positive endpoints)');
}
console.log(`pass=${pass} fail=${fail}`);
process.exit(fail ? 1 : 0);
