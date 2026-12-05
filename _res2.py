import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Extract resource tree properly
import pefile
pe=pefile.PE(p)
TYPES={1:'CURSOR',2:'BITMAP',3:'ICON',4:'MENU',5:'DIALOG',6:'FONT',7:'FONTDIR',9:'STRING',10:'RCData',11:'MESSAGEBOX',12:'GROUP_ICON',13:'JUMP_ARPADE',14:'GROUP_CURSOR',16:'VERSION',17:'VARSERCODE',19:'PLUGPLAY',20:'VCD',21:'ANCARD',22:'ANCARD_ID',23:'HTML',24:'MANIFEST',25:'DIRECTORIES'}
leaves=[]
def walk(entry,path):
    for e in entry.entries:
        nm = e.name.decode() if e.name else str(e.id)
        if hasattr(e,'directory') and e.directory is not None:
            walk(e.directory,path+'/'+nm)
        else:
            s=e.struct
            leaves.append((path+'/'+nm, e.id if isinstance(e.id,int) else None, s.OffsetToData, s.Size))
walk(pe.DIRECTORY_ENTRY_RESOURCE,'')
from collections import Counter
print('leaves',len(leaves))
c=Counter(TYPES.get(t,'?') for _,t,_,_ in leaves)
print(c)
print('=== non-RCData leaves ===')
for pth,t,off,size in leaves:
    if t!=10:
        print(TYPES.get(t,'?'), 'id=',t, pth, 'off=',hex(off),'size=',size)
print('=== RCData (first 60) ===')
n=0
for pth,t,off,size in leaves:
    if t==10:
        print(pth,'off=',hex(off),'size=',size)
        n+=1
        if n>60: break
