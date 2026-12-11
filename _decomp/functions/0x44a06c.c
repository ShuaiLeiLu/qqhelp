// rea decompile_all
// name: FUN_0044a06c
// address: 0x44a06c
// body: available
// range: 0x44a06c-0x44a0f9 inclusive
// range: 0x44a101-0x44a107 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44a0bc (push 0x44a0fa followed by fs-segment stack chaining); handler 0x44a0fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a06c(int *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x44a083;
  iVar2 = (**(code **)(*param_1 + 0xd0))();
  puStack_1c = (undefined1 *)0x44a090;
  iVar3 = (**(code **)(*param_1 + 0xcc))();
  puStack_1c = (undefined1 *)0x44a09d;
  FUN_004053cc(param_2,0,iVar3);
  if (iVar3 == 0) {
    return;
  }
  puStack_1c = (undefined1 *)0x44a0a8;
  iVar4 = FUN_0045a124(param_1);
  puStack_1c = (undefined1 *)0x44a0ae;
  iVar4 = FUN_0040dfd8(iVar4 + 1);
  puStack_20 = &LAB_0044a0fa;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  uVar5 = FUN_0040dfec(iVar4);
  FUN_0045a134(param_1,iVar4,uVar5);
  FUN_00403188(iVar4 + iVar2,*param_2,iVar3);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x44a101;
  puStack_20 = (undefined1 *)0x44a0f9;
  FUN_0040e034(iVar4,uStack_24,puVar1);
  return;
}

