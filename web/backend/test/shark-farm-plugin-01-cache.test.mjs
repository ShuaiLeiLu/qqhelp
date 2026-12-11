import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { farmCache } from '../src/shark/farmPlugin/cache.ts';
import { originalCache, originalCacheInstance } from './support/shark-01-cache-host.mjs';

const from = Date.parse('2024-02-29T00:00:03+08:00') / 1000;
const until = Date.parse('2034-03-01T00:00:03+08:00') / 1000;
const numericKeys = ['exchange_coupon_done','coupon_exchange_9107','coupon_exchange_9201',
  'sm_dailydata','wish_gift_data','wishtree_helpdata','xiaoxian_gongfeng_done','xiaoxian_addfris_sent'];

test('逐包核对 01 直接导入的 cache 以及商店 forever 的调用', () => {
  const root = new URL('../../../_shark/农•功能[番茄]@0.0.1/src/',import.meta.url);
  for (const file of ['farm/exchange','farm/wish','farm/square','farm/xiaoxian','farm/transport','farm/fish','shopStat']) {
    const artifact = readFunctions(readFileSync(new URL(file+'.jsc',root)));
    assert.ok(artifact.imports.some(i => i.name==='cache' && i.dependency==='shark'),file);
    const writes = artifact.rows.flatMap(r => (r.source || '').split('\n').filter(line => line.includes('cache.set(')));
    assert.ok(writes.length,file);
    for (const line of writes) assert.equal(line.includes("'forever'"),file==='shopStat',line);
  }
});

test('升级清理旧数值标记，保留商店池及历史，重载不续期', () => {
  let now = from, saves = 0;
  let disk = Object.fromEntries(numericKeys.map(key => [key,{expires:until*1000,value:'旧回执'}]));
  Object.assign(disk,{shopstat_pool:{expires:0,value:{charm:{}}},shopstat_changes:{expires:0,value:['记录']},
    outside:{expires:until*1000,value:7}});
  const open = () => farmCache(disk,() => now,data => {disk=structuredClone(data); saves++;},() => {});
  let cache = open();
  assert.equal(saves,1);
  for (const key of numericKeys) {
    assert.equal(cache.get(key),undefined);
    assert.equal(Object.hasOwn(disk,key),false);
    cache.set(key,'新回执',4070880000000);
  }
  cache.set('shopstat_pool','覆盖',86400000);
  assert.equal(saves,1);
  assert.equal(disk.shopstat_pool.expires,until*1000);
  assert.deepEqual(disk.outside,{expires:until*1000,value:7});
  now=until-1;
  cache=open();
  assert.deepEqual(cache.get('shopstat_pool'),{charm:{}});
  assert.deepEqual(cache.get('shopstat_changes'),['记录']);
  now++;
  assert.equal(cache.get('shopstat_pool'),undefined);
  assert.equal(saves,1);
});

test('与固定 6.2.7 宿主对跑北京时间闰日、十年截止前一秒和到点', {skip:!process.env.SHARK_627_PLAYER_SAMPLE}, () => {
  let now=from;
  const reference=originalCache(() => now);
  const local=farmCache({},() => now,() => {},() => {});
  for(const cache of [local,reference]){
    cache.set('shopstat_dates',['a'],'forever');
    cache.set('shopstat_dates','覆盖',4070880000000);
    cache.set('exchange_coupon_done','已兑',86400000);
  }
  for(const time of [from,until-1,until,until+1]){
    now=time;
    assert.deepEqual(local.get('shopstat_dates'),reference.get('shopstat_dates'));
    assert.deepEqual(local.get('shopstat_dates'),time<until?['a']:undefined);
    assert.equal(local.get('exchange_coupon_done'),reference.get('exchange_coupon_done'));
  }
});

test('与宿主 onTick/onInit 对跑商店首次修改、合并、删除和重建', {skip:!process.env.SHARK_627_PLAYER_SAMPLE}, () => {
  let now=from, disk={}, originalDisk={}, writes=0;
  const create=()=>farmCache(disk,()=>now,s=>{disk=s;writes++;},()=>{});
  let local=create(), ref=originalCacheInstance(now);
  function tick(offset, expected) {
    now=from+offset;
    const snapshot=ref.at(now);
    const before=writes;
    local.tick();
    assert.equal(snapshot!==undefined,expected);
    assert.equal(writes-before,Number(expected));
    if(snapshot){
      originalDisk=JSON.parse(JSON.stringify(snapshot));
      const normalized=Object.fromEntries(Object.entries(originalDisk).map(([key,entry])=>
        [key,{value:entry.value,expires:entry.expired*1000}]));
      assert.deepEqual(disk,normalized);
    }
  }
  function set(key,v,ttl='forever'){
    ref.shark.setCache(key,v,ttl);
    local.set(key,v,ttl);
  }
  function del(key){ref.shark.deleteCache(key);local.delete(key);}
  del('shopstat_pool');
  set('exchange_coupon_done',1,86400000);
  tick(15,false);
  set('shopstat_pool',{charm:1});
  tick(20,false);
  set('shopstat_latest','第一时段');
  set('shopstat_pool',{charm:2});
  tick(25,false);
  assert.equal(create().get('shopstat_pool'),undefined);
  tick(26,true);
  ref=originalCacheInstance(now,originalDisk);
  local=create();
  assert.equal(ref.shark.getCache('shopstat_pool').charm,local.get('shopstat_pool').charm);
  tick(27,false);
  del('shopstat_pool');
  tick(37,false);
  assert.equal(create().get('shopstat_pool').charm,2);
  tick(38,true);
  tick(39,false);
  assert.equal(create().get('shopstat_pool'),undefined);
  assert.equal(create().get('shopstat_latest'),'第一时段');
});

test('商店快照存储失败后在下个心跳重试，成功输出后停止', () => {
  let now=from, attempts=0, saved;
  const cache=farmCache({},()=>now,s=>{
    if(++attempts===1) throw Error('模拟存储失败');
    saved=s;
  },()=>{});
  cache.set('shopstat_dates',['a'],'forever');
  now+=11;
  assert.throws(()=>cache.tick(),/存储失败/);
  now++;
  cache.tick(); cache.tick();
  assert.equal(attempts,2);
  assert.deepEqual(saved.shopstat_dates.value,['a']);
});
