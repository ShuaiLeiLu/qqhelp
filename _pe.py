import sys, struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
pe=struct.unpack_from('<I',d,0x3C)[0]
nsec=struct.unpack_from('<H',d,pe+6)[0]
optsz=struct.unpack_from('<H',d,pe+20)[0]
opt=pe+24
ep=struct.unpack_from('<I',d,opt+16)[0]
ib=struct.unpack_from('<I',d,opt+28)[0]
print('file size',len(d))
print('PE off',hex(pe),'nsec',nsec,'optsize',optsz)
print('entry',hex(ep),'imagebase',hex(ib))
secs=[]
for i in range(nsec):
    o=opt+optsz+i*40
    name=d[o:o+8].rstrip(b'\0').decode('latin1')
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8)
    ch=struct.unpack_from('<I',d,o+36)[0]
    secs.append((name,va,vs,rp,rs,ch))
    print(f'{name:8} VA=0x{va:08X} VS=0x{vs:08X} raw=0x{rp:08X} RS=0x{rs:08X} ch=0x{ch:08X}')
def v2o(va):
    for name,sva,svs,srp,srs,_ in secs:
        if sva<=va<sva+svs: return srp+(va-sva)
    return -1
print('entry raw', hex(v2o(ep)))
# data dirs
dd=opt+96
for i in range(16):
    va,sz=struct.unpack_from('<II',d,dd+i*8)
    if va or sz: print('dd',i,hex(va),hex(sz))
