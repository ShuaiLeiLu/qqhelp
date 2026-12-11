import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { brotliDecompressSync } from 'node:zlib';

export function readHostSort(executable) {
  const bytes = readFileSync(executable);
  const digest = data => createHash('sha256').update(data).digest('hex');
  assert.equal(digest(bytes), '3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  const asset = '/assets/PluginPreview-DcwmVJo5.js';
  assert.equal(bytes.toString('ascii',38107437,38107470),asset);
  const decoded = brotliDecompressSync(bytes.subarray(38107470,38107470+0xe88f2));
  assert.equal(digest(decoded),'d3916349584131793a86a9a419a1c63053f95771c58ba20c98e111fc7411ca58');
  const source = decoded.toString().replaceAll('\\n','\n');
  assert.ok(source.includes('const version$1 = "2.8.5"'));
  assert.match(source,/sortOrders: \{\s*type: Array,\s*default: \(\) => \{\s*return \["ascending", "descending", null\]/);
  const start = source.indexOf('const orderBy = function(');
  const end = source.indexOf('const getColumnById =',start);
  assert.ok(start >= 0 && end > start);
  return runInNewContext(source.slice(start,end)+'\norderBy',{
    isObject$1:value=>value !== null && typeof value === 'object', get:(row,key)=>row[key],
  });
}
