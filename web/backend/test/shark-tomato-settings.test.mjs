import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { pathToFileURL, fileURLToPath } from 'node:url';
import test from 'node:test';
import JSON5 from 'json5';
import { openDb, upsertAccount } from '../src/db.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';

test('十五包规则的真实 HTTP、跨账号与重启恢复，含番茄专用接口',async () => {
  const unpacked = new URL('../../../_shark/', import.meta.url);
  const inventory = JSON.parse(readFileSync(new URL('rea-inventory.json', unpacked), 'utf8'));
  const plugins = inventory.artifacts.map(({file}) => {
    const dir = file.slice(0, -4);
    const manifest = JSON5.parse(readFileSync(new URL(dir + '/shark.json5', unpacked), 'utf8'));
    return { id: sharkPluginById(dir).id, defaults: manifest['default-rule'] ?? {} };
  });
  assert.equal(plugins.length, 15);
  const lingbao = sharkPluginById('灵宝自动处理[王叔]@1.6.1').id;
  let savedConfig;
  const temp=mkdtempSync(join(tmpdir(),'qqhelper-tomato-'));
  try {
    const db=openDb(temp);
    const own=upsertAccount('900041','离线案例',0,''), other=upsertAccount('900042','独立账号',0,'');
    db.close();
    const preload=join(temp,'offline.mjs');
    writeFileSync(preload,`import net from 'node:net';
import http from 'node:http';import https from 'node:https';import {syncBuiltinESMExports} from 'node:module';
const offline=()=>{throw Error('Offline')};http.get=https.get=http.request=https.request=globalThis.fetch=offline;syncBuiltinESMExports();
const listen=net.Server.prototype.listen;
net.Server.prototype.listen=function(port,...args){this.once('listening',()=>process.send(this.address().port));return listen.call(this,0,'127.0.0.1',...args)};`);
    for(const phase of ['save','restart']){
      const child=spawn(process.execPath,['--import','tsx','--import',pathToFileURL(preload).href,'src/server.ts'],{
        cwd:fileURLToPath(new URL('../',import.meta.url)),windowsHide:true,stdio:['ignore','ignore','pipe','ipc'],
        env:{...process.env,QQHELPER_DATA:temp,QQHELPER_DESKTOP_ROOT:temp,PORT:'0'}});
      const exit=once(child,'exit');let errors='';child.stderr.on('data',chunk=>{errors+=chunk});
      try {
        const [port]=await Promise.race([once(child,'message',{signal:AbortSignal.timeout(20000)}),exit.then(()=>{throw Error(errors)})]);
        const api=async(path,init)=>{const res=await fetch('http://127.0.0.1:'+port+path,init);assert.equal(res.status,200);return res.json()};
        const endpoint='/api/accounts/'+own.id, read=id=>api('/api/accounts/'+id+'/shark-tomato');
        const initial=await read(own.id);
        const readConfig = async id => (await api('/api/accounts/' + id + '/shark')).config;
        const baseline = await readConfig(other.id);
        for (const {id, defaults} of plugins) {
          assert.equal(baseline[id].enabled, false, id);
          for (const [key, value] of Object.entries(defaults)) {
            assert.deepEqual(baseline[id].rule[key], value, id + '.' + key);
          }
        }
        assert.equal(initial.panel.activities.length,110);
        assert.equal(Object.keys(initial.rule).length,176);
        if(phase==='save'){
          assert.deepEqual(await readConfig(own.id), baseline);
          for (const {id} of plugins.filter(plugin => plugin.id !== initial.pluginId)) {
            const change = id === lingbao ? {enabled:true, rule:{time_interval:7.5}} : {enabled:true};
            await api(endpoint + '/shark/' + encodeURIComponent(id), {
              method:'PUT', headers:{'content-type':'application/json'}, body:JSON.stringify(change),
            });
          }
          assert.equal(initial.enabled,false);assert.equal(initial.rule.enable_activity,false);
          const put='/shark/'+encodeURIComponent(initial.pluginId);
          const update=change=>api(endpoint+put,{method:'PUT',headers:{'content-type':'application/json'},body:JSON.stringify(change)});
          await update({enabled:true,rule:{enable_activity:true,kaikaile_open_count:'12'}});
          await update({rule:{fsrm:{enable:true,auto_search:true},app_farm_partConversion:[]}});
          const run=await api(endpoint+put+'/run',{method:'POST',headers:{'content-type':'application/json'},body:'{}'});
          assert.equal(run.result.actions,0);assert.equal(run.result.ok,false);
          const configs=await api('/api/gamedata/activity-configs?source=farm&search=activitygemgamble&refresh=true');
          assert.ok(configs.rows.some(row=>row.moduleABName==='activitygemgamble'));
        }
        const changed=await read(own.id), untouched=await read(other.id);
        assert.deepEqual(changed.rule.app_farm_partConversion,[]);
        assert.equal(untouched.rule.app_farm_partConversion,false);
        assert.equal(changed.enabled,true);assert.equal(changed.rule.enable_activity,true);assert.equal(changed.rule.kaikaile_open_count,'12');
        assert.deepEqual(changed.rule.fsrm,{enable:true,auto_search:true,agree_model:0,invite_qq_list:''});
        assert.equal(untouched.enabled,false);assert.equal(untouched.rule.kaikaile_open_count,'');assert.equal(untouched.rule.fsrm.enable,false);
        const config = await readConfig(own.id);
        for (const {id} of plugins) assert.equal(config[id].enabled, true, id);
        assert.equal(config[lingbao].rule.time_interval, 7.5);
        if (phase === 'save') savedConfig = config;
        else assert.deepEqual(config, savedConfig);
        assert.deepEqual(await readConfig(other.id), baseline);
      } finally { if(child.exitCode===null && child.signalCode===null)child.kill();await exit; }
    }
  } finally {rmSync(temp,{recursive:true,force:true,maxRetries:3})}
});
