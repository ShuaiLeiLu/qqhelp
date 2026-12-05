import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Find all "db XX YY 00 00" wide CJK pairs in .rsrc and .help that are >= 3 chars
# Focus on .rsrc region raw 0x129200..0x1C8600
regions=[('.rsrc',0x129200,0x1C8600),('.help',0x1C8600,0x1E0000),('DATA',0x121600,0x127C00),('.idata',0x127C00,0x129000)]
for name,lo,hi in regions:
    runs=[]
    o=lo
    while o<hi-1:
        # try wide CJK
        lo2,hi2=d[o],d[o+1]
        cp=lo2|(hi2<<8)
        if 0x4e00<=cp<=0x9fff:
            j=o; chars=[]
            while j<hi-1:
                a,b2=d[j],d[j+1]
                c2=a|(b2<<8)
                if (0x4e00<=c2<=0x9fff) or (32<=c2<127) or c2 in (0x3001,0x3002,0xff0c,0xff1a,0xff01,0xff1f,0x2014,0x2026,0x00b7,0xff08,0xff09,0xff5b,0xff5d,0x2018,0x2019,0x201c,0x201d):
                    chars.append(chr(c2)); j+=2
                else: break
            if len(chars)>=3:
                runs.append((o,''.join(chars))); o=j; continue
        o+=2
    print(f'=== {name}: {len(runs)} runs ===')
    seen=set()
    for o,s in runs:
        if s in seen: continue
        seen.add(s)
        print(hex(o),repr(s[:80]))
        if len(seen)>60: break
