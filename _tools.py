import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The .help section at 0x568000 is the "loader" (Delphi/BCB startup). 
# Entry 0x568001: 60 (pushad) e8 03 00 00 00 (call 0x56800A) e9 eb 04 5d 45 ...
# Wait, e9 at 0x568007 with operand eb 04 5d 45 = 0x455D04EB. That's the bug.
# UNLESS the entry is actually 0x568000 and 0x568000 is 0x90 (nop). Then 0x568001=60 pushad...
# Actually maybe this is a "Delphi 7" style entry where the real startup is at a different place.
# Let's check: the classic Delphi entry is: 
#   0x568000: push 0 (or nop)
# Actually the standard Delphi/C++Builder PE entry:
#   e8 00 00 00 00  call next; pop ecx  (PIC-ish)
# Here we have 60 e8 03 00 00 00 = pushad; call +3.
# call +3 from 0x568002 -> 0x56800A. At 0x56800A: 5d 45 55 c3 = pop ebp; inc ebp; push ebp; ret
# That's odd. Let's just disassemble 0x56800A as a function.
# 5d = pop ebp; 45 = inc ebp (or rex? no); 55 = push ebp; c3 = ret
# So 0x56800A pops ebp, increments it, pushes it, rets. That's a "return value in ebp+1" stub? 
# Hmm, more likely my byte alignment is off. Let's check the call target: call rel32=03 00 00 00 = 3. 
# next IP after call = 0x568007. target = 0x568007 + 3 = 0x56800A. Yes.
# At 0x56800A: 5d 45 55 c3. But wait, maybe 0x56800A is 0x5D = pop ebp, then 0x45 = ?, then 0x55 0xC3...
# Actually 0x5D 0x45 0x55 0xC3 doesn't decode cleanly. Let me check if maybe the call goes to 0x56800B or elsewhere.
# Let's just get a proper disassembler. Try installing capstone from a local wheel or use a different approach: 
# write a full x86 decoder. That's heavy. Instead, let's use the fact that REA's ghidra provider exists but needs GHIDRA_INSTALL_DIR.
# Check if there's a bundled ghidra or a way to set it.
import subprocess
for c in ['where.exe java','where.exe ghidra','where.exe analyzeHeadless','where.exe rizin','where.exe r2','where.exe radare2','where.exe objdump','where.exe ndisasm','where.exe windbg','where.exe cdb']:
    r=subprocess.run(c,shell=True,capture_output=True,text=True)
    print(c,'=>',r.stdout.strip() or r.stderr.strip()[:80])
