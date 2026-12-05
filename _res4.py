import pefile
pe=pefile.PE(r'C:\workspace\qqhelper\QQHelper_1547.exe')
TYPES={1:'CURSOR',2:'BITMAP',3:'ICON',4:'MENU',5:'DIALOG',6:'FONT',7:'FONTDIR',9:'STRING',10:'RCData',11:'MESSAGEBOX',12:'GROUP_ICON',13:'JUMP_ARPADE',14:'GROUP_CURSOR',16:'VERSION',17:'VARSERCODE',19:'PLUGPLAY',20:'VCD',21:'ANCARD',22:'ANCARD_ID',23:'HTML',24:'MANIFEST',25:'DIRECTORIES'}
leaves=[]
def walk(entry,path):
    for e in entry.entries:
        nm = e.name.decode() if e.name else str(e.id)
        if e.directory is not None:
            walk(e.directory,path+'/'+nm)
        else:
            s=e.struct
            leaves.append((path+'/'+nm, e.id, s.OffsetToData, s.Sizeof if hasattr(s,'Sizeof') else None, s.OffsetToDirectory))
walk(pe.DIRECTORY_ENTRY_RESOURCE,'')
from collections import Counter
print('leaves',len(leaves))
c=Counter(TYPES.get(t,'?') for _,t,_,_,_ in leaves)
print(c)
print('=== sample RCData ===')
n=0
for pth,t,off,sz,od in leaves:
    if t==10:
        print(pth,'off=',hex(off),'sz=',sz); n+=1
        if n>40: break
print('=== non-RCData ===')
for pth,t,off,sz,od in leaves:
    if t!=10:
        print(TYPES.get(t,'?'),'id=',t,pth,'off=',hex(off),'sz=',sz)
