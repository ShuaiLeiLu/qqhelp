import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
for pat in ['农牧助手','QQ农牧','农牧']:
    b=pat.encode('utf-16-le')
    for m in re.finditer(re.escape(b),d):
        o=m.start()
        print(pat, hex(o), d[max(0,o-24):o+60].hex(' '))
print('--- ascii 农牧 (gbk?) ---')
for pat in ['农牧助手']:
    for enc in ['gbk','utf-8','gb2312']:
        try: b=pat.encode(enc)
        except: continue
        for m in re.finditer(re.escape(b),d):
            print(enc, hex(m.start()))
