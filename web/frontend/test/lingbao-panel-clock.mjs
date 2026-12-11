import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const bundleDir = new URL('../../../_shark/灵宝自动处理[王叔]@1.6.1/', import.meta.url);
function original(file, digest) {
  const bytes = readFileSync(new URL(file, bundleDir));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), digest, file);
  return (file.endsWith('.jsc') ? bytes.map(x => x ^ 123) : bytes).toString();
}
function body(source, prefix) {
  const start = source.indexOf(prefix);
  assert.notEqual(start, -1, prefix);
  return source.slice(start, source.indexOf('\n}', start) + 2);
}
const vue = original('panel.vue', 'd87e74aaeb91e81743b58e285cc72e020cfe4fd89a97a13dd2be4c43f29af533');
const adapter = original('adpter.jsc', '9425fe16c779f4799eb17a5ef1212bbec755751587928697c651106566e542a7');
const plugin = original('plugin.jsc', '5cea1beae8c7ea87cb0a82a48d281303d50302940f99fa2310545e86b780cc82');
const setup = vue.split('<script setup>')[1].split('</script>')[0].replace(/^import .* from 'vue';$/m, '');
const entry = `
import React from 'react';
import { createRoot } from 'react-dom/client';
import { flushSync } from 'react-dom';
import { SharkLingbaoPanel } from './src/components/SharkLingbaoPanel';
let root, mounted, unmounted, sequence = 0;
const started = Date.now();
const trace = { original: [], local: [] };
const config = { failCheck: false, rejectRead: false, badPool: false };
let gate, held, revision = 0, acknowledged = -1;
let panelNeedRefresh = true, manaPoolinfo, opCallbacks = {}, opDownloads = [], timeLock = 0;
const logger = { log() {}, error() {} };
const getmanaPool = async () => {
  if (held === 'pool') await gate.promise;
  manaPoolinfo = { lingbaos: [{quality: 3, heroIndex: 0}] };
  return { isok: !config.badPool };
};
const dayManage = async () => {};
const onPanelShow = ${body(plugin, 'async function (refresh) {')};
const needRefresh = ${body(plugin, 'async () => {\n  return panelNeedRefresh;')};
const show = ${body(adapter, "async () => {\n  if (typeof onPanelShow")};
const op = ${body(adapter, 'async (op, data) => {')};
async function event(side, name) {
  trace[side].push([Date.now() - started, name]);
  if (held === name) await gate.promise;
}
const sharkHost = { async invoke(name, ...args) {
  await event('original', name);
  if (name === 'needRefresh') { if (config.failCheck) throw 'probe failed'; const pending = await needRefresh(); if (held === 'probeReply') await gate.promise; return pending; }
  if (name === 'getShowData') { if (config.rejectRead) throw 'read failed'; return show(); }
  if (name === 'doOp') return op(...args);
  throw Error(name);
} };
window.fetch = async url => {
  if (url.endsWith('/shark')) return Response.json({config:{'灵宝自动处理_王叔_1_6_1':{enabled:false,rule:{}}}});
  if (url.endsWith('check=1')) {
    await event('local','needRefresh');
    if (config.failCheck) throw Error('probe failed');
    const response = {revision, pending: revision !== acknowledged};
    if (held === 'probeReply') await gate.promise;
    return Response.json(response);
  }
  if (url.endsWith('/panel')) {
    await event('local','getShowData');
    if (config.rejectRead) throw Error('read failed');
    acknowledged = revision;
    const atStart = revision;
    if (held === 'pool') await gate.promise;
    return Response.json({ revision: atStart, counts: config.badPool ? undefined : {gold:1,purple:0,blue:0} });
  }
  if (url.endsWith('/organize')) { await event('local','doOp'); return Response.json({ok:true,summary:'完成'}); }
  throw Error(url);
};
function originalInstance() {
  const ref = value => ({value}), inject = () => sharkHost, toRaw = x => x;
  const onMounted = fn => { mounted = fn; }, onUnmounted = fn => { unmounted = fn; };
  ${setup}
  return {click: () => onClickOperation('一键整理', {}), state: () => ({
    count: panelData.value.data[0]?.gold ?? null, alert: tipsVisiable.value ? tipsContent.value : ''
  })};
}
let panel;
window.fixture = {
  trace, config, dirty() { panelNeedRefresh = true; revision++; },
  mount() { panel = originalInstance(); mounted(); root = createRoot(document.querySelector('main'));
    flushSync(() => root.render(<SharkLingbaoPanel key={++sequence} id={7}/>)); },
  leave() { unmounted(); root.unmount(); },
  click() {
    void panel.click();
    flushSync(() => [...document.querySelectorAll('button')].find(b=>b.textContent==='操作').click());
    document.querySelector('[role="menuitem"]').click();
  },
  state() { return panel.state(); },
  hold(name) { held = name; gate = Promise.withResolvers(); },
  release() { held = undefined; gate.resolve(); }
};`;

