import struct,re,collections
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
# find all occurrences of 'VirtualAlloc' and print context
for pat in [b'VirtualAlloc', b'ExitProcess', b'LOADER ERROR', b'kernel32.dll', b'Microsoft']:
    for m in re.finditer(re.escape(pat),d):
        o=m.start()
        print(pat, hex(o), d[max(0,o-16):o+40].hex(' '))
    print('---')
# entropy of .help code
c=collections.Counter(d[0x1C8600:0x1E0000])
import math
print('help entropy', -sum((v/len(d[0x1C8600:0x1E0000]))*math.log2(v/len(d[0x1C8600:0x1E0000])) for v in c.values()))
