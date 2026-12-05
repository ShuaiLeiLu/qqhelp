import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .rdata raw 0x129000 size 0x200
print('=== .rdata 0x129000..0x129200 ===')
for i in range(0,0x200,4):
    v=struct.unpack_from('<I',d,0x129000+i)[0]
    print(hex(0x393000+i), hex(v))
