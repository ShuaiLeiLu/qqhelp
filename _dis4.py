import struct
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
REGS=['eax','ecx','edx','ebx','esp','ebp','esi','edi']
def disasm_at(raw, va0, count=200):
    ip=va0; o=raw; out=[]
    for _ in range(count):
        start=o; s=''
        b=d[o]; o+=1
        # prefixes
        while b in (0x66,0x67,0xF2,0xF3):
            if b==0x66: o+=1; b=d[o]
            elif b==0x67: o+=1; b=d[o]
            elif b==0xF2: o+=1; b=d[o]
            elif b==0xF3: o+=1; b=d[o]
        def r(n): return REGS[n]
        def modrm():\n            nonlocal o\n            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            base=None; idx=None; disp=0
            if mod==3: return mod,reg,rm,base,idx,disp
            if rm==4:
                sib=d[o]; o+=1; sc=sib>>6; iv=(sib>>3)&7; bv=sib&7
                idx=None if iv==4 else iv; base=bv
                if bv==5 and mod==0: disp=struct.unpack_from('<i',d,o)[0]; o+=4; base=None
                elif mod==1: disp=struct.unpack_from('<b',d,o)[0]; o+=1
                elif mod==2: disp=struct.unpack_from('<i',d,o)[0]; o+=4
            else:
                base=rm
                if rm==5 and mod==0: disp=struct.unpack_from('<i',d,o)[0]; o+=4; base=None
                elif mod==1: disp=struct.unpack_from('<b',d,o)[0]; o+=1
                elif mod==2: disp=struct.unpack_from('<i',d,o)[0]; o+=4
            return mod,reg,rm,base,idx,disp
        def mem(mod,base,idx,disp):
            if base is None and idx is None: return '[%s]'%(hex(disp) if disp else '0')
            ps=[]
            if base is not None: ps.append(r(base))
            if idx is not None: ps.append(r(idx))
            if disp: ps.append(('%+d'%disp) if disp>0 else hex(disp))
            return '['+'+'.join(ps)+']'
        if b==0x90: s='nop'
        elif b==0x60: s='pushad'
        elif b==0x61: s='popad'
        elif b==0x9C: s='pushfd'
        elif b==0x9D: s='popfd'
        elif 0x50<=b<=0x57: s='push '+r(b-0x50)
        elif 0x58<=b<=0x5F: s='pop '+r(b-0x58)
        elif b in (0x04,0x0C,0x14,0x1C,0x24,0x2C,0x34,0x3C):
            i=d[o]; o+=1; s={0x04:'add al',0x0C:'or al',0x14:'adc al',0x1C:'sbb al',0x24:'and al',0x2C:'sub al',0x34:'xor al',0x3C:'cmp al'}[b]+',0x%02X'%i
        elif b in (0x05,0x0D,0x15,0x1D,0x25,0x2D,0x35,0x3D):
            i=struct.unpack_from('<I',d,o)[0]; o+=4; s={0x05:'add eax',0x0D:'or eax',0x15:'adc eax',0x1D:'sbb eax',0x25:'and eax',0x2D:'sub eax',0x35:'xor eax',0x3D:'cmp eax'}[b]+',0x%X'%i
        elif b==0xA0: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='mov al,[0x%X]'%a
        elif b==0xA1: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='mov eax,[0x%X]'%a
        elif b==0xA2: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='mov [0x%X],al'%a
        elif b==0xA3: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='mov [0x%X],eax'%a
        elif b==0xA8: i=d[o]; o+=1; s='test al,0x%02X'%i
        elif b==0xA9: i=struct.unpack_from('<I',d,o)[0]; o+=4; s='test eax,0x%X'%i
        elif b==0xC3: s='ret'
        elif b==0xC2: i=struct.unpack_from('<H',d,o)[0]; o+=2; s='ret 0x%X'%i
        elif b==0xE8: rel=struct.unpack_from('<i',d,o)[0]; o+=4; s='call 0x%X'%(o+rel)
        elif b==0xE9: rel=struct.unpack_from('<i',d,o)[0]; o+=4; s='jmp 0x%X'%(o+rel)
        elif b==0xEB: rel=struct.unpack_from('<b',d,o)[0]; o+=1; s='jmp short 0x%X'%(o+rel)
        elif 0x70<=b<=0x7F:
            rel=struct.unpack_from('<b',d,o)[0]; o+=1
            s={0x70:'jo',0x71:'jno',0x72:'jb',0x73:'jae',0x74:'je',0x75:'jne',0x76:'jbe',0x77:'ja',0x78:'js',0x79:'jns',0x7A:'jp',0x7B:'jnp',0x7C:'jl',0x7D:'jge',0x7E:'jle',0x7F:'jg'}[b]+' 0x%X'%(o+rel)
        elif b in (0xE0,0xE1,0xE2):
            rel=struct.unpack_from('<b',d,o)[0]; o+=1; s={0xE0:'loopne',0xE1:'loope',0xE2:'loop'}[b]+' 0x%X'%(o+rel)
        elif b==0xE3:
            rel=struct.unpack_from('<b',d,o)[0]; o+=1; s='jecxz 0x%X'%(o+rel)
        elif b==0xFF:
            m=d[o]; o+=1; reg=(m>>3)&7
            mod,rg,rm,base,idx,disp=modrm()
            if reg==2: s='call '+(r(rm) if mod==3 else mem(mod,base,idx,disp))
            elif reg==4: s='jmp '+(r(rm) if mod==3 else mem(mod,base,idx,disp))
            elif reg==6: s='push '+(r(rm) if mod==3 else mem(mod,base,idx,disp))
            elif reg==0: s='add '+(r(rm) if mod==3 else mem(mod,base,idx,disp))+','+r(rm) if mod==3 else 'add r/m32,r32'
            elif reg==1: s='or r/m32,r32'
            elif reg==3: s='callf'
            elif reg==5: s='push r/m32'
            else: s='ff /%d'%reg
        elif b==0x8B:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            if mod==3: s='mov %s,%s'%(r(reg),r(rm))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='mov %s,%s'%(r(reg),mem(mod,base,idx,disp))
        elif b==0x89:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            if mod==3: s='mov %s,%s'%(r(rm),r(reg))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='mov %s,%s'%(mem(mod,base,idx,disp),r(reg))
        elif b==0x8D:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            if mod==3: s='lea %s,%s'%(r(reg),r(rm))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='lea %s,%s'%(r(reg),mem(mod,base,idx,disp))
        elif b==0x81:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7; i=struct.unpack_from('<I',d,o)[0]; o+=4
            op={0:'add',1:'or',2:'adc',3:'sbb',4:'and',5:'sub',6:'xor',7:'cmp'}[reg]
            if mod==3: s='%s %s,0x%X'%(op,r(rm),i)
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='%s %s,0x%X'%(op,mem(mod,base,idx,disp),i)
        elif b==0x83:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7; i=struct.unpack_from('<b',d,o)[0]; o+=1
            op={0:'add',1:'or',2:'adc',3:'sbb',4:'and',5:'sub',6:'xor',7:'cmp'}[reg]
            if mod==3: s='%s %s,0x%X'%(op,r(rm),i&0xFF)
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='%s %s,0x%X'%(op,mem(mod,base,idx,disp),i&0xFF)
        elif b in (0x39,0x3B):
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            if mod==3: s='cmp %s,%s'%(r(reg),r(rm))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='cmp %s,%s'%(r(reg),mem(mod,base,idx,disp))
        elif b in (0x85,0x84):
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            if mod==3: s='test %s,%s'%(r(reg),r(rm))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='test %s,%s'%(r(reg),mem(mod,base,idx,disp))
        elif b in (0x33,0x21,0x09,0x29,0x0B,0x03,0x11,0x19,0x1B,0x31,0x23,0x2B):
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            op={0x33:'xor',0x21:'and',0x09:'or',0x29:'sub',0x0B:'or',0x03:'add',0x11:'adc',0x19:'sbb',0x1B:'sbb',0x31:'xor',0x23:'and',0x2B:'sub'}[b]
            if mod==3: s='%s %s,%s'%(op,r(reg),r(rm))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='%s %s,%s'%(op,r(reg),mem(mod,base,idx,disp))
        elif b==0xF7:
            m=d[o]; o+=1; reg=(m>>3)&7
            if reg in (2,3,4,5,6,7): s={2:'mul',3:'imul',4:'div',5:'idiv',6:'not',7:'neg'}[reg]+' r/m32'
            else:
                i=struct.unpack_from('<I',d,o)[0]; o+=4; s='test r/m32,0x%X'%i
        elif b==0x69:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7; i=struct.unpack_from('<i',d,o)[0]; o+=4
            if mod==3: s='imul %s,%s,0x%X'%(r(reg),r(rm),i)
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='imul %s,%s,0x%X'%(r(reg),mem(mod,base,idx,disp),i)
        elif b==0x6B:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7; i=struct.unpack_from('<b',d,o)[0]; o+=1
            if mod==3: s='imul %s,%s,0x%X'%(r(reg),r(rm),i)
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='imul %s,%s,0x%X'%(r(reg),mem(mod,base,idx,disp),i)
        elif b==0x6A: i=struct.unpack_from('<b',d,o)[0]; o+=1; s='push 0x%X'%(i&0xFF)
        elif b==0x68: i=struct.unpack_from('<I',d,o)[0]; o+=4; s='push 0x%X'%i
        elif b==0xC1:
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7; i=d[o]; o+=1
            op={0:'rol',1:'ror',2:'rcl',3:'rcr',4:'shl',5:'shr',6:'shl',7:'sar'}[reg]
            if mod==3: s='%s %s,0x%X'%(op,r(rm),i)
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='%s %s,0x%X'%(op,mem(mod,base,idx,disp),i)
        elif b in (0xD1,0xD3):
            m=d[o]; o+=1; reg=(m>>3)&7
            op={0:'rol',1:'ror',2:'rcl',3:'rcr',4:'shl',5:'shr',6:'shl',7:'sar'}[reg]
            if b==0xD1:
                mod,rg,rm,base,idx,disp=modrm(); s='%s %s'%(op,mem(mod,base,idx,disp) if (m>>6)!=3 else r(m&7))
            else: s='%s r/m32,cl'%op
        elif b in (0xD0,0xD2):
            m=d[o]; o+=1; reg=(m>>3)&7
            op={0:'rol',1:'ror',2:'rcl',3:'rcr',4:'shl',5:'shr',6:'shl',7:'sar'}[reg]
            s='%s r/m32,cl'%op
        elif b==0x0F:
            b2=d[o]; o+=1
            if b2 in (0x85,0x84):
                rel=struct.unpack_from('<i',d,o)[0]; o+=4; s=('jne' if b2==0x85 else 'je')+' 0x%X'%(o+rel)
            elif b2==0xB6 or b2==0xB7 or b2==0xBF:
                m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
                if mod==3: s='movzx %s,%s'%(r(reg),r(rm))
                else:
                    mod,rg,rm,base,idx,disp=modrm(); s='movzx %s,%s'%(r(reg),mem(mod,base,idx,disp))
            elif b2==0xBA:
                m=d[o]; o+=1; reg=(m>>3)&7; i=struct.unpack_from('<I',d,o)[0]; o+=4
                s={2:'shl',3:'shr',4:'shl',5:'shr',6:'shl',7:'shr'}.get(reg,'bt')+' r/m32,0x%X'%i
            elif b2==0xAB: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='mov [0x%X],eax'%a
            elif b2==0xAF: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='mov eax,[0x%X]'%a
            elif b2==0xA3: a=struct.unpack_from('<I',d,o)[0]; o+=4; s='push [0x%X]'%a
            else: s='0f %02X ?'%b2
        elif b==0xCC: s='int3'
        elif b in (0x00,0x01,0x02,0x08,0x0A,0x10,0x12,0x18,0x1A,0x20,0x22,0x28,0x2A,0x30,0x32,0x38,0x3A):
            m=d[o]; o+=1; mod=m>>6; reg=(m>>3)&7; rm=m&7
            op={0x00:'add',0x01:'add',0x02:'add',0x08:'or',0x0A:'or',0x10:'adc',0x12:'adc',0x18:'sbb',0x1A:'sbb',0x20:'and',0x22:'and',0x28:'sub',0x2A:'sub',0x30:'xor',0x32:'xor',0x38:'cmp',0x3A:'cmp'}[b]
            if mod==3: s='%s %s,%s'%(op,r(rm),r(reg))
            else:
                mod,rg,rm,base,idx,disp=modrm(); s='%s %s,%s'%(op,mem(mod,base,idx,disp),r(reg))
        else:
            s='db %02X'%b
        out.append((va0+(start-raw), s))
    return out
for ip,s in disasm_at(0x1C8601, 0x568001, 140):
    print(hex(ip),s)

