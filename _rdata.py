import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# TLS raw: start VA 0x792000 end 0x792014 (20 bytes), callbacks 0x793010
# find raw offsets: search .rdata region raw 0x129000..0x129200
for raw in range(0x129000,0x129200,4):
    print(hex(raw), hex(struct.unpack_from('<I',d,raw)[0]))
