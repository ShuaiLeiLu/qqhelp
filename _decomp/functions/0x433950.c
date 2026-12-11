// rea decompile_all
// name: FUN_00433950
// address: 0x433950
// body: available
// range: 0x433950-0x4339e0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00433950(undefined4 param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined1 local_a9 [61];
  undefined4 local_6c;
  int local_68;
  int local_64;
  undefined1 *local_60;
  undefined1 *local_5c;
  int *local_58;
  undefined1 local_54 [76];
  undefined4 local_8;
  
  local_58 = param_2;
  local_8 = param_1;
  do {
    FUN_00433864();
    local_68 = FUN_004338bc();
    local_5c = local_54;
    local_60 = local_a9;
    iVar2 = 0;
    if (0 < local_68) {
      do {
        local_6c = FUN_0043370c(local_5c,&local_64);
        iVar1 = 0;
        while (0 < local_64) {
          *local_60 = local_a9[iVar1 + 0x3d];
          local_60 = local_60 + 1;
          local_64 = local_64 + -1;
          iVar1 = iVar1 + 1;
        }
        local_5c = local_5c + 4;
        iVar2 = iVar2 + 4;
      } while (iVar2 < local_68);
    }
    (**(code **)(*local_58 + 0x10))(local_58,local_a9,(int)local_60 - (int)local_a9);
  } while (local_68 != 0);
  return;
}

