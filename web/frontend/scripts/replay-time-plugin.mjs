// Run from web/frontend. Writes only a temporary bundle and a disposable browser profile.
import { build } from 'esbuild';
import assert from 'node:assert/strict';
import { execFile } from 'node:child_process';
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { promisify } from 'node:util';
import { createRequire } from 'node:module';
import { runInNewContext } from 'node:vm';

const frontend = fileURLToPath(new URL('../', import.meta.url));
const root = resolve(frontend, '../..');
const json5 = createRequire(resolve(root, 'web/backend/package.json'))('json5');
const defaults = json5.parse(readFileSync(resolve(root, '_shark/农•时光[番茄]@0.0.1/shark.json5'), 'utf8'))['default-rule'];
const originalRule = readFileSync(resolve(root, '_shark/农•时光[番茄]@0.0.1/rule.vue'), 'utf8');
const limits = Object.fromEntries([...originalRule.matchAll(/<el-input-number v-model="shark\.rule\.(\w+)(?:\[i - 1\])?" :min="(\d+)" :max="(\d+)" :step="(\d+)"/g)]
  .map(([, key, min, max, step]) => [key, [min,max,step].join('/')]));
assert.equal(Object.keys(limits).length, 8);
const originalSkillGroups = json5.parse(originalRule.match(/const kejiIdOptions = (\[[\s\S]*?\]);/)[1]);
const originalFertilizers = json5.parse(originalRule.match(/const fertilizerTools = (\[[\s\S]*?\]);/)[1]);
const resetSource = originalRule.match(/function resetPlan\(\) \{[\s\S]*?\r?\n\}/)[0];
const presets = {};
for (const plan of ['b','c']) {
  const rule = {jq_plan:plan};
  runInNewContext(resetSource + '\nresetPlan()', {shark:{rule}});
  presets[plan] = rule['jq_plan_' + plan];
}
const originalPanel = readFileSync(resolve(root, '_shark/农•时光[番茄]@0.0.1/panel.vue'), 'utf8');
const seasonHandlers = ['runJieqi','runSteal'].map(name => {
  const start = originalPanel.indexOf('async function ' + name + '()');
  assert.ok(start >= 0);
  return originalPanel.slice(start, originalPanel.indexOf('\n}', start) + 2);
});
const rowConditions = [...originalPanel.matchAll(/:disabled="([^"]+)" @click="(?:ripenTimeOne|eradicateTimeOne)\(scope.row\)"/g)].map(m => m[1]);
assert.equal(rowConditions.length, 2);
const landCases = [[0,'空地'],[0,'水稻'],[1,'水稻'],[5,'水稻'],[6,'水稻'],[7,'枯萎作物'],[3,'空地'],[3,''],[-1,'水稻']];
const expectedButtons = landCases.map(([stage,cName]) => rowConditions.map(expr => runInNewContext(expr, {scope:{row:{stage,cName}}})));
const searchSource = originalRule.match(/async function findCrop\(\) \{[\s\S]*?\r?\n\}/)?.[0];
assert.ok(searchSource);
const cropRows = Array.from({ length: 20 }, (_, i) => ({ id: 6085 + i, name: '水稻' + i }));
const cropKeyword = { value: '' }, cropResult = { value: '' }, cropCalls = [], expectedSearch = [];
const searchOriginal = runInNewContext('(' + searchSource + ')', { cropKeyword, cropResult,
  shark: { invoke(method, kw) { cropCalls.push([method, kw]); return kw === '水稻' ? cropRows : []; } } });
for (const input of [' 水稻 ', '无匹配', '   ']) {
  cropKeyword.value = input;
  await searchOriginal();
  expectedSearch.push(cropResult.value);
}
assert.deepEqual(cropCalls, [['findCropId', '水稻'], ['findCropId', '无匹配']]);
assert.equal(expectedSearch[2], '');
const chrome = [process.env.CHROME_PATH, 'C:/Program Files/Google/Chrome/Application/chrome.exe',
  'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', '/usr/bin/chromium'].find(p => p && existsSync(p));
