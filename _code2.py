import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Try to decode CODE as x86 with a minimal manual disassembler to count C3 rets and find function prologues
code=d[0x400:0x121600]
# count common patterns
import collections
c=collections.Counter()
for i in range(len(code)-1):
    b0=code[i]; b1=code[i+1]
    if b0==0x55 and b1==0x8B: c['push ebp;mov ebp,esp']+=1
    if b0==0x53: c['push ebx']+=1
    if b0==0xC3: c['ret']+=1
    if b0==0xE8: c['call']+=1
    if b0==0xE9: c['jmp']+=1
    if b0==0x8B and b1==0xFF: c['mov edi,[edi]']+=1
print(c)
# The CODE section is 0x374000 bytes = 3.6MB. That's huge for a QQ helper.
# Check if it's actually a packed/compressed section: entropy was 7.99 => high. 
# A Delphi exe with 3.6MB code and high entropy => likely packed or contains embedded data.
# Let's check the .adata section (VA 0x580000, size 0x1000, raw 0x1E0000 size 0) - it's BSS-like (no raw data)
# .adata = "additional data" maybe runtime-generated.
# Look at what's at the very end of CODE (0x121600 is DATA). 
print('last 64 bytes of CODE:', d[0x1215C0:0x121600].hex(' '))
print('first 64 bytes of CODE:', d[0x400:0x440].hex(' '))
# Check for a known Delphi/Win32 signature near the end of CODE
print('bytes around 0x121000:', d[0x121000:0x121100].hex(' '))
