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
def o2v(off):
    for s in secs:
        if s['raw']<=off<s['raw']+s['rs']: return s['va']+(off-s['raw'])
    return -1
# print all ascii strings with their VAs
out=[]
for m in re.finditer(rb'[\x20-\x7E]{4,}\x00',d):
    off=m.start()
    v=o2v(off)
    if v is not None:
        out.append((v,off,m.group()[:-1].decode('latin1')))
print('strings with VA:',len(out))
# show those in .rdata/.rsrc/.help ranges
for v,off,s in out:
    if 0x375000<=v<0x395000 or 0x568000<=v<0x581000:
        print(hex(v),hex(off),repr(s[:80]))
