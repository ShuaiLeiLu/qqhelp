import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Extract resource tree manually (pefile gave us offsets). Use manual parser.
import pefile
pe=pefile.PE(p)
data=pe.__data__
def rva2off(rva):
    for s in pe.sections:
        vs=max(s.Misc_VirtualSize,s.SizeOfRawData)
        if s.VirtualAddress<=rva<s.VirtualAddress+vs:
            return s.PointerToRawData+(rva-s.VirtualAddress)
    return -1
TYPES={1:'CURSOR',2:'BITMAP',3:'ICON',4:'MENU',5:'DIALOG',6:'FONT',7:'FONTDIR',9:'STRING',10:'RCData',11:'MESSAGEBOX',12:'GROUP_ICON',13:'JUMP_ARPADE',14:'GROUP_CURSOR',16:'VERSION',17:'VARSERCODE',19:'PLUGPLAY',20:'VCD',21:'ANCARD',22:'ANCARD_ID',23:'HTML',24:'MANIFEST',25:'DIRECTORIES'}
leaves=[]
def walk_dir(rva,path):
    base=rva2off(rva)
    nids=struct.unpack_from('<H',data,base+14)[0]
    for i in range(nids):
        ent=base+16+i*8
        nameid,off2=struct.unpack_from('<II',data,ent)
        isdir=bool(off2 & 0x80000000)
        idx=off2 & 0x7FFFFFFF
        nm = TYPES.get(nameid, str(nameid)) if nameid<0x80000000 else 'name@%x'%nameid
        if isdir:
            walk_dir(idx, path+'/'+nm)
        else:
            do=rva2off(idx)
            if do<0: 
                leaves.append((path+'/'+nm,nameid,-1,0)); continue
            sz=struct.unpack_from('<I',data,do+4)[0]
            cp=struct.unpack_from('<I',data,do+8)[0]
            ico=struct.unpack_from('<I',data,do)[0]
            leaves.append((path+'/'+nm,nameid,do,sz,cp))
walk_dir(pe.OPTIONAL_HEADER.DATA_DIRECTORY[2].VirtualAddress,'')
from collections import Counter
print('leaves',len(leaves))
print(Counter(TYPES.get(t,'?') for _,t,_,_,_ in leaves))
print('=== non-RCData ===')
for pth,t,do,sz,cp in leaves:
    if t!=10:
        print(TYPES.get(t,'?'),'id=',t,pth,'off=',hex(do),'sz=',sz,'cp=',cp)
print('=== RCData first 80 ===')
n=0
for pth,t,do,sz,cp in leaves:
    if t==10:
        print(pth,'off=',hex(do),'sz=',sz,'cp=',cp); n+=1
        if n>80: break
