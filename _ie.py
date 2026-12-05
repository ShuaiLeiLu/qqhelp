import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .idata import entries: 20 bytes each. Let's list all entries until terminator with name RVA
io=0x127C00
def v2o(va):
    secs=[('CODE',0x1000,0x374000,0x400),('DATA',0x375000,0x13000,0x121600),('BSS',0x388000,0x6000,0x127c00),('.idata',0x38e000,0x4000,0x127c00),('.tls',0x392000,0x1000,0x129000),('.rdata',0x393000,0x1000,0x129000),('.reloc',0x394000,0x33000,0x129200),('.rsrc',0x3c7000,0x1a1000,0x129200),('.help',0x568000,0x18000,0x1c8600),('.adata',0x580000,0x1000,0x1e0000)]
    for n,va,vs,raw in secs:
        if va<=va and False: pass
    for n,sva,svs,sraw in secs:
        if sva<=va<sva+svs: return sraw+(va-sva)
    return -1
def o2v(off):
    secs=[('CODE',0x1000,0x374000,0x400),('DATA',0x375000,0x13000,0x121600),('BSS',0x388000,0x6000,0x127c00),('.idata',0x38e000,0x4000,0x127c00),('.tls',0x392000,0x1000,0x129000),('.rdata',0x393000,0x1000,0x129000),('.reloc',0x394000,0x33000,0x129200),('.rsrc',0x3c7000,0x1a1000,0x129200),('.help',0x568000,0x18000,0x1c8600),('.adata',0x580000,0x1000,0x1e0000)]
    for n,sva,svs,sraw in secs:
        if sraw<=off<sraw+ (svs if n in ('BSS','.adata') else 0x100000): 
            # use raw sizes
            pass
    # simpler: raw sizes
    raws=[('CODE',0x1000,0x374000,0x400,0x121200),('DATA',0x375000,0x13000,0x121600,0x6600),('BSS',0x388000,0x6000,0x127c00,0),('.idata',0x38e000,0x4000,0x127c00,0x1400),('.tls',0x392000,0x1000,0x129000,0),('.rdata',0x393000,0x1000,0x129000,0x200),('.reloc',0x394000,0x33000,0x129200,0),('.rsrc',0x3c7000,0x1a1000,0x129200,0x9f400),('.help',0x568000,0x18000,0x1c8600,0x17a00),('.adata',0x580000,0x1000,0x1e0000,0)]
    for n,sva,svs,sraw,srs in raws:
        if srs and sraw<=off<sraw+srs: return sva+(off-sraw)
    return -1
idx=0
entries=[]
while True:
    e=d[io+idx*20:io+idx*20+20]
    if len(e)<20: break
    ilt,ts,fc,nm,rva=struct.unpack_from('<IIIII',e)
    if nm==0 and ilt==0 and rva==0: break
    entries.append((ilt,ts,fc,nm,rva,hex(io+idx*20)))
    idx+=1
    if idx>200: break
print('entries',len(entries))
for ilt,ts,fc,nm,rva,off in entries:
    print(off,'ilt',hex(ilt),'ts',hex(ts),'fc',hex(fc),'name',hex(nm),'rva',hex(rva))
