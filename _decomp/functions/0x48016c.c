// rea decompile_all
// name: FUN_0048016c
// address: 0x48016c
// body: available
// range: 0x48016c-0x4801ef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4801aa (push 0x4801f0 followed by fs-segment stack chaining); handler 0x4801f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0048016c(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined4 local_20;
  
  for (iVar1 = param_3; -1 < iVar1; iVar1 = iVar1 + -1) {
  }
  puVar2 = (undefined4 *)((int)register0x00000010 + -0x1c);
  local_20 = (undefined1 *)0x48019f;
  FUN_00406094((int)register0x00000010 + -0x1c,PTR_DAT_00401144,param_3 + 1);
  puStack_24 = &LAB_004801f0;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (-1 < param_3) {
    iVar1 = param_3 + 1;
    bVar3 = true;
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      FUN_004056e8(param_1,*puVar2);
      if (bVar3) break;
      puVar2 = puVar2 + 1;
      iVar1 = iVar1 + -1;
      bVar3 = iVar1 == 0;
    } while (!bVar3);
  }
  *in_FS_OFFSET = uStack_28;
  local_20 = &LAB_004801f7;
  puStack_24 = (undefined1 *)0x4801ef;
  FUN_00405f54((int)register0x00000010 + -0x1c,PTR_DAT_00401144,param_3 + 1);
  return;
}

