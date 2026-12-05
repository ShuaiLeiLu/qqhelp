import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# wide CJK strings anywhere
cjk=[]
i=0;n=len(d)
while i<n-1:
    lo,hi=d[i],d[i+1]
    cp=lo|(hi<<8)
    if 0x4e00<=cp<=0x9fff or 0x3000<=cp<=0x303f or 0xff00<=cp<=0xffef:
        j=i; chars=[]
        while j<n-1:
            lo2,hi2=d[j],d[j+1]
            c2=lo2|(hi2<<8)
            if (0x4e00<=c2<=0x9fff) or (0x3000<=c2<=0x303f) or (0xff00<=c2<=0xffef) or (32<=c2<127) or c2 in (0x2018,0x2019,0x201c,0x201d,0x2026,0x00b7):
                chars.append(chr(c2)); j+=2
            else: break
        if len(chars)>=2:
            cjk.append((i,''.join(chars)))
            i=j; continue
    i+=2
print('wide CJK runs',len(cjk))
seen=set(); shown=0
for off,s in cjk:
    key=s[:16]
    if key in seen: continue
    seen.add(key); shown+=1
    print(hex(off), repr(s[:80]))
    if shown>200: break
