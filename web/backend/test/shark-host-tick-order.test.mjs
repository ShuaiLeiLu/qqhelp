import assert from 'node:assert/strict';
import test from 'node:test';
import { createHash } from 'node:crypto';
import { closeSync, mkdtempSync, openSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { runInNewContext } from 'node:vm';
import { originalCacheInstance, originalTickFactorySource } from './support/shark-01-cache-host.mjs';

test('固定宿主 PE：两个心跳调用点共用入口，两个读字段位置分别引用回包和缓存', {
  skip:!process.env.SHARK_627_PLAYER_SAMPLE,
}, () => {
  const image=readFileSync(process.env.SHARK_627_PLAYER_SAMPLE);
  assert.equal(createHash('sha256').update(image).digest('hex'),'3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  const pe=image.readUInt32LE(0x3c);
  const sections=pe+24+image.readUInt16LE(pe+20);
  function offset(rva) {
    for(let i=0;i<image.readUInt16LE(pe+6);i++) {
      const section=sections+40*i;
      const delta=rva-image.readUInt32LE(section+12);
      if(delta>=0 && delta<image.readUInt32LE(section+16)) return image.readUInt32LE(section+20)+delta;
    }
    assert.fail('RVA outside file-backed sections');
  }
  // RIP-relative LEA and direct CALL displacements in this exact build.
  function fieldAt(rva,register,name) {
    const pos=offset(rva);
    assert.equal(image.subarray(pos,pos+3).toString('hex'),register);
    const field=offset(rva+7+image.readInt32LE(pos+3));
    assert.equal(image.toString('ascii',field,field+name.length),name);
  }
  function callee(rva) {
    const pos=offset(rva);
    assert.equal(image[pos],0xe8);
    return rva+5+image.readInt32LE(pos+1);
  }
  for (const [nameRef,call] of [[0x198563e,0x1985652],[0x198613a,0x198614e]]) {
    fieldAt(nameRef,'4c8d05','__sharkOnTick');
    assert.equal(callee(call),0x197f050);
  }
  // Both wrappers enter the same native callback bridge. On its success edge
  // the returned JSValue is passed straight to the output writer.
  assert.equal(callee(0x197f113),0x211bf10);
  assert.equal(callee(0x211c10d),0x2156150);
  const edge = offset(0x211c112);
  assert.equal(image.subarray(edge,edge+26).toString('hex'),
    '488b4b08837808060f1030750d488bd7e869130000e986000000');
  assert.equal(callee(0x211c137),0x211a740);
  assert.equal(callee(0x211a7b6),0x211a8f0);
  assert.equal(callee(0x211a861),0x211daa0);
  assert.equal(callee(0x211a875),0x211d680);
  for(const [rva,register,name] of [
    [0x1694ef1,'4c8d3d','shark_requests'],[0x16950fc,'4c8d3d','call_responses'],[0x1695381,'488d15','cache'],
    [0x169573f,'488d3d','shark_requests'],[0x16958d3,'488d3d','call_responses'],[0x1695aa2,'4c8d05','cache'],
  ]) fieldAt(rva,register,name);
});

async function observeTick(createHost) {
  const start = 1800000000;
  const {shark,onTick} = createHost(start);
  const events = [];
  const frame = (offset, responses=[], calls=[]) => onTick({
    ts:start+offset,ms:(start+offset)*1000,shark_responses:responses,call_requests:calls,
  });
  const seen = () => shark.getCache('stock');
  shark.setCache('stock',3,'forever');
  const timer = shark.delayCall(11).then(() => events.push(['timer',seen()]));
  const read = shark.requestShark(0,{}).then(value => {
    events.push(['receipt',seen()]);
    shark.setCache('stock',value,'forever');
  });
  shark.listeners.set('panel',async () => {
    events.push(['panel',seen()]);
    await Promise.resolve();
    events.push(['panel resumed',seen()]);
    return seen();
  });
  const sent = frame(0);
  const before = frame(10);
  const collision = frame(11,[{id:sent.shark_requests[0].id,data:7}],[{id:1,channel:'panel',args:[]}]);
  const early = JSON.stringify(collision.cache);
  const synchronous = events.slice();
  await Promise.all([timer,read]);
  // Returning the listener result enqueues the host continuation that records the panel response.
  await Promise.resolve();
  const late = JSON.stringify(collision.cache);
  const restore = snapshot => {
    const fresh = createHost(start+12,JSON.parse(snapshot)).shark;
    return [fresh.getCache('stock'), fresh.requestCallbacks.size];
  };
  return {earlyCache:!!before.cache,cacheByReference:collision.cache===shark.cacheObj,synchronous,events,restored:[restore(early),restore(late)],sameTick:collision.call_responses.length,
    next:frame(12).call_responses.map(row=>row.data),atTen:!!frame(21).cache,atEleven:frame(22).cache.stock.value};
}

const expected = {earlyCache:false,cacheByReference:true,synchronous:[['panel',3]],
  events:[['panel',3],['timer',3],['receipt',3],['panel resumed',7]],
  restored:[[3,0],[7,0]],sameTick:0,next:[7],atTen:false,atEleven:7};

test('6.2.7 同心跳：已到期的等待、在途回包、面板观察与缓存输出',{
  skip:!process.env.SHARK_627_PLAYER_SAMPLE,
}, async () => {
  assert.deepEqual(JSON.parse(JSON.stringify(await observeTick(originalCacheInstance))),expected);
});
test('QuickJS-ng v0.7.0/WASI 与 Node 同帧回包、面板及快照恢复结果一致',{
  skip:!process.env.SHARK_627_PLAYER_SAMPLE || !process.env.SHARK_QJS_070_WASM,
}, async () => {
  const wasm = readFileSync(process.env.SHARK_QJS_070_WASM);
  assert.equal(createHash('sha256').update(wasm).digest('hex'),'bf45be69cde07369fb24418c2a535713ecc12055f7a5f84788e2b7f0f0c647d8');
  const expression = '(' + observeTick.toString() + ')(' + originalTickFactorySource() + ')';
  const reference = JSON.parse(JSON.stringify(await runInNewContext(expression)));
  assert.deepEqual(reference,expected);
  const {WASI} = await import('node:wasi');
  const dir = mkdtempSync(join(tmpdir(),'shark-qjs-tick-'));
  const output = join(dir,'result.json');
  const stdout = openSync(output,'w');
  try {
    const wasi = new WASI({version:'preview1',stdout,returnOnExit:true,env:{},preopens:{},
      args:['qjs','-e',expression + '.then(result=>console.log(JSON.stringify(result)))']});
    const {instance} = await WebAssembly.instantiate(wasm,wasi.getImportObject());
    assert.equal(wasi.start(instance),0);
    assert.deepEqual(JSON.parse(readFileSync(output,'utf8')),reference);
  } finally {
    closeSync(stdout);
    rmSync(dir,{recursive:true,force:true});
  }
});
