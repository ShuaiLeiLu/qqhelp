// rea decompile_all
// name: FUN_006f2100
// address: 0x6f2100
// body: available
// range: 0x6f2100-0x6f239c inclusive
// range: 0x6f23a7-0x6f23e5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f212a (push 0x6f23e6 followed by fs-segment stack chaining); handler 0x6f23e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f2138 (push 0x6f239d followed by fs-segment stack chaining); handler 0x6f239d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f2100(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 fVar6;
  float10 in_ST2;
  int in_stack_00000004;
  undefined1 local_88 [16];
  undefined1 local_78 [16];
  undefined1 local_68 [16];
  undefined4 local_58;
  undefined1 local_54 [16];
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined2 uStack_38;
  undefined2 uStack_36;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined1 *puStack_20;
  undefined1 auStack_e [10];
  
  puStack_20 = auStack_e + 10;
  puStack_2c = auStack_e + 10;
  iVar3 = 0x10;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  piVar4 = (int *)(in_stack_00000004 + -4);
  piVar5 = (int *)(in_stack_00000004 + -8);
  local_24 = &LAB_006f23e6;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_30 = &LAB_006f239d;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  *(undefined4 *)(*(int *)(*piVar4 + 0xc0) + 0x30 + *piVar5 * 0x40) = 0xffffffff;
  uStack_38 = 0x2163;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_LandID_006f23fc,auStack_e + -6);
  uStack_38 = 0x216b;
  uStack_36 = 0x6f;
  uVar1 = FUN_0041c184(auStack_e + -6);
  *(undefined4 *)(*(int *)(*piVar4 + 0xc0) + *piVar5 * 0x40) = uVar1;
  uStack_38 = 0x218e;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_CropID_006f240c,&local_24);
  uStack_38 = 0x2196;
  uStack_36 = 0x6f;
  uVar1 = FUN_0041c184(&local_24);
  *(undefined4 *)(*(int *)(*piVar4 + 0xc0) + 4 + *piVar5 * 0x40) = uVar1;
  uStack_38 = 0x21b7;
  uStack_36 = 0x6f;
  uVar1 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar1);
  *(undefined4 *)(*(int *)(*piVar4 + 0xc0) + 0xc + *piVar5 * 0x40) = uVar1;
  uStack_38 = 0x21db;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_OutPut_006f241c,&local_34);
  uStack_38 = 0x21e3;
  uStack_36 = 0x6f;
  uVar1 = FUN_0041c184(&local_34);
  *(undefined4 *)(*(int *)(*piVar4 + 0xc0) + 0x10 + *piVar5 * 0x40) = uVar1;
  uStack_38 = 0x2207;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_NowNum_006f242c,&uStack_44);
  uStack_38 = 0x220f;
  uStack_36 = 0x6f;
  uVar1 = FUN_0041c184(&uStack_44);
  *(undefined4 *)(*(int *)(*piVar4 + 0xc0) + 0x14 + *piVar5 * 0x40) = uVar1;
  uStack_38 = 0x2233;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_StolenList_006f243c,local_54);
  uStack_38 = 0x224c;
  uStack_36 = 0x6f;
  FUN_0041eae4(*(int *)(*piVar4 + 0xc0) + 0x18 + *piVar5 * 0x40,local_54);
  uStack_38 = (undefined2)*(undefined4 *)(DAT_0078dc08 + 0x24);
  uStack_36 = (undefined2)((uint)*(undefined4 *)(DAT_0078dc08 + 0x24) >> 0x10);
  uStack_3c = *(undefined4 *)(DAT_0078dc08 + 0x20);
  uStack_40 = 0x6f225f;
  FUN_0040d194(&local_58);
  uStack_38 = 0x2278;
  uStack_36 = 0x6f;
  iVar3 = FUN_004058e0(local_58,*(undefined4 *)(*(int *)(*piVar4 + 0xc0) + 0x18 + *piVar5 * 0x40));
  if (iVar3 < 1) {
    *(undefined1 *)(*(int *)(*piVar4 + 0xc0) + 0x20 + *piVar5 * 0x40) = 0;
  }
  else {
    *(undefined1 *)(*(int *)(*piVar4 + 0xc0) + 0x20 + *piVar5 * 0x40) = 1;
  }
  iVar3 = *piVar5;
  fVar6 = _DAT_006f2448 * (float10)*(int *)(*(int *)(*piVar4 + 0xc0) + 0x10 + iVar3 * 0x40);
  uStack_40 = SUB104(fVar6,0);
  uStack_3c = (undefined4)((unkuint10)fVar6 >> 0x20);
  uStack_38 = (undefined2)((unkuint10)fVar6 >> 0x40);
  uStack_44 = 0x6f22c7;
  iVar2 = FUN_0043d9a8();
  if ((iVar2 < *(int *)(*(int *)(*piVar4 + 0xc0) + 0x14 + iVar3 * 0x40)) ||
     (*(int *)(*(int *)(*piVar4 + 0xc0) + 0x10 + *piVar5 * 0x40) < 1)) {
    *(undefined1 *)(*(int *)(*piVar4 + 0xc0) + 0x21 + *piVar5 * 0x40) = 0;
  }
  else {
    *(undefined1 *)(*(int *)(*piVar4 + 0xc0) + 0x21 + *piVar5 * 0x40) = 1;
  }
  uStack_38 = 0x2322;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_HarvestTime_006f245c,local_68);
  uStack_38 = 0x232a;
  uStack_36 = 0x6f;
  FUN_0041dad4(local_68);
  *(double *)(*(int *)(*piVar4 + 0xc0) + 0x28 + *piVar5 * 0x40) = (double)in_ST0;
  uStack_38 = 0x234f;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_UpdateTime_006f2470,local_78);
  uStack_38 = 0x2357;
  uStack_36 = 0x6f;
  FUN_0041dad4(local_78);
  *(double *)(*(int *)(*piVar4 + 0xc0) + 0x38 + *piVar5 * 0x40) = (double)in_ST1;
  uStack_38 = 0x237f;
  uStack_36 = 0x6f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -0xc),s_UpdateTime_006f2470,local_88);
  uStack_38 = 0x238a;
  uStack_36 = 0x6f;
  FUN_0041dad4(local_88);
  *(double *)(*piVar4 + 200) = (double)in_ST2;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_006f23ed;
  local_24 = (undefined1 *)0x6f23ca;
  FUN_00405f54(local_88,PTR_DAT_00401160,3);
  local_24 = (undefined1 *)0x6f23d2;
  FUN_004052dc(&local_58);
  local_24 = (undefined1 *)0x6f23e5;
  FUN_00405f54(local_54,PTR_DAT_00401160,5);
  return;
}

