import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
pe=struct.unpack_from('<I',d,0x3C)[0]
nsec=struct.unpack_from('<H',d,pe+6)[0]
optsz=struct.unpack_from('<H',d,pe+20)[0]
opt=pe+24
secs=[]
for i in range(nsec):
    o=opt+optsz+i*40
    name=d[o:o+8].rstrip(b'\0').decode('latin1')
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8)
    secs.append(dict(name=name,va=va,vs=vs,raw=rp,rs=rs))
def v2o(va):
    for s in secs:
        if s['va']<=va<s['va']+s['vs']: return s['raw']+(va-s['va'])
    return -1
# .idata import entries (the custom format): 20-byte entries with name RVA
# but earlier those were random. Let's check: the ACTUAL import dir dd[1]=0x568FAC gave 20 dlls with 22 funcs.
# Now: the "real" import table is in .idata (0x38E000). It has 237 entries of 20 bytes = random? 
# Let's look at what .idata actually contains: maybe it's the IAT with absolute addresses.
io=0x127C00
print('=== .idata as u32 (first 80) ===')
for i in range(0,80):
    v=struct.unpack_from('<I',d,io+i*4)[0]
    print(hex(0x38E000+i*4), hex(v))
