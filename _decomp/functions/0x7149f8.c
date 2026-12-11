// rea decompile_all
// name: FUN_007149f8
// address: 0x7149f8
// body: available
// range: 0x7149f8-0x714ca6 inclusive
// range: 0x714cb1-0x714cfe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x714a30 (push 0x714cff followed by fs-segment stack chaining); handler 0x714cff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x714a3e (push 0x714ca7 followed by fs-segment stack chaining); handler 0x714ca7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007149f8(int param_1)

{
  undefined1 *puVar1;
  float10 fVar2;
  float10 fVar3;
  char cVar4;
  uint uVar5;
  int extraout_EDX;
  int iVar6;
  int iVar7;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar10;
  undefined4 *puStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  int local_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_34;
  int local_30;
  undefined8 local_1c;
  int *local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_7c = 0;
  local_74 = 0;
  local_70 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_94 = (undefined1 *)0x714a25;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_98 = &LAB_00714cff;
  local_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_9c;
  puStack_a4 = &LAB_00714ca7;
  puStack_a8 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_a8;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = (int)puStack_a8;
    puStack_a0 = local_6c + 0x68;
    puStack_94 = local_6c + 0x68;
    goto LAB_00714cb9;
  }
  iVar6 = 0;
  puStack_a0 = local_6c + 0x68;
  puStack_94 = local_6c + 0x68;
  FUN_006cee98(PTR_DAT_006cc754);
  local_1c = (double)in_ST0;
  fVar10 = in_ST7;
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOPayWorkTool_00714d14);
  if (cVar4 == '\0') {
    iVar7 = *(int *)(param_1 + 0x1a8);
    if (-1 < iVar7 + -1) {
      fVar9 = in_ST1;
      fVar2 = in_ST2;
      fVar3 = in_ST3;
      do {
        in_ST3 = in_ST4;
        in_ST2 = fVar3;
        in_ST1 = fVar2;
        iVar6 = iVar6 + 1;
        puStack_a4 = local_1c._4_4_;
        puStack_a8 = (undefined4 *)local_1c;
        FUN_004ad71c();
        local_1c = (double)fVar9;
        if (*(double *)(param_1 + 0x1b8) <= local_1c) break;
        iVar7 = iVar7 + -1;
        fVar9 = in_ST1;
        fVar2 = in_ST2;
        fVar3 = in_ST3;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        in_ST7 = fVar10;
      } while (iVar7 != 0);
    }
  }
  else {
    iVar7 = *(int *)(param_1 + 0x1a8) + *(int *)(param_1 + 0x1ac);
    if (-1 < iVar7 + -1) {
      fVar9 = in_ST1;
      fVar2 = in_ST2;
      fVar3 = in_ST3;
      do {
        in_ST3 = in_ST4;
        in_ST2 = fVar3;
        in_ST1 = fVar2;
        iVar6 = iVar6 + 1;
        puStack_a4 = local_1c._4_4_;
        puStack_a8 = (undefined4 *)local_1c;
        FUN_004ad71c();
        local_1c = (double)fVar9;
        if (*(double *)(param_1 + 0x1b8) <= local_1c) break;
        iVar7 = iVar7 + -1;
        fVar9 = in_ST1;
        fVar2 = in_ST2;
        fVar3 = in_ST3;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        in_ST7 = fVar10;
      } while (iVar7 != 0);
    }
  }
  if (*(int *)(param_1 + 0x1a8) < iVar6) {
    puStack_a4 = local_1c._4_4_;
    puStack_a8 = (undefined4 *)local_1c;
    uVar5 = FUN_004ad538();
    if (extraout_EDX == 0) {
      if (0x1d < uVar5) {
LAB_00714b1f:
        iVar6 = iVar6 + -1;
      }
    }
    else if (-1 < extraout_EDX) goto LAB_00714b1f;
  }
  if ((iVar6 < 1) || (local_1c < *(double *)(param_1 + 0x1b8))) {
    *in_FS_OFFSET = (int)puStack_a0;
  }
  else {
    puStack_a4 = (undefined1 *)0x714b55;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkFreeCD_00714d74,
                 s_http___nc_qzone_qq_com_cgi_bin_c_00714d38);
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_30 = iVar6 >> 0x1f;
    puStack_a4 = (undefined1 *)0x1;
    puStack_a8 = &local_8;
    local_34 = iVar6;
    FUN_006ebda4(param_1,CONCAT22((short)(iVar6 >> 0x1f),0xef),local_6c);
    uVar8 = local_8 == 0;
    if ((bool)uVar8) {
      *in_FS_OFFSET = (int)puStack_a8;
    }
    else {
      FUN_00405b74(&local_70,local_8);
      FUN_005e5b04(local_70,&local_c);
      (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00714d88,&local_74);
      FUN_00405cb0(local_74,&DAT_00714d98);
      if ((bool)uVar8) {
        if (*(int *)(param_1 + 0x1a8) < iVar6) {
          *(int *)(param_1 + 0x1ac) =
               *(int *)(param_1 + 0x1ac) - (iVar6 - *(int *)(param_1 + 0x1a8));
          *(undefined4 *)(param_1 + 0x1a8) = 0;
        }
        else {
          *(int *)(param_1 + 0x1a8) = *(int *)(param_1 + 0x1a8) - iVar6;
        }
        FUN_0040d0a8(iVar6,&local_7c);
        FUN_004055e8(&local_78,&DAT_00714da4,local_7c);
        FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
        FUN_004ad71c();
        FUN_006cee98(PTR_DAT_006cc754);
        if (in_ST2 < (float10)(double)in_ST1) {
          *(undefined4 *)(param_1 + 0x1a0) = 4;
        }
        else {
          *(undefined4 *)(param_1 + 0x1a0) = 1;
        }
        FUN_004ad71c();
        *(double *)(param_1 + 0x1b8) = (double)in_ST3;
        FUN_0070dd54(param_1);
      }
      else {
        FUN_0070ffb8(param_1);
      }
      puVar1 = puStack_a0;
      *in_FS_OFFSET = (int)puStack_a8;
      puStack_a0 = (undefined1 *)0x714cb9;
      FUN_00407300(&local_c,puStack_a8,puVar1);
    }
  }
LAB_00714cb9:
  puVar1 = puStack_94;
  *in_FS_OFFSET = local_9c;
  puStack_94 = &LAB_00714d06;
  puStack_98 = (undefined1 *)0x714cd3;
  FUN_00405300(&local_7c,2,puVar1);
  puStack_98 = (undefined1 *)0x714ce0;
  FUN_00405a00(&local_74,2);
  puStack_98 = (undefined1 *)0x714cee;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x714cf6;
  FUN_00407300(&local_c);
  puStack_98 = (undefined1 *)0x714cfe;
  FUN_004052dc(&local_8);
  return;
}

