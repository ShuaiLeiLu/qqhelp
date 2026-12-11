import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';

const sample = process.env.SHARK_627_PLAYER_SAMPLE;
let methods, cacheMethods, queueMethods, initialize, tick;
if (sample) {
  const bytes = readFileSync(sample);
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  const code = bytes.subarray(40694000,40716900).map(b => b ^ 123).toString('latin1');
  assert.equal(code.indexOf('setCache(key, value, expired, offset) {') + 40694000,40699376);
  const method = signature => {
    const start = code.indexOf(signature + ' {'), end = code.indexOf('\r\n  }', start);
    assert.ok(start >= 0 && end > start);
    return Buffer.from(code.slice(start,end+5),'latin1').toString();
  };
  const functions = ['getFormatDate(ts)', 'setCache(key, value, expired, offset)', 'getCache(key)', 'deleteCache(key)'].map(method);
  queueMethods = '({' + ['delayCall(seconds)', 'requestShark(type, data)', 'async executeCallback(callback, ...args)',
    'async executeListener(listener, id, args)'].map(method).join(',') + '})';
  cacheMethods = '({' + functions.join(',') + '})';
  methods = runInNewContext(cacheMethods,{weekDate:{}});
  const lifecycle = name => {
    const start = code.indexOf('function '+name+'('), end = code.indexOf('\r\n}', start);
    assert.ok(start >= 0 && end > start);
    return '('+Buffer.from(code.slice(start,end+3),'latin1').toString()+')';
  };
  initialize=lifecycle('onInit');
  tick=lifecycle('onTick');
}

// Runs the pinned JavaScript host callbacks with caller-supplied tick frames.
export function originalCacheInstance(ts, cache={}) {
  const {shark,onTick}=runInNewContext('('+originalTickFactorySource()+')')(ts,cache);
  return {shark, onTick, at:time=>onTick({ts:time,ms:time*1000,shark_responses:[],call_requests:[]}).cache};
}

// Self-contained version for engines without Node's vm module.
export function originalTickFactorySource() {
  assert.ok(sample);
  return `function(ts, cache={}) {
    const player={}, global={}, weekDate={};
    const shark={...${cacheMethods},...${queueMethods},deepFreeze:value=>value,timers:new Map(),
      timerId:0,requestId:0,requestCallbacks:new Map(),listeners:new Map(),eventListeners:new Map(),
      tickLogs:[],tickSharkRequests:[],tickCallResponses:[]};
    ${initialize}(JSON.stringify({ts,ms:ts*1000,cache,rule:{}}));
    return {shark,onTick:${tick}};
  }`;
}

export function originalCache(clock) {
  if (methods) {
    const host = {...methods,cacheObj:{},get timestamp(){return clock();}};
    return {get:host.getCache.bind(host),set:host.setCache.bind(host)};
  }
  // Sample-free business fixtures exercise only ignored numbers (01) and now+offset (05).
  const entries = new Map();
  return {
    get(key) {
      const entry = entries.get(key);
      return entry && clock() < entry.until ? entry.value : undefined;
    },
    set(key,value,mode,offset) {
      if (typeof mode !== 'string') return;
      assert.equal(mode,'now');
      entries.set(key,{value,until:clock()+offset});
    },
  };
}
