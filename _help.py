import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The .help section looks like it contains a table of 0x200-byte records (3L6t at 0x56e380, 0x57c19c etc). 
# Let's inspect structure around 0x56e380 raw 0x1ce980
for base in (0x1ce980, 0x1ce900):
    print('=== raw',hex(base))
    for off in range(base,base+0x220,16):
        print(hex(off), d[off:off+16].hex(' '))
