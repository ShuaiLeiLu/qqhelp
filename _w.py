import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# wide CJK strings: sequences of (lo,hi) pairs where hi in 0x4e-0x9f (CJK) plus ascii
out=[]
i=0
n=len(d)
while i < n-3:
    # try to start a wide string of >=2 CJK chars
    lo,hi=d[i],d[i+1]
    if 0x4e<=hi<=0x9f:
        j=i
        chars=[]
        while j < n-1:
            lo2,hi2=d[j],d[j+1]
            cp=lo2|(hi2<<8)
            if (0x4e00<=cp<=0x9fff) or (0x3000<=cp<=0x303f) or (0xff00<=cp<=0xffef) or (32<=cp<127):
                chars.append(chr(cp)); j+=2
            else: break
        if len(chars)>=2:
            out.append((i,''.join(chars)))
            i=j
            continue
    i+=2
print('wide runs',len(out))
seen=set(); n2=0
for off,s in out:
    if s in seen: continue
    seen.add(s); n2+=1
    print(hex(off), s[:100])
    if n2>250: break
