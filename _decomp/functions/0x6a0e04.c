// rea decompile_all
// name: FUN_006a0e04
// address: 0x6a0e04
// body: available
// range: 0x6a0e04-0x6a113b inclusive
// range: 0x6a1146-0x6a11b3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a0e4c (push 0x6a11b4 followed by fs-segment stack chaining); handler 0x6a11b4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a0e5a (push 0x6a113c followed by fs-segment stack chaining); handler 0x6a113c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006a0f19) */

void FUN_006a0e04(int param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  int *piStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined1 local_78;
  int local_74;
  undefined1 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [28];
  undefined4 local_30;
  int local_28;
  int local_1c;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_6c = 0;
  local_60 = 0;
  local_64 = 0;
  local_5c = 0;
  local_54 = 0;
  local_58 = 0;
  local_50 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_8c = (undefined1 *)0x6a0e41;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_90 = &LAB_006a11b4;
  local_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_94;
  puStack_9c = &LAB_006a113c;
  piStack_a0 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &piStack_a0;
  puStack_98 = local_4c + 0x48;
  puStack_8c = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BuyAnimal_006a1200,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a11cc);
  local_30 = param_2;
  local_1c = param_3;
  local_10 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,param_2);
  if ((*(char *)(local_10 + 0x4a) != '\0') && (*PTR_DAT_00787470 == '\0')) {
    FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a1214,0xff);
    FUN_00766628(*(undefined4 *)PTR_DAT_00786710);
    *in_FS_OFFSET = piStack_a0;
    goto LAB_006a114e;
  }
  local_28 = *(int *)(local_10 + 0x8c);
  FUN_0069a0c4(param_1,1,local_4c,&local_8,1);
  FUN_00405b74(&local_50,local_8);
  FUN_005e5b04(local_50,&local_c);
  (**(code **)(*local_c + 0x34))(local_c,u_errorCode_006a124c);
  if ((extraout_EDX == 0) || (-1 < extraout_EDX)) {
    piStack_a0 = local_c;
    FUN_006e2554(PTR_DAT_006cc7a8,1,local_4c);
  }
  else {
    piStack_a0 = (int *)0x6a0f2e;
    iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_errorCode_006a124c);
    if ((extraout_EDX_00 == -1) && (iVar3 == -0x2b07)) {
      (**(code **)(*local_c + 0x4c))(local_c,u_direction_006a1264,&local_58);
      FUN_00405564(&local_54,local_58);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_54,0xff);
      FUN_006a5c54(param_1);
      *in_FS_OFFSET = piStack_a0;
      goto LAB_006a114e;
    }
    if (local_1c != 1) {
      local_1c = 1;
      FUN_0069a0c4(param_1,1,local_4c,&local_8,1);
      FUN_00405b74(&local_5c,local_8);
      FUN_005e5b04(local_5c,&local_c);
      iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_errorCode_006a124c);
      if ((extraout_EDX_01 == -1) && (iVar3 == -0x2b07)) {
        piStack_a0 = (int *)0x6a0fdd;
        (**(code **)(*local_c + 0x4c))(local_c,u_direction_006a1264,&local_64);
        FUN_00405564(&local_60,local_64);
        FUN_006e23a0(PTR_DAT_006cc7a8,local_60,0xff);
        FUN_006a5c54(param_1);
        *in_FS_OFFSET = piStack_a0;
        goto LAB_006a114e;
      }
      if (local_28 == 1) {
        uVar1 = *(uint *)(local_10 + 0x14);
        if (*(int *)(PTR_DAT_00786598 + 4) == (int)uVar1 >> 0x1f) {
          if (*(uint *)PTR_DAT_00786598 < uVar1) {
LAB_006a103f:
            piStack_a0 = (int *)0x6a1048;
            FUN_006b7c94(param_1,CONCAT31((int3)(uVar1 >> 8),1));
          }
        }
        else if (*(int *)(PTR_DAT_00786598 + 4) < (int)uVar1 >> 0x1f) goto LAB_006a103f;
      }
      else if (local_28 == 2) {
        uVar1 = *(uint *)(local_10 + 0x18);
        if (*(int *)(param_1 + 0x3c) == (int)uVar1 >> 0x1f) {
          if (*(uint *)(param_1 + 0x38) < uVar1) {
LAB_006a106c:
            piStack_a0 = (int *)0x6a1075;
            FUN_006b7c94(param_1,CONCAT31((int3)(uVar1 >> 8),1));
          }
        }
        else if (*(int *)(param_1 + 0x3c) < (int)uVar1 >> 0x1f) goto LAB_006a106c;
      }
      piStack_a0 = local_c;
      FUN_006e2554(PTR_DAT_006cc7a8,1,local_4c);
    }
    iVar3 = FUN_004058e0(&DAT_006a1280,local_8);
    if (((0 < iVar3) || (iVar3 = FUN_004058e0(&DAT_006a1290,local_8), 0 < iVar3)) ||
       (iVar3 = FUN_004058e0(&DAT_006a12a0,local_8), 0 < iVar3)) {
      FUN_006b7c94(param_1,1);
    }
  }
  if (*(char *)(param_1 + 0x108) != '\0') {
    local_78 = 0;
    local_70 = 0;
    local_7c = param_2;
    local_74 = param_3;
    FUN_0040e878(s__d__d_006a1304,&local_7c,1,&local_6c);
    FUN_0040565c(&local_68,3);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_68,0xff);
  }
  puVar2 = puStack_98;
  *in_FS_OFFSET = piStack_a0;
  puStack_98 = (undefined1 *)0x6a114e;
  FUN_00407300(&local_c,piStack_a0,puVar2);
LAB_006a114e:
  puVar2 = puStack_8c;
  *in_FS_OFFSET = local_94;
  puStack_8c = &LAB_006a11bb;
  puStack_90 = (undefined1 *)0x6a1168;
  FUN_00405300(&local_6c,2,puVar2);
  puStack_90 = (undefined1 *)0x6a1170;
  FUN_004059e8(&local_64);
  puStack_90 = (undefined1 *)0x6a1178;
  FUN_004052dc(&local_60);
  puStack_90 = (undefined1 *)0x6a1185;
  FUN_00405a00(&local_5c,2);
  puStack_90 = (undefined1 *)0x6a118d;
  FUN_004052dc(&local_54);
  puStack_90 = (undefined1 *)0x6a1195;
  FUN_004059e8(&local_50);
  puStack_90 = (undefined1 *)0x6a11a3;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_90 = (undefined1 *)0x6a11ab;
  FUN_00407300(&local_c);
  puStack_90 = (undefined1 *)0x6a11b3;
  FUN_004052dc(&local_8);
  return;
}

