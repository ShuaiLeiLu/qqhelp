// rea decompile_all
// name: FUN_006975d0
// address: 0x6975d0
// body: available
// range: 0x6975d0-0x697749 inclusive
// range: 0x697754-0x69778e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6975ea (push 0x69778f followed by fs-segment stack chaining); handler 0x69778f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6975f8 (push 0x69774a followed by fs-segment stack chaining); handler 0x69774a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006975d0(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_0069778f;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uVar5 = 1;
  puStack_38 = &LAB_0069774a;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  FUN_00696de0(param_1);
  FUN_005e5b04(&DAT_006977a4,&local_8);
  (**(code **)(*local_8 + 0x38))(local_8,&DAT_006977b0);
  FUN_00405b74(&local_c,DAT_0078d9dc);
  (**(code **)(*local_8 + 0x50))(local_8,&DAT_006977b8,local_c);
  uVar2 = FUN_0040d2cc(*(undefined4 *)PTR_DAT_0078762c);
  (**(code **)(*local_8 + 0x38))(local_8,&DAT_006977c0,*local_8,uVar2,extraout_EDX);
  FUN_004056e8(DAT_0078d9e0,&DAT_006977cc);
  if (!(bool)uVar5) {
    uVar5 = 1;
    iVar3 = FUN_0040d250(DAT_0078d9e0);
    (**(code **)(*local_8 + 0x38))(local_8,&DAT_006977d4,*local_8,iVar3,iVar3 >> 0x1f);
  }
  FUN_004056e8(DAT_0078d9e4,&DAT_006977cc);
  if (!(bool)uVar5) {
    uVar5 = 1;
    iVar3 = FUN_0040d250(DAT_0078d9e4);
    (**(code **)(*local_8 + 0x38))(local_8,&DAT_006977e0,*local_8,iVar3,iVar3 >> 0x1f);
  }
  FUN_004056e8(DAT_0078d9e8,&DAT_006977cc);
  if (!(bool)uVar5) {
    uVar4 = FUN_0040d2cc(DAT_0078d9e8);
    (**(code **)(*local_8 + 0x38))(local_8,&LAB_006977ec,*local_8,uVar4,extraout_EDX_00);
  }
  if ((*(char *)(*(int *)(param_1 + 0x304) + 0x30) != '\0') &&
     (iVar3 = (**(code **)(*local_8 + 0x34))(local_8,&DAT_006977c0),
     extraout_EDX_01 != 0 || iVar3 != 0)) {
    (**(code **)(*local_8 + 0x8c))(local_8,&local_18);
    FUN_00405564(&local_14,local_18);
    FUN_00582684(local_14,&local_10);
    FUN_006271c0(*(undefined4 *)(*(int *)(param_1 + 0x304) + 0x90),local_10);
  }
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_8,uVar2,1);
  puVar1 = puStack_38;
  *in_FS_OFFSET = 0;
  puStack_38 = &LAB_00697796;
  uStack_3c = 0x697771;
  FUN_004059e8(&local_18,0,puVar1);
  uStack_3c = 0x69777e;
  FUN_00405300(&local_14,2);
  uStack_3c = 0x697786;
  FUN_004059e8(&local_c);
  uStack_3c = 0x69778e;
  FUN_00407300(&local_8);
  return;
}

