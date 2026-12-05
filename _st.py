import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
def cstr(off):
    try:
        e=d.index(b'\0',off)
    except ValueError:
        return None
    return d[off:e]
ascii_runs=[]
for m in re.finditer(rb'[\x20-\x7E]{4,}\x00',d):
    s=m.group()[:-1]
    if s.count(b' ')==0 and len(s)<6: continue
    ascii_runs.append((m.start(),s.decode('latin1')))
uni_runs=[]
for m in re.finditer(rb'(?:[\x20-\x7E]\x00){4,}\x00\x00',d):
    s=m.group().decode('utf-16-le',errors='ignore')[:-1]
    uni_runs.append((m.start(),s))
print('ascii runs',len(ascii_runs),'uni runs',len(uni_runs))
# wide CJK
cjk=[]
for m in re.finditer(rb'(?:[\x00-\xff][\x4e-\x9f]){2,}(?:\x00\x00)',d):
    pass
print('--- sample ascii (first 60 unique-ish) ---')
seen=set(); n=0
for off,s in ascii_runs:
    k=s[:20]
    if k in seen: continue
    seen.add(k); n+=1
    print(hex(off), s[:120])
    if n>150: break