export async function comparePanelClocks(browser) {
  const script = await build({ stdin: { contents: entry, loader: 'tsx',
    resolveDir: fileURLToPath(new URL('../', import.meta.url)) }, bundle: true, write: false,
    define: { 'process.env.NODE_ENV': '"production"' } });
  const page = await browser.newPage();
  try {
    await page.clock.install({ time: new Date('2026-12-09T00:00:00Z') });
    await page.clock.pauseAt(new Date('2026-12-09T00:00:01Z'));
    await page.setContent('<main></main>');
    await page.addScriptTag({ content: script.outputFiles[0].text });
    const expected = [];
    async function compare(...events) {
      expected.push(...events);
      const trace = await page.evaluate(() => fixture.trace);
      assert.deepEqual(trace.original, expected, '原包事件');
      assert.deepEqual(trace.local, expected, '本地事件');
    }
    async function state(count, warning) {
      const original = await page.evaluate(() => fixture.state());
      assert.equal(original.count, count);
      assert.equal(original.alert.includes('read failed'), warning);
      assert.equal(await page.getByText(/未穿金色 1/).count(), count === 1 ? 1 : 0);
      assert.equal(await page.getByRole('alert').count(), warning ? 1 : 0);
    }
    await page.evaluate(() => fixture.mount());
    await page.getByText(/未穿金色 1/).waitFor();
    await compare([0,'getShowData']);
    await page.clock.runFor(4999);
    await compare();
    await page.clock.runFor(1);
    await compare([5000,'needRefresh']);
    await page.clock.runFor(2500);
    await page.evaluate(() => fixture.click());
    await compare([7500,'doOp'], [7500,'getShowData']);
    await page.evaluate(() => { fixture.dirty(); fixture.config.failCheck = true; });
    await page.clock.runFor(2500);
    await compare([10000,'needRefresh']);
    await state(1, false);
    await page.evaluate(() => { fixture.config.failCheck = false; fixture.config.badPool = true; });
    await page.clock.runFor(5000);
    await compare([15000,'needRefresh'], [15000,'getShowData']);
    await state(null, false);
    await page.clock.runFor(5000);
    await compare([20000,'needRefresh']);
    await page.evaluate(() => { fixture.config.badPool = false; fixture.dirty(); });
    await page.clock.runFor(5000);
    await compare([25000,'needRefresh'], [25000,'getShowData']);
    await state(1, false);
    // Transport rejection occurs before the host consumes the flag.
    await page.evaluate(() => { fixture.config.rejectRead = true; fixture.dirty(); });
    await page.clock.runFor(5000);
    await compare([30000,'needRefresh'], [30000,'getShowData']);
    await state(1, true);
    await page.evaluate(() => { fixture.config.rejectRead = false; });
    await page.clock.runFor(5000);
    await compare([35000,'needRefresh'], [35000,'getShowData']);
    await state(1, false);
    await page.evaluate(() => { fixture.hold('pool'); fixture.dirty(); });
    await page.clock.runFor(5000);
    await compare([40000,'needRefresh'], [40000,'getShowData']);
    await page.clock.runFor(5000);
    await compare([45000,'needRefresh']);
    await page.evaluate(() => fixture.leave());
    await page.clock.runFor(5000);
    await page.evaluate(() => fixture.release());
    assert.equal(await page.locator('main').innerText(), '');
    await compare();
    await page.evaluate(() => fixture.mount());
    await page.getByText(/未穿金色 1/).waitFor();
    await compare([50000,'getShowData']);
    await page.evaluate(() => { fixture.dirty(); fixture.hold('needRefresh'); });
    await page.clock.runFor(5000);
    await compare([55000,'needRefresh']);
    await page.evaluate(() => { fixture.leave(); fixture.release(); });
    await page.clock.runFor(10000);
    const last = await page.evaluate(() => fixture.trace);
    assert.deepEqual(last.original, [...expected, [55000,'getShowData']]);
    assert.deepEqual(last.local, last.original);
    await page.evaluate(() => fixture.mount());
    await page.getByText(/未穿金色 1/).waitFor();
    await page.evaluate(() => { fixture.hold('doOp'); fixture.click(); });
    await page.evaluate(() => { fixture.click(); fixture.leave(); });
    await page.clock.runFor(5000);
    await page.evaluate(() => fixture.release());
    const afterOperation = await page.evaluate(() => fixture.trace);
    assert.deepEqual(afterOperation.original.slice(last.original.length), [[65000,'getShowData'],
      [65000,'doOp'], [65000,'doOp'], [70000,'getShowData'], [70000,'getShowData']]);
    assert.deepEqual(afterOperation.local, afterOperation.original);
    await page.evaluate(() => fixture.mount());
    await page.getByText(/未穿金色 1/).waitFor();
    await page.evaluate(() => { fixture.dirty(); fixture.hold('probeReply'); });
    await page.clock.runFor(5000);
    await page.evaluate(() => fixture.click());
    await page.evaluate(() => fixture.release());
    const delayedProbe = await page.evaluate(() => fixture.trace);
    assert.deepEqual(delayedProbe.original.slice(afterOperation.original.length), [
      [70000,'getShowData'], [75000,'needRefresh'], [75000,'doOp'],
      [75000,'getShowData'], [75000,'getShowData'],
    ]);
    assert.deepEqual(delayedProbe.local, delayedProbe.original);
    console.log('原包与网页面板共用 75 秒模拟时钟：检查、整理、失败恢复、卸载与重挂通过');
  } finally { await page.close(); }
}
