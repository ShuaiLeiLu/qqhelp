import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkStorageLock } from '../src/shark/storageLock.ts';
import { FarmHelperWork } from '../src/shark/farmHelper/host.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';

const bytes = readFileSync(new URL('../../../_shark/农场助手[毛巴马]@0.7.5/src/logic.jsc', import.meta.url));
assert.equal(createHash('sha256').update(bytes).digest('hex'), '7299f7cc034167724b23232b16c4175873964c7824a32c53443c632f7cd1b066');
const source = bytes.map(b => b ^ 123).toString();
function extract(start, end) {
  const at = source.indexOf(start);
  const until = source.indexOf(end, at);
  assert.ok(at >= 0 && until > at);
  return source.slice(at, until);
}
const helper = extract('function processIds(', '\n}') + '\n}\n' +
  extract('async function tolockcrop(', '\n}') + '\n}\n(async () => {\n' +
  extract('    if (player.rule.fruit_lock) {', '    if (player.rule.fruit_sale) {') + '\n})()';

for (const storageFirst of [true, false]) {
  for (const target of [1, 2]) {
    test('订单果实共享库存，仓库先运行=' + storageFirst + '，仓库目标=' + target, async t => {
      t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
      let lock = 2;
      const writes = [];
      const fruit = () => ({ cId: 20, cName: '订单作物', amount: 3, isLock: lock });
      function write(owner, crop) {
        const [id, value] = crop.split(':').map(Number);
        assert.equal(id, 20);
        assert.notEqual(value, lock);
        writes.push([owner, value]);
        lock = value;
        return { ecode: 0 };
      }
      async function storage() {
        const result = await runSharkStorageLock({ qq: 'fixture', farm: {}, farmNowSeconds: () => 345600,
          log() {}, noteAction() {}, cgi: { callShark(domain, path, fields) {
            let data;
            if (path === 'cgi_farm_seedhb') data = { ecode: 0, seedList: [] };
            else if (path === 'cgi_farm_getusercrop') data = { crop: [fruit()] };
            else if (path === 'cgi_fish_user_rep') data = [];
            else {
              assert.equal(domain, 'ncf');
              assert.equal(path, 'cgi_farm_set_lock');
              data = write('仓库', fields.crop);
            }
            return { ok: true, data };
          } } }, { isLock8: target });
        assert.equal(result.ok, true);
      }
      async function farmHelper() {
        await runInNewContext(helper, { player: { rule: { fruit_lock: '20' } }, state: { rep_crop: [fruit()], rep_couponcrop: [] },
          cropData: { 20: { name: '订单作物' } }, logger: { log() {}, error: assert.fail },
          actpost(_seconds, _name, url, data) {
            assert.equal(url, '{!ncf}cgi_farm_set_lock');
            return write('助手', data.crop);
          } });
      }
      async function localHelper() {
        const worker = new FarmHelperWork();
        const host = { qq: '101', uid: '1', now: () => 345600, active: () => true,
          crops: [{ id: 20, name: '订单作物' }], vipLevel: () => 0, vipUntil: () => 0,
          readCache: () => ({}), saveCache() {}, log() {}, delay: async () => {},
          nutrients: async () => ({ actions: 0 }), train: async () => undefined,
          cgi: { async callShark(channel, path, params) {
            let data;
            switch (path) {
              case 'cgi_farm_getusercrop': data = { crop: params.buyway ? [] : [fruit()] }; break;
              case 'cgi_farm_getuserseed': data = []; break;
              case 'cgi_farm_get_virtualtools': data = { virtualtool: [] }; break;
              case 'cgi_farm_qzuan_query': data = { ecode: 0 }; break;
              case 'cgi_farm_seedhb': data = { ecode: 0, seedList: [], tasks: [], skillList: [], itemList: [] }; break;
              case 'cgi_farm_index': data = { user: { uinLogin: 101 }, farmlandStatus: [] }; break;
              case 'cgi_farm_set_lock':
                assert.equal(channel, 'ncf');
                data = write('助手', params.crop);
                break;
              default: assert.fail(path);
            }
            return { ok: true, data };
          } } };
        const result = await runSharkPlugin('农场助手[毛巴马]@0.7.5',
          { farm_enable: true, fruit_lock: '20', jieqi_enable: false, garden_enable: false, friend_farm_enable: false },
          { runFarmHelperWork: (lane, rule) => worker.step(lane, rule, host, true),
            runFarmHelperVip: async () => ({ ok: true, actions: 0 }), onAuthExpired: assert.fail });
        assert.ok(result.ok, result.summary);
      }
      const expected = storageFirst ? [[target === 1 ? '仓库' : '助手', 1]] : [['助手', 1]];
      if (!storageFirst && target === 2) expected.push(['仓库', 2]);
      for (const runHelper of [farmHelper, localHelper]) {
        lock = 2;
        writes.length = 0;
        for (const run of storageFirst ? [storage, runHelper] : [runHelper, storage]) await run();
        assert.deepEqual(writes, expected);
        assert.equal(lock, expected.at(-1)[1]);
      }
    });
  }
}
