import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# entropy per 64KB block
import math, collections
n=len(d)
for start in range(0,n,65536):
    blk=d[start:start+65536]
    c=collections.Counter(blk)
    ent=-sum((v/len(blk))*math.log2(v/len(blk)) for v in c.values())
    print(f'{hex(start)}..{hex(start+len(blk))} entropy={ent:.3f} zeros={c.get(0,0)}')
