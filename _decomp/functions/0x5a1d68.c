// rea decompile_all
// name: FUN_005a1d68
// address: 0x5a1d68
// body: available
// range: 0x5a1d68-0x5a1e0e inclusive
// range: 0x5a1e16-0x5a1e1d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a1d83 (push 0x5a1e0f followed by fs-segment stack chaining); handler 0x5a1e0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_005a1d68(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = 0;
  local_10 = 0;
  puStack_20 = &LAB_005a1e0f;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_c = 0;
  while( true ) {
    puVar3 = &local_c;
    iVar2 = (**(code **)PTR_DAT_00787114)();
    if (iVar2 != -1) {
      if ((0 < iVar2) && (local_14 = local_10, -1 < iVar2 + -1)) {
        do {
          if (*(int *)(local_14 + 0x4c) == 2) {
            local_5 = 1;
            FUN_00404cfc();
            return local_5;
          }
          local_14 = local_14 + 0x174;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      *in_FS_OFFSET = 0;
      uVar1 = FUN_00402f10(local_10,0,puVar3,0x5a1e16);
      return uVar1;
    }
    iVar2 = (**(code **)PTR_DAT_00787520)();
    if (iVar2 != 0x2747) break;
    FUN_00402f30(&local_10,local_c);
  }
  FUN_00404cfc();
  return local_5;
}

