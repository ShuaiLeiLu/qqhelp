import struct,sys,re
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
def o2v(off):
    for name,sva,svs,srp,srs in secs:
        if srp<=off<srp+srs: return sva+(off-srp)
    return -1
# parse import table dd[1]
dd=opt+96
iva,isz=struct.unpack_from('<II',d,dd+8)
imp_va,imp_sz=struct.unpack_from('<II',d,dd+1*8)
print('IMPORT', hex(imp_va), hex(imp_sz))
o=v2o(imp_va)
idx=0
while True:
    e=d[o+idx*20:o+idx*20+20]
    if len(e)<20: break
    ilt,ts,fc,name,iat=struct.unpack_from('<IIIII',e)
    if name==0 and ilt==0: break
    no=v2o(name)
    nm=d[no:d.index(b'\0',no)].decode('latin1')
    funcs=[]
    fo=v2o(ilt if ilt else iat)
    while True:
        v=struct.unpack_from('<I',d,fo)[0]
        if v==0: break
        if v & 0x80000000: funcs.append('ord%d'%(v&0xFFFF))
        else:
            no2=v2o(v)
            if no2>=0 and no2+2<len(d) and d[no2:no2+2]==b'\xff\xff' or True:
                try:
                    st=no2+2
                    en=d.index(b'\0',st)
                    funcs.append(d[st:en].decode('latin1'))
                except Exception:
                    funcs.append('?')
        fo+=4
    print(f'{nm} ({len(funcs)}): '+', '.join(funcs))
    idx+=1
    if idx>200: break
