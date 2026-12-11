import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import {createRoot} from 'react-dom/client';
    import {OptionFormPanel} from './src/components/OptionFormPanel';
    const options = { farm:{saleOnlyIHave:false, saleOnlyIHaveSeeds:false, saleExceptMill:false,autoSaleFruitIds:"99/2",autoSaleSeedIds:"99/2"}, ranch:{}, global:{} };
    const root = createRoot(document.querySelector('main'));
    window.selectAccount = id => root.render(<section data-account={id}><OptionFormPanel key={id} id={id} domain="farm" initialTab="Sale"
      options={options} onSaved={() => {}}/></section>);
    window.selectAccount(1);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader:'tsx',
}, bundle:true, write:false, define:{'process.env.NODE_ENV':'"production"'} });
const browser = await chromium.launch({headless:true, executablePath:process.env.CHROMIUM_PATH});
try {
  const page = await browser.newPage();
  const writes = [];
  await page.route('**/*', route => {
    if (new URL(route.request().url()).pathname.endsWith('/farm-sale/options')) {
      return route.fulfill({json:{rows:[
        {id:1,name:'99'}, {id:40,name:'牧草',bulkSaleBlocked:true}, {id:2,name:'锁定作物',bulkSaleBlocked:true},
        {id:3,name:'99'}, {id:4,name:'零库存',bulkSaleBlocked:true},
      ]}});
    }
    if (route.request().method() === 'PUT') {
      writes.push(route.request().postDataJSON());
      return route.fulfill({json:{options:{farm:{}, ranch:{}, global:{}}}});
    }
    return route.fulfill({contentType:'text/html', body:'<main></main>'});
  });
  await page.goto('http://offline.test/');
  const load = () => page.addScriptTag({content:bundle.outputFiles[0].text});
  await load();
  const fruit = page.getByLabel('仅显示仓库有的', {exact:true});
  const seed = page.getByLabel('仅显示背包有的', {exact:true});
  assert.equal(await fruit.isChecked(), true);
  assert.equal(await seed.isChecked(), true);
  // Both visible crops are named after the hidden selected ID 99.
  const cropRow = id => page.getByRole('row').filter({has:page.getByRole('cell', {name:String(id), exact:true})});
  const open = page.getByRole('button', {name:'选择售出果实'});
  for (const button of [page.getByRole('button', {name:'选择售出种子'}), open]) {
    await button.click();
    const locked = page.getByLabel('选定锁定作物');
    await locked.waitFor();
    assert.equal(await locked.isChecked(), true);
    for (const id of [1, 3]) assert.equal(await cropRow(id).getByRole('checkbox').isChecked(), false);
    await locked.click();
    assert.equal(await locked.isDisabled(), true);
    await page.getByRole('cell', {name:'锁定作物', exact:true}).click();
    assert.equal(await locked.isChecked(), false);
    assert.equal(await page.getByLabel('选定牧草').isDisabled(), true);
    assert.equal(await page.getByLabel('选定零库存').isDisabled(), true);
    if (button !== open) {
      await cropRow(3).getByRole('checkbox').click();
      await page.getByRole('button', {name:'确认写入'}).click();
    }
  }
  assert.equal(await page.getByRole('button', {name:'全部保留'}).isDisabled(), true);
  await page.getByRole('button', {name:'全部售出'}).click();
  assert.equal(await page.getByLabel('选定牧草').isChecked(), false);
  assert.equal(await page.getByLabel('选定锁定作物').isChecked(), false);
  assert.equal(await cropRow(1).getByRole('checkbox').isChecked(), true);
  assert.equal(await cropRow(3).getByRole('checkbox').isChecked(), true);
  await page.getByRole('button', {name:'全部保留'}).click();
  assert.equal(await cropRow(1).getByRole('checkbox').isChecked(), false);
  await page.getByRole('button', {name:'全部售出'}).click();
  await page.getByRole('button', {name:'确认写入'}).click();
  for (const label of ['自动卖出并保留果实个数', '自动卖出并保留种子个数']) {
    const reserve = page.getByRole('spinbutton', {name:label, exact:true});
    await reserve.fill('12');
    await reserve.press('ArrowUp');
    assert.equal(await reserve.inputValue(), '112');
    await page.getByRole('button', {name:'减少' + label}).click();
    assert.equal(await reserve.inputValue(), '12');
    await reserve.press('ArrowDown');
    assert.equal(await reserve.inputValue(), '0');
    await reserve.fill('99950');
    await page.getByRole('button', {name:'增加' + label}).click();
    assert.equal(await reserve.inputValue(), '99999');
  }
  const fruitKeep = page.getByRole('spinbutton', {name:'自动卖出并保留果实个数', exact:true});
  await fruitKeep.fill('00012');
  await fruitKeep.press('Tab');
  assert.equal(await fruitKeep.inputValue(), '00012');
  await fruit.click();
  await page.getByLabel('不卖牧场能用到的作物', {exact:true}).click();
  await page.getByRole('button', {name:'保存设置',exact:true}).click();
  await page.getByText('农场设置已保存', {exact:true}).waitFor();
  assert.equal(writes.length, 1);
  assert.equal(writes[0].farm.autoSaleCropsKeep, '00012');
  assert.equal(writes[0].farm.autoSaleSeedsKeep, 99999);
  assert.equal(writes[0].farm.saleExceptMill, true);
  assert.equal(writes[0].farm.autoSaleSeedIds, '99/3');
  assert.equal(writes[0].farm.autoSaleFruitIds, '99/3/1');
  assert.equal('saleOnlyIHave' in writes[0].farm, false);
  assert.equal('saleOnlyIHaveSeeds' in writes[0].farm, false);
  await page.evaluate(() => window.selectAccount(2));
  await page.locator('section[data-account="2"]').waitFor();
  assert.equal(await fruitKeep.inputValue(), '200');
  assert.equal(await fruit.isChecked(), false);
  assert.equal(await seed.isChecked(), true);
  await page.reload();
  await load();
  assert.equal(await fruit.isChecked(), true);
  assert.equal(await seed.isChecked(), true);
  console.log('果实与种子单项选择、批量选择、保存、重开与筛选状态回归通过。');
} finally { await browser.close(); }
