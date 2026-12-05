import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The import tables are in .help. Find the CODE that loads these (the loader stub).
# The loader is at entry 0x568001. Let's disassemble it with a manual x86 decoder.
# First, find references to the import directory (0x568FAC) and the loader strings.
# Search CODE for LEA/push of 0x568FAC, 0x568F5C, 0x568F54
for va in (0x568fac,0x568f5c,0x568f54,0x568f3c):
    tb=struct.pack('<I',va)
    hits=[m.start() for m in re.finditer(re.escape(tb),d)]
    print(hex(va),'hits',[hex(h) for h in hits[:10]])
print()
# Let's find the loader code: it's in .help at the start (0x568001 entry). 
# Disassemble manually from 0x568001.
print('=== entry bytes ===')
o=0x1C8601
print(d[o:o+0x60].hex(' '))
