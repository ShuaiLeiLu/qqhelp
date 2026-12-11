import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { readFile } from 'node:fs/promises';
import { createHash } from 'node:crypto';
import { Script } from 'node:vm';
import { build } from 'esbuild';
const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const manifest = JSON.parse(await readFile(new URL('../../../_shark/梦幻竞技场[戒]@1.3.2/shark.json5', import.meta.url), 'utf8'));
// 原包面板生成的文件名与正文作为参照，只替换宿主的查询和下载。
const panelBytes = await readFile(new URL('../../../_shark/梦幻竞技场[戒]@1.3.2/panel.vue', import.meta.url));
assert.equal(createHash('sha256').update(panelBytes).digest('hex'), '81353b7c1a8263241f03f7726794c8ad1876feac3190b9ba6b1d892a2abcddf2');
const vue = panelBytes.toString().replaceAll('\r\n', '\n');
const start = vue.indexOf('const calculationTime = async (type) => {');
const end = vue.indexOf('\n};', start);
assert.ok(start >= 0 && end > start);
const original = new Script(vue.slice(start, end + 3) + '\ncalculationTime(mode)');
// The panel writes LF-delimited UTF-8 CSV. Inside a quoted cell CR/LF are data.
function parseDownload(text) {
  const cell = /(?:"((?:[^"]|"")*)"|([^",\r\n]*))(,|\n)/gy;
  const records = [];
  let row = [];
  while (cell.lastIndex < text.length) {
    const offset = cell.lastIndex;
    const match = cell.exec(text);
    assert.ok(match, `Malformed CSV at character ${offset}`);
    row.push(match[1] === undefined ? match[2] : match[1].replaceAll('""', '"'));
    if (match[3] === '\n') {
      records.push(row);
      row = [];
    }
  }
  assert.equal(row.length, 0, '缺少末行 LF');
  return records;
}
async function originalDownloads(mode, enabled, data, miners, gear) {
  const files = [];
  await original.runInNewContext({
    mode, minerId: { value: miners }, equipmentId: { value: gear }, exportCSV: { value: enabled },
    ElMessage: { success() {} },
    shark: { invoke(action, ...args) {
      if (action === 'calculationTime') {
        assert.deepEqual(args, [miners, gear, mode]);
        return data;
      }
      assert.equal(action, '@createDownload');
      files.push(args);
    } },
  });
  return files;
}
const script = await build({
  stdin: {
    contents: `import {createRoot} from 'react-dom/client';
  import {DreamArenaPanel} from './src/components/DreamArenaPanel';createRoot(document.getElementById('app')).render(<DreamArenaPanel id={3}/>);`,
    resolveDir: root,
    loader: 'tsx',
  },
  jsx: 'automatic',
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});
const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });
try {
  const page = await browser.newPage();
  const calls = [],
    errors = [],
    downloads = [];
  const plugin = '梦幻竞技场_戒_1_3_2';
  let miningData;
  let loadingError = false;
  await page.addInitScript(() => {
    window.csvClicks = 0;
    const click = HTMLAnchorElement.prototype.click;
    HTMLAnchorElement.prototype.click = function () {
      if (this.download) window.csvClicks++;
      return click.call(this);
    };
  });
  page.on('pageerror', (e) => errors.push(String(e)));
  page.on('download', (d) => downloads.push(d.suggestedFilename()));
  await page.route('**/*', async (route) => {
    const path = new URL(route.request().url()).pathname;
    if (path === '/')
      return route.fulfill({
        contentType: 'text/html',
        body: '<meta charset=utf-8><main id=app></main><script src=/panel.js></script>',
      });
    if (path === '/panel.js')
      return route.fulfill({ contentType: 'text/javascript', body: script.outputFiles[0].text });
    if (path.endsWith('/shark'))
      return route.fulfill({
        json: { config: { [plugin]: { enabled: false, rule: manifest['default-rule'] } } },
      });
    const body = route.request().postDataJSON();
    calls.push([decodeURIComponent(path).split('/').at(-1), body]);
    if (path.endsWith('/checkAuth')) return route.fulfill({ json: { authorized: true, special: true } });
    if (path.endsWith('/loadingTeam')) {
      if (loadingError) return route.fulfill({ status: 400, json: { message: '竞技场回包缺少队伍列表' } });
      return route.fulfill({ json: { group1: '1,9', group2: '', group3: '' } });
    }
    if (path.endsWith('/down')) return route.fulfill({ status: 400, json: { message: '模拟账号已过期' } });
    if (path.endsWith('/calculationTime'))
      return route.fulfill({ json: miningData });
    return route.fulfill({ json: { ok: true } });
  });
  await page.goto('http://offline.test/', { waitUntil: 'networkidle' });
  await page.locator('summary').first().click();
  const button = (name) => page.getByRole('button', { name, exact: true });
  const field = name => page.getByLabel(name, {exact:true});
  for (const name of ['开始','结束','排名间隔（秒）','查榜间隔（秒）','上阵时间','下阵时间','逐渐逼近'])
    assert.equal(await field(name).count(), 0, name);
  await field('启用指定目标').check();
  assert.equal(await field('排名战力上限').inputValue(), '0');
  assert.equal(await field('QQ 战力上限').inputValue(), '0');
  assert.equal(await field('月榜已第一时跳过指定排名').isChecked(), true);
  assert.match(await field('开始').inputValue(), /^12:00(:00)?$/);
  assert.match(await field('结束').inputValue(), /^22:00(:00)?$/);
  await field('目标附近名次').fill('5');
  await field('逐渐逼近').check();
  await field('启用指定目标').uncheck();
  assert.equal(await field('开始').count(), 0);
  assert.equal(await field('逐渐逼近').isChecked(), true);
  await field('前 200 查找 QQ').fill('007');
  await field('查榜间隔（秒）').fill('12');
  await field('查看自身排名变化').check();
  await field('排名间隔（秒）').fill('34');
  await field('自动上阵防守队伍').check();
  await field('上阵时间').fill('15:20');
  await field('自动下阵防守队伍').check();
  await field('下阵时间').fill('15:21:01');
  await field('排除 QQ').fill('7, 无限PK次数, ');
  await field('激活码').focus();
  assert.equal(await field('回放次数').count(), 1);
  assert.equal(await button('无限PK次数（离线回放）').count(), 0);
  await page.getByLabel('激活码', { exact: true }).fill('opaque-test');
  await button('激活').click();
  await page.getByText('激活成功', { exact: true }).waitFor();
  const saved = calls.find(([a])=>a === plugin)[1].rule;
  assert.equal(saved.autoTime,'15:20:00');
  assert.equal(saved.upTime,'15:21:01');
  assert.deepEqual(saved.excludeQQs,['7','无限PK次数']);
  assert.equal(saved.refreshTime,'12');
  assert.equal(saved.rank_refreshTime,'34');
  await page.getByLabel('回放次数').fill('3');
  const before = calls.length;
  await button('无限PK次数（离线回放）').click();
  await page.getByText(/重复 3 次/).waitFor();
  assert.equal(calls.length, before);
  await page.getByRole('combobox', { name: '队伍', exact: true }).selectOption('4');
  const saves = () => calls.filter(([name]) => name === plugin).length;
  const beforeLoad = saves();
  await button('加载游戏中配置').click();
  await page.getByText('已加载游戏中配置', { exact: true }).waitFor();
  assert.equal(await page.getByLabel('阵容 1').inputValue(), '1,9');
  assert.equal(saves(),beforeLoad);
  await button('一键上阵').click();
  await page.getByText('队伍 4 已上阵').waitFor();
  await page.getByLabel('阵容 1').fill('1,8');
  loadingError = true;
  const beforeFailedLoad = saves();
  await button('加载游戏中配置').click();
  await page.getByText(/竞技场回包缺少队伍列表/).waitFor();
  assert.equal(await page.getByLabel('阵容 1').inputValue(), '1,8');
  assert.equal(saves(),beforeFailedLoad);
  const beforeDown = saves();
  await button('一键下阵').click();
  await page.getByText(/模拟账号已过期/).waitFor();
  assert.equal(saves(),beforeDown);
  assert.deepEqual(
    calls.filter(([a]) => ['up', 'down', 'loadingTeam'].includes(a)).map((c) => c[1]),
    Array(4).fill({ teamIndex: 4 }),
  );
  const mixed = [
    { team:'队伍1', id:7, starRating:0, name:'矿,"工"', pk:0, rate:null, skill_0:'左\r\n右', skill_1:'', skill_2:'上\n下', skill_3:'甲\r乙' },
    { team:'队伍1', id:2, name:'  矿工乙  ', power:-2, skill_0:'+2', skill_1:'-甲', skill_2:'@乙', skill_3:'=名称' },
    { team:'队伍1合计', id:'矿石数[0]' }, {}, { team:'队伍2', id:7, name:' \t=矿,"工"\r\n乙', rate:'-2' },
    { team:'装备名称' }, { team:'装备乙', pk:9 }, { team:'装备甲', pk:1 }, { team:'所有队伍3次挖矿合计' },
  ];
  const plain = [{team:'队伍1', name:'蓝矮人', pk:-2, skill_0:'效率1级'}];
  const keys = ['team','id','starRating','name','pk','rate','power','v','max_load','skill_0','skill_1','skill_2','skill_3'];
  const header = ['队伍','id','星级','名称','职级','寻宝','体力','效率','负重','技能1','技能2','技能3','技能4'];
  let expectedCount = 0;
  for (const teamList of [mixed, plain, [{}], []]) {
    miningData = { uin:'91', teamList };
    const miners = teamList === mixed ? '7,2;7' : '';
    const gear = teamList === mixed ? '9,1' : '';
    await page.getByLabel('矿工 ID').fill(miners);
    await page.getByLabel('装备 ID').fill(gear);
    for (const enabled of [true, false]) {
      await page.getByLabel('导出 CSV', {exact:true}).setChecked(enabled);
      for (const [name, mode] of [['导出矿工以及装备信息','3'],['导出限时队伍信息','0'],['导出常驻队伍信息','1']]) {
        const files = await originalDownloads(mode, enabled, miningData, miners, gear);
        const download = files.length ? page.waitForEvent('download') : undefined;
        await Promise.all([page.waitForResponse(r => r.url().endsWith('/calculationTime')), button(name).click()]);
        await page.waitForFunction(() => !document.querySelector('.module-card fieldset').disabled);
        assert.deepEqual(calls.at(-1), ['calculationTime',{type:mode,miners,gear}]);
        assert.equal(saves(),beforeDown);
        if (download) {
          const d = await download;
          const [[filename, content]] = files;
          assert.equal(d.suggestedFilename(), filename);
          const parsed = parseDownload(await readFile(await d.path(), 'utf8'));
          if (teamList !== mixed) {
            assert.deepEqual(parsed, parseDownload(content));
          }
          // 原包的特殊字符样本未转义，无法从其下载正文还原行列。直接对照相同输入单元格。
          const expectedRows = teamList.map(r => ({...r}));
          if (teamList === mixed) {
            Object.assign(expectedRows[1], {skill_0:"'+2", skill_1:"'-甲", skill_2:"'@乙", skill_3:"'=名称"});
            Object.assign(expectedRows[4], {name:"' \t=矿,\"工\"\r\n乙", rate:"'-2"});
          }
          assert.deepEqual(parsed, [header, ...expectedRows.map(r => [...keys.map(k => String(r[k] ?? '')), ''])]);
        }
        expectedCount += files.length;
        assert.equal(await page.evaluate(() => window.csvClicks), expectedCount);
      }
    }
  }
  assert.equal(downloads.length, 9);
  assert.deepEqual(errors, []);
  console.log('面板通过：激活、离线次数、队伍、服务端错误提示；CSV 同组对照 24 组，9 次下载逐格一致，15 次零下载');
} finally {
  await browser.close();
}
