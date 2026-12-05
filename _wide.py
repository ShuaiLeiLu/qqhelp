import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Find all wide (utf-16le) strings of length>=2 anywhere, decode and show unique
runs=[]
i=0;n=len(d)
while i<n-1:
    # gather wide chars that are printable ascii or CJK
    j=i; chars=[]
    while j<n-1:
        lo,hi=d[j],d[j+1]
        cp=lo|(hi<<8)
        if (32<=cp<127) or (0x4e00<=cp<=0x9fff) or cp in (0x3001,0x3002,0xff0c,0xff1a,0xff01,0xff1f,0x2014,0x2026,0x00b7,0xff08,0xff09):
            chars.append(chr(cp)); j+=2
        else: break
    if len(chars)>=2 and any(0x4e00<=ord(c)<=0x9fff or (32<=ord(c)<127) for c in chars):
        runs.append((i,''.join(chars)))
        i=j; continue
    i+=2
print('wide runs',len(runs))
# filter: runs containing at least one CJK
cjk=[(o,s) for o,s in runs if any(0x4e00<=ord(c)<=0x9fff for c in s)]
print('cjk runs',len(cjk))
seen=set()
for o,s in cjk:
    if s in seen: continue
    seen.add(s)
    print(hex(o),repr(s[:70]))
    if len(seen)>120: break
