const assert = require('node:assert/strict');
const {readFileSync} = require('node:fs');
const {resolve} = require('node:path');
const {createHash} = require('node:crypto');

module.exports = async function mountHostControls(browser, mount) {
  const asset = resolve(process.env.SHARK_627_PLAYER_SAMPLE, '../remote-ui/assets/index-B5g4yNgN.js');
  const bytes = readFileSync(asset);
  assert.equal(createHash('sha256').update(bytes).digest('hex'),
    '564dc10351631193f205e1dc998c890b0ff62b8af3adca49a5dac94e682cb936');
  const boot = 'IC(vre).use(zte,{size:"small",zIndex:3e3}).mount("#app");';
  const source = bytes.toString();
  assert.ok(source.includes(boot));
  const reference = await browser.newPage();
  await reference.route('**/*', route => {
    const url = new URL(route.request().url());
    if (url.origin === 'http://host.fixture' && url.pathname === '/') return route.fulfill({
      contentType:'text/html', body:'<main id="app"></main><script type="module" src="/host.js"></script>',
    });
    if (url.origin === 'http://host.fixture' && url.pathname === '/host.js') return route.fulfill({
      contentType:'text/javascript', body:source.replace(boot,()=>mount),
    });
    return route.abort();
  });
  await reference.goto('http://host.fixture/');
  await reference.waitForFunction(()=>typeof window.loadRule === 'function');
  return reference;
};
