import pefile,struct
pe=pefile.PE(r'C:\workspace\qqhelper\QQHelper_1547.exe')
TYPES={1:'CURSOR',2:'BITMAP',3:'ICON',4:'MENU',5:'DIALOG',6:'FONT',7:'FONTDIR',9:'STRING',10:'RCData',11:'MESSAGEBOX',12:'GROUP_ICON',13:'JUMP_ARPADE',14:'GROUP_CURSOR',16:'VERSION',17:'VARSERCODE',19:'PLUGPLAY',20:'VCD',21:'ANCARD',22:'ANCARD_ID',23:'HTML',24:'MANIFEST',25:'DIRECTORIES'}
# manual parse of resource tree from raw
data=pe.__data__
# find resource dir rva
dd=pe.OPTIONAL_HEADER.DATA_DIRECTORY[2]
res_off=dd.VirtualAddress
def rva2off(rva):
    for s in pe.sections:
        if s.VirtualAddress<=rva<s.VirtualAddress+max(s.Misc_VirtualSize,s.SizeOfRawData):
            return s.PointerToRawData+(rva-s.VirtualAddress)
    return -1
leaves=[]
def walk_dir(off,path):
    base=rva2off(off)
    chars=struct.unpack_from('<H',data,base+12)[0]
    nids=struct.unpack_from('<H',data,base+14)[0]
    for i in range(nids):
        ent=base+16+i*8
        nameid,off2=struct.unpack_from('<II',data,ent)
        isdir=off2 & 0x80000000
        idx=off2 & 0x7FFFFFFF
        nm = TYPES.get(nameid,str(nameid)) if nameid<0x80000000 else 'name@%x'%nameid
        if isdir:
            walk_dir(idx,path+'/'+nm)
        else:
            d=rva2off(idx)
            sz=struct.unpack_from('<I',data,d+4)[0]
            cp=struct.unpack_from('<I',data,d+8)[0]
            ico=struct.unpack_from('<I',data,d)[0]
            leaves.append((path+'/'+nm,nameid,d,sz,cp,ico))
walk_dir(res_off,'')
from collections import Counter
print('leaves',len(leaves))
print(Counter(TYPES.get(t,'?') for _,t,_,_,_,_ in leaves))
for pth,t,d,sz,cp,ico in leaves:
    if t!=10:
        print(TYPES.get(t,'?'),'id=',t,pth,'off=',hex(d),'sz=',sz,'codepage=',cp,'ico=',hex(ico))
print('=== RCData sample ===')
n=0
for pth,t,d,sz,cp,ico in leaves:
    if t==10:
        print(pth,'off=',hex(d),'sz=',sz); n+=1
        if n>50: break
