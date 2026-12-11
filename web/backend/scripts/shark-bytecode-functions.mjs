// QuickJS-ng BC_VERSION 19. Walk serialized records without loading modules or executing them.
export function readFunctions(bytes) {
  const buf = bytes.map(byte => byte ^ 123);
  let pos = 0;
  function take(size) {
    if (!Number.isSafeInteger(size) || size < 0 || pos + size > buf.length) throw Error('Invalid length at ' + pos);
    const start = pos;
    pos += size;
    return buf.subarray(start, pos);
  }
  const byte = () => take(1)[0];
  function leb() {
    let result = 0;
    for (let shift = 0; shift <= 28; shift += 7) {
      const value = byte();
      result += (value & 127) * 2 ** shift;
      if (value < 128) return result;
    }
    throw Error('Invalid LEB128 at ' + pos);
  }
  function string() {
    const descriptor = leb();
    const wide = descriptor % 2;
    return take(Math.floor(descriptor / 2) * (1 + wide)).toString(wide ? 'utf16le' : 'latin1');
  }
  function repeat(count, fn) {
    if (count > buf.length - pos) throw Error('Invalid count at ' + pos);
    for (let i = 0; i < count; i++) fn();
  }
  if (byte() !== 19) throw Error('Unsupported QuickJS bytecode');
  const atoms = [];
  repeat(leb(), () => atoms.push(byte() ? string() : '#' + take(4).readUInt32LE()));
  if (byte() !== 13) throw Error('Expected module');
  const firstAtom = leb() / 2;
  const atom = () => {
    const n = leb();
    return n % 2 ? String(Math.floor(n / 2)) : atoms[n / 2 - firstAtom] ?? '#' + n / 2;
  };
  const modules = [], imports = [];
  repeat(leb(), () => modules.push(atom()));
  repeat(leb(), () => { const type = byte(); leb(); if (type) atom(); atom(); });
  repeat(leb(), leb);
  repeat(leb(), () => {
    leb();
    const name = atom(), dependency = modules[leb()];
    if (!dependency) throw Error('Invalid import module');
    imports.push({ name, dependency });
  });
  byte(); // Top-level await.
  const rows = [];
  function object(moduleRoot = false) {
    const type = byte();
    switch (type) {
      case 1: case 2: case 3: case 4: return;
      case 5: leb(); return;
      case 6: take(8); return;
      case 7: string(); return;
      case 8: repeat(leb(), () => { atom(); object(); }); return;
      case 9: repeat(leb(), object); return;
      case 11: repeat(leb(), object); object(); return;
      case 12: readFunction(moduleRoot); return;
      case 17: string(); string(); return;
      default: throw Error('Unsupported object ' + type + ' at ' + (pos - 1));
    }
  }
  function readFunction(moduleRoot) {
    const flags = take(2).readUInt16LE();
    byte(); // JS mode.
    const name = atom();
    repeat(4, leb); // Arguments, locals, defined arguments, stack size.
    const refs = leb(), constants = leb(), codeLength = leb(), locals = leb();
    repeat(locals, () => { atom(); leb(); leb(); byte(); });
    repeat(refs, () => { atom(); leb(); byte(); });
    repeat(constants, object);
    const codeOffset = pos;
    take(codeLength);
    let source = '', offset = codeOffset;
    if (flags & 2048) {
      atom(); leb(); leb();
      take(leb()); // PC to source line map.
      const size = leb();
      if (size) { offset = pos; source = take(size).toString('utf8'); }
    }
    rows.push({ name, source, offset, moduleRoot, code: moduleRoot ? Array.from(buf.subarray(codeOffset, codeOffset + codeLength)) : undefined });
  }
  object(true);
  if (pos !== buf.length) throw Error('Unparsed bytes at ' + pos);
  return { rows: rows.sort((a, b) => a.offset - b.offset), imports, atoms, firstAtom };
}

// Read literal initializers following the top-level function declarations. Inputs with
// other opcodes fail generation instead of introducing a guessed default.
export function moduleConstants(artifact) {
  const code = Buffer.from(artifact.rows.find(row => row.moduleRoot).code);
  let pos = 2 + code[2];
  if (code[0] !== 8 || code[1] !== 0xea || code[pos - 1] !== 0x29) throw Error('模块常量区缺失');
  const stack = [], values = [];
  const atom = () => { const n = code.readUInt32LE(pos); pos += 4; return artifact.atoms[n - artifact.firstAtom] ?? ({ 55: 'name', 65: 'value' })[n]; };
  while (pos < code.length) {
    const op = code[pos++];
    if (op === 0x06 && code[pos] === 0x2e) break;
    if (op === 0x04) stack.push(atom());
    else if (op === 0x06) stack.push(undefined);
    else if (op === 0xc0) stack.push('');
    else if (op === 0x07) stack.push(null);
    else if (op === 0x0b) stack.push({});
    else if (op === 0x01) { stack.push(code.readInt32LE(pos)); pos += 4; }
    else if (op >= 0xb3 && op <= 0xbb) stack.push(op - 0xb4);
    else if (op === 0xbc) stack.push(code.readInt8(pos++));
    else if (op === 0xbd) { stack.push(code.readInt16LE(pos)); pos += 2; }
    else if (op === 0x26) { const n = code.readUInt16LE(pos); pos += 2; stack.push(stack.splice(stack.length - n, n)); }
    else if (op === 0x4c) { const key = atom(); if (!key) throw Error('未知对象属性'); const v = stack.pop(); stack.at(-1)[key] = v; }
    else if (op === 0x5f) { pos += 2; values.push(stack.pop()); }
    else throw Error('未识别的常量指令 ' + op.toString(16));
  }
  return values;
}

