import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Find the wide 'QQ农牧助手' and nearby strings in .rsrc / .help
pat='QQ农牧助手'.encode('utf-16-le')
for m in re.finditer(re.escape(pat),d):
    o=m.start()
    print(hex(o), d[o-8:o+40].hex(' '))
# Also search for the wide '农牧' alone
pat2='农牧'.encode('utf-16-le')
for m in re.finditer(re.escape(pat2),d):
    o=m.start()
    print('nong',hex(o))
# Search for wide strings containing '助手'
pat3='助手'.encode('utf-16-le')
for m in re.finditer(re.escape(pat3),d):
    o=m.start()
    print('zhushou',hex(o), d[o-8:o+24].hex(' '))
