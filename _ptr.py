import struct,re,collections
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# scan whole file for 4-byte LE values that look like image VAs (0x400000..0x581000)
cand=collections.Counter()
for i in range(0,len(d)-4,4):
    v=struct.unpack_from('<I',d,i)[0]
    if 0x400000<=v<0x581000:
        cand[v]+=1
print('unique in-range VAs:',len(cand))
print('most common:',[(hex(k),v) for k,v in cand.most_common(30)])
# check .idata u32 list
io=0x127C00
inr=[]
for i in range(0,0x1400,4):
    v=struct.unpack_from('<I',d,io+i)[0]
    if 0x400000<=v<0x581000: inr.append((hex(io+i),hex(v)))
print('in-range in .idata:',len(inr))
print(inr[:40])
