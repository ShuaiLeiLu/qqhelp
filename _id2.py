import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
io=0x127C00
# entry stride 0x14? check
for s in (0x14,0x10,0x18):
    e=d[io+s:io+2*s]
    print('stride',hex(s),e.hex(' '))
print()
# The .idata region raw 0x127C00 size 0x1400 -> 0x1400/0x14 = 256 entries
# Maybe entries are 20 bytes but fields differ. Let's print first 5 as 5x u32
for i in range(5):
    print(i, [hex(struct.unpack_from('<I',d,io+i*20+j*4)[0]) for j in range(5)])
print()
# check if there's a sentinel all-zero entry
z=0
for i in range(0,0x1400,4):
    if struct.unpack_from('<I',d,io+i)[0]==0: z+=1
print('zero u32 in idata',z)
# find first all-zero 20-byte entry
for i in range(0,0x1400-20,4):
    if d[io+i:io+i+20]==b'\0'*20:
        print('first zero entry at',hex(io+i), i//20)
        break
