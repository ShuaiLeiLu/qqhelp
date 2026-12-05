import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .idata: 237 entries * 20 bytes. Each entry: [ilt][ts][fc][name][rva]? They look random.
# Maybe the .idata section is NOT an import table but contains the program's data (a table).
# Let's check: is there any structure? Look for repeating 20-byte patterns or a header.
io=0x127C00
# print entries 237..256 (the zero tail) and check if .idata size 0x1400 = 312 entries of 20 bytes? 0x1400/20=256.
print('0x1400/20 =',0x1400/20)
# 256 entries of 20 bytes. Entry 237 is terminator. So 237 entries + terminator.
# The values look like random 32-bit. Could be a hash table or jump table.
# Let's check if any entry's 'name' field points into the image (VA range)
def v2o(va):
    secs=[('CODE',0x1000,0x374000,0x400),('DATA',0x375000,0x13000,0x121600),('BSS',0x388000,0x6000,0x127c00),('.idata',0x38e000,0x4000,0x127c00),('.tls',0x392000,0x1000,0x129000),('.rdata',0x393000,0x1000,0x129000),('.reloc',0x394000,0x33000,0x129200),('.rsrc',0x3c7000,0x1a1000,0x129200),('.help',0x568000,0x18000,0x1c8600),('.adata',0x580000,0x1000,0x1e0000)]
    for n,va,vs,raw in secs:
        if va<=va<va+vs: return raw+(va-va)
    return -1
# count entries whose field[3] (name) is in 0x400000..0x981000
cnt=0
for i in range(237):
    o=io+i*20
    vals=struct.unpack_from('<5I',d,o)
    for v in vals:
        if 0x400000<=v<0x981000: cnt+=1; break
print('entries with in-range VA:',cnt)
# So .idata is mostly random data. It's likely the "adata" or a resource. 
# Actually wait - maybe this PE is a "Delphi application" whose real import table is small (the 22 funcs)
# and the .idata section holds something else entirely (e.g., the app's config/data table).
# Let's look at .idata as 20-byte records and check if field patterns repeat
from collections import Counter
fields=[[] for _ in range(5)]
for i in range(237):
    o=io+i*20
    vals=struct.unpack_from('<5I',d,o)
    for k,v in enumerate(vals): fields[k].append(v)
for k in range(5):
    c=Counter(fields[k])
    print('field',k,'unique',len(c),'top',[(hex(v),n) for v,n in c.most_common(5)])
