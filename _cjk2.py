import struct,re,collections
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# find runs of >=3 CJK wide chars (utf-16le)
runs=[]
i=0;n=len(d)
while i<n-1:
    lo,hi=d[i],d[i+1]
    cp=lo|(hi<<8)
    if 0x4e00<=cp<=0x9fff:
        j=i; chars=[]
        while j<n-1:
            lo2,hi2=d[j],d[j+1]
            c2=lo2|(hi2<<8)
            if 0x4e00<=c2<=0x9fff or (32<=c2<127) or c2 in (0x3001,0x3002,0xff0c,0xff1a,0xff08,0xff09,0x2014,0x2026):
                chars.append(chr(c2)); j+=2
            else: break
        if len(chars)>=3:
            runs.append((i,''.join(chars))); i=j; continue
    i+=2
print('runs>=3 CJK',len(runs))
c=collections.Counter(s for _,s in runs)
for s,n2 in c.most_common(60):
    print(n2, repr(s[:60]))
print('--- unique ---')
seen=set()
for off,s in runs:
    if s in seen: continue
    seen.add(s)
    print(hex(off), repr(s[:70]))
    if len(seen)>80: break
