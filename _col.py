import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .help records: find 4-byte tag + 12 zeros
base=0x1C8600; end=0x1E0000
recs=[]
o=base
while o<end-16:
    if d[o+4:o+16]==b'\0'*12:
        tag=d[o:o+4]
        recs.append((o,tag))
        o+=16
    else:
        o+=4
# Filter to records whose tag is a short printable ascii (color names like '3L6t')
color=[(o,t) for o,t in recs if all(32<=c<127 for c in t) and len(t)==4]
print('color-ish records',len(color))
for o,t in color:
    print(hex(o),t, d[o+16:o+24].hex(' '))
