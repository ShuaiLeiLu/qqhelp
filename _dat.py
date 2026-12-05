import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .idata entries are random 20-byte records. Maybe they are a hash table of (key,value) pairs.
# Let's check if the 5 fields form a pattern: maybe it's 4 x u32 key + 1 x u32 value, or a struct.
# Look at the FIRST entry bytes
io=0x127C00
print(d[io:io+20].hex(' '))
print(d[io+20:io+40].hex(' '))
print(d[io+40:io+60].hex(' '))
# Check if entries are sorted by some key
vals=[struct.unpack_from('<I',d,io+i*20)[0] for i in range(237)]
print('field0 sorted?', vals==sorted(vals))
print('field0 first 20:',[hex(v) for v in vals[:20]])
# Maybe the .idata is actually the "import name table" with 237 function names but stored as hashes.
# Let's check the DATA section (0x375000, raw 0x121600, size 0x6600) - it had structured data earlier
# The DATA section at 0x121600 looked like a table of 4-byte values. Let's analyze it.
print()
print('=== DATA section analysis ===')
dat=d[0x121600:0x127C00]
print('DATA len',len(dat))
# look for pointer-like values in DATA
cnt=0
for i in range(0,len(dat)-4,4):
    v=struct.unpack_from('<I',dat,i)[0]
    if 0x400000<=v<0x981000: cnt+=1
print('DATA in-range VA count',cnt)
# print first 0x100 of DATA as u32
for i in range(0,0x100,4):
    print(hex(0x375000+i),hex(struct.unpack_from('<I',dat,i)[0]))
