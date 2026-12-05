import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Enumerate .help section records: look for 4-byte tag followed by 12 zero bytes then data
base=0x1C8600; end=0x1E0000
recs=[]
o=base
while o<end-16:
    tag=d[o:o+4]
    if d[o+4:o+16]==b'\0'*12 and tag!=b'\0'*4:
        recs.append((o,tag))
        o+=16
    else:
        o+=4
print('records found',len(recs))
for o,tag in recs:
    print(hex(o),tag)
