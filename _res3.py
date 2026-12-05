import pefile
pe=pefile.PE(r'C:\workspace\qqhelper\QQHelper_1547.exe')
res=pe.DIRECTORY_ENTRY_RESOURCE
# inspect structure of an entry
e=res.entries[0]
print(type(e), dir(e)[:40])
print('id',e.id,'name',e.name)
print('struct',type(e.struct))
print([a for a in dir(e.struct) if not a.startswith('_')])
print(e.struct)
