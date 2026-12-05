import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# TLS callbacks at VA 0x793010? That's beyond image base+size (0x400000+0x581000=0x981000). Actually image end = 0x400000+0x581000 = 0x981000, so 0x793010 is within? No: 0x793010 > 0x981000? 0x793010 = 7,939,088; image end 0x981000 = 9,965,568. So within.
# find raw for VA 0x793010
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
print('sections',[(s['name'],hex(s['va']),hex(s['vs'])) for s in secs])
print('image end VA', hex(0x400000+max(s['va']+s['vs'] for s in secs)))
for va in (0x792000,0x793010,0x7750d4):
    print(hex(va),'->raw',hex(v2o(va)))
