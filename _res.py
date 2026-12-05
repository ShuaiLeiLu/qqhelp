import pefile
pe=pefile.PE(r'C:\workspace\qqhelper\QQHelper_1547.exe')
TYPES={1:'CURSOR',2:'BITMAP',3:'ICON',4:'MENU',5:'DIALOG',6:'FONT',7:'FONTDIR',9:'STRING',10:'RCData',11:'MESSAGEBOX',12:'GROUP_ICON',13:'JUMP_ARPADE',14:'GROUP_CURSOR',16:'VERSION',17:'VARSERCODE',19:'PLUGPLAY',20:'VCD',21:'ANCARD',22:'ANCARD_ID',23:'HTML',24:'MANIFEST',25:'DIRECTORIES'}
def walk(entry,depth,path):
    out=[]
    for e in entry.entries:
        nm = e.name.decode() if e.name else str(e.id)
        t = TYPES.get(e.id if isinstance(e.id,int) else -1, str(e.id))
        if hasattr(e,'directory'):
            out+=walk(e.directory,depth+1,path+'/'+nm)
        else:
            for d in e.struct.Data if hasattr(e,'struct') else []:
                pass
            data=e.struct
            out.append((path+'/'+nm, t, data.OffsetToData, data.Size, data.CodePage, getattr(e,'id',None)))
    return out
res=pe.DIRECTORY_ENTRY_RESOURCE
rows=walk(res,0,'')
print('total leaves',len(rows))
from collections import Counter
c=Counter(t for _,t,_,_,_,_ in rows)
print('by type',c)
# print RCDATA (10) and DIALOG(5) and BITMAP(2)/ICON(3) leaves
for p,t,off,size,cp,rid in rows:
    if t in ('RCData','DIALOG','BITMAP','ICON','MANIFEST','VERSION','FONT','STRING','GROUP_ICON'):
        print(t, 'id=',rid, p, 'off=',hex(off),'size=',size)
