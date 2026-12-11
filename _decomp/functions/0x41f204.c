// rea decompile_all
// name: FUN_0041f204
// address: 0x41f204
// body: available
// range: 0x41f204-0x41f23c inclusive
// range: 0x41f291-0x41f4b8 inclusive
// range: 0x41f50d-0x41f749 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41f224 (push 0x41f74a followed by fs-segment stack chaining); handler 0x41f74a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f204(undefined4 param_1,ushort *param_2)

{
  ushort uVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  float10 fVar6;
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
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined2 local_24;
  undefined2 uStack_22;
  undefined4 local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  undefined4 local_c;
  undefined4 local_8;
  
  local_18 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 0xe;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = &LAB_0041f74a;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  uVar1 = *param_2;
  switch(uVar1) {
  case 0:
    local_24 = 0xf298;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004059e8(param_1);
    break;
  case 1:
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    if ((char)PTR_LAB_00776108 != '\0') {
      local_24 = 0xf2b3;
      uStack_22 = 0x41;
      local_18 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041abfc(1,8);
    }
    local_24 = 0xf2c0;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,DAT_0077610c);
    break;
  case 2:
    local_24 = 0xf2d1;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8((int)(short)param_2[4],&local_8);
    local_24 = 0xf2db;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,local_8);
    break;
  case 3:
    local_24 = 0xf2eb;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8(*(undefined4 *)(param_2 + 4),&local_c);
    local_24 = 0xf2f5;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,local_c);
    break;
  case 4:
    fVar6 = (float10)*(float *)(param_2 + 4);
    uStack_2c = SUB104(fVar6,0);
    local_28 = (undefined4)((unkuint10)fVar6 >> 0x20);
    local_24 = (undefined2)((unkuint10)fVar6 >> 0x40);
    uStack_30 = 0x41f30c;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040f778((int)register0x00000010 + -0x10);
    local_24 = 0xf316;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,unaff_EBX);
    break;
  case 5:
    fVar6 = (float10)*(double *)(param_2 + 4);
    uStack_2c = SUB104(fVar6,0);
    local_28 = (undefined4)((unkuint10)fVar6 >> 0x20);
    local_24 = (undefined2)((unkuint10)fVar6 >> 0x40);
    uStack_30 = 0x41f32d;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040f778((int)register0x00000010 + -0x14);
    local_24 = 0xf337;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,unaff_ESI);
    break;
  case 6:
    local_24 = (undefined2)*(undefined4 *)(param_2 + 6);
    uStack_22 = (undefined2)((uint)*(undefined4 *)(param_2 + 6) >> 0x10);
    local_28 = *(undefined4 *)(param_2 + 4);
    uStack_2c = 0x41f34a;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e7fc(&local_18);
    local_24 = 0xf354;
    uStack_22 = 0x41;
    FUN_00405a24(param_1,local_18);
    break;
  case 7:
    local_24 = (undefined2)*(undefined4 *)(param_2 + 6);
    uStack_22 = (undefined2)((uint)*(undefined4 *)(param_2 + 6) >> 0x10);
    local_28 = *(undefined4 *)(param_2 + 4);
    uStack_2c = 0x41f367;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e834(&local_1c);
    local_24 = 0xf371;
    uStack_22 = 0x41;
    FUN_00405a24(param_1,local_1c);
    break;
  case 8:
    local_24 = (undefined2)param_1;
    uStack_22 = (undefined2)((uint)param_1 >> 0x10);
    local_28 = 0x41f389;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00405d34(*(undefined4 *)(param_2 + 4),1,0x7fffffff);
    break;
  case 9:
  case 0xd:
    local_24 = 0xf451;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f020(param_2,&local_38);
    local_24 = 0xf45b;
    uStack_22 = 0x41;
    FUN_00405a24(param_1,local_38);
    break;
  default:
    if (uVar1 == 0x100) {
      local_24 = 0xf47a;
      uStack_22 = 0x41;
      local_18 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00405b74(param_1,*(undefined4 *)(param_2 + 4));
    }
    else if (uVar1 == 0x101) {
      local_24 = 0xf489;
      uStack_22 = 0x41;
      local_18 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041f0d8(param_2,&local_3c);
      local_24 = 0xf493;
      uStack_22 = 0x41;
      FUN_00405a24(param_1,local_3c);
    }
    else if ((uVar1 & 0x4000) == 0) {
      local_24 = 0xf6b3;
      uStack_22 = 0x41;
      local_18 = (undefined1 *)((int)register0x00000010 + -4);
      uVar4 = FUN_004059e8(param_1);
      local_24 = 0xf6bc;
      uStack_22 = 0x41;
      cVar3 = FUN_0041f13c(param_2,uVar4);
      if (cVar3 == '\0') {
        local_24 = 0xf6ca;
        uStack_22 = 0x41;
        FUN_0041f020(param_2,&local_74);
        local_24 = 0xf6d4;
        uStack_22 = 0x41;
        FUN_00405a24(param_1,local_74);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        local_24 = 0xf6a0;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041f020(param_2,&local_70);
        local_24 = 0xf6aa;
        uStack_22 = 0x41;
        FUN_00405a24(param_1,local_70);
        break;
      case 2:
        local_24 = 0xf51b;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8((int)**(short **)(param_2 + 4),&local_40);
        local_24 = 0xf525;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_40);
        break;
      case 3:
        local_24 = 0xf537;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(**(undefined4 **)(param_2 + 4),&local_44);
        local_24 = 0xf541;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_44);
        break;
      case 4:
        fVar6 = (float10)**(float **)(param_2 + 4);
        uStack_2c = SUB104(fVar6,0);
        local_28 = (undefined4)((unkuint10)fVar6 >> 0x20);
        local_24 = (undefined2)((unkuint10)fVar6 >> 0x40);
        uStack_30 = 0x41f55a;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040f778(&local_48);
        local_24 = 0xf564;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_48);
        break;
      case 5:
        fVar6 = (float10)**(double **)(param_2 + 4);
        uStack_2c = SUB104(fVar6,0);
        local_28 = (undefined4)((unkuint10)fVar6 >> 0x20);
        local_24 = (undefined2)((unkuint10)fVar6 >> 0x40);
        uStack_30 = 0x41f57d;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040f778(&local_4c);
        local_24 = 0xf587;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_4c);
        break;
      case 6:
        uVar4 = (*(undefined4 **)(param_2 + 4))[1];
        local_24 = (undefined2)uVar4;
        uStack_22 = (undefined2)((uint)uVar4 >> 0x10);
        local_28 = **(undefined4 **)(param_2 + 4);
        uStack_2c = 0x41f59c;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e7fc(&local_50);
        local_24 = 0xf5a6;
        uStack_22 = 0x41;
        FUN_00405a24(param_1,local_50);
        break;
      case 7:
        uVar4 = (*(undefined4 **)(param_2 + 4))[1];
        local_24 = (undefined2)uVar4;
        uStack_22 = (undefined2)((uint)uVar4 >> 0x10);
        local_28 = **(undefined4 **)(param_2 + 4);
        uStack_2c = 0x41f5bb;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e834(&local_54);
        local_24 = 0xf5c5;
        uStack_22 = 0x41;
        FUN_00405a24(param_1,local_54);
        break;
      case 8:
        local_24 = 0xf5d6;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00405b38(param_1,**(undefined4 **)(param_2 + 4));
        break;
      case 0xb:
        local_24 = 0xf5e9;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041e86c(CONCAT22((short)((uint)*(undefined2 **)(param_2 + 4) >> 0x10),
                              **(undefined2 **)(param_2 + 4)),&local_58);
        local_24 = 0xf5f3;
        uStack_22 = 0x41;
        FUN_00405a24(param_1,local_58);
        break;
      case 0xc:
        local_24 = 0xf694;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041f204(param_1,*(undefined4 *)(param_2 + 4));
        break;
      case 0x10:
        local_24 = 0xf606;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8((int)**(char **)(param_2 + 4),&local_5c);
        local_24 = 0xf610;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_5c);
        break;
      case 0x11:
        local_24 = 0xf623;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(**(undefined1 **)(param_2 + 4),&local_60);
        local_24 = 0xf62d;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_60);
        break;
      case 0x12:
        local_24 = 0xf640;
        uStack_22 = 0x41;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d0a8(**(undefined2 **)(param_2 + 4),&local_64);
        local_24 = 0xf64a;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_64);
        break;
      case 0x13:
        local_28 = **(undefined4 **)(param_2 + 4);
        local_24 = 0;
        uStack_22 = 0;
        uStack_2c = 0x41f660;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d194(&local_68);
        local_24 = 0xf66a;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_68);
        break;
      case 0x14:
        uVar4 = (*(undefined4 **)(param_2 + 4))[1];
        local_24 = (undefined2)uVar4;
        uStack_22 = (undefined2)((uint)uVar4 >> 0x10);
        local_28 = **(undefined4 **)(param_2 + 4);
        uStack_2c = 0x41f67c;
        local_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0040d194(&local_6c);
        local_24 = 0xf686;
        uStack_22 = 0x41;
        FUN_00405b74(param_1,local_6c);
      }
    }
    break;
  case 0xb:
    local_24 = 0xf39a;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041e86c(param_2[4],&local_20);
    local_24 = 0xf3a4;
    uStack_22 = 0x41;
    FUN_00405a24(param_1,local_20);
    break;
  case 0xc:
    local_24 = 0xf442;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f204(param_1,*(undefined4 *)(param_2 + 4));
    break;
  case 0x10:
    local_24 = 0xf3b5;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8((int)(char)param_2[4],&local_24);
    uVar4 = CONCAT22(uStack_22,local_24);
    local_24 = 0xf3bf;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,uVar4);
    break;
  case 0x11:
    local_24 = 0xf3d1;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8((char)param_2[4],&local_28);
    local_24 = 0xf3db;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,local_28);
    break;
  case 0x12:
    local_24 = 0xf3ec;
    uStack_22 = 0x41;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d0a8(param_2[4],&uStack_2c);
    local_24 = 0xf3f6;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,uStack_2c);
    break;
  case 0x13:
    local_28 = *(undefined4 *)(param_2 + 4);
    local_24 = 0;
    uStack_22 = 0;
    uStack_2c = 0x41f40a;
    local_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040d194(&uStack_30);
    local_24 = 0xf414;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,uStack_30);
    break;
  case 0x14:
    local_24 = (undefined2)*(undefined4 *)(param_2 + 6);
    uStack_22 = (undefined2)((uint)*(undefined4 *)(param_2 + 6) >> 0x10);
    local_28 = *(undefined4 *)(param_2 + 4);
    uStack_2c = 0x41f427;
    FUN_0040d194(&local_34);
    local_24 = 0xf431;
    uStack_22 = 0x41;
    FUN_00405b74(param_1,local_34);
  }
  puVar2 = local_18;
  *in_FS_OFFSET = local_20;
  local_18 = &LAB_0041f751;
  local_1c = (undefined1 *)0x41f6ee;
  FUN_00405a00(&local_74,2,puVar2);
  local_1c = (undefined1 *)0x41f6fb;
  FUN_00405300(&local_6c,5);
  local_1c = (undefined1 *)0x41f708;
  FUN_00405a00(&local_58,3);
  local_1c = (undefined1 *)0x41f715;
  FUN_00405300(&local_4c,4);
  local_1c = (undefined1 *)0x41f722;
  FUN_00405a00(&local_3c,2);
  local_1c = (undefined1 *)0x41f72f;
  FUN_00405300(&local_34,5);
  local_1c = (undefined1 *)0x41f73c;
  FUN_00405a00(&local_20,3);
  local_1c = (undefined1 *)0x41f749;
  FUN_00405300((int)register0x00000010 + -0x14,4);
  return;
}

