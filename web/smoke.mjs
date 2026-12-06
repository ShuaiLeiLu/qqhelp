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
  const st = await jput(`/api/accounts/${id}/options`, { farm: { refreshMyFarmMinutes: 45 } });
  ok('options save', st.options.farm.refreshMyFarmMinutes === 45, '');
  await jput(`/api/accounts/${id}/options`, { farm: { refreshMyFarmMinutes: 30 } });
  const upd = await jget('/api/update-check');
  ok('update-check shape', typeof upd.current === 'string' && 'remote' in upd, '');
  const log = await jget(`/api/accounts/${id}/log?after=0`);
  ok('log endpoint', Array.isArray(log.lines), '');
} else {
  console.log('  (no account; create one via POST /api/accounts first)');
}
console.log(`pass=${pass} fail=${fail}`);
process.exit(fail ? 1 : 0);