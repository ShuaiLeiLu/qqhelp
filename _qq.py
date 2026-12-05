import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
for off in [0x1C9D80,0x1C9DD0,0x1C9E10,0x1C9E70,0x1C9EB0,0x1C9EF0,0x1C9F40,0x1C9F80,0x1C9FC0]:
    print(hex(off), d[off:off+96].hex(' '))
print()
# decode as utf16le
for off in range(0x1C9D80,0x1CA100,2):
    pass
seg=d[0x1C9D00:0x1CA200]
print('utf16 guess:')
try:
    print(seg.decode('utf-16-le',errors='replace')[:300])
except Exception as e:
    print(e)
