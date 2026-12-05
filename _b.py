import struct,re,collections
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# byte histogram of whole file, and of regions
def hist(lo,hi):
    c=collections.Counter(d[lo:hi])
    return c
c=hist(0,len(d))
top=c.most_common(20)
print('top bytes:',[(hex(b),n) for b,n in top])
print('distinct',len(c))
# look for repeated 4-byte patterns / pointer-ish values in CODE
seg=d[0x400:0x121600]
cc=collections.Counter()
for i in range(0,len(seg)-4,4):
    v=struct.unpack_from('<I',seg,i)[0]
    cc[v>>24]+=1
print('CODE high-byte dist:',sorted(cc.items()))
