// rea decompile_all
// name: FUN_0046e4d0
// address: 0x46e4d0
// body: available
// range: 0x46e4d0-0x46e647 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046e4d0(undefined4 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  UINT UVar3;
  UINT UVar4;
  int local_1c;
  UINT local_18;
  UINT local_14;
  UINT local_10;
  undefined1 local_c [8];
  
  *(undefined4 *)(param_2 + 0xc) = 0;
  local_10 = 0xffffffff;
  local_14 = 0xffffffff;
  local_18 = 0xffffffff;
  iVar2 = GetMenuItemCount(*(HMENU *)(param_2 + 8));
  if (-1 < iVar2 + -1) {
    UVar4 = 0;
    local_1c = iVar2;
    do {
      UVar3 = GetMenuState(*(HMENU *)(param_2 + 8),UVar4,0x400);
      cVar1 = FUN_0046e38c(*(undefined4 *)(param_2 + 8),UVar3,UVar4,*(undefined1 *)(param_2 + 4));
      if (cVar1 != '\0') {
        if ((UVar3 & 2) == 0) {
          if ((int)local_10 < 0) {
            *(undefined4 *)(param_2 + 0xc) = 2;
            local_10 = UVar4;
          }
          else {
            *(undefined4 *)(param_2 + 0xc) = 3;
          }
          if ((UVar3 & 0x80) == 0) {
            if (-1 < (int)local_14) {
              local_18 = UVar4;
            }
          }
          else {
            local_14 = UVar4;
          }
        }
        else if ((int)local_10 < 0) {
          local_10 = 0xfffffffe;
        }
      }
      UVar4 = UVar4 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  if ((int)local_10 < -1) {
    *(undefined4 *)(param_2 + 0xc) = 0x10000;
  }
  else {
    if (((int)local_10 < 0) && (-1 < iVar2 + -1)) {
      UVar4 = 0;
      local_1c = iVar2;
      do {
        UVar3 = GetMenuState(*(HMENU *)(param_2 + 8),UVar4,0x400);
        cVar1 = FUN_0046e3e8(*(undefined4 *)(param_2 + 8),UVar3,UVar4,*(undefined1 *)(param_2 + 4),
                             local_c + 8);
        if (cVar1 != '\0') {
          if ((UVar3 & 2) != 0) {
            *(undefined4 *)(param_2 + 0xc) = 0x10000;
            return;
          }
          if ((int)local_10 < 0) {
            *(undefined4 *)(param_2 + 0xc) = 2;
            local_10 = UVar4;
          }
          else {
            *(undefined4 *)(param_2 + 0xc) = 3;
          }
          if ((UVar3 & 0x80) == 0) {
            if (-1 < (int)local_14) {
              local_18 = UVar4;
            }
          }
          else {
            local_14 = UVar4;
          }
        }
        UVar4 = UVar4 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    if (*(int *)(param_2 + 0xc) == 2) {
      *(UINT *)(param_2 + 0xc) = local_10 | 0x20000;
    }
    else if (*(int *)(param_2 + 0xc) == 3) {
      if ((int)local_18 < 0) {
        local_18 = local_10;
      }
      *(UINT *)(param_2 + 0xc) = local_18 | 0x30000;
    }
  }
  return;
}

