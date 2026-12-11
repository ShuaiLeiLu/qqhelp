// rea decompile_all
// name: FUN_005e3740
// address: 0x5e3740
// body: available
// range: 0x5e3740-0x5e381e inclusive
// range: 0x5e382e-0x5e386e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e375e (push 0x5e386f followed by fs-segment stack chaining); handler 0x5e386f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e37ab (push 0x5e381f followed by fs-segment stack chaining); handler 0x5e381f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e3740(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_24 = &LAB_005e386f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x5e3778;
  local_8 = param_1;
  FUN_005cbfa8(*(undefined4 *)(param_1 + 0xc0),*(undefined4 *)(param_1 + 0xb8));
  puStack_2c = (undefined1 *)0x5e3789;
  iVar2 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0xc) + 0x14))();
  if (iVar2 < 1) {
    if (*(int *)(*(int *)(local_8 + 0xc0) + 0x10) != 0) {
      puStack_2c = (undefined1 *)0x5e3854;
      FUN_00405330(local_8 + 0x10,*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x10));
    }
    puVar1 = puStack_20;
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_005e3876;
    puStack_24 = (undefined1 *)0x5e386e;
    FUN_00405300(&local_14,2,puVar1);
    return;
  }
  puStack_2c = (undefined1 *)0x5e379d;
  local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_30 = &LAB_005e381f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005c44fc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0xc),local_c);
  iVar2 = (**(code **)(*local_c + 0x14))();
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      FUN_0042a698(local_c,iVar3,&local_10);
      if (local_10 != 0) {
        FUN_0059aadc(local_c,iVar3,&local_14);
        FUN_005c4cbc(*(undefined4 *)(local_8 + 0xc),local_10,local_14);
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &DAT_005e3826;
  puStack_30 = (undefined1 *)0x5e381e;
  FUN_004043ac(local_c,uStack_34,puVar1);
  return;
}

