import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { SharkWeeklyCommand } from '../src/shark/weeklyCommand.ts';

const packages = [
  ['活动[戒]@2.7.1/src', '32443db9b251e14d71d72c3349ee4cc1e31270d4fc5f33a3a95ba1c8d3c2d207'],
  ['农•活动[番茄]@0.0.1/src/activities', '50aa037690c7c4310d9dfbc2f31bff5b0b2c33353a95035f0b61fcfa29e121ce'],
];
const origin = 'https://qqnc.qq.com';
for (const scenario of ['成功', '已经领取', '已达上限', '拒绝', '列表失败', '无链接', '无口令']) {
  test('两包周口令回放 ' + scenario, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const page = (url) => url === origin ? { status: scenario === '列表失败' ? 503 : 200,
      data: scenario === '无链接' ? '' : '<a href="/webplat/info/news_version3/a"><a href="/webplat/info/news_version3/b">' }
      : { status: 200, data: scenario === '无口令' || url.endsWith('/a') ? '农牧场公告' : '本周口令： <b>春 禾</b></p>' };
    const reply = { ecode: scenario === '成功' ? 0 : -1, direction: scenario };
    const actual = [];
    const local = new SharkWeeklyCommand(async url => { actual.push(url); return page(url); });
    const ctx = { farmNowSeconds: () => 1900000000, cgi: { callShark(ch, path, data) {
      actual.push([ch,path,data]); return { data: reply };
    } } };
    const states = [];
    for (let i=0;i<2;i++) states.push((await local.run(ctx)).status === 'error' ? 'failed' : 'success');
    for (const [dir, hash] of packages) {
      const bytes = readFileSync(new URL('../../../_shark/'+dir+'/Farm30ZhouKouLing.jsc', import.meta.url));
      assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
      const source = bytes.map(n=>n^123).toString();
      const start = source.indexOf('async function activityLogic(');
      assert.ok(start >= 0);
      const expected = [], records = [], cache = new Map();
      const run = runInNewContext('('+source.slice(start, source.indexOf('\n}',start)+2)+')', {
        regexps: [/本周.*：(.*?)<\//, /本周.*:(.*?)<\//], logger: {log(){},warn(){}}, delay(){},
        player: {rule:{farm_zhoukouling:true}}, ErrCode:{SUCCESSED:'success',FAILED:'failed'},
        cache:{get:k=>cache.get(k),set:(k,v,...args)=>{cache.set(k,v);records.push([k,...args]);}},
        http:{get:({url})=>{expected.push(url);return page(url);}},
        delayRequest:({url,data})=>{expected.push(['nc',url.slice(5),{...data}]);return reply;},
      });
      for(const state of states) assert.equal(await run(),state);
      assert.deepEqual(actual,expected);
      if(scenario==='已经领取') assert.deepEqual(records[0],['week_command_last_used','next_tuesday',46800]);
      if(scenario==='成功') assert.deepEqual(records[0],['week_command_last_used','next_tuesday']);
    }
  });
}
