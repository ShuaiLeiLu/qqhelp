// rea decompile_all
// name: FUN_00584680
// address: 0x584680
// body: available
// range: 0x584680-0x58474d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00584680(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  
  iVar2 = FUN_00584de8(*(undefined4 *)(param_1 + 0x14),*(undefined4 *)(param_2 + 0x14));
  if ((iVar2 == 0) &&
     (iVar2 = FUN_00584dd0(CONCAT31((int3)((uint)*(undefined1 **)(param_1 + 0x10) >> 8),
                                    **(undefined1 **)(param_1 + 0x10)),
                           **(undefined1 **)(param_2 + 0x10)), iVar2 == 0)) {
    iVar2 = *(int *)(param_1 + 0x14);
    local_20 = *(undefined1 **)(param_1 + 0x10);
    local_1c = *(undefined1 **)(param_2 + 0x10);
    cVar1 = FUN_0040c8e0(local_20,local_1c,iVar2);
    if (cVar1 == '\0') {
      local_18 = local_20 + iVar2;
      local_14 = local_1c + iVar2;
      do {
        local_18 = local_18 + -1;
        local_14 = local_14 + -1;
        if (local_20 == local_18) {
          return 0;
        }
        iVar2 = FUN_00584dd0(CONCAT31((int3)((uint)local_18 >> 8),*local_18),*local_14);
        if (iVar2 != 0) {
          return iVar2;
        }
        local_20 = local_20 + 1;
        local_1c = local_1c + 1;
        if (local_20 == local_18) {
          return 0;
        }
        iVar2 = FUN_00584dd0(CONCAT31((int3)((uint)local_20 >> 8),*local_20),*local_1c);
      } while (iVar2 == 0);
    }
    else {
      iVar2 = 0;
    }
  }
  return iVar2;
}