assert.ok(chrome, 'Set CHROME_PATH to a local Chromium executable');
const dir = mkdtempSync(join(tmpdir(), 'qq-time-panel-'));
try {
  const source = `
    import React from 'react';
    import { createRoot } from 'react-dom/client';
    import { TimePluginControls } from './src/components/TimePluginControls';
    const defaults = ${JSON.stringify(defaults)};
    let saved, action, revision = 1, release;
    const posts = [], reads = [], published = [];
    const seasonReplies = {score: [], steal: []};
    let stealRevision = 0;
    window.fetch = async (url, init = {}) => {
      const respond = value => new Response(JSON.stringify(value));
      if (url.endsWith('/time-plugin/status')) {
        reads.push(url);
        return respond({ running: false, logs: [], now: 100, homeAt: 100, homeRevision: revision, lands: [],
          score:{plan:'A', direction:'查询节气订单失败', crops:[{id:6101,amount:null}], weekRule:[],
            orders:[{slot:4,cropid:6101,need:3,special:2,score:6,extra:7,skipped:true}],
            shop:[{id:2,price:7,bought:0},{id:13,price:5,bought:4},{id:'13',price:8,bought:7}]}, steal:{syncRevision:stealRevision, remaining:[], logs:['记录'], direction:'查询节气信息失败[暂未开场]'} });
      }
      if (url === '/api/accounts/43/time-plugin') return respond({ pluginId: 'test', enabled: true, rule: defaults, defaults });
      if (url === '/api/accounts/42/time-plugin') return respond({ pluginId: 'test', enabled: false, rule: defaults, defaults });
      if (url === '/api/accounts/42/shark/test' && init.method === 'PUT') { saved = JSON.parse(init.body); return respond({ state: saved }); }
      if (url === '/api/accounts/42/time-plugin/action') {
        action = JSON.parse(init.body); posts.push(action.action); revision++;
        if (action.action in seasonReplies) {
          const accepted = await new Promise(resolve => seasonReplies[action.action].push(resolve));
          return respond({result:{ok:accepted,summary:accepted?'已启动':'正在执行'},status:{accountId:42}});
        }
        if (action.action === 'harvest') await new Promise(resolve => { release = resolve; });
        return respond({ result: { ok: true, summary: '模拟确认' }, status: { accountId: 42 } }); }
      if (url.startsWith('/api/gamedata/time-plugin/crops?')) {
        const name = new URL(url, 'http://localhost').searchParams.get('q');
        if (!name) throw Error('空名称发起查询');
        return respond({ items: name === '水稻' ? ${JSON.stringify(cropRows)} : [] });
      }
      throw Error('unexpected request: ' + url);
    };
    const root = createRoot(document.querySelector('main'));
    const mount = id => root.render(<TimePluginControls id={id} loggedIn onStatus={s => published.push(s.accountId)}
      lands={[{landId:8, seedName:'水稻', state:'生长', timeStage:2}, ...${JSON.stringify(landCases)}.map(([stage,crop],i) =>
        ({landId:20+i, seedName:'桌面名称', timePanelCrop:crop, state:'桌面状态', timeStage:stage}))]} />);
    mount(42);
    const wait = () => new Promise(resolve => setTimeout(resolve, 40));
    const button = text => [...document.querySelectorAll('button')].find(el => el.textContent === text);
    function check(value, description) { if (!value) throw Error(description); }
    async function checkSeasonButtons() {
      const jqRunning = {value:false}, stealRunning = {value:false};
      const jq = {value:{syncTime:0}}, steal = {value:{syncTime:0,logs:[]}};
      const originals = {runJieqiScore:[], runStealSeeds:[]};
      const safeInvoke = name => new Promise(resolve => originals[name].push(resolve));
      const ElMessage = {success(){},info(){},warning(){}};
      const loadTimeState = async () => {
        jq.value.syncTime = 1;
        steal.value = {syncTime:stealRevision, logs:['记录']};
      };
      ${seasonHandlers.join('\n')}
      for (const [key, label, original, method, flag] of [
        ['score','执行节气控分',runJieqi,'runJieqiScore',jqRunning],
        ['steal','执行偷种',runSteal,'runStealSeeds',stealRunning]
      ]) {
        const click = () => { original(); button(label).click(); };
        const compare = expected => check(button(label).matches(':disabled') === flag.value && flag.value === expected, key + ' 按钮时序');
        click(); await wait(); compare(false);
        click(); await wait(); compare(false);
        check(seasonReplies[key].length === 2 && originals[method].length === 2, key + ' 慢回执二次提交');
        originals[method][0]({started:true}); seasonReplies[key][0](true); await wait(); compare(true);
        click(); await wait();
        check(seasonReplies[key].length === 2 && originals[method].length === 2, key + ' 等待回读拦截重入');
        const accepted = key === 'score';
        originals[method][1]({started:accepted}); seasonReplies[key][1](accepted); await wait(); compare(true);
        stealRevision++;
        await new Promise(resolve => setTimeout(resolve, 3200)); compare(false);
      }
    }
    async function run() {
      for(let i=0; i<50 && !button('保存规则'); i++) await wait();
      document.querySelector('summary').click();
      check(button('一键收获').matches(':disabled'), '默认总开关');
      const set = (input, value) => {
        Object.getOwnPropertyDescriptor(Object.getPrototypeOf(input), 'value').set.call(input, value);
        input.dispatchEvent(new Event(input.tagName === 'SELECT' ? 'change' : 'input', {bubbles:true}));
      };
      const section = name => [...document.querySelectorAll('summary')].find(el => el.textContent === name).click();
      const control = label => [...document.querySelectorAll('label')].find(el => el.textContent.trim().startsWith(label))?.querySelector('select,input,textarea');
      const limits = ${JSON.stringify(limits)};
      const checkLimit = (key, input) => check([input.min,input.max,input.step].join('/') === limits[key],key+' 范围');
      const mode = control('施肥模式');
      const seedIds = () => control('施肥种子 ID');
      const matrix = () => [...document.querySelectorAll('label')].filter(el => /季 · 阶段/.test(el.textContent));
      check(matrix().length===10 && !seedIds() && !control('间隔施肥道具 ID'),'阶段模式');
      set(mode,'seed'); await wait(); check(matrix().length===10 && seedIds()?.tagName==='TEXTAREA','种子模式');
      set(seedIds(),'6085'); await wait();
      set(mode,'time'); await wait(); check(!matrix().length && !seedIds() && control('间隔施肥道具 ID'),'间隔模式');
      checkLimit('time_fertilizeInterval',control('施肥间隔'));
      const fertOptions = [...control('间隔施肥道具 ID').options];
      const fertilizers = ${JSON.stringify(originalFertilizers)};
      check(fertilizers.every(f=>fertOptions.some(o=>o.value===String(f.tId) &&
        o.textContent===f.tName+'（-'+f.cut+'）')),'十一种肥料的编号、名称及缩短时长');
      set(mode,'seed'); await wait(); check(seedIds().value==='6085','切模式保留未保存的过滤条件');
      const seedNumbers = [1,2,3,4].map(i=>document.querySelector('[aria-label="第 '+i+' 种节气种子购买量"]'));
      seedNumbers.forEach(el=>checkLimit('purchaseJieQiNums',el));
      set(seedNumbers[1],'31'); await wait(); set(seedNumbers[3],'7'); await wait();
      for(const [key,label] of [['time_interval','扫描间隔'],['yard_treasure_max','累计探宝上限'],
        ['jq_task_limit','每日订单上限'],['jq_exceed','普通订单最大溢值'],['jq_threshold','库存不足放弃分界'],['jq_steal_other_hour','其他好友开始小时']])
        checkLimit(key,control(label));
      check(!control('经典方案自动买种') && !control('铲除过期节气作物'),'规则页固化配置');
      set(control('扫描间隔'),'2000'); await wait();
      button('保存规则').click(); await wait();
      check(saved.rule.time_interval===1440 && saved.rule.purchaseJieQiNums.join()==='0,30,0,7' &&
        saved.rule.time_fertilize_seed_ids==='6085' && !('purchaseJieQi' in saved.rule),'数值边界及独立差量保存');
      section('节气控分与技能');
      const skillPicker = document.querySelector('[aria-label="添加技能分组"]');
      const skillOptions = ${JSON.stringify(originalSkillGroups)};
      check(skillPicker.options.length === 7 && skillOptions.every(({name,value}, i) =>
        skillPicker.options[i+1].textContent === name && skillPicker.options[i+1].value === value),'六组技能名称和编号与原包一致');
      const skillCaps = document.querySelector('[placeholder="默认 30 级"]');
      set(skillPicker,skillOptions[2].value); await wait(); set(skillPicker,skillOptions[0].value); await wait();
      set(skillCaps,'3;5;10'); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.keji_ids.join('|') === [skillOptions[2].value,skillOptions[0].value].join('|') &&
        saved.rule.keji_lv === '3;5;10' && skillPicker.options[3].disabled,'分组保存选取顺序和等级文本');
      document.querySelector('[aria-label="移除第 1 个技能分组"]').click(); await wait();
      document.querySelector('[aria-label="移除第 1 个技能分组"]').click(); await wait();
      set(skillCaps,''); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.keji_ids.length === 0 && saved.rule.keji_lv === '' && posts.length === 0,'清空技能不启动业务');
      const plan = [...document.querySelectorAll('label')].find(el => el.textContent.startsWith('控分方案')).querySelector('select');
      set(plan,'b'); await wait(); button('恢复方案默认').click(); await wait();
      document.querySelector('input[type=checkbox]').click(); await wait(); button('保存规则').click(); await wait();
      check(saved?.enabled && saved.rule.enable && saved.rule.jq_plan === 'b' && saved.rule.jq_plan_b.jq_week_scores.join() === '2500,5000,5000,10000', 'B 恢复值');
      check(!('purchaseJieQi' in saved.rule), '未碰的星钻选项');
      const presets = ${JSON.stringify(presets)};
      const matchesPreset = (actual, expected) => Object.keys(actual).length === Object.keys(expected).length &&
        Object.keys(expected).every(key => JSON.stringify(actual[key]) === JSON.stringify(expected[key]));
      check(matchesPreset(saved.rule.jq_plan_b,presets.b),'B 完整恢复值');
      const cell = name => document.querySelector('[aria-label="' + name + '"]');
      check(cell('分周提交配置').querySelectorAll('tbody input,tbody select').length === 20,'四周各五项');
      set(cell('第 2 周目标分'),'6000'); await wait(); set(cell('第 4 周总订单数量上限'),'2-5=17'); await wait();
      button('保存规则').click(); await wait();
      check(saved.rule.jq_plan_b.jq_week_scores[1] === 6000 && saved.rule.jq_plan_b.jq_order_limit[3] === '2-5=17' &&
        saved.rule.jq_plan_b.jq_threshold === 100 && !('jq_plan_c' in saved.rule),'B 分周独立保存');
      set(plan,'c'); await wait(); button('恢复方案默认').click(); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.jq_plan_c.jq_week_scores.join() === '2500,2500,8000,10000' && !('jq_plan_b' in saved.rule), '独立 C 恢复值');
      check(matchesPreset(saved.rule.jq_plan_c,presets.c),'C 完整恢复值');
      set(plan,'b'); await wait();
      check(cell('第 2 周目标分').value === '6000' && cell('第 4 周总订单数量上限').value === '2-5=17','恢复 C 后保留 B 自定义值');
      set(plan,'a'); await wait();
      check(!cell('分周提交配置') && cell('第 2 周目标分').value === '600','A 的单独周目标');
      set(cell('第 2 周目标分'),'1500'); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.jq_week_scores.join() === '600,1500,600,8000' && !('jq_plan_b' in saved.rule) && !('jq_plan_c' in saved.rule),'保存 A 只改选中的周');
      section('偷种');
      section('庭院');
      const qualityField = [...document.querySelectorAll('legend')].find(el => el.textContent === '物华天宝提交').parentElement;
      const qualities = [...qualityField.querySelectorAll('input[type=checkbox]')];
      check(qualities.map(el=>el.value + el.parentElement.textContent).join() === '3蓝色,4紫色,5金色,6暗金' &&
        qualities.every(el=>!el.checked),'四种奇珍品质默认关闭');
      for (const i of [3,0,1,2]) { qualities[i].click(); await wait(); }
      button('保存规则').click(); await wait();
      check(JSON.stringify(saved.rule.yard_submit_treasures) === '[6,3,4,5]','按选择顺序保存数字品质');
      for (const el of qualities) { el.click(); await wait(); }
      button('保存规则').click(); await wait();
      check(saved.rule.yard_submit_treasures.length === 0 && posts.length === 0,'清空奇珍品质无动作命令');
      const weekly = [1,2,3,4].map(week => cell('第 ' + week + ' 周偷取计划'));
      check(weekly.every((input,i) => input.value === defaults.jq_steal_plans[i]), '四周偷种计划初始值');
      const hour = [...document.querySelectorAll('label')].find(el => el.textContent.startsWith('其他好友开始小时')).querySelector('input');
      const friends = document.querySelector('[placeholder="多个好友用英文逗号分隔"]');
      set(weekly[0],''); set(weekly[2],'4-2=0,1,2,3|3=3,2,1,0');
      set(friends,'910001,910002'); set(hour,''); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.jq_steal_plans.join(';') === ['',defaults.jq_steal_plans[1],'4-2=0,1,2,3|3=3,2,1,0',defaults.jq_steal_plans[3]].join(';') &&
        saved.rule.jq_steal_other_hour === null && saved.rule.jq_steal_friends === '910001,910002','分周编辑、指定好友及清空时段');
      for (const [entry,expected] of [['0',0],['24',23],['-1',0],['12',12]]) {
        set(hour,entry); await wait(); button('保存规则').click(); await wait();
        check(saved.rule.jq_steal_other_hour === expected && Number(hour.value) === expected,'非指定好友小时 ' + entry);
      }
      section('农地与种子'); const cropInput = document.querySelector('[aria-label="作物名称"]');
      set(cropInput,' 水稻 '); await wait(); button('查询作物 ID').click(); await wait();
      check(document.body.textContent.includes(${JSON.stringify(expectedSearch[0])}) && !document.body.textContent.includes('水稻10=ID6095'), '作物查询只展示前十项');
      set(cropInput,'无匹配'); await wait(); cropInput.dispatchEvent(new KeyboardEvent('keydown',{key:'Enter',bubbles:true})); await wait();
      check(document.body.textContent.includes(${JSON.stringify(expectedSearch[1])}), '回车查询无结果');
      set(cropInput,'   '); await wait(); button('查询作物 ID').click(); await wait();
      check(!document.body.textContent.includes('未找到匹配作物'), '空名称清空结果');
      const target = document.querySelector('select[aria-label="秒熟或铲除的地块"]');
      for (const [i, [ripen, dig]] of ${JSON.stringify(expectedButtons)}.entries()) {
        set(target, String(20+i)); await wait();
        check(button('秒熟').matches(':disabled') === ripen && button('铲除').matches(':disabled') === dig, '地块按钮条件 ' + i);
        if (ripen) button('秒熟').click();
        if (dig) button('铲除').click();
      }
      check(posts.length === 0, '禁用按钮不发命令');
      const shopRows = () => [...document.querySelectorAll('table[aria-label="阳光商店"] tbody tr')].map(row => [...row.cells].map(c=>c.textContent).join('|')).join(',');
      check(shopRows() === '深海黄晶石*10|5|4/9次', '默认兑换列表匹配数值编号');
      check(document.body.textContent.includes('节气控分：查询节气订单失败') && document.body.textContent.includes('#6101 × —'), '控分失败原因与未知库存');
      check(document.body.textContent.includes('偷节气种子：查询节气信息失败[暂未开场]'), '偷种计划失败原因');
      const orderTable = [...document.querySelectorAll('table')].find(table => table.caption?.textContent === '节气订单');
      check(orderTable?.tBodies[0].rows.length === 9 && orderTable.tBodies[0].rows[3].textContent.includes('6/7CD中'), '九个订单槽与特殊单额外奖励');
      const exchange = document.querySelector('select[aria-label="添加兑换商品"]');
      const removeFirst = () => document.querySelector('button[aria-label="移除第 1 项兑换商品"]').click();
      check(exchange.options.length === 17 && exchange.options[13].disabled,'16 种商品与已选商品');
      set(exchange,'2'); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.jq_exchange.join() === '13,2','按点击顺序保存');
      check(shopRows() === '节气点*500|7|0/9次,深海黄晶石*10|5|4/9次', '保存后按商店原序显示两项');
      removeFirst(); await wait(); set(exchange,'13'); await wait();
      const schedule = [...document.querySelectorAll('label')].find(el => el.textContent.startsWith('兑换时间')).querySelector('select');
      check([...schedule.options].map(option => option.value).join() === '10/0,3/0,3/20,8/0','兑换时段');
      set(schedule,'3/20'); await wait(); button('保存规则').click(); await wait();
      check(saved.rule.jq_exchange.join() === '2,13' && saved.rule.jq_exchange_time === '3/20','重选后置及周三时段');
      const rewardTime = [...document.querySelectorAll('label')].find(el => el.textContent.startsWith('奖励领取时间')).querySelector('select');
      check(rewardTime.value === '10/10','领奖默认时段');
      for (const [index,value] of ['10/10','3/0','3/20','8/0'].entries()) {
        check(rewardTime.options[index].value === value,'领奖原包选值');
        set(rewardTime,value); await wait(); button('保存规则').click(); await wait();
        check(saved.rule.jq_reward_time === value && !('jq_exchange_time' in saved.rule),'领奖独立保存');
      }
      removeFirst(); await wait(); removeFirst(); await wait(); button('保存规则').click(); await wait();
      check(!shopRows() && posts.length === 0,'清空后隐藏商品且无业务请求');
      await checkSeasonButtons();
      set(target,'8'); await wait();
      button('秒熟').click(); await wait(); check(action.action === 'ripen' && action.landid === 8, '单块 ID');
      check(button('秒熟').matches(':disabled') && !button('一键收获').matches(':disabled'), '秒熟等待期间只锁定本按钮');
      button('秒熟').click(); button('一键收获').click(); await wait();
      const expectedPosts = 'score,score,steal,steal,ripen,harvest';
      check(posts.join() === expectedPosts && action.landid === undefined && action.acknowledgeStart === true, '独立启动收获，同一地块秒熟不重入');
      await new Promise(resolve => setTimeout(resolve, 3200));
      check(!button('秒熟').matches(':disabled') && button('一键收获').matches(':disabled'), '出现新地块版本后秒熟独立退出，收获回执仍在途');
      mount(43); await wait(); await wait();
      const oldReads = () => reads.filter(url => url.includes('/42/')).length;
      const oldCount = oldReads();
      release(); await wait(); await new Promise(resolve => setTimeout(resolve, 3200));
      check(oldReads() === oldCount && published.join() === '42,42,42,42,42', '切账号后旧回执及计时器失效');
      check(reads.filter(url => url.includes('/43/')).length >= 4, '新账号每秒读缓存');
      root.unmount(); const afterLeave = reads.length;
      await new Promise(resolve => setTimeout(resolve, 3100));
      check(reads.length === afterLeave && posts.join() === expectedPosts, '离开后清理所有定时器且无重复动作');
      document.querySelector('output').textContent = 'PASS';
    }
    run().catch(error => document.querySelector('output').textContent = 'FAIL ' + error.message);
  `;
  const bundle = await build({ write: false, stdin: { contents: source, resolveDir: frontend, loader: 'tsx' }, bundle: true,
    jsx: 'automatic', define: { 'process.env.NODE_ENV': '"production"' }, outfile: join(dir, 'app.js') });
  writeFileSync(join(dir, 'app.js'), bundle.outputFiles[0].contents);
  const html = join(dir, 'index.html');
  writeFileSync(html, '<meta charset="utf-8"><main></main><output>pending</output><script src="app.js"></script>');
  const { stdout } = await promisify(execFile)(chrome, ['--headless', '--disable-gpu', '--disable-background-networking',
    '--no-first-run', '--user-data-dir=' + join(dir, 'profile'), '--virtual-time-budget=30000', '--dump-dom', pathToFileURL(html).href],
    { timeout: 60000, maxBuffer: 2 ** 20, windowsHide: true });
  assert.equal(stdout.match(/<output>([^<]*)<\/output>/)?.[1], 'PASS');
  console.log('PASS · 默认禁用、B/C 独立重置、保存差量、作物查询、单块秒熟、批量收获、切账号丢弃旧回执、离页停止轮询');
} finally {
  if (dirname(dir) === resolve(tmpdir())) rmSync(dir, { recursive: true, force: true, maxRetries: 5, retryDelay: 200 });
}
