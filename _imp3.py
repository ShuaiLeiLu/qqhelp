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
dd=opt+96
iva,isz=struct.unpack_from('<II',d,dd+8)
o=v2o(iva)
print('=== IMPORT TABLE (fixed raw offset) ===')
idx=0; allf=[]
while True:
    e=d[o+idx*20:o+idx*20+20]
    if len(e)<20: break
    ilt,ts,fc,nm,rva=struct.unpack_from('<IIIII',e)
    if nm==0 and ilt==0 and rva==0: break
    no=v2o(nm)
    name=d[no:d.index(b'\0',no)].decode('latin1') if no>=0 else hex(nm)
    th=o+idx*20+20  # ILT is inline (ilt==rva?) check
    base=ilt if ilt else rva
    to=v2o(base)
    thunks=[]
    while to>=0:
        v=struct.unpack_from('<I',d,to)[0]
        if v==0: break
        if v & 0x80000000: thunks.append('ord%d'%(v&0xFFFF))
        else:
            fn=v2o(v)
            if fn>=0:
                st=fn+2
                try: en=d.index(b'\0',st)
                except ValueError: en=st+16
                thunks.append(d[st:en].decode('latin1'))
            else: thunks.append('?%x'%v)
        to+=4
    allf.append((name,thunks))
    idx+=1
    if idx>400: break
tot=0
for nm,th in allf:
    tot+=len(th)
    print(f'{nm} ({len(th)}):')
    for f in th: print('   ',f)
print('dlls',len(allf),'funcs',tot)
