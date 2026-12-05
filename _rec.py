import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# .help records: 4-byte tag + 0x00 padding, then 64 records of (r,g,b,a)? Let's check the first record fully
base=0x1ce980
print('tag', d[base:base+4], 'pad', d[base+4:base+16].hex())
rec=d[base+16:base+16+64*4]
print('rec len',len(rec))
for i in range(0,64*4,4):
    r,g,b,a=rec[i],rec[i+1],rec[i+2],rec[i+3]
    print(i//4, r,g,b,a)
