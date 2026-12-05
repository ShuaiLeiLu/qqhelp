import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
def v2o(va):
    secs=[('CODE',0x1000,0x374000,0x400,0x121200),('DATA',0x375000,0x13000,0x121600,0x6600),('BSS',0x388000,0x6000,0x127c00,0),('.idata',0x38e000,0x4000,0x127c00,0x1400),('.tls',0x392000,0x1000,0x129000,0),('.rdata',0x393000,0x1000,0x129000,0x200),('.reloc',0x394000,0x33000,0x129200,0),('.rsrc',0x3c7000,0x1a1000,0x129200,0x9f400),('.help',0x568000,0x18000,0x1c8600,0x17a00),('.adata',0x580000,0x1000,0x1e0000,0)]
    for n,sva,svs,sraw,srs in secs:
        if sva<=va<sva+svs: return sraw+(va-sva)
    return -1
o=0x1C95AC
dlls=[]
while True:
    e=d[o:o+20]
    if len(e)<20: break
    ilt,ts,fc,nm,rva=struct.unpack_from('<5I',e)
    if nm==0 and ilt==0 and rva==0: break
    no=v2o(nm)
    name=d[no:d.index(b'\0',no)].decode('latin1')
    # ILT at rva (since ilt==0), IAT also rva? In this custom format, rva points to ILT
    to=v2o(rva)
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
    dlls.append((name,rva,thunks))
    o+=20
tot=0
for name,rva,th in dlls:
    tot+=len(th)
    print(f'{name} (rva {hex(rva)}, {len(th)} funcs):')
    for f in th: print('    ',f)
print('DLLs',len(dlls),'funcs',tot)
