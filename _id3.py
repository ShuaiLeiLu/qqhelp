import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
io=0x127C00
# print entries 230..250 as u32x5 to see terminator
for i in range(225,256):
    o=io+i*20
    vals=[struct.unpack_from('<I',d,o+j*4)[0] for j in range(5)]
    print(i, hex(o), [hex(v) for v in vals])
