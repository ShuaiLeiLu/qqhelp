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
    secs.append(dict(name=name,va=va,vs=vs,raw=rp,rs=rs))
def v2o(va):
    for s in secs:
        if s['va']<=va<s['va']+s['vs']: return s['raw']+(va-s['va'])
    return -1
def o2v(off):
    for s in secs:
        if s['raw']<=off<s['raw']+s['rs']: return s['va']+(off-s['raw'])
    return -1
print('sections',[(s['name'],hex(s['va']),hex(s['vs']),hex(s['raw']),hex(s['rs'])) for s in secs])
# .idata raw 0x127C00 size 0x1400
io=0x127C00
print('idata bytes:',d[io:io+64].hex())
idx=0
while True:
    e=d[io+idx*20:io+idx*20+20]
    if len(e)<20: break
    ilt,ts,fc,nm,iat=struct.unpack_from('<IIIII',e)
    if ilt==0 and nm==0: break
    no=v2o(nm) if nm else -1
    name=d[no:d.index(b'\0',no)].decode('latin1') if no>=0 else hex(nm)
    print(f'entry {idx}: ilt={hex(ilt)} ts={ts} fc={fc} name={hex(nm)}({name}) iat={hex(iat)}')
    idx+=1
    if idx>40: break
print('total entries',idx)
