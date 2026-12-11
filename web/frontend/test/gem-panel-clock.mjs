import assert from 'node:assert/strict';

export async function replayGemPolling(browser, bundle) {
  const page = await browser.newPage();
  try {
    await page.clock.install({ time: new Date('2026-01-01T00:00:00Z') });
    await page.clock.pauseAt(new Date('2026-01-01T00:00:01Z'));
    await page.setContent('<main></main>');
    await page.evaluate(() => {
      const start = Date.now();
      const reads = [];
      const actions = [];
      const invoke = (queue) => new Promise((resolve, reject) => queue.push({ at: Date.now() - start, resolve, reject }));
      window.fixture = { reads, actions };
      window.fetch = async (url, options) => {
        if (url.endsWith('/panel')) return Response.json(await invoke(reads));
        if (url.endsWith('/action')) {
          if (JSON.parse(options.body).action !== 'gem_sync') throw Error('unexpected action');
          const error = await invoke(actions);
          return Response.json({ result: { ok: !error, message: error || '完成' } });
        }
        if (!url.endsWith('/mp_gem_yanling')) throw Error(`unexpected url ${url}`);
        return Response.json({ ok: true, rows: [], metrics: [], columns: [] });
      };
    });
    await page.addScriptTag({ content: bundle });
    await page.getByRole('alert').filter({ hasText: '暂未同步' }).waitFor();

    const trace = async (expected) => {
      const times = await page.evaluate(() => window.fixture.reads.map((r) => r.at));
      assert.deepEqual(times, expected);
    };
    const reply = (queue, index, value, reject = false) =>
      page.evaluate(
        ({ queue, index, value, reject }) => {
          const pending = window.fixture[queue][index];
          if (reject) pending.reject(new Error('fixture offline'));
          else if (queue === 'reads') pending.resolve({ status: 'done', types: [], equipGems: { 17: value } });
          else pending.resolve(value);
        },
        { queue, index, value, reject },
      );
    const online = async (count) => {
      await page.getByText(`守卫 17 · ${count} 颗`).waitFor();
      await page.getByRole('alert').filter({ hasText: '暂未同步' }).waitFor({ state: 'hidden' });
    };
    const offline = async () => {
      await page.getByRole('alert').filter({ hasText: '暂未同步' }).waitFor();
    };
    const advance = (ms) => page.clock.runFor(ms);
    const sync = (count = 1) =>
      page.evaluate((n) => {
        const button = [...document.querySelectorAll('button')].find((b) => b.textContent === '同步宝石背包');
        for (let i = 0; i < n; i++) button.click();
      }, count);

    const reads = [0];
    await advance(6500);
    await trace(reads);
    await reply('reads', 0, 1);
    await online(1);
    await advance(8500);
    reads.push(10000, 15000);
    await trace(reads);
    await reply('reads', 2, null, true);
    await offline();
    await advance(5100);
    await trace(reads);
    await reply('reads', 1, 2);
    await online(2);
    await advance(4900);
    reads.push(25000);
    await trace(reads);
    await reply('reads', 3, null, true);
    await offline();
    await advance(6000);
    await sync();
    await reply('actions', 0, null, true);
    await offline();
    await advance(5000);
    await trace(reads);
    await sync();
    await reply('actions', 1, '业务失败');
    reads.push(36000);
    await trace(reads);
    await reply('reads', 4, 3);
    await online(3);
    await page.evaluate(() => window.unmountGem());
    await page.getByText('宝石库存', { exact: true }).waitFor({ state: 'hidden' });
    await advance(15000);
    await trace(reads);

    // Late reply from previous account must not populate newly mounted account
    await page.evaluate(() => window.mountGem(9));
    await page.getByRole('alert').filter({ hasText: '暂未同步' }).waitFor();
    await advance(5000);
    assert.equal(await page.evaluate(() => window.fixture.reads.length), reads.length + 1);
    console.log('原生宝石面板 5 秒虚拟时钟与切号隔离回放通过');
  } finally {
    await page.close();
  }
}
