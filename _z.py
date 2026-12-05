import struct,collections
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
print('=== .idata region as u32 ===')
io=0x127C00
vals=[]
for i in range(0,0x1400,4):
    vals.append(struct.unpack_from('<I',d,io+i)[0])
for i,v in enumerate(vals[:64]):
    print(f'[{i}] {hex(v)}')
print('=== .rdata ===')
ro=0x129000
for i in range(0,0x200,4):
    print(hex(0x393000+i), hex(struct.unpack_from('<I',d,ro+i)[0]))
print('=== TLS dir dd[9] va 0x568f3c size 0x18 ===')
to=v2o(0x568f3c)
print('tls raw',hex(to))
for i in range(6):
    print([hex(struct.unpack_from('<I',d,to+i*4)[0]) for i in range(0)])
print(struct.unpack_from('<6I',d,to))
