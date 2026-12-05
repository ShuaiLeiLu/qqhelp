import struct,re,collections
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Find all ASCII runs and check if any contain typical Delphi/Win32 identifiers or paths
cands=[]
for m in re.finditer(rb'[\x20-\x7E]{4,}\x00',d):
    s=m.group()[:-1].decode('latin1')
    if re.search(r'[a-z]{3}',s) or re.search(r'[A-Z]{3}',s):
        cands.append((m.start(),s))
print('candidates',len(cands))
seen=set()
for off,s in cands:
    k=s[:24]
    if k in seen: continue
    seen.add(k)
    print(hex(off), repr(s[:90]))
    if len(seen)>120: break
