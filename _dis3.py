import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Write a compact x86 (32-bit) disassembler sufficient for Delphi/BCB code.
REGS=['eax','ecx','edx','ebx','esp','ebp','esi','edi']
def rm(modrm,mod,reg):
    # returns (base_or_idx, disp_size, has_sib, sib)
    pass
class D:
    def __init__(self,data,base):
        self.d=data; self.ip=0; self.base=base
    def u8(self):
        v=self.d[self.ip]; self.ip+=1; return v
    def u16(self):
        v=struct.unpack_from('<H',self.d,self.ip)[0]; self.ip+=2; return v
    def u32(self):
        v=struct.unpack_from('<I',self.d,self.ip)[0]; self.ip+=4; return v
    def i32(self):
        v=struct.unpack_from('<i',self.d,self.ip)[0]; self.ip+=4; return v
    def i8(self):
        v=struct.unpack_from('<b',self.d,self.ip)[0]; self.ip+=1; return v
    def modrm(self):
        m=self.u8(); mod=m>>6; reg=(m>>3)&7; rm=m&7; sib=0; disp=0; dsz=0; base=None; idx=None
        if mod==3:
            return mod,reg,rm,None,None,0
        if rm==4:
            sib=self.u8(); scale=sib>>6; idxv=(sib>>3)&7; basev=sib&7
            idx = None if idxv==4 else idxv
            base = basev
            if basev==5 and mod==0:
                disp=self.i32(); dsz=4; base=None
            elif mod==1:
                disp=self.i8(); dsz=1
            elif mod==2:
                disp=self.i32(); dsz=4
        else:
            base=rm
            if base==5 and mod==0:
                disp=self.i32(); dsz=4; base=None
            elif mod==1:
                disp=self.i8(); dsz=1
            elif mod==2:
                disp=self.i32(); dsz=4
        return mod,reg,rm,base,idx,disp
    def disasm(self,count=200):
        out=[]
        for _ in range(count):
            start=self.ip
            b=self.u8()
            ip=start
            # prefixes
            opsize=False; addrsize=False; rep=''
            while b in (0x66,0x67,0xF2,0xF3,0x2E,0x36,0x3E,0x26,0x64,0x65):
                if b==0x66: opsize=True
                elif b==0x67: addrsize=True
                elif b in (0xF2,0xF3): rep={0xF2:'repne ',0xF3:'rep '}[b]
                b=self.u8()
            s=''
            def reg(n): return REGS[n]
            def memref(mod,reg,base,idx,disp):
                if base is None and idx is None:
                    return '[%s]'%(hex(disp) if disp else '0')
                parts=[]
                if base is not None: parts.append(reg(base))
                if idx is not None: parts.append('e'+reg(idx) if idx<4 else reg(idx))
                if disp: parts.append(('%+d'%disp) if disp>0 else hex(disp))
                return '['+'+'.join(parts)+']'
            if b==0x90: s='nop'
            elif b==0x60: s='pushad'
            elif b==0x61: s='popad'
            elif b==0x9C: s='pushfd'
            elif b==0x9D: s='popfd'
            elif 0x50<=b<=0x57: s='push '+reg(b-0x50)
            elif 0x58<=b<=0x5F: s='pop '+reg(b-0x58)
            elif b==0x04 or b==0x0C or b==0x14 or b==0x1C or b==0x24 or b==0x2C or b==0x34 or b==0x3C:
                imm=self.u8(); s={0x04:'add al',0x0C:'or al',0x14:'adc al',0x1C:'sbb al',0x24:'and al',0x2C:'sub al',0x34:'xor al',0x3C:'cmp al'}[b]+' ,0x%02X'%imm
            elif b==0x05 or b==0x0D or b==0x15 or b==0x1D or b==0x25 or b==0x2D or b==0x35 or b==0x3D:
                imm=self.u32(); s={0x05:'add eax',0x0D:'or eax',0x15:'adc eax',0x1D:'sbb eax',0x25:'and eax',0x2D:'sub eax',0x35:'xor eax',0x3D:'cmp eax'}[b]+',0x%X'%imm
            elif b==0xA0: 
                a=self.u32(); s='mov al,[0x%X]'%a
            elif b==0xA1:
                a=self.u32(); s='mov eax,[0x%X]'%a
            elif b==0xA2:
                a=self.u32(); s='mov [0x%X],al'%a
            elif b==0xA3:
                a=self.u32(); s='mov [0x%X],eax'%a
            elif b==0xA8:
                imm=self.u8(); s='test al,0x%02X'%imm
            elif b==0xA9:
                imm=self.u32(); s='test eax,0x%X'%imm
            elif b==0xC3: s='ret'
            elif b==0xC2:
                imm=self.u16(); s='ret 0x%X'%imm
            elif b==0xE8:
                rel=self.i32(); s='call 0x%X'%(self.ip+rel)
            elif b==0xE9:
                rel=self.i32(); s='jmp 0x%X'%(self.ip+rel)
            elif b==0xEB:
                rel=self.i8(); s='jmp short 0x%X'%(self.ip+rel)
            elif 0x70<=b<=0x7F:
                rel=self.i8(); s={0x70:'jo',0x71:'jno',0x72:'jb',0x73:'jae',0x74:'je',0x75:'jne',0x76:'jbe',0x77:'ja',0x78:'js',0x79:'jns',0x7A:'jp',0x7B:'jnp',0x7C:'jl',0x7D:'jge',0x7E:'jle',0x7F:'jg'}[b]+' 0x%X'%(self.ip+rel)
            elif b==0xE0 or b==0xE1 or b==0xE2:
                rel=self.i8(); s={0xE0:'loopne',0xE1:'loope',0xE2:'loop'}[b]+' 0x%X'%(self.ip+rel)
            elif b==0xE3:
                rel=self.i8(); s='jrcxz 0x%X'%(self.ip+rel)
            elif b==0xFF:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                if reg==2: # call
                    mod2,_,_,base,idx,disp=self.modrm(); s='call '+ (memref(mod,reg,base,idx,disp) if mod!=3 else reg(rm))
                elif reg==4: # jmp
                    mod2,_,_,base,idx,disp=self.modrm(); s='jmp '+ (memref(mod,reg,base,idx,disp) if mod!=3 else reg(rm))
                elif reg==6: # push
                    mod2,_,_,base,idx,disp=self.modrm(); s='push '+ (memref(mod,reg,base,idx,disp) if mod!=3 else reg(rm))
                elif reg==0: # add
                    mod2,_,_,base,idx,disp=self.modrm(); s='add '+ (memref(mod,reg,base,idx,disp) if mod!=3 else reg(rm))+',%s'%(reg(rm) if mod==3 else '')
                    s='add r/m32, r32'
                elif reg==1: # or
                    s='or r/m32,r32'
                elif reg==3:
                    s='call/far?'
                elif reg==5: # push
                    s='push r/m32'
                else:
                    s='ff /%d'%reg
            elif b==0x8B:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                if mod==3: s='mov %s,%s'%(reg(reg),reg(rm))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='mov %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
            elif b==0x89:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                if mod==3: s='mov %s,%s'%(reg(rm),reg(reg))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='mov %s,%s'%(memref(mod2,reg,base,idx,disp),reg(reg))
            elif b==0x8D:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                if mod==3: s='lea %s,%s'%(reg(reg),reg(rm))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='lea %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
            elif b==0x81:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                imm=self.u32()
                op={0:'add',1:'or',2:'adc',3:'sbb',4:'and',5:'sub',6:'xor',7:'cmp'}[reg]
                if mod==3: s='%s %s,0x%X'%(op,reg(rm),imm)
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s,0x%X'%(op,memref(mod2,reg,base,idx,disp),imm)
            elif b==0x83:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                imm=self.i8()
                op={0:'add',1:'or',2:'adc',3:'sbb',4:'and',5:'sub',6:'xor',7:'cmp'}[reg]
                if mod==3: s='%s %s,0x%X'%(op,reg(rm),imm&0xFF)
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s,0x%X'%(op,memref(mod2,reg,base,idx,disp),imm&0xFF)
            elif b in (0x39,0x3B):
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                op='cmp'
                if mod==3: s='%s %s,%s'%(op,reg(reg),reg(rm))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s,%s'%(op,reg(reg),memref(mod2,reg,base,idx,disp))
            elif b in (0x85,0x84):
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                if mod==3: s='test %s,%s'%(reg(reg),reg(rm))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='test %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
            elif b==0x33 or b==0x21 or b==0x09 or b==0x29 or b==0x0B or b==0x03 or b==0x11 or b==0x19 or b==0x1B or b==0x31 or b==0x23 or b==0x2B or b==0x39:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                op={0x33:'xor',0x21:'and',0x09:'or',0x29:'sub',0x0B:'or',0x03:'add',0x11:'adc',0x19:'sbb',0x1B:'sbb',0x31:'xor',0x23:'and',0x2B:'sub'}[b]
                if mod==3: s='%s %s,%s'%(op,reg(reg),reg(rm))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s,%s'%(op,reg(reg),memref(mod2,reg,base,idx,disp))
            elif b==0xF7:
                m=self.u8(); reg=(m>>3)&7
                if reg==0: s='test r/m32,r32'
                elif reg==2: s='mul r/m32'
                elif reg==3: s='imul r/m32'
                elif reg==4: s='div r/m32'
                elif reg==5: s='idiv r/m32'
                elif reg==6: s='not r/m32'
                elif reg==7: s='neg r/m32'
                else:
                    imm=self.u32()
                    op={0:'add',1:'or',2:'adc',3:'sbb',4:'and',5:'sub',6:'xor',7:'cmp'}[reg&7] if False else ''
                    # reg==0 with imm? no. F7 /0 = test r/m,imm
                    s='test r/m32,0x%X'%imm
            elif b==0x69:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                imm=self.i32()
                if mod==3: s='imul %s,%s,0x%X'%(reg(reg),reg(rm),imm)
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='imul %s,%s,0x%X'%(reg(reg),memref(mod2,reg,base,idx,disp),imm)
            elif b==0x6B:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                imm=self.i8()
                if mod==3: s='imul %s,%s,0x%X'%(reg(reg),reg(rm),imm)
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='imul %s,%s,0x%X'%(reg(reg),memref(mod2,reg,base,idx,disp),imm)
            elif b==0x6A:
                imm=self.i8(); s='push 0x%X'%(imm&0xFF)
            elif b==0x68:
                imm=self.i32(); s='push 0x%X'%imm
            elif b==0x64 or b==0x65:
                s='fs/gs'
            elif b==0xC1:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                imm=self.i8()
                op={0:'rol',1:'ror',2:'rcl',3:'rcr',4:'shl',5:'shr',6:'shl',7:'sar'}[reg]
                if mod==3: s='%s %s,0x%X'%(op,reg(rm),imm)
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s,0x%X'%(op,memref(mod2,reg,base,idx,disp),imm)
            elif b==0xD1 or b==0xD3:
                m=self.u8(); reg=(m>>3)&7
                op={0:'rol',1:'ror',2:'rcl',3:'rcr',4:'shl',5:'shr',6:'shl',7:'sar'}[reg]
                if b==0xD1:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s'%(op,memref(mod2,reg,base,idx,disp) if (m>>6)!=3 else reg(m&7))
                else:
                    s='%s r/m32,cl'%op
            elif b==0xD0 or b==0xD2:
                m=self.u8(); reg=(m>>3)&7
                op={0:'rol',1:'ror',2:'rcl',3:'rcr',4:'shl',5:'shr',6:'shl',7:'sar'}[reg]
                s='%s r/m32,cl'%op
            elif b==0xF6 or b==0xFE or b==0xFF and False:
                pass
            elif b==0x0F:
                b2=self.u8()
                if b2==0x85:
                    rel=self.i32(); s='jne 0x%X'%self.ip
                elif b2==0x84:
                    rel=self.i32(); s='je 0x%X'%self.ip
                elif b2==0x8C:
                    m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='mov %s,%s'%(memref(mod2,reg,base,idx,disp),reg(reg))
                elif b2==0x8D:
                    m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='lea %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
                elif b2==0xB6:
                    m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                    if mod==3: s='movzx %s,%s'%(reg(reg),reg(rm))
                    else:
                        mod2,_,_,base,idx,disp=self.modrm()
                        s='movzx %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
                elif b2==0xBF:
                    m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                    if mod==3: s='movzx %s,%s'%(reg(reg),reg(rm))
                    else:
                        mod2,_,_,base,idx,disp=self.modrm()
                        s='movzx %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
                elif b2==0xB7:
                    m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                    if mod==3: s='movzx %s,%s'%(reg(reg),reg(rm))
                    else:
                        mod2,_,_,base,idx,disp=self.modrm()
                        s='movzx %s,%s'%(reg(reg),memref(mod2,reg,base,idx,disp))
                elif b2==0xBA:
                    m=self.u8(); reg=(m>>3)&7; imm=self.i32()
                    s='bt/shr %s,0x%X'%({2:'shl',3:'shr',4:'shl',5:'shr',6:'shl',7:'shr'}.get(reg,'?'),imm)
                elif b2==0xA3:
                    a=self.u32(); s='push [0x%X]'%a
                elif b2==0xAB:
                    a=self.u32(); s='mov [0x%X],eax'%a
                elif b2==0xAF:
                    a=self.u32(); s='mov eax,[0x%X]'%a
                else:
                    s='0f %02X ?'%b2
            elif b==0xCC: s='int3'
            elif b==0x00 or b==0x01 or b==0x02 or b==0x08 or b==0x0A or b==0x10 or b==0x12 or b==0x18 or b==0x1A or b==0x20 or b==0x22 or b==0x28 or b==0x2A or b==0x30 or b==0x32 or b==0x38 or b==0x3A:
                m=self.u8(); mod=(m>>6); reg=(m>>3)&7; rm=m&7
                op={0x00:'add',0x01:'add',0x02:'add',0x08:'or',0x0A:'or',0x10:'adc',0x12:'adc',0x18:'sbb',0x1A:'sbb',0x20:'and',0x22:'and',0x28:'sub',0x2A:'sub',0x30:'xor',0x32:'xor',0x38:'cmp',0x3A:'cmp'}[b]
                if mod==3: s='%s %s,%s'%(op,reg(rm),reg(reg))
                else:
                    mod2,_,_,base,idx,disp=self.modrm()
                    s='%s %s,%s'%(op,memref(mod2,reg,base,idx,disp),reg(reg))
            else:
                s='db %02X'%b
            out.append((0x568000+start, s))
            if b==0xC3 or b==0xE9: 
                pass
        return out
dec=D(d,0x1C8601)
for ip,s in dec.disasm(120):
    print(hex(ip),s)
