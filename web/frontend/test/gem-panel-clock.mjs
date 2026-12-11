import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';

export async function replayGemPolling(browser, bundle) {
  const file = new URL('../../../_shark/宝石合成[佚名]@1.1.0/panel.vue', import.meta.url);
  const bytes = readFileSync(file);
  assert.equal(createHash('sha256').update(bytes).digest('hex'),
    '436bbea42c5acdd57ebbcdc9804be8026e11a1879c8837b8c3202107212e324b');
  const script = bytes.toString().split('const shark =')[1].split('</script>')[0];
  const page = await browser.newPage();
  try {
    await page.clock.install({ time: new Date('2026-01-01T00:00:00Z') });
    await page.clock.pauseAt(new Date('2026-01-01T00:00:01Z'));
    await page.setContent('<main></main>');
    await page.evaluate(source => {
      const start = Date.now();
      function host() {
        const reads = [], actions = [];
        function invoke(method) {
          const queue = method === 'getGemData' ? reads : actions;
          return new Promise((resolve, reject) => queue.push({ at: Date.now() - start, resolve, reject }));
        }
        return { reads, actions, invoke };
      }
      const vue = host(), react = host();
      window.fixture = { vue, react };
      let mounted, unmount;
      // Run the original setup script, including refresh, onSync and both lifecycle hooks.
      const setup = new Function('inject', 'ref', 'computed', 'onMounted', 'onBeforeUnmount', 'ElMessage',
        'const shark =' + source + '\nreturn { onSync, online: () => alive };');
      window.originalPanel = setup(() => vue, value => ({ value }), get => ({ get value() { return get(); } }),
        cb => { mounted = cb; }, cb => { unmount = cb; }, { success() {}, error() {}, warning() {} });
      window.originalPanel.unmount = unmount;
      mounted();
      window.fetch = async (url, options) => {
        if (url.endsWith('/panel')) return Response.json(await react.invoke('getGemData'));
        if (url.endsWith('/action')) {
          if (JSON.parse(options.body).action !== 'gem_sync') throw Error('unexpected action');
          const error = await react.invoke('onManualSync');
          return Response.json({ result: { ok: !error, message: error || '完成' } });
        }
        if (!url.endsWith('/mp_gem_yanling')) throw Error('unexpected url ' + url);
        return Response.json({ ok: true, rows: [], metrics: [], columns: [] });
      };
    }, script);
    await page.addScriptTag({ content: bundle });
    await page.getByRole('alert').filter({ hasText: '未响应' }).waitFor();
    const trace = async expected => {
      const times = await page.evaluate(() =>
        [fixture.vue, fixture.react].map(h => h.reads.map(r => r.at)));
      assert.deepEqual(times[0], expected);
      assert.deepEqual(times[1], times[0]);
    };
    const reply = (queue, index, value, reject = false) => page.evaluate(({ queue, index, value, reject }) => {
      for (const h of [fixture.vue, fixture.react]) {
        const pending = h[queue][index];
        if (reject) pending.reject(new Error('fixture offline'));
        else if (queue === 'reads') pending.resolve({ status: 'done', types: [], equipGems: { 17: value } });
        else pending.resolve(value);
      }
    }, { queue, index, value, reject });
    const online = async count => {
      await page.getByText('守卫 17 · ' + count + ' 颗').waitFor();
      await page.getByRole('alert').filter({ hasText: '未响应' }).waitFor({ state: 'hidden' });
      assert.equal(await page.evaluate(() => originalPanel.online()), true);
    };
    const offline = async () => {
      await page.getByRole('alert').filter({ hasText: '未响应' }).waitFor();
      assert.equal(await page.evaluate(() => originalPanel.online()), false);
    };
    const advance = ms => page.clock.runFor(ms);
    const sync = (count = 1) => page.evaluate(n => {
      const button = [...document.querySelectorAll('button')].find(b => b.textContent === '同步宝石背包');
      for (let i = 0; i < n; i++) { void originalPanel.onSync(); button.click(); }
    }, count);
    const reads = [0];
    await advance(6500); await trace(reads); // initial response still pending at 5s
    await reply('reads', 0, 1); await online(1);
    await advance(8500); reads.push(10000, 15000); await trace(reads);
    await reply('reads', 2, null, true); await offline();
    await advance(5100); await trace(reads); // offline at the 20s tick
    await reply('reads', 1, 2); await online(2); // outstanding older read can restore polling
    await advance(4900); reads.push(25000); await trace(reads);
    await reply('reads', 3, null, true); await offline();
    await advance(6000); await sync();
    await reply('actions', 0, null, true); await offline();
    await advance(5000); await trace(reads); // transport rejection causes no read
    await sync(); await reply('actions', 1, '业务失败');
    reads.push(36000); await trace(reads);
    await reply('reads', 4, 3); await online(3);
    await advance(4000); reads.push(40000); await trace(reads);
    await advance(1000); await sync(2);
    await reply('actions', 2, null); await reply('actions', 3, '第二笔被拒');
    reads.push(41000, 41000); await trace(reads);
    await reply('reads', 7, 4); await online(4);
    await reply('reads', 6, 5); await online(5);
    const success = page.getByText('背包数据已同步',{exact:true});
    const refused = page.getByText('第二笔被拒',{exact:true});
    await success.waitFor(); await refused.waitFor();
    await advance(1500);
    await success.waitFor({state:'hidden'}); await refused.waitFor();
    await advance(1000);
    await refused.waitFor({state:'hidden'});
    await advance(1500); reads.push(45000); await trace(reads);
    await sync(); await reply('actions', 4, null, true); await offline();
    await advance(5000); await trace(reads);
    await sync(); await reply('actions', 5, null); reads.push(50000); await trace(reads);
    await page.evaluate(() => { originalPanel.unmount(); unmountGem(); });
    await page.getByText('宝石库存', { exact: true }).waitFor({ state: 'hidden' });
    await reply('reads', 8, 6);
    await advance(15000); await trace(reads);
    // A late reply from account 8 also cannot populate the next mounted account.
    await page.evaluate(() => mountGem(9));
    await page.getByRole('alert').filter({ hasText: '未响应' }).waitFor();
    await reply('reads', 5, 99);
    await advance(5000);
    assert.equal(await page.getByText('守卫 17 · 99 颗').count(), 0);
    assert.equal(await page.evaluate(() => fixture.react.reads.length), reads.length + 1);
    console.log('原 Vue 与 React 面板的固定 5 秒虚拟时钟回放通过');
  } finally {
    await page.close();
  }
}
