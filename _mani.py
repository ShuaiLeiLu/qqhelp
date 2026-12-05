import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
for pat in [b'win32', b'Delphi', b'assemblyIdentity', b'trustInfo', b'Common-Controls', b'asInvoker', b'urn:schemas']:
    for m in re.finditer(re.escape(pat),d):
        print(pat, hex(m.start()))
print('--- context around 0x1c9a40 ---')
print(d[0x1c9a20:0x1c9d80].decode('latin1'))
