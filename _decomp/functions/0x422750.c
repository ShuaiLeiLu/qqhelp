// rea decompile_all
// name: FUN_00422750
// address: 0x422750
// body: available
// range: 0x422750-0x422885 inclusive
// range: 0x4228b2-0x422a59 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x422780 (push 0x422a8a followed by fs-segment stack chaining); handler 0x422a8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4227b1 (push 0x422a5a followed by fs-segment stack chaining); handler 0x422a5a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00422750(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  char cVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  float fVar9;
  float extraout_EDX;
  int iVar10;
  int iVar11;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 *puVar12;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  double *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  local_1c = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  puStack_48 = &LAB_00422a8a;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x42278b;
  local_c = param_2;
  local_8 = param_1;
  local_10 = FUN_00421dac(param_2);
  if (local_10 == 0) {
    puStack_50 = (undefined1 *)0x42279e;
    FUN_0041b084(0x80070057);
  }
  puStack_50 = (undefined1 *)0x4227a6;
  FUN_00421e1c(local_c);
  puStack_54 = &LAB_00422a5a;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = FUN_00402ee0(local_10 << 2);
  if (-1 < local_10 + -1) {
    iVar10 = 0;
    iVar11 = local_10;
    do {
      iVar5 = FUN_00421df8(local_c,iVar10 + 1);
      iVar6 = FUN_00421dd4(local_c,iVar10 + 1);
      *(int *)(local_14 + iVar10 * 4) = (iVar5 - iVar6) + 1;
      iVar10 = iVar10 + 1;
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
  }
  FUN_00406888(local_8,param_3,local_10,local_14);
  FUN_004221a8(param_3);
  iVar11 = FUN_00422384(param_3);
  FUN_00422250(*local_8,param_3,&local_18);
  FUN_00406a40(local_18,PTR_DAT_00401314,&local_1c);
  do {
    puVar12 = &local_34;
    uVar7 = FUN_00406860(local_1c);
    FUN_00421fac(local_c,local_1c,uVar7,puVar12);
    uVar7 = param_3;
    uVar8 = FUN_00406860(local_1c);
    local_20 = (double *)FUN_00422140(*local_8,local_1c,uVar8,uVar7);
    if (iVar11 < 0xc) {
      if (iVar11 == 0xb) {
        uVar4 = FUN_0041d58c(&local_34);
        *(undefined2 *)local_20 = uVar4;
      }
      else {
        switch(iVar11) {
        case 2:
          uVar4 = FUN_0041c184(&local_34);
          *(undefined2 *)local_20 = uVar4;
          break;
        case 3:
          fVar9 = (float)FUN_0041c184(&local_34);
          *(float *)local_20 = fVar9;
          break;
        case 4:
          FUN_0041dad4(&local_34);
          *(float *)local_20 = (float)in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          break;
        case 5:
          FUN_0041dad4(&local_34);
          *local_20 = (double)in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          break;
        case 6:
          FUN_0041e430(&local_34);
          *local_20 = (double)(longlong)ROUND(in_ST0);
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          break;
        case 7:
          FUN_0041dad4(&local_34);
          *local_20 = (double)in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          break;
        case 8:
          FUN_0041f204(local_20,&local_34);
          break;
        case 9:
          FUN_0041f89c(local_20,&local_34);
          break;
        case 10:
          fVar9 = (float)FUN_0041cc48(&local_34);
          *(float *)local_20 = fVar9;
        }
      }
    }
    else if (iVar11 < 0x13) {
      if (iVar11 == 0x12) {
        uVar4 = FUN_0041c184(&local_34);
        *(undefined2 *)local_20 = uVar4;
      }
      else if (iVar11 == 0xc) {
        FUN_0041b874(local_20,&local_34);
      }
      else if (iVar11 == 0xd) {
        FUN_0041f7d0(local_20,&local_34);
      }
      else if (iVar11 == 0x10) {
        uVar2 = FUN_0041c184(&local_34);
        *(undefined1 *)local_20 = uVar2;
      }
      else if (iVar11 == 0x11) {
        uVar2 = FUN_0041c184(&local_34);
        *(undefined1 *)local_20 = uVar2;
      }
    }
    else if (iVar11 == 0x13) {
      fVar9 = (float)FUN_0041cc48(&local_34);
      *(float *)local_20 = fVar9;
    }
    else if (iVar11 == 0x14) {
      fVar9 = (float)FUN_0041cc48(&local_34);
      *(float *)local_20 = fVar9;
      *(float *)((int)local_20 + 4) = extraout_EDX;
    }
    else if (iVar11 == 0x100) {
      FUN_0041eae4(local_20,&local_34);
    }
    cVar3 = FUN_004222a8(&local_1c,local_18);
  } while (cVar3 != '\0');
  FUN_00402f10(local_14);
  puVar1 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_00422a61;
  puStack_54 = (undefined1 *)0x422a59;
  FUN_00421e3c(local_c,uStack_58,puVar1);
  return;
}

