import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
for base in (0x121600, 0x400, 0x1C8600):
    print('=== base',hex(base))
    for off in range(base,base+0x200,16):
        a=d[off:off+16].hex(' ')
        b=d[off:off+16][::-1].hex(' ')
        print(hex(off), a, ' | ', b)
