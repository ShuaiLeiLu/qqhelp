// rea decompile_all
// name: FUN_005aeee8
// address: 0x5aeee8
// body: available
// range: 0x5aeee8-0x5af019 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5aef03 (push 0x5af037 followed by fs-segment stack chaining); handler 0x5af037 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5aef57 (push 0x5af01a followed by fs-segment stack chaining); handler 0x5af01a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005aeee8(DWORD param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  DWORD dwMilliseconds;
  DWORD DVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_005af037;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_28 = (undefined1 *)0x5aef10;
  cVar2 = FUN_005a47f0(PTR_PTR_005a458c);
  if (cVar2 == '\0') {
    uVar3 = 0x7d;
  }
  else {
    puStack_28 = (undefined1 *)0x5aef28;
    uVar3 = FUN_00598624(*(undefined4 *)(*(int *)PTR_DAT_00787750 + 0x34),0x7d);
  }
  puStack_28 = (undefined1 *)0x5aef49;
  local_8 = FUN_005af320(PTR_LAB_005aee08,1,*(undefined4 *)(*(int *)(param_4 + -4) + 0xd8));
  puStack_2c = &LAB_005af01a;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_005a47f0(PTR_PTR_005a458c);
  if (cVar2 == '\0') {
    WaitForSingleObject(*(HANDLE *)(local_8 + 4),param_1);
  }
  else {
    while ((0 < (int)param_1 && (*(char *)(local_8 + 0xd) == '\0'))) {
      dwMilliseconds = FUN_00598624(param_1,uVar3);
      DVar4 = WaitForSingleObject(*(HANDLE *)(local_8 + 4),dwMilliseconds);
      if (DVar4 != 0x102) break;
      FUN_005a472c(PTR_PTR_005a458c,1,0);
      param_1 = param_1 - dwMilliseconds;
    }
  }
  if (*(char *)(local_8 + 0xd) == '\0') {
    FUN_0043221c(local_8);
    (**(code **)(**(int **)(param_4 + -4) + 0x7c))();
    FUN_00432224(local_8);
    FUN_004077e0(PTR_PTR_00786f70,&local_c);
    FUN_00594e4c(PTR_PTR_005a6ed8,1,local_c);
    FUN_00404c50();
  }
  else {
    FUN_005af3f0(local_8);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005af021;
  puStack_2c = (undefined1 *)0x5af019;
  FUN_004043ac(local_8,uStack_30,puVar1);
  return;
}

