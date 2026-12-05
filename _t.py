import struct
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
    secs.append((name,va,vs,rp,rs))
def v2o(va):
    for name,sva,svs,srp,srs in secs:
        if sva<=va<sva+svs: return srp+(va-sva)
    return -1
dd=opt+96
# IAT = dd[12] typically
import struct
for i in range(16):
    va,sz=struct.unpack_from('<II',d,dd+i*8)
    print(i,hex(va),hex(sz))
