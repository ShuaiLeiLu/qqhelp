import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The entry disassembly was misaligned. Let's re-read entry bytes carefully.
o=0x1C8601
print('entry raw',hex(o))
print(d[o:o+32].hex(' '))
# 60 e8 03 00 00 00 e9 eb 04 ...
# 60 pushad
# e8 03 00 00 00 call rel32=+3 -> next=0x56800C, target=0x56800F? No: call computes 0x56800C + 3 = 0x56800F
# Wait: e8 at 0x568002, length 5, next IP = 0x568007, rel32=3 => target 0x56800A
# then e9 at 0x568007, jmp rel32? e9 eb 04 5d 45 => rel32 = 0x455DEB?? That's huge. 
# Actually e9 = jmp rel32 (4 bytes). bytes after e9: eb 04 5d 45 = 0x455D04EB. target = 0x56800C + 0x455D04EB = way out.
# So this is NOT standard. It's likely the "Delphi" startup where entry is 0x568001 but the real code starts elsewhere.
# Hmm, wait: maybe entry is actually at 0x568000 (the 0x568000 byte is 0x90 nop? no, at 0x1C8600 we saw 90 60 e8...)
# Let's check 0x568000 raw 0x1C8600:
print('0x568000 raw', d[0x1C8600:0x1C8620].hex(' '))
# 90 60 e8 03 00 00 00 e9 eb 04 5d 45 55 c3 ...
# 90 nop; 60 pushad; e8 03 00 00 00 call +3; e9 eb 04 5d 45 jmp...
# The e9 eb 04 5d 45: e9 = jmp rel32, operand = eb 04 5d 45 = 0x455D04EB. 
# Hmm that doesn't make sense either. Unless e9 here is "jmp rel8"? No, e9 is rel32.
# Actually maybe the entry point 0x568001 points into the MIDDLE: 0x568000=90(nop), 0x568001=60(pushad)...
# So entry = 0x568001 = pushad; then e8 03 00 00 00 = call to (0x568007+3)=0x56800A; 
# at 0x56800A: e9 eb 04 5d 45? Let's see bytes from 0x1C860A:
for k in range(0x1C8600,0x1C8640):
    pass
print('bytes 0x1C8600..0x1C8640:', d[0x1C8600:0x1C8640].hex(' '))
# index: 0x1C8600=90,01=60,02=e8,03=03,04=00,05=00,06=00,07=e9,08=eb,09=04,0a=5d,0b=45,0c=55,0d=c3,0e=e8,0f=01,10=00,11=00,12=00,13=eb,14=5d,15=bb,16=ed,17=ff,18=ff,19=ff,1a=03,1b=dd,1c=81,1d=eb,1e=00,1f=80
# So: 0x568000 nop; 0x568001 pushad; 0x568002 call 0x56800A; 0x568007 jmp 0x455D04EB?? 
# Wait e9 at 0x568007, operand bytes 08..0B = eb 04 5d 45 = 0x455D04EB -> jmp 0x56800C+0x455D04EB = 0x45B384F7. Out of range!
# Unless... the entry is a "call" to a location and the jmp is data. This looks like the classic Delphi/BCB "GetExeList" or a packed stub.
# Let's instead check: is 0x56800A a valid code address? 0x56800A raw 0x1C860A = 5d 45 55 c3 e8 01 00 00 00 eb 5d
# 5d=pop ebp; 45=inc ebp; 55=push ebp; c3=ret; e8 01 00 00 00 = call +1; eb 5d = jmp short +0x5D
# So 0x56800A is code! The call at 0x568002 -> 0x56800A. And the jmp at 0x568007 -> 0x45B384F7 is bogus because e9 here might be misparsed.
# Actually wait: maybe the entry is 0x568001 and the first instruction is pushad, then call 0x56800A (which is a function), then when it returns, jmp 0x45B384F7?? 
# Hmm. Let's look at what's at 0x56800A more carefully and what 0x45B384F7 could be.
# 0x45B384F7 is not in the image (max 0x981000). So the jmp target is wrong => my parse of e9 is wrong.
# Let's check: maybe e9 is "jmp rel32" but the operand is little-endian eb 04 5d 45 -> 0x455D04EB. 
# OR maybe the byte at 0x568007 is not e9. Let me recount.
print()
print('recount:')
for i,byte in enumerate(d[0x1C8600:0x1C8620]):
    print(hex(0x568000+i), '%02X'%byte)
