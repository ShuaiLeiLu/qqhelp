import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The import table only has 22 functions -> that's the "loader" stub import (kernel32 GetProcAddress etc).
# This is a Delphi app: the real imports are resolved at runtime via GetProcAddress.
# Let's find the Delphi PE header signature: look for the classic Delphi RTL strings in .data or .rsrc
# Search for 'Borland','Delphi','Program Manager','TForm','TButton' etc in all encodings
for pat in [b'Borland',b'Delphi',b'TForm',b'TButton',b'TControl',b'Windows',b'SysUtils',b'Classes',b'Graphics',b'Messages',b'Controls',b'Forms',b'StdCtrls',b'ExtCtrls',b'ComCtrls',b'TabSheet',b'PageControl',b'TListView',b'TTreeView',b'TStatusBar',b'TMainMenu',b'TToolBar',b'TImageList',b'TTimer',b'TSocket',b'THttpClient',b'TXmlDoc',b'TRegString',b'TIniFile',b'TRegistry']:
    for enc in ('utf-8','utf-16-le','gbk'):
        try: b=pat.decode('latin1').encode(enc)
        except: continue
        idxs=[m.start() for m in re.finditer(re.escape(b),d)]
        if idxs:
            print(pat,enc,[hex(i) for i in idxs[:5]])
