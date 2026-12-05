import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# find all wide "QQ..." occurrences and dump context decoded
for m in re.finditer('QQ'.encode('utf-16-le'),d):
    o=m.start()
    # expand to a plausible wide string window
    lo=max(0,o-40); hi=min(len(d),o+200)
    seg=d[lo:hi]
    # decode utf-16le from aligned start
    if (lo%2): lo+=1
    seg=d[lo:hi]
    try: t=seg.decode('utf-16-le',errors='replace')
    except Exception: t=''
    print(hex(o), repr(t[:120]))
print('==== ascii Microsoft context ====')
o=0x1c9b77
seg=d[o-200:o+600]
print(seg.decode('latin1'))
