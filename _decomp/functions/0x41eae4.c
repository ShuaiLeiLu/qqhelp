// rea decompile_all
// name: FUN_0041eae4
// address: 0x41eae4
// body: available
// range: 0x41eae4-0x41eb1d inclusive
// range: 0x41eb72-0x41eda6 inclusive
// range: 0x41edfb-0x41f010 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41eb05 (push 0x41f011 followed by fs-segment stack chaining); handler 0x41f011 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041eae4(undefined4 param_1,ushort *param_2)

{
  ushort uVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  float10 fVar5;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0xe;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_0041f011;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uVar1 = *param_2;
  switch(uVar1) {
  case 0:
    local_28._0_2_ = 0xeb79;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_1);
    break;
  case 1:
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    if ((char)PTR_LAB_00776108 != '\0') {
      local_28._0_2_ = 0xeb94;
      local_28._2_2_ = 0x41;
      local_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041abfc(1,0x100);
    }
    local_28._0_2_ = 0xeba1;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,DAT_0077610c);
    break;
  case 2:
    local_28._0_2_ = 0xebb2;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8((int)(short)param_2[4],&local_8);
    local_28._0_2_ = 0xebbc;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,local_8);
    break;
  case 3:
    local_28._0_2_ = 0xebcc;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8(*(undefined4 *)(param_2 + 4),&local_c);
    local_28._0_2_ = 0xebd6;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,local_c);
    break;
  case 4:
    fVar5 = (float10)*(float *)(param_2 + 4);
    uStack_30 = SUB104(fVar5,0);
    local_2c = (undefined4)((unkuint10)fVar5 >> 0x20);
    local_28._0_2_ = (undefined2)((unkuint10)fVar5 >> 0x40);
    uStack_34 = 0x41ebed;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040f778(&local_10);
    local_28._0_2_ = 0xebf7;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,local_10);
    break;
  case 5:
    fVar5 = (float10)*(double *)(param_2 + 4);
    uStack_30 = SUB104(fVar5,0);
    local_2c = (undefined4)((unkuint10)fVar5 >> 0x20);
    local_28._0_2_ = (undefined2)((unkuint10)fVar5 >> 0x40);
    uStack_34 = 0x41ec0e;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040f778((int)register0x00000010 + -0x14);
    local_28._0_2_ = 0xec18;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,unaff_EBX);
    break;
  case 6:
    local_28._0_2_ = (undefined2)*(undefined4 *)(param_2 + 6);
    local_28._2_2_ = (undefined2)((uint)*(undefined4 *)(param_2 + 6) >> 0x10);
    local_2c = *(undefined4 *)(param_2 + 4);
    uStack_30 = 0x41ec2b;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e7fc((int)register0x00000010 + -0x18);
    local_28._0_2_ = 0xec35;
    local_28._2_2_ = 0x41;
    FUN_00405564(param_1,unaff_ESI);
    break;
  case 7:
    local_28._0_2_ = (undefined2)*(undefined4 *)(param_2 + 6);
    local_28._2_2_ = (undefined2)((uint)*(undefined4 *)(param_2 + 6) >> 0x10);
    local_2c = *(undefined4 *)(param_2 + 4);
    uStack_30 = 0x41ec48;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e834(&local_1c);
    local_28._0_2_ = 0xec52;
    local_28._2_2_ = 0x41;
    FUN_00405564(param_1,local_1c);
    break;
  case 8:
    local_28 = &local_20;
    local_2c = 0x41ec6d;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00405d34(*(undefined4 *)(param_2 + 4),1,0x7fffffff);
    local_28._0_2_ = 0xec77;
    local_28._2_2_ = 0x41;
    FUN_00405564(param_1,local_20);
    break;
  case 9:
  case 0xd:
    local_28._0_2_ = 0xed3f;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e930(param_2,&local_3c);
    local_28._0_2_ = 0xed49;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,local_3c);
    break;
  default:
    if (uVar1 == 0x100) {
      local_28._0_2_ = 0xed68;
      local_28._2_2_ = 0x41;
      local_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405330(param_1,*(undefined4 *)(param_2 + 4));
    }
    else if (uVar1 == 0x101) {
      local_28._0_2_ = 0xed77;
      local_28._2_2_ = 0x41;
      local_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041e9fc(param_2,&local_40);
      local_28._0_2_ = 0xed81;
      local_28._2_2_ = 0x41;
      FUN_00405330(param_1,local_40);
    }
    else if ((uVar1 & 0x4000) == 0) {
      local_28._0_2_ = 0xefa1;
      local_28._2_2_ = 0x41;
      local_1c = (undefined1 *)((int)register0x00000010 + -4);
      uVar4 = FUN_004052dc(param_1);
      local_28._0_2_ = 0xefaa;
      local_28._2_2_ = 0x41;
      cVar3 = FUN_0041ea60(param_2,uVar4);
      if (cVar3 == '\0') {
        local_28._0_2_ = 0xefb8;
        local_28._2_2_ = 0x41;
        FUN_0041e930(param_2,&local_78);
        local_28._0_2_ = 0xefc2;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_78);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        local_28._0_2_ = 0xef8e;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e930(param_2,&local_74);
        local_28._0_2_ = 0xef98;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_74);
        break;
      case 2:
        local_28._0_2_ = 0xee09;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8((int)**(short **)(param_2 + 4),&local_44);
        local_28._0_2_ = 0xee13;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_44);
        break;
      case 3:
        local_28._0_2_ = 0xee25;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(**(undefined4 **)(param_2 + 4),&local_48);
        local_28._0_2_ = 0xee2f;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_48);
        break;
      case 4:
        fVar5 = (float10)**(float **)(param_2 + 4);
        uStack_30 = SUB104(fVar5,0);
        local_2c = (undefined4)((unkuint10)fVar5 >> 0x20);
        local_28._0_2_ = (undefined2)((unkuint10)fVar5 >> 0x40);
        uStack_34 = 0x41ee48;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040f778(&local_4c);
        local_28._0_2_ = 0xee52;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_4c);
        break;
      case 5:
        fVar5 = (float10)**(double **)(param_2 + 4);
        uStack_30 = SUB104(fVar5,0);
        local_2c = (undefined4)((unkuint10)fVar5 >> 0x20);
        local_28._0_2_ = (undefined2)((unkuint10)fVar5 >> 0x40);
        uStack_34 = 0x41ee6b;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040f778(&local_50);
        local_28._0_2_ = 0xee75;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_50);
        break;
      case 6:
        uVar4 = (*(undefined4 **)(param_2 + 4))[1];
        local_28._0_2_ = (undefined2)uVar4;
        local_28._2_2_ = (undefined2)((uint)uVar4 >> 0x10);
        local_2c = **(undefined4 **)(param_2 + 4);
        uStack_30 = 0x41ee8a;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e7fc(&local_54);
        local_28._0_2_ = 0xee94;
        local_28._2_2_ = 0x41;
        FUN_00405564(param_1,local_54);
        break;
      case 7:
        uVar4 = (*(undefined4 **)(param_2 + 4))[1];
        local_28._0_2_ = (undefined2)uVar4;
        local_28._2_2_ = (undefined2)((uint)uVar4 >> 0x10);
        local_2c = **(undefined4 **)(param_2 + 4);
        uStack_30 = 0x41eea9;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e834(&local_58);
        local_28._0_2_ = 0xeeb3;
        local_28._2_2_ = 0x41;
        FUN_00405564(param_1,local_58);
        break;
      case 8:
        local_28._0_2_ = 0xeec4;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00405504(param_1,**(undefined4 **)(param_2 + 4));
        break;
      case 0xb:
        local_28._0_2_ = 0xeed7;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e86c(CONCAT22((short)((uint)*(undefined2 **)(param_2 + 4) >> 0x10),
                              **(undefined2 **)(param_2 + 4)),&local_5c);
        local_28._0_2_ = 0xeee1;
        local_28._2_2_ = 0x41;
        FUN_00405564(param_1,local_5c);
        break;
      case 0xc:
        local_28._0_2_ = 0xef82;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041eae4(param_1,*(undefined4 *)(param_2 + 4));
        break;
      case 0x10:
        local_28._0_2_ = 0xeef4;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8((int)**(char **)(param_2 + 4),&local_60);
        local_28._0_2_ = 0xeefe;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_60);
        break;
      case 0x11:
        local_28._0_2_ = 0xef11;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(**(undefined1 **)(param_2 + 4),&local_64);
        local_28._0_2_ = 0xef1b;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_64);
        break;
      case 0x12:
        local_28._0_2_ = 0xef2e;
        local_28._2_2_ = 0x41;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(**(undefined2 **)(param_2 + 4),&local_68);
        local_28._0_2_ = 0xef38;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_68);
        break;
      case 0x13:
        local_2c = **(undefined4 **)(param_2 + 4);
        local_28._0_2_ = 0;
        local_28._2_2_ = 0;
        uStack_30 = 0x41ef4e;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d194(&local_6c);
        local_28._0_2_ = 0xef58;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_6c);
        break;
      case 0x14:
        uVar4 = (*(undefined4 **)(param_2 + 4))[1];
        local_28._0_2_ = (undefined2)uVar4;
        local_28._2_2_ = (undefined2)((uint)uVar4 >> 0x10);
        local_2c = **(undefined4 **)(param_2 + 4);
        uStack_30 = 0x41ef6a;
        local_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d194(&local_70);
        local_28._0_2_ = 0xef74;
        local_28._2_2_ = 0x41;
        FUN_00405330(param_1,local_70);
      }
    }
    break;
  case 0xb:
    local_28._0_2_ = 0xec88;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e86c(param_2[4],&local_24);
    local_28._0_2_ = 0xec92;
    local_28._2_2_ = 0x41;
    FUN_00405564(param_1,local_24);
    break;
  case 0xc:
    local_28._0_2_ = 0xed30;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041eae4(param_1,*(undefined4 *)(param_2 + 4));
    break;
  case 0x10:
    local_28._0_2_ = 0xeca3;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8((int)(char)param_2[4],&local_28);
    uVar4 = CONCAT22(local_28._2_2_,(undefined2)local_28);
    local_28._0_2_ = 0xecad;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,uVar4);
    break;
  case 0x11:
    local_28._0_2_ = 0xecbf;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8((char)param_2[4],&local_2c);
    local_28._0_2_ = 0xecc9;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,local_2c);
    break;
  case 0x12:
    local_28._0_2_ = 0xecda;
    local_28._2_2_ = 0x41;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8(param_2[4],&uStack_30);
    local_28._0_2_ = 0xece4;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,uStack_30);
    break;
  case 0x13:
    local_2c = *(undefined4 *)(param_2 + 4);
    local_28._0_2_ = 0;
    local_28._2_2_ = 0;
    uStack_30 = 0x41ecf8;
    local_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d194(&uStack_34);
    local_28._0_2_ = 0xed02;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,uStack_34);
    break;
  case 0x14:
    local_28._0_2_ = (undefined2)*(undefined4 *)(param_2 + 6);
    local_28._2_2_ = (undefined2)((uint)*(undefined4 *)(param_2 + 6) >> 0x10);
    local_2c = *(undefined4 *)(param_2 + 4);
    uStack_30 = 0x41ed15;
    FUN_0040d194(&local_38);
    local_28._0_2_ = 0xed1f;
    local_28._2_2_ = 0x41;
    FUN_00405330(param_1,local_38);
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0041f018;
  local_20 = (undefined1 *)0x41efdc;
  FUN_00405300(&local_78,7,puVar2);
  local_20 = (undefined1 *)0x41efe9;
  FUN_00405a00(&local_5c,3);
  local_20 = (undefined1 *)0x41eff6;
  FUN_00405300(&local_50,0xb);
  local_20 = (undefined1 *)0x41f003;
  FUN_00405a00(&local_24,4);
  local_20 = (undefined1 *)0x41f010;
  FUN_00405300((int)register0x00000010 + -0x14,4);
  return;
}

