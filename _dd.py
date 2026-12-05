import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .rdata head
print('=== .rdata raw 0x129000..0x129200 as u32 ===')
for i in range(0,0x200,4):
    v=struct.unpack_from('<I',d,0x129000+i)[0]
    if v or i<0x40: print(hex(0x393000+i), hex(v))
print()
# .adata raw 0x1E0000 size 0
print('=== .adata ===')
print(d[0x1E0000:0x1E0040].hex(' '))
print()
# Look at .idata: entries 20 bytes, but they look random. Maybe it's NOT an import table but a data table.
# The real import directory is dd[1] at VA 0x568FAC (in .help!). Let's parse that.
print('=== dd[1] import dir at VA 0x568FAC raw? ===')
# .help raw 0x1C8600 + (0x568FAC-0x568000)=0xFAC => 0x1C95AC
o=0x1C95AC
print('raw',hex(o))
for i in range(0,0x480,20):
    e=d[o+i:o+i+20]
    if len(e)<20: break
    ilt,ts,fc,nm,rva=struct.unpack_from('<5I',e)
    if nm==0 and ilt==0 and rva==0: 
        print('TERMINATOR at +',hex(i)); break
    print(f'+{hex(i)} ilt={hex(ilt)} ts={ts} fc={fc} name={hex(nm)} rva={hex(rva)}')
