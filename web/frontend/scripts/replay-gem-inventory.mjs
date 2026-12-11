import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { runInNewContext } from 'node:vm';
import { build } from 'esbuild';

const frontend = fileURLToPath(new URL('../', import.meta.url));
const original = readFileSync(resolve(frontend, '../../_shark/宝石合成[佚名]@1.1.0/panel.vue'), 'utf8');
const formulas = original.slice(original.indexOf('const bagNum ='), original.indexOf('// 面板自动合成的目标等级'));
const ids = { 红玛瑙: [2786,2821,2822], 绿翡翠: [2793,2825,2826], 蓝水晶: [2800,2823,2824], 虎眼石: [2807,2827,2828] };
const chrome = [process.env.CHROME_PATH, 'C:/Program Files/Google/Chrome/Application/chrome.exe',
  'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', '/usr/bin/chromium'].find(p => p && existsSync(p));
assert.ok(chrome, 'Set CHROME_PATH to a Chromium executable');
const dir = mkdtempSync(join(tmpdir(), 'qq-gem-inventory-'));
try {
  for (const fixture of ['empty', 'mixed', 'strings']) {
    const empty = fixture === 'empty';
    const bag = {}, map = {};
    const types = Object.entries(ids).map(([type, [first, eighth, ninth]], column) => {
      map[type] = {};
      const levels = Array.from({ length: 9 }, (_, index) => {
        const id = index < 7 ? first + index : index === 7 ? eighth : ninth;
        map[type][index + 1] = id;
        const count = fixture === 'strings' && index === 0 ? String(column + 1) : empty ? 0 : index === 8 ? 99 : (index + column) % 8;
        bag[id] = count;
        return { lv: index + 1, id, count };
      });
      return { type, target: 8, running: !empty && column === 2, levels };
    });
    const equipGems = empty ? {} : { 17: 2, 88: 4 };
    const computed = fn => ({ get value() { return fn(); } });
    const expected = runInNewContext(formulas + '\n({total:bagTotal.value,equipped:equipGemTotal.value,heroes:equipGemList.value,rows:levelRows.value,stats:stats.value,byType:typeTotals.value})', {
      computed, data: { value: { bag, equipGems, running: Object.fromEntries(types.map(t => [t.type,t.running])) } },
      GEM_TYPES: { value: Object.keys(ids) }, GEM_ID_MAP: { value: map }, MAX_LV: { value: 9 }, SYNTH_COST: { value: 3 },
    });
    const contents = `
      import {createRoot} from 'react-dom/client';
      import {GemPanel} from './src/components/GemPanel';
      const expected = ${JSON.stringify(expected)};
      const panel = ${JSON.stringify({ types, equipGems, status:'idle' })};
      const reader = { current:null };
      const root = createRoot(document.querySelector('main'));
      let reply = panel, reads = 0, timer, period, cleared = false;
      window.setInterval = (callback, ms) => { timer=callback; period=ms; return 123; };
      window.clearInterval = id => { if (id===123) cleared=true; };
      window.fetch = async () => {
        reads++;
        if (reply instanceof Error) throw reply;
        return Response.json(reply);
      };
      root.render(<GemPanel id={1} reader={reader} run={async()=>{}}/>);
      function check(condition, name) { if (!condition) throw Error(name); }
      async function verify() {
        for(let i=0;i<50 && (!document.querySelector('table') || document.querySelector('[role=alert]'));i++)
          await new Promise(resolve=>setTimeout(resolve,50));
        const text=document.querySelector('main').innerText;
        check(text.includes('背包 '+expected.total+' 颗') && text.includes('装备 '+expected.equipped+' 颗'),'总计');
        for(const {hero,num} of expected.heroes) check(text.includes('守卫 '+hero+' · '+num+' 颗'),'装备明细');
        const summaries=[...document.querySelectorAll('.mac-subbar')].filter(row=>row.querySelector('select'));
        expected.stats.forEach((s,i)=>{
          const label='库存 '+expected.byType[i].total+' 颗 · '+(s.running?'合成中':'可合成 '+s.times+' 次');
          check(summaries[i].innerText.includes(label),s.type);
        });
        const rows=[...document.querySelectorAll('tbody tr')];
        check(rows.length===9,'等级行数');
        expected.rows.forEach((row,i)=>{
          const cells=rows[i].cells;
          check(cells[0].innerText===row.level+' 级' && cells[5].innerText===String(row.total),'每级合计');
          row.cells.forEach((c,j)=>{
            const buttons=[...cells[j+1].querySelectorAll('button')];
            check(cells[j+1].innerText.startsWith(c.num+' 颗') && buttons.length===2 &&
              buttons.every(b=>b.disabled===!c.canSynth),'库存或按钮 '+c.id);
          });
        });
        const settle = () => new Promise(resolve=>setTimeout(resolve,50));
        check(period===5000 && reads===1,'初次读取与轮询间隔');
        reply='无效字符串';
        timer(); await settle();
        check(reads===2 && !document.querySelector('[role=alert]'),'无效字符串保持连接');
        reply=new Error('模拟断开');
        timer(); await settle();
        check(reads===3 && document.querySelector('[role=alert]') &&
          document.querySelector('main').innerText.includes('背包 '+expected.total+' 颗'),'掉线保留库存');
        timer(); await settle();
        check(reads===3,'掉线期间暂停读取');
        reply=JSON.stringify({...panel,status:'正在同步'});
        await reader.current.refresh(); await settle();
        check(reads===4 && !document.querySelector('[role=alert]') &&
          document.querySelector('main').innerText.includes('正在同步'),'字符串快照恢复及透传状态');
        timer(); await settle();
        check(reads===5,'恢复后重新轮询');
        root.unmount();
        check(cleared && reader.current===null,'离页面板清理');
        document.querySelector('output').textContent='PASS';
      }
      verify().catch(e=>document.querySelector('output').textContent=e.message);
    `;
    const bundle = await build({ write:false, bundle:true, jsx:'automatic', define:{ 'process.env.NODE_ENV':'"production"' },
      stdin:{contents,resolveDir:frontend,loader:'tsx'} });
    writeFileSync(join(dir,'app.js'),bundle.outputFiles[0].contents);
    const html = join(dir,'index.html');
    writeFileSync(html,'<meta charset="utf-8"><main></main><output>pending</output><script src="app.js"></script>');
    const dom = execFileSync(chrome,['--headless','--disable-gpu','--disable-background-networking','--no-first-run',
      '--user-data-dir='+join(dir,'profile'),'--virtual-time-budget=5000','--dump-dom',pathToFileURL(html).href],
      {windowsHide:true,timeout:30000,encoding:'utf8',stdio:['ignore','pipe','ignore']});
    assert.equal(dom.match(/<output>([^<]*)<\/output>/)?.[1],'PASS');
  }
  console.log('PASS · 空库存、混合库存与字符串库存的面板统计、36 格按钮、满级和运行态');
} finally {
  if (dirname(dir) === resolve(tmpdir())) rmSync(dir,{recursive:true,force:true,maxRetries:5,retryDelay:200});
}
