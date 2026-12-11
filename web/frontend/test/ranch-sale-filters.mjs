import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import { createRoot } from 'react-dom/client';
    import { OptionFormPanel } from './src/components/OptionFormPanel';
    const options = { farm:{}, global:{}, ranch:{ workUntil:false, mcSaleOnlyIHave:true, mcCubOnlyIHave:true,
      mcSaleProductIds:'31/32', mcCubSaleIds:'31/32', mcAutoSaleKeep:'9007199254740993', mcAutoCubSaleKeep:'9223372036854775807' } };
    createRoot(document.querySelector('main')).render(<OptionFormPanel id={7} domain="ranch" scope="1.0"
      initialTab="Sale" options={options} onSaved={() => {}}/>);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader:'tsx',
}, bundle:true, write:false, define:{'process.env.NODE_ENV':'"production"'} });
const browser = await chromium.launch({headless:true, executablePath:process.env.CHROMIUM_PATH});
try {
  const page = await browser.newPage();
  const reads = [];
  const writes = [];
  await page.route('**/*', route => {
    const url = new URL(route.request().url());
    if (url.pathname === '/') return route.fulfill({contentType:'text/html', body:'<main></main>'});
    if (url.pathname.endsWith('/sale-options') || url.pathname.endsWith('/ranch-sale-options')) {
      const owned = url.searchParams.get('owned');
      reads.push([url.pathname.split('/').at(-1), owned, url.searchParams.get('opening')]);
      const rows = [{id:31,name:'有库存',level:1}, {id:32,name:'无库存',level:2}];
      return route.fulfill({json:{rows:owned === '1' ? rows.slice(0,1) : rows}});
    }
    if (route.request().method() === 'PUT') {
      const patch = route.request().postDataJSON();
      writes.push(patch.ranch);
      return route.fulfill({json:{options:{ranch:patch.ranch, farm:{}, global:{}}}});
    }
    return route.abort();
  });
  await page.goto('http://offline.test/');
  await page.addScriptTag({content:bundle.outputFiles[0].text});
  for (const [button, flag] of [['选择售出品种','仅显示仓库有的'],['选择售出幼崽','仅显示背包有的']]) {
    const open = page.getByRole('button',{name:button,exact:true});
    const cub = flag.includes('背包');
    const keep = page.getByRole('spinbutton', { name: cub ? '自动卖出并保留幼崽数量' : '自动卖出并保留动物或副产品数量' });
    assert.equal(await keep.inputValue(), cub ? '9223372036854775807' : '9007199254740993');
    await open.click();
    await page.getByLabel('选定有库存').waitFor();
    assert.equal(await page.getByLabel('选定无库存').count(),0,JSON.stringify(reads));
    assert.equal(await page.getByRole('button',{name:'全部售出'}).isDisabled(),true);
    await page.getByRole('button',{name:'全部保留'}).click();
    assert.equal(await page.getByRole('button',{name:'全部保留'}).isDisabled(),true);
    assert.equal(await page.getByRole('button',{name:'全部售出'}).isEnabled(),true);
    await page.getByRole('button',{name:'确认写入'}).click();
    await page.getByLabel(flag,{exact:true}).click();
    await open.click();
    await page.getByLabel('选定无库存').waitFor();
    assert.equal(await page.getByLabel('选定无库存').isChecked(),true);
    assert.equal(await page.getByLabel('选定有库存').isChecked(),false);
    assert.equal(await page.getByRole('button',{name:'全部售出'}).isEnabled(),true);
    assert.equal(await page.getByRole('button',{name:'全部保留'}).isEnabled(),true);
    await page.getByRole('button',{name:'确认写入'}).click();
  }
  assert.deepEqual(writes,[]);
  await page.getByRole('button',{name:'保存设置',exact:true}).click();
  await page.getByText('牧场设置已保存',{exact:true}).waitFor();
  assert.deepEqual(reads,[['ranch-sale-options','1','1'],['ranch-sale-options','0','1'],['sale-options','1','1'],['sale-options','0','1']]);
  assert.deepEqual(writes,[{mcSaleOnlyIHave:false,mcSaleProductIds:'32',mcCubOnlyIHave:false,mcCubSaleIds:'32',workUntil:false}]);
  const productLabel = '自动卖出并保留动物或副产品数量';
  const cubLabel = '自动卖出并保留幼崽数量';
  const productKeep = page.getByRole('spinbutton', {name:productLabel});
  const cubKeep = page.getByRole('spinbutton', {name:cubLabel});
  await productKeep.fill('00007');
  await cubKeep.fill('99950');
  await page.getByRole('button', {name:'增加' + cubLabel,exact:true}).click();
  assert.equal(await cubKeep.inputValue(), '99999');
  await cubKeep.press('ArrowDown');
  assert.equal(await cubKeep.inputValue(), '99899');
  assert.equal(await productKeep.inputValue(), '00007');
  const write = page.waitForRequest(request => request.method() === 'PUT');
  await page.getByRole('button', {name:'保存设置',exact:true}).click();
  const edited = (await write).postDataJSON().ranch;
  assert.deepEqual([edited.mcAutoSaleKeep, edited.mcAutoCubSaleKeep], ['00007', 99899]);
  console.log('两种牧场出售名单均保留隐藏勾选，确认保存时写入。');
} finally {
  await browser.close();
}
