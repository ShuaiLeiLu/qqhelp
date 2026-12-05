import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Find who references the function-name strings (0x568F7B..) - search whole file for those VAs as LEA operands
# They are referenced from the import thunk table at rva 0x568F5C (kernel32) etc.
# Let's dump the ILT/IAT tables: kernel32 ILT at 0x568F5C
def v2o(va):
    secs=[('CODE',0x1000,0x374000,0x400,0x121200),('DATA',0x375000,0x13000,0x121600,0x6600),('BSS',0x388000,0x6000,0x127c00,0),('.idata',0x38e000,0x4000,0x127c00,0x1400),('.tls',0x392000,0x1000,0x129000,0),('.rdata',0x393000,0x1000,0x129000,0x200),('.reloc',0x394000,0x33000,0x129200,0),('.rsrc',0x3c7000,0x1a1000,0x129200,0x9f400),('.help',0x568000,0x18000,0x1c8600,0x17a00),('.adata',0x580000,0x1000,0x1e0000,0)]
    for n,sva,svs,sraw,srs in secs:
        if sva<=va<sva+svs: return sraw+(va-sva)
    return -1
for name,rva in [('kernel32',0x568F5C),('user32',0x569230),('advapi32',0x569238),('oleaut32',0x569240),('version',0x569250),('gdi32',0x569258),('shell32',0x569268),('ole32',0x569278),('comctl32',0x569288),('winspool',0x569290),('wininet',0x569298),('shell32b',0x5692A0),('wsock32',0x5692A8),('wininetb',0x5692B0),('kernel32b',0x5692B8),('winmm',0x5692C0)]:
    o=v2o(rva)
    vals=[]
    while o>=0:
        v=struct.unpack_from('<I',d,o)[0]
        if v==0: break
        vals.append(v); o+=4
    print(name, hex(rva), [hex(v) for v in vals])
