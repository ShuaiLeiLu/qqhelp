// rea decompile_all
// name: FUN_005e3f28
// address: 0x5e3f28
// body: available
// range: 0x5e3f28-0x5e3fa0 inclusive
// range: 0x5e3fda-0x5e3ffa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3f46 (push 0x5e3ffb followed by fs-segment stack chaining); handler 0x5e3ffb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3f62 (push 0x5e3fa1 followed by fs-segment stack chaining); handler 0x5e3fa1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e3f28(int param_1,int param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_005e3ffb;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_28 = (undefined1 *)0x5e3f57;
  local_8 = param_1;
  FUN_005e47e0(*(undefined4 *)(param_1 + 4),&local_c);
  puStack_2c = &LAB_005e3fa1;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  for (iVar3 = 0; (puVar2 = puStack_28, local_c != 0 && ((0 < param_2 || (iVar3 < param_2))));
      iVar3 = iVar3 + 1) {
    piVar1 = *(int **)(*(int *)(local_8 + 0xc) + 0xc);
    (**(code **)(*piVar1 + 0x38))(piVar1,local_c);
    FUN_005e47e0(*(undefined4 *)(local_8 + 4),&local_c);
  }
  *in_FS_OFFSET = uStack_30;
  iVar3 = **(int **)(local_8 + 0xc);
  puStack_28 = (undefined1 *)0x5e3fe5;
  (**(code **)(iVar3 + 0xc))(*(int **)(local_8 + 0xc),iVar3,puVar2);
  puVar2 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005e4002;
  puStack_20 = (undefined1 *)0x5e3ffa;
  FUN_004052dc(&local_c,uStack_24,puVar2);
  return;
}

