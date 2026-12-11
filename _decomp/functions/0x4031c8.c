// rea decompile_all
// name: FUN_004031c8
// address: 0x4031c8
// body: available
// range: 0x4031c8-0x40332b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte * FUN_004031c8(byte *param_1,int *param_2)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  byte *local_28;
  
  local_28 = param_1;
  while( true ) {
    for (; (pbVar3 = local_28, *local_28 != 0 && (*local_28 < 0x21));
        local_28 = (byte *)CharNextA((LPCSTR)local_28)) {
    }
    if ((*local_28 != 0x22) || (local_28[1] != 0x22)) break;
    local_28 = local_28 + 2;
  }
  pbVar4 = (byte *)0x0;
  while (0x20 < *local_28) {
    if (*local_28 == 0x22) {
      local_28 = (byte *)CharNextA((LPCSTR)local_28);
      while ((*local_28 != 0 && (*local_28 != 0x22))) {
        pbVar2 = (byte *)CharNextA((LPCSTR)local_28);
        pbVar4 = pbVar2 + ((int)pbVar4 - (int)local_28);
        local_28 = pbVar2;
      }
      if (*local_28 != 0) {
        local_28 = (byte *)CharNextA((LPCSTR)local_28);
      }
    }
    else {
      pbVar2 = (byte *)CharNextA((LPCSTR)local_28);
      pbVar4 = pbVar2 + ((int)pbVar4 - (int)local_28);
      local_28 = pbVar2;
    }
  }
  FUN_00405928(param_2,pbVar4);
  iVar1 = *param_2;
  iVar5 = 0;
  local_28 = pbVar3;
  while (0x20 < *local_28) {
    if (*local_28 == 0x22) {
      local_28 = (byte *)CharNextA((LPCSTR)local_28);
      while ((*local_28 != 0 && (*local_28 != 0x22))) {
        pbVar3 = (byte *)CharNextA((LPCSTR)local_28);
        for (; local_28 < pbVar3; local_28 = local_28 + 1) {
          *(byte *)(iVar1 + iVar5) = *local_28;
          iVar5 = iVar5 + 1;
        }
      }
      if (*local_28 != 0) {
        local_28 = (byte *)CharNextA((LPCSTR)local_28);
      }
    }
    else {
      pbVar3 = (byte *)CharNextA((LPCSTR)local_28);
      for (; local_28 < pbVar3; local_28 = local_28 + 1) {
        *(byte *)(iVar1 + iVar5) = *local_28;
        iVar5 = iVar5 + 1;
      }
    }
  }
  return local_28;
}

