import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
print('=== TLS dir ===')
to=0x1C953C
start,end,base,cb,zero,ch=struct.unpack_from('<6I',d,to)
print('StartRaw=0x%X EndRaw=0x%X TLSBase=0x%X Callbacks=0x%X ZeroFill=%d Chars=%d'%(start,end,base,cb,zero,ch))
print('=== .rdata head ===')
for i in range(0,0x20,4):
    print(hex(0x393000+i), hex(struct.unpack_from('<I',d,0x129000+i)[0]))
print('=== CODE entry disasm (0x568001) ===')
ep=0x568001
eo=0x1C8601
print(d[eo:eo+0x40].hex(' '))
# manual: 60 pushad? Actually entry is 0x568001 = raw 0x1C8601
# bytes at 0x1C8601: e8 03 00 00 00 -> call +? ; then e9 eb 04 -> jmp
# Let's decode with a tiny manual
b=d[eo:eo+0x20]
print(' '.join('%02x'%x for x in b))
