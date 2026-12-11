// rea decompile_all
// name: FUN_0060b8f4
// address: 0x60b8f4
// body: available
// range: 0x60b8f4-0x60bb24 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0060b8f4(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  byte local_20;
  uint local_1c;
  uint local_18;
  byte local_14;
  undefined1 local_12;
  char local_10 [4];
  
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 2) != 0) {
    iVar6 = *(int *)(param_1 + 0x20);
    uVar4 = 0;
    do {
      if (uVar4 < *(uint *)(param_1 + 0x24)) {
        local_14 = '\0';
      }
      else {
        local_14 = *(char *)(*(int *)(param_1 + 0x3c) + (uVar4 - *(uint *)(param_1 + 0x24)));
      }
      *(byte *)(*(int *)(param_1 + 0x2c) + uVar4) =
           *(char *)(*(int *)(param_1 + 0x3c) + uVar4) - local_14;
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 4) != 0) {
    iVar6 = *(int *)(param_1 + 0x20);
    iVar5 = 0;
    do {
      *(char *)(*(int *)(param_1 + 0x30) + iVar5) =
           *(char *)(*(int *)(param_1 + 0x3c) + iVar5) - *(char *)(*(int *)(param_1 + 0x28) + iVar5)
      ;
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 8) != 0) {
    iVar6 = *(int *)(param_1 + 0x20);
    uVar4 = 0;
    do {
      if (uVar4 < *(uint *)(param_1 + 0x24)) {
        local_14 = 0;
      }
      else {
        local_14 = *(byte *)(*(int *)(param_1 + 0x3c) + (uVar4 - *(uint *)(param_1 + 0x24)));
      }
      *(char *)(*(int *)(param_1 + 0x34) + uVar4) =
           *(char *)(*(int *)(param_1 + 0x3c) + uVar4) -
           (char)((uint)*(byte *)(*(int *)(param_1 + 0x28) + uVar4) + (uint)local_14 >> 1);
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  if ((*(byte *)(*(int *)(param_1 + 0xc) + 300) & 0x10) != 0) {
    local_14 = 0;
    local_12 = 0;
    iVar6 = *(int *)(param_1 + 0x20);
    uVar4 = 0;
    do {
      if (*(uint *)(param_1 + 0x24) <= uVar4) {
        local_14 = *(undefined1 *)(*(int *)(param_1 + 0x3c) + (uVar4 - *(uint *)(param_1 + 0x24)));
        local_12 = *(undefined1 *)(*(int *)(param_1 + 0x28) + (uVar4 - *(int *)(param_1 + 0x24)));
      }
      cVar1 = FUN_006082ec(CONCAT31((int3)((uint)*(int *)(param_1 + 0x28) >> 8),local_14),
                           *(undefined1 *)(*(int *)(param_1 + 0x28) + uVar4),local_12);
      *(char *)(*(int *)(param_1 + 0x38) + uVar4) =
           *(char *)(*(int *)(param_1 + 0x3c) + uVar4) - cVar1;
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  FUN_00408b14(*(undefined4 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x3c),
               *(undefined4 *)(param_1 + 0x20));
  local_1c = *(uint *)(param_1 + 0xc);
  if ((DAT_0060bb28 == *(char *)(local_1c + 300)) ||
     (local_1c = *(uint *)(param_1 + 0xc), DAT_0060bb2c == *(char *)(local_1c + 300))) {
    local_20 = 0;
  }
  else {
    local_18 = 0;
    local_20 = 0;
    uVar4 = 0;
    do {
      local_1c = *(uint *)(param_1 + 0xc);
      bVar3 = (byte)uVar4;
      bVar7 = bVar3 < 7;
      if (bVar3 < 8) {
        bVar7 = (*(byte *)(local_1c + 300 + ((int)(uVar4 & 0x7f) >> 3)) >> (uVar4 & 7) & 1) != 0;
      }
      if (bVar7) {
        local_1c = 0;
        uVar2 = FUN_00403da4(local_10,uVar4,1);
        if (local_10[0] == *(char *)(*(int *)(param_1 + 0xc) + 300)) {
          local_1c = CONCAT31((int3)((uint)uVar2 >> 8),local_10[0]);
          local_20 = bVar3;
          break;
        }
        if (1 < *(int *)(param_1 + 0x20) - 1U) {
          iVar5 = *(int *)(param_1 + 0x20) + -2;
          iVar6 = 2;
          do {
            if ((*(char *)(*(int *)(param_1 + 0x28 + uVar4 * 4) + iVar6) ==
                 *(char *)(*(int *)(param_1 + 0x28 + uVar4 * 4) + -1 + iVar6)) ||
               (*(char *)(*(int *)(param_1 + 0x28 + uVar4 * 4) + iVar6) ==
                *(char *)(*(int *)(param_1 + 0x28 + uVar4 * 4) + -2 + iVar6))) {
              local_1c = local_1c + 1;
            }
            iVar6 = iVar6 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        if (local_18 < local_1c) {
          local_18 = local_1c;
          local_20 = bVar3;
        }
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 != 5);
  }
  return CONCAT31((int3)(local_1c >> 8),local_20);
}

