import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The entry 0x568001 = 60 e8 03 00 00 00 e9 eb 04 ...
# 60 = pushad; e8 03 00 00 00 = call +8 (to 0x56800C? no: entry+5+3 = 0x568009? wait)
# Actually entry is 0x568001. bytes: 60 (pushad) e8 03 00 00 00 (call rel32=3 -> 0x56800A) e9 eb 04 (jmp rel32? e9 = jmp rel32 -> 0x56800B+4=...)
# Hmm this looks like a Delphi/Pascal "startup" stub. Let's just get a real disassembler.
# Install capstone quickly
import subprocess
r=subprocess.run(['pip','install','capstone','--quiet'],capture_output=True,text=True)
print(r.returncode, r.stdout[-500:], r.stderr[-500:])
