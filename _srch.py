import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# 1) version resource / RT_* strings anywhere
for pat in [rb'VersionInfo', rb'StringFileInfo', rb'CompanyName', rb'FileDescription', rb'OriginalFilename', rb'ProductName', rb'FileVersion', rb'LegalCopyright', rb'VarFileInfo', rb'VS_VERSION_INFO', rb'#\d+', rb'Microsoft', rb'QQ', rb'\.dll', rb'\.ini', rb'\.txt', rb'http', rb'\\x00']:
    ms=list(re.finditer(pat,d))
    print(pat, len(ms), [hex(m.start()) for m in ms[:6]])
print('---')
# 2) search for UTF-16 "QQ" or common words
for pat in ['QQ','版本','登录','帮助','设置','文件','编辑','查看','窗口','工具']:
    b=pat.encode('utf-16-le')
    idxs=[m.start() for m in re.finditer(re.escape(b),d)]
    print(pat, len(idxs), [hex(i) for i in idxs[:8]])
