import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# find 'QQ' in wide encoding in CODE region and print wide-decoded context
for m in re.finditer('QQ'.encode('utf-16-le'),d):
    o=m.start()
    lo=(o//2)*2
    seg=d[lo:lo+200]
    t=seg.decode('utf-16-le',errors='replace')
    print(hex(o), repr(t[:90]))
