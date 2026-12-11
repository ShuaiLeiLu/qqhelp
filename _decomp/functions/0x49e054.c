// rea decompile_all
// name: FUN_0049e054
// address: 0x49e054
// body: available
// range: 0x49e054-0x49e256 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049e054(int *param_1)

{
  uint uVar1;
  ushort uVar2;
  int iVar3;
  uint local_14;
  ushort *local_c;
  uint local_8;
  short local_4;
  
  uVar1 = *(uint *)((int)param_1 + 0x1e);
  while( true ) {
    local_8 = (*(int *)((int)param_1 + 0x2e) - *(int *)((int)param_1 + 0x66)) -
              *(int *)((int)param_1 + 0x5e);
    if (((local_8 == 0) && (*(int *)((int)param_1 + 0x5e) == 0)) &&
       (*(int *)((int)param_1 + 0x66) == 0)) {
      local_8 = uVar1;
    }
    else if (local_8 == 0xffffffff) {
      local_8 = 0xfffffffe;
    }
    else if (*(int *)((int)param_1 + 0x1e) + -0x106 + uVar1 <= *(uint *)((int)param_1 + 0x5e)) {
      FUN_0049c9e4();
      *(int *)((int)param_1 + 0x62) = *(int *)((int)param_1 + 0x62) - uVar1;
      *(int *)((int)param_1 + 0x5e) = *(int *)((int)param_1 + 0x5e) - uVar1;
      *(int *)((int)param_1 + 0x4e) = *(int *)((int)param_1 + 0x4e) - uVar1;
      local_14 = *(int *)((int)param_1 + 0x3e);
      local_c = (ushort *)(local_14 * 2 + *(int *)((int)param_1 + 0x36));
      do {
        local_c = local_c + -1;
        local_4 = (short)uVar1;
        if (*local_c < uVar1) {
          uVar2 = 0;
        }
        else {
          uVar2 = *local_c - local_4;
        }
        *local_c = uVar2;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
      local_c = (ushort *)(uVar1 * 2 + *(int *)((int)param_1 + 0x32));
      local_14 = uVar1;
      do {
        local_c = local_c + -1;
        if (*local_c < uVar1) {
          uVar2 = 0;
        }
        else {
          uVar2 = *local_c - local_4;
        }
        *local_c = uVar2;
        local_14 = local_14 - 1;
      } while (local_14 != 0);
      local_8 = local_8 + uVar1;
    }
    if (*(int *)(*param_1 + 4) == 0) break;
    iVar3 = FUN_0049dc28(*param_1,*(int *)((int)param_1 + 0x2a) + *(int *)((int)param_1 + 0x5e) +
                                  *(int *)((int)param_1 + 0x66),local_8);
    *(int *)((int)param_1 + 0x66) = *(int *)((int)param_1 + 0x66) + iVar3;
    if (2 < *(uint *)((int)param_1 + 0x66)) {
      *(uint *)((int)param_1 + 0x3a) =
           (uint)*(byte *)(*(int *)((int)param_1 + 0x2a) + *(int *)((int)param_1 + 0x5e));
      *(uint *)((int)param_1 + 0x3a) =
           (*(int *)((int)param_1 + 0x3a) << ((byte)*(undefined4 *)((int)param_1 + 0x4a) & 0x1f) ^
           (uint)*(byte *)(*(int *)((int)param_1 + 0x2a) + 1 + *(int *)((int)param_1 + 0x5e))) &
           *(uint *)((int)param_1 + 0x46);
    }
    if (0x105 < *(uint *)((int)param_1 + 0x66)) {
      return;
    }
    if (*(int *)(*param_1 + 4) == 0) {
      return;
    }
  }
  return;
}

