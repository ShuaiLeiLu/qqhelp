import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
print('version blob raw len check')
# VS_VERSION_INFO at 0x1c9cc0? find
import re
for m in re.finditer('VS_VERSION_INFO'.encode('utf-16-le'),d):
    print('VS_VERSION_INFO at',hex(m.start()))
for m in re.finditer('StringFileInfo'.encode('utf-16-le'),d):
    print('StringFileInfo at',hex(m.start()))
# dump the fixed fileinfo as parsed structure: at 0x1c9d90 there is a 0x34020000 length? Let's find the version struct start
o=0x1c9d88
# The string table starts after fixed info. Print hex from 0x1c9d90
for off in range(0x1c9d80,0x1c9e20,16):
    print(hex(off), d[off:off+16].hex(' '))
