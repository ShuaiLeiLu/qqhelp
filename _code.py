import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# find wide 'QQ' in CODE region (0x400..0x121600)
lo=0x400; hi=0x121600
for m in re.finditer('QQ'.encode('utf-16-le'),d[lo:hi]):
    o=lo+m.start()
    seg=d[o-4:o+120]
    t=seg.decode('utf-16-le',errors='replace')
    print(hex(o), repr(t[:70]))
print('--- count QQ wide total ---', len(re.findall('QQ'.encode('utf-16-le'),d)))
# also check for 'Win32','Delphi','Vcl','Forms','Controls' wide
for pat in ['Delphi','Vcl','Forms','Controls','SysUtils','Classes','Windows','Messages']:
    b=pat.encode('utf-16-le')
    n=len(re.findall(re.escape(b),d))
    print(pat,n)
