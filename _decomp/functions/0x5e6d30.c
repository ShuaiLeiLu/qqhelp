// rea decompile_all
// name: FUN_005e6d30
// address: 0x5e6d30
// body: available
// range: 0x5e6d30-0x5e6db9 inclusive
// range: 0x5e6dc1-0x5e6dc8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e6d5d (push 0x5e6dba followed by fs-segment stack chaining); handler 0x5e6dba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e6d30(int *param_1,undefined1 param_2,undefined1 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x5e6d4f;
  iVar2 = FUN_005ecc80(PTR_PTR_005e5004,1);
  puStack_1c = &LAB_005e6dba;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  uVar4 = 0;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = (**(code **)(*param_1 + 0xc))(param_1,iVar2,param_2,0,param_3);
  if (iVar3 < 0) {
    FUN_004059e8(param_4);
    FUN_00404cfc();
    return;
  }
  if (*(int *)(iVar2 + 8) < 1) {
    FUN_004059e8(param_4);
  }
  else {
    FUN_00405b38(param_4,*(undefined4 *)(iVar2 + 4));
  }
  uVar1 = uStack_20;
  *in_FS_OFFSET = uVar4;
  uStack_20 = 0x5e6dc1;
  FUN_004043ac(iVar2,uVar4,uVar1);
  return;
}

