import pefile
pe=pefile.PE(r'C:\workspace\qqhelper\QQHelper_1547.exe')
print('== PEFILE ==')
print('entrypoint',hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint))
print('imagebase',hex(pe.OPTIONAL_HEADER.ImageBase))
print('subsystem',pe.OPTIONAL_HEADER.Subsystem)
print('dllchars',hex(pe.OPTIONAL_HEADER.DllCharacteristics))
print('== sections ==')
for s in pe.sections:
    nm=s.Name.rstrip(b'\0').decode()
    print('%-10s VA=%s VS=%s raw=%s RS=%s ch=%s'%(nm,hex(s.VirtualAddress),hex(s.Misc_VirtualSize),hex(s.PointerToRawData),hex(s.SizeOfRawData),hex(s.Characteristics)))
print('== data dirs ==')
for i,dd in enumerate(pe.OPTIONAL_HEADER.DATA_DIRECTORY):
    if dd.VirtualAddress or dd.Size: print(i,hex(dd.VirtualAddress),hex(dd.Size))
print('== imports ==')
for e in pe.DIRECTORY_ENTRY_IMPORT:
    names=[imp.name.decode() if imp.name else imp.ordinal for imp in e.imports]
    print(e.dll.decode(), names)
print('== exports ==')
try:
    for e in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        print(e.name, e.ordinal, hex(e.address))
except Exception as ex: print('no exports',ex)
print('== resources ==')
try:
    for r in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        print('res type',r.id, r.name)
except Exception as ex: print('no res',ex)
print('== TLS ==')
try:
    t=pe.DIRECTORY_ENTRY_TLS
    print('TLS', t.struct.StartAddressOfRawData, t.struct.EndAddressOfRawData)
except Exception as ex: print('no tls',ex)
print('== version info ==')
try:
    fs=pe.FILEINFO
    for f in fs:
        print(f)
except Exception as ex: print('no fi',ex)
