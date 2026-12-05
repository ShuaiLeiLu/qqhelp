import struct, os

SRC = r'C:\workspace\qqhelper\QQHelper_1547.exe'
U2 = r'C:\workspace\qqhelper\_unpacked2'
OUT = r'C:\workspace\qqhelper\QQHelper_unpacked.exe'
d = open(SRC, 'rb').read()

pe = struct.unpack_from('<I', d, 0x3C)[0]
nsec = struct.unpack_from('<H', d, pe + 6)[0]
optsize = struct.unpack_from('<H', d, pe + 20)[0]
secoff = pe + 24 + optsize
FI = 0x200

# original section table
secs = []
for i in range(nsec):
    o = secoff + i * 40
    name = d[o:o+8].rstrip(b'\x00')
    vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
    ch = struct.unpack_from('<I', d, o + 36)[0]
    secs.append([name, va, vs, rs, rp, ch, None])

# replacement raw data (memory images from pre-dump)
REPL = {
    'CODE':   open(os.path.join(U2, 'code.bin'), 'rb').read(),
    'DATA':   open(os.path.join(U2, 'data.bin'), 'rb').read(),
    '.idata': open(os.path.join(U2, 'idata.bin'), 'rb').read(),
    '.rdata': d[0x129000:0x129200],
    '.rsrc':  open(os.path.join(U2, 'rsrc.bin'), 'rb').read(),
    '.help':  d[0x1C8600:0x1C8600 + 0x17A00],
}
for s in secs:
    name = s[0].decode()
    if name in REPL:
        s[6] = REPL[name]
    else:
        s[6] = b''

def align(x, a):
    return (x + a - 1) // a * a

# build file
hdr = bytearray(d[:0x400])
# patch entry point (optional header +16)
struct.pack_into('<I', hdr, pe + 24 + 16, 0x573CC0)
# patch data directory[1] (imports) -> pristine descriptor array in .idata
struct.pack_into('<II', hdr, pe + 24 + 96 + 1 * 8, 0x38E000, 480)

# section table patch + layout
off = 0x400
for s in secs:
    raw = s[6]
    rs = align(len(raw), FI)
    struct.pack_into('<I', hdr, secoff + s[7] * 40 + 16, rs) if False else None
# recompute: store new offsets
newsecs = []
for s in secs:
    raw = s[6]
    rs = align(len(raw), FI)
    newsecs.append((s[0], s[1], s[2], rs, off, s[5], raw))
    off += rs

# write section headers with new offsets
for (nm, va, vs, rs, rp, ch, raw) in newsecs:
    o = secoff + newsecs.index((nm, va, vs, rs, rp, ch, raw)) * 40
# simpler: iterate by index
for i, (nm, va, vs, rs, rp, ch, raw) in enumerate(newsecs):
    o = secoff + i * 40
    struct.pack_into('<IIII', hdr, o + 8, vs, va, rs, rp)
    # zero out the rest of the header entry (ptr to relocs/linenum, nreloc, etc.)
    struct.pack_into('<HH', hdr, o + 32, 0, 0)

out = bytearray(hdr)
for (nm, va, vs, rs, rp, ch, raw) in newsecs:
    out += raw
    pad = rs - len(raw)
    if pad:
        out += b'\x00' * pad
open(OUT, 'wb').write(bytes(out))
print('wrote', OUT, len(out), 'bytes')
for (nm, va, vs, rs, rp, ch, raw) in newsecs:
    print('  %-8s VA=%06X VS=%07X RP=%07X RS=%07X rawlen=%d' % (nm.decode(), va, vs, rp, rs, len(raw)))