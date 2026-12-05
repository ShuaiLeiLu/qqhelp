import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
pe=struct.unpack_from('<I',d,0x3C)[0]
nsec=struct.unpack_from('<H',d,pe+6)[0]
optsz=struct.unpack_from('<H',d,pe+20)[0]
opt=pe+24
secs=[]
for i in range(nsec):
    o=opt+optsz+i*40
    name=d[o:o+8].rstrip(b'\0').decode('latin1')
    vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8)
    secs.append(dict(name=name,va=va,vs=vs,raw=rp,rs=rs))
# TLS struct: StartAddressOfRawData, EndAddressOfRawData, ImageBaseOfTLS, AddressOfCallBacks, SizeOfZeroFill, Characteristics
to=0x1C953C
start,end,base,cb,zero,ch=struct.unpack_from('<6I',d,to)
print('TLS start',hex(start),'end',hex(end),'base',hex(base),'callbacks',hex(cb),'zerofill',zero,'chars',ch)
# dump callbacks
def v2o(va):
    for s in secs:
        if s['va']<=va<s['va']+s['vs']: return s['raw']+(va-s['va'])
    return -1
co=v2o(cb)
print('callback raw',hex(co))
for i in range(8):
    v=struct.unpack_from('<I',d,co+i*4)[0]
    print(' cb',hex(v))
    if v==0: break
# TLS data region
so=v2o(start)
print('TLS data raw',hex(so),'len',end-start)
print(d[so:so+64].hex(' '))
