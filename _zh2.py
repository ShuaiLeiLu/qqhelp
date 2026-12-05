import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The version resource strings are at 0x1c9e20 etc (in .help). 
# The "QQ农牧助手" wide string: QQ=51 00 51 00, 农=9c 51, 牧=67 72, 助=a9 52, 手=4b 62
# So 农=0x519C, 牧=0x7267, 助=0x52A9, 手=0x624B
# Now search the WHOLE file for these 4 chars in sequence (wide)
target=bytes([0x51,0x00,0x51,0x00,0x9c,0x51,0x67,0x72,0xa9,0x52,0x4b,0x62])
import re
for m in re.finditer(re.escape(target),d):
    print('QQ农牧助手 at',hex(m.start()))
# Also search for just 农牧 (0x9c51 0x7267)
t2=bytes([0x9c,0x51,0x67,0x72])
for m in re.finditer(re.escape(t2),d):
    print('农牧 at',hex(m.start()))
# And 助手
t3=bytes([0xa9,0x52,0x4b,0x62])
for m in re.finditer(re.escape(t3),d):
    print('助手 at',hex(m.start()))
