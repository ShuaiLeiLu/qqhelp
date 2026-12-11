// rea decompile_all
// name: FUN_006eed50
// address: 0x6eed50
// body: available
// range: 0x6eed50-0x6ef094 inclusive
// range: 0x6ef09f-0x6ef0e3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6eed7f (push 0x6ef0e4 followed by fs-segment stack chaining); handler 0x6ef0e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6eed8d (push 0x6ef095 followed by fs-segment stack chaining); handler 0x6ef095 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006eed50(void)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  int in_stack_00000004;
  undefined1 local_cc [16];
  undefined1 local_bc [16];
  undefined1 local_ac [16];
  undefined4 local_9c;
  undefined1 local_98 [16];
  undefined1 local_88 [16];
  undefined1 local_78 [16];
  undefined1 local_68 [16];
  undefined1 local_58 [16];
  undefined1 local_48 [12];
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  
  uStack_1c = local_48 + 0x44;
  local_28 = local_48 + 0x44;
  iVar2 = 0x19;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  piVar3 = (int *)(in_stack_00000004 + -4);
  piVar4 = (int *)(in_stack_00000004 + -8);
  puVar5 = (undefined4 *)(in_stack_00000004 + -0xc);
  puStack_20 = &LAB_006ef0e4;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_006ef095;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 8 + *piVar4 * 0x68) = 0;
  puStack_34 = (undefined1 *)0x6eedb0;
  FUN_00640458(*puVar5,s_LandID_006ef0fc,local_48 + 0x30);
  puStack_34 = (undefined1 *)0x6eedb8;
  uVar1 = FUN_0041c184(local_48 + 0x30);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + *piVar4 * 0x68) = uVar1;
  iVar2 = *piVar4;
  if (*(int *)(*(int *)(*piVar3 + 0xa0) + iVar2 * 0x68) < *(int *)PTR_DAT_00787210) {
    *(undefined1 *)(*(int *)(*piVar3 + 0xa0) + 0x18 + iVar2 * 0x68) = 0;
  }
  else {
    *(undefined1 *)(*(int *)(*piVar3 + 0xa0) + 0x18 + iVar2 * 0x68) = 1;
  }
  puStack_34 = (undefined1 *)0x6eee09;
  FUN_00640458(*puVar5,s_CropID_006ef10c,&local_28);
  puStack_34 = (undefined1 *)0x6eee11;
  uVar1 = FUN_0041c184(&local_28);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 4 + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eee35;
  uVar1 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar1);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0xc + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eee53;
  FUN_00640458(*puVar5,s_NowHarvestNum_006ef11c,&local_38);
  puStack_34 = (undefined1 *)0x6eee5b;
  uVar1 = FUN_0041c184(&local_38);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x10 + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eee79;
  FUN_00640458(*puVar5,s_IsRed_006ef134,local_48);
  puStack_34 = (undefined1 *)0x6eee81;
  uVar1 = FUN_0041c184(local_48);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x14 + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eee9f;
  FUN_00640458(*puVar5,s_Status_006ef144,local_58);
  puStack_34 = (undefined1 *)0x6eeea7;
  uVar1 = FUN_0041c184(local_58);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x2c + *piVar4 * 0x68) = uVar1;
  local_38 = 0x6eeebc;
  puStack_34 = local_48 + 0x44;
  FUN_006eec4c();
  puStack_34 = (undefined1 *)0x6eeecc;
  FUN_00640458(*puVar5,s_OutPut_006ef154,local_68);
  puStack_34 = (undefined1 *)0x6eeed4;
  uVar1 = FUN_0041c184(local_68);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x30 + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eeef2;
  FUN_00640458(*puVar5,s_NowNum_006ef164,local_78);
  puStack_34 = (undefined1 *)0x6eeefa;
  uVar1 = FUN_0041c184(local_78);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x34 + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eef1b;
  FUN_00640458(*puVar5,s_KeepNum_006ef174,local_88);
  puStack_34 = (undefined1 *)0x6eef26;
  uVar1 = FUN_0041c184(local_88);
  *(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x38 + *piVar4 * 0x68) = uVar1;
  puStack_34 = (undefined1 *)0x6eef47;
  FUN_00640458(*puVar5,s_StolenList_006ef184,local_98);
  puStack_34 = (undefined1 *)0x6eef61;
  FUN_0041eae4(*(int *)(*piVar3 + 0xa0) + 0x3c + *piVar4 * 0x68,local_98);
  puStack_34 = *(undefined1 **)(DAT_0078dc08 + 0x24);
  local_38 = *(undefined4 *)(DAT_0078dc08 + 0x20);
  uStack_3c = 0x6eef77;
  FUN_0040d194(&local_9c);
  puStack_34 = (undefined1 *)0x6eef91;
  iVar2 = FUN_004058e0(local_9c,*(undefined4 *)(*(int *)(*piVar3 + 0xa0) + 0x3c + *piVar4 * 0x68));
  if (iVar2 < 1) {
    *(undefined1 *)(*(int *)(*piVar3 + 0xa0) + 0x40 + *piVar4 * 0x68) = 0;
  }
  else {
    *(undefined1 *)(*(int *)(*piVar3 + 0xa0) + 0x40 + *piVar4 * 0x68) = 1;
  }
  if (*(char *)(*(int *)(*piVar3 + 0xa0) + 0x19 + *piVar4 * 0x68) == '\x02') {
    if (*(int *)(*(int *)(*piVar3 + 0xa0) + 0x38 + *piVar4 * 0x68) <
        *(int *)(*(int *)(*piVar3 + 0xa0) + 0x34 + *piVar4 * 0x68)) {
      *(undefined1 *)(*(int *)(*piVar3 + 0xa0) + 0x41 + *piVar4 * 0x68) = 0;
    }
    else {
      *(undefined1 *)(*(int *)(*piVar3 + 0xa0) + 0x41 + *piVar4 * 0x68) = 1;
    }
  }
  puStack_34 = (undefined1 *)0x6ef01d;
  FUN_00640458(*puVar5,s_HarvestTime_006ef198,local_ac);
  puStack_34 = (undefined1 *)0x6ef028;
  FUN_0041dad4(local_ac);
  *(double *)(*(int *)(*piVar3 + 0xa0) + 0x50 + *piVar4 * 0x68) = (double)in_ST0;
  puStack_34 = (undefined1 *)0x6ef04a;
  FUN_00640458(*puVar5,s_UpdateTime_006ef1ac,local_bc);
  puStack_34 = (undefined1 *)0x6ef055;
  FUN_0041dad4(local_bc);
  *(double *)(*(int *)(*piVar3 + 0xa0) + 0x60 + *piVar4 * 0x68) = (double)in_ST1;
  puStack_34 = (undefined1 *)0x6ef077;
  FUN_00640458(*puVar5,s_UpdateTime_006ef1ac,local_cc);
  puStack_34 = (undefined1 *)0x6ef082;
  FUN_0041dad4(local_cc);
  *(double *)(*piVar3 + 0xb8) = (double)in_ST2;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = uStack_24;
  uStack_1c = &LAB_006ef0eb;
  puStack_20 = (undefined1 *)0x6ef0c2;
  FUN_00405f54(local_cc,PTR_DAT_00401160,3);
  puStack_20 = (undefined1 *)0x6ef0cd;
  FUN_004052dc(&local_9c);
  puStack_20 = (undefined1 *)0x6ef0e3;
  FUN_00405f54(local_98,PTR_DAT_00401160,9);
  return;
}

