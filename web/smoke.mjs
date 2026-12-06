/**
 * 端到端冒烟（web/smoke.mjs）—— 起服务后逐个打端点断言。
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

console.log('smoke against', BASE);
const health = await jget('/api/health');
ok('health', health.ok === true, JSON.stringify(health));
const shark = await jget('/api/shark');
ok('shark catalog', shark.domains?.length === 2 && shark.plugins?.length === 25, JSON.stringify(shark.stats ?? {}));
ok('shark domains 农场/牧场', shark.domains?.[0]?.label === '农场' && shark.domains?.[1]?.label === '牧场', '');
ok('shark farm/ranch split', (shark.stats?.farm?.plugins ?? 0) > 0 && (shark.stats?.ranch?.plugins ?? 0) > 0, JSON.stringify(shark.stats ?? {}));
const sharkRanch = await jget('/api/shark/domain/ranch');
ok('shark domain ranch', sharkRanch.domain === 'ranch' && sharkRanch.plugins?.every((p) => p.domain === 'ranch'), '');
const canonMerged = shark.plugins?.some((p) => p.modules?.some((m) => m.features?.some((f) => f.merged?.length > 0)));
ok('shark dedup merged markers', canonMerged === true, '');
const sharkJson = JSON.stringify(shark);
ok('shark no third-party external domains', !/vicp\.fun|shark5\.cn/i.test(sharkJson), '');
const cov = await jget('/api/rea/coverage');
ok('rea coverage 362 actions', cov.qqhelper?.actions?.ncCount === 267 && cov.qqhelper?.actions?.mcCount === 95 && cov.qqhelper?.actions?.total === 362, JSON.stringify(cov.qqhelper?.actions ?? {}));
ok('rea coverage 25 shark plugins', cov.shark?.plugins === 25 && (cov.shark?.farm?.keys ?? 0) + (cov.shark?.ranch?.keys ?? 0) > 2000, JSON.stringify(cov.shark ?? {}));
const accounts = await jget('/api/accounts');
ok('accounts list', Array.isArray(accounts), JSON.stringify(accounts).slice(0, 80));
const id = accounts[0]?.id;
if (id != null) {
  const det = await jget(`/api/accounts/${id}`);
  ok('account detail', det.account && det.options && det.status, '');
  ok('options defaults', det.options.farm.refreshMyFarmMinutes === 30 && det.options.ranch.autoBuyFoodLow === 100, JSON.stringify(det.options.farm).slice(0, 80));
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
  await jpost(`/api/accounts/${id}/system`, { action: 'monitor', on: false });   // 复原（不留监控态）
  const prevFarmMin = det.options.farm.refreshMyFarmMinutes;
  const prevGlobal = { ...det.options.global };
  const st = await jput(`/api/accounts/${id}/options`, { farm: { refreshMyFarmMinutes: 45 }, global: { enablePacing: true, bossKey: 'Ctrl+Alt+H', autoShutdownSeconds: 60 } });
  ok('options save + global 1:1 fields', st.options.farm.refreshMyFarmMinutes === 45 && st.options.global.enablePacing === true && st.options.global.bossKey === 'Ctrl+Alt+H' && st.options.global.autoShutdownSeconds === 60, '');
  await jput(`/api/accounts/${id}/options`, { farm: { refreshMyFarmMinutes: prevFarmMin }, global: prevGlobal });
  const shCfg = await jget(`/api/accounts/${id}/shark`);
  const firstPlugin = shark.plugins?.[0];
  ok('account shark config 25 plugins', shCfg.config && Object.keys(shCfg.config).length === 25, '');
  if (firstPlugin?.id) {
    const shPut = await jput(`/api/accounts/${id}/shark/${encodeURIComponent(firstPlugin.id)}`, { enabled: true });
    ok('account shark save enabled', shPut.ok === true && shPut.state?.enabled === true, '');
    await jput(`/api/accounts/${id}/shark/${encodeURIComponent(firstPlugin.id)}`, { enabled: false });
    const shRun = await jpost(`/api/accounts/${id}/shark/${encodeURIComponent(firstPlugin.id)}/run`, {});
    ok('account shark run endpoint', Boolean(shRun.result && shRun.result.pluginId === firstPlugin.id), JSON.stringify(shRun.result ?? {}));
  }
  for (const mod of ['mine', 'magic_ext', 'lingbao', 'family', 'activities', 'ranch_family', 'dreamland', 'sprite_ext']) {
    const nm = await jget(`/api/accounts/${id}/native/${mod}`);
    ok(`native module GET ${mod}`, nm && nm.module === mod && Array.isArray(nm.rows), JSON.stringify(nm).slice(0, 80));
  }
  const nAct = await jpost(`/api/accounts/${id}/native/mine/action`, { action: 'egg' });
  ok('native module POST mine/action', Boolean(nAct.result && nAct.result.module === 'mine'), JSON.stringify(nAct.result ?? {}));
  const optExt = await jput(`/api/accounts/${id}/options`, {
    farm: { mineAutoEnable: true, mpAutoGemSynth: true, lingbaoAutoEnable: true, familyTechAutoUpgrade: true, activityAutoEnable: true },
    ranch: { mcFamilyEnable: true, dreamlandEnable: true, spritePerformHome: true },
  });
  ok(
    'native fused options persistence',
    optExt.options?.farm?.mineAutoEnable === true &&
      optExt.options?.farm?.mpAutoGemSynth === true &&
      optExt.options?.farm?.lingbaoAutoEnable === true &&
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
    },
    ranch: {
      mcFamilyEnable: Boolean(det.options.ranch.mcFamilyEnable),
      dreamlandEnable: Boolean(det.options.ranch.dreamlandEnable),
      spritePerformHome: Boolean(det.options.ranch.spritePerformHome),
    },
  });
  const actRes = await jpost(`/api/accounts/${id}/action`, { label: '翻地', channel: 'farm', targetId: 0 });
  ok('popup action endpoint', actRes.ok === true, JSON.stringify(actRes).slice(0, 80));
  const log = await jget(`/api/accounts/${id}/log?after=0`);
  ok('log endpoint', Array.isArray(log.lines), '');
} else {
  console.log('  (no account; create one via POST /api/accounts first)');
}
console.log(`pass=${pass} fail=${fail}`);
process.exit(fail ? 1 : 0);