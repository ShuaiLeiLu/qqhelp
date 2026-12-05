import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
print('=== TLS dir (0x568f3c) ===')
# find raw for va 0x568f3c : .help raw 0x1C8600 + (0x568f3c-0x568000)=0xF3C => 0x1C953C
to=0x1C8600+0xF3C
print('tls raw',hex(to))
print(struct.unpack_from('<6I',d,to))
print('=== .rdata 0x393000 raw 0x129000 ===')
for i in range(0,0x200,4):
    v=struct.unpack_from('<I',d,0x129000+i)[0]
    print(hex(0x393000+i), hex(v))
