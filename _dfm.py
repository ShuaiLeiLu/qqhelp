import struct, os, re, sys

d = open(r'C:\workspace\qqhelper\_unpacked\rsrc.bin', 'rb').read()
BASE = 0x7C7000

class P:
    def __init__(self, d, pos):
        self.d = d
        self.pos = pos
    def u8(self):
        v = self.d[self.pos]; self.pos += 1; return v
    def u16(self):
        v = struct.unpack_from('<H', self.d, self.pos)[0]; self.pos += 2; return v
    def u32(self):
        v = struct.unpack_from('<I', self.d, self.pos)[0]; self.pos += 4; return v
    def name(self):
        n = self.u8()
        b = self.d[self.pos:self.pos+n]; self.pos += n
        return b.decode('latin1')
    def wname(self):
        n = self.u32()
        b = self.d[self.pos:self.pos+n*2]; self.pos += n*2
        return b.decode('utf-16-le', 'replace')

def dec(s):
    try:
        return s.encode('latin1').decode('cp936')
    except Exception:
        return s

out = open(r'C:\workspace\qqhelper\_dfmtree.txt', 'w', encoding='utf-8')
diag = []

def parse_object(p, depth, path, lines):
    cls = p.name()
    inst = p.name()
    ind = '  ' * depth
    lines.append('%s%s (%s)' % (ind, cls, inst))
    # properties
    while True:
        if p.pos >= len(p.d):
            break
        # peek for end marker
        save = p.pos
        try:
            # property name: [len][chars]; but end marker is 0x00
            b0 = p.d[p.pos]
            if b0 == 0:
                p.pos += 1
                break
            pname = p.name()
            val = parse_value(p, lines, depth + 1)
            lines.append('%s%s%s  = %s' % ('  ' * depth, '', pname, val))
        except Exception as e:
            p.pos = save
            lines.append('%s!! prop parse err at %X: %s' % ('  ' * depth, p.pos, e))
            break
    # children
    while True:
        if p.pos >= len(p.d):
            break
        b0 = p.d[p.pos]
        if b0 == 0:
            p.pos += 1
            break
        # child: [len][class][len][inst] — sanity: len in 1..40 and next bytes look like a name
        try:
            save = p.pos
            n = p.d[p.pos]
            if n == 0 or n > 40:
                p.pos = save
                break
            # try parse as object
            parse_object(p, depth + 1, path + '/' + inst, lines)
        except Exception as e:
            p.pos = save
            break
    return cls, inst

def parse_value(p, lines, depth):
    b0 = p.d[p.pos]; p.pos += 1
    if b0 == 0x02:
        return 'int8=%d' % p.u8()
    if b0 == 0x03:
        return 'int16=%d' % p.u16()
    if b0 == 0x06:
        return 'str"%s"' % dec(p.name())
    if b0 == 0x07:
        return 'sym"%s"' % dec(p.name())
    if b0 == 0x08:
        return 'True'
    if b0 == 0x09:
        return 'False'
    if b0 == 0x0A:
        ln = p.u32()
        p.pos += ln
        return 'blob(%d)' % ln
    if b0 == 0x0B:
        items = []
        while True:
            b = p.d[p.pos]
            if b == 0:
                p.pos += 1
                break
            if b > 60:
                items.append('?%X' % b)
                break
            items.append(dec(p.name()))
        return 'set{%s}' % ','.join(items)
    if b0 == 0x14:
        n = p.u32()
        b = p.d[p.pos:p.pos+n]; p.pos += n
        return 'utf8"%s"' % b.decode('utf-8', 'replace')
    if b0 == 0x12:
        n = p.u32()
        b = p.d[p.pos:p.pos+n*2]; p.pos += n*2
        return 'wide"%s"' % b.decode('utf-16-le', 'replace')
    if b0 == 0x0E:
        # collection: scan to matching 0x00 (flat), record inner text
        q = p.pos
        depth = 0
        while q < len(p.d) and p.d[q] != 0:
            q += 1
        inner = p.d[p.pos:q]
        p.pos = q + 1
        try:
            t = inner.decode('gbk')
        except Exception:
            t = inner.hex()
        return 'coll(%d)%s' % (len(inner), t[:60])
    if b0 == 0x00:
        return '(nil)'
    return 'mk%02X@%X' % (b0, p.pos - 1)

# find all TPF0s
tps = [m.start() for m in re.finditer(re.escape(b'TPF0'), d)]
for x in tps:
    p = P(d, x + 4)
    lines = []
    try:
        parse_object(p, 0, '', lines)
    except Exception as e:
        lines.append('ERR %s at %X' % (e, p.pos))
    endpos = p.pos
    out.write('\n===== TPF0 @ %08X (ends +%d) =====\n' % (BASE + x, endpos - x))
    out.write('\n'.join(lines[:400]))
    out.write('\n')
out.close()
print('forms parsed:', len(tps))
print(open(r'C:\workspace\qqhelper\_dfmtree.txt', encoding='utf-8').read()[:3000])