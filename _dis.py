import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Manual x86 disassembler for the loader entry.
# Entry 0x568001, raw 0x1C8601.
# Let's write a tiny decoder for common instructions to trace the loader.
def disasm_at(raw, count=80):
    ip=0x568001
    o=raw
    out=[]
    for _ in range(count):
        b=d[o]
        if b==0x60: s='pushad'; o+=1
        elif b==0x61: s='popad'; o+=1
        elif b==0x9C: s='pushfd'; o+=1
        elif b==0x9D: s='popfd'; o+=1
        elif b==0xE8:
            rel=struct.unpack_from('<i',d,o+1)[0]; s='call 0x%X'%(ip+5+rel); o+=5
        elif b==0xE9:
            rel=struct.unpack_from('<i',d,o+1)[0]; s='jmp 0x%X'%(ip+5+rel); o+=5
        elif b==0xEB:
            rel=struct.unpack_from('<b',d,o+1)[0]; s='jmp short 0x%X'%(ip+2+rel); o+=2
        elif b==0xC3: s='ret'; o+=1
        elif b==0xC2:
            im=struct.unpack_from('<H',d,o+1)[0]; s='ret 0x%X'%im; o+=3
        elif b==0x50+ (0): s='push eax'; o+=1
        elif b==0x51: s='push ecx'; o+=1
        elif b==0x52: s='push edx'; o+=1
        elif b==0x53: s='push ebx'; o+=1
        elif b==0x55: s='push ebp'; o+=1
        elif b==0x56: s='push esi'; o+=1
        elif b==0x57: s='push edi'; o+=1
        elif b==0x58: s='pop eax'; o+=1
        elif b==0x59: s='pop ecx'; o+=1
        elif b==0x5A: s='pop edx'; o+=1
        elif b==0x5B: s='pop ebx'; o+=1
        elif b==0x5D: s='pop ebp'; o+=1
        elif b==0x5E: s='pop esi'; o+=1
        elif b==0x5F: s='pop edi'; o+=1
        elif b==0xFF and d[o+1]==0x15:
            va=struct.unpack_from('<I',d,o+2)[0]; s='call [0x%X]'%va; o+=6
        elif b==0xFF and d[o+1]==0x25:
            va=struct.unpack_from('<I',d,o+2)[0]; s='jmp [0x%X]'%va; o+=6
        elif b==0x8B:
            modrm=d[o+1]; s='mov r32,r/m32 (modrm 0x%02X)'%modrm; o+=2+((modrm>>3)&7 in (4,)*0)  # rough
            o+=2
            if (modrm & 0xC7)==0x04 or (modrm & 0xC7)==0x05: o+=1
            # skip sib/disp handling roughly
            continue
        elif b==0x89:
            s='mov r/m32,r32'; o+=2
            continue
        elif b==0x8D:
            s='lea r32,[...]'; o+=2; continue
        elif b==0x81:
            s='cmp/add/or/and/sub/xor r/m32,imm32'; o+=6; continue
        elif b==0x83:
            s='r/m32,imm8'; o+=3; continue
        elif b==0x39: s='cmp'; o+=2; continue
        elif b==0x3B: s='cmp'; o+=2; continue
        elif b==0x0F and d[o+1]==0x85: s='jne rel32'; o+=6; continue
        elif b==0x0F and d[o+1]==0x84: s='je rel32'; o+=6; continue
        elif b==0x74: s='je rel8'; o+=2; continue
        elif b==0x75: s='jne rel8'; o+=2; continue
        elif b==0x70: s='jo rel8'; o+=2; continue
        elif b==0x71: s='jno rel8'; o+=2; continue
        elif b==0x72: s='jb rel8'; o+=2; continue
        elif b==0x73: s='jae rel8'; o+=2; continue
        elif b==0x7C: s='jl rel8'; o+=2; continue
        elif b==0x7E: s='jle rel8'; o+=2; continue
        elif b==0x7F: s='jg rel8'; o+=2; continue
        elif b==0x7D: s='jge rel8'; o+=2; continue
        elif b==0xE0: s='loopne rel8'; o+=2; continue
        elif b==0xE1: s='loope rel8'; o+=2; continue
        elif b==0xE2: s='loop rel8'; o+=2; continue
        elif b==0xA1: s='mov eax,[moffs]'; o+=5; continue
        elif b==0xA3: s='mov [moffs],eax'; o+=5; continue
        elif b==0x33: s='xor'; o+=2; continue
        elif b==0x21: s='and'; o+=2; continue
        elif b==0x09: s='or'; o+=2; continue
        elif b==0x29: s='sub'; o+=2; continue
        elif b==0x39: s='cmp'; o+=2; continue
        elif b==0x3B: s='cmp'; o+=2; continue
        elif b==0x85: s='test'; o+=2; continue
        elif b==0x84: s='test'; o+=2; continue
        elif b==0xF7: s='group3 (mul/imul/not/neg/div/idiv/and/or/xor/test)'; o+=2; continue
        elif b==0x69: s='imul r32,r/m32,imm32'; o+=6; continue
        elif b==0x6B: s='imul r32,r/m32,imm8'; o+=3; continue
        elif b==0x6A: s='push imm8'; o+=2; continue
        elif b==0x68: s='push imm32'; o+=5; continue
        elif b==0x66: s='opsize'; o+=1; continue
        elif b==0x90: s='nop'; o+=1; continue
        else:
            s='db 0x%02X ?'%b; o+=1
        out.append((ip,s)); ip+= (o - (raw + (ip-0x568001)))  # not tracked well
        ip = 0x568001 + (o-raw)
    return out
for ip,s in disasm_at(0x1C8601, 60):
    print(hex(ip), s)
