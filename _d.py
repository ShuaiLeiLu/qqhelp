import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# DATA section raw 0x121600 size 0x6600 ; BSS raw 0x127c00 size 0
print('=== DATA first 0x400 bytes ===')
for off in range(0x121600,0x121600+0x400,16):
    print(hex(off), d[off:off+16].hex(' '))
