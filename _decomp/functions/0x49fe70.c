// rea decompile_all
// name: FUN_0049fe70
// address: 0x49fe70
// body: available
// range: 0x49fe70-0x4a0173 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049fe70(void)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined2 *puVar3;
  undefined2 uVar4;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int *local_64;
  undefined *local_5c;
  undefined4 *local_58;
  int *local_54;
  undefined *local_4c;
  undefined4 *local_48;
  undefined *local_3c;
  undefined2 *local_34;
  undefined2 *local_30;
  undefined2 *local_24;
  undefined2 local_20 [7];
  short local_12;
  short local_10;
  short local_e;
  
  if (DAT_007778ac == 0) {
    local_70 = 0;
    local_6c = 0;
    local_58 = &DAT_00777724;
    local_64 = &DAT_0078c88c;
    do {
      *local_64 = local_70;
      local_5c = &DAT_0078c78c + local_70;
      for (local_78 = 0; local_78 < 1 << ((byte)*local_58 & 0x1f); local_78 = local_78 + 1) {
        *local_5c = (undefined1)local_6c;
        local_70 = local_70 + 1;
        local_5c = local_5c + 1;
      }
      local_6c = local_6c + 1;
      local_58 = local_58 + 1;
      local_64 = local_64 + 1;
    } while (local_6c < 0x1c);
    (&DAT_0078c78b)[local_70] = (undefined1)local_6c;
    local_68 = 0;
    local_6c = 0;
    local_48 = &DAT_00777798;
    local_54 = &DAT_0078c900;
    do {
      *local_54 = local_68;
      local_4c = &DAT_0078c58c + local_68;
      for (local_78 = 0; local_78 < 1 << ((byte)*local_48 & 0x1f); local_78 = local_78 + 1) {
        *local_4c = (undefined1)local_6c;
        local_68 = local_68 + 1;
        local_4c = local_4c + 1;
      }
      local_6c = local_6c + 1;
      local_48 = local_48 + 1;
      local_54 = local_54 + 1;
    } while (local_6c < 0x10);
    local_68 = local_68 >> 7;
    puVar1 = &DAT_00777798 + local_6c;
    piVar2 = &DAT_0078c900 + local_6c;
    for (; local_6c < 0x1e; local_6c = local_6c + 1) {
      *piVar2 = local_68 << 7;
      local_3c = &DAT_0078c68c + local_68;
      for (local_78 = 0; local_78 < 1 << ((char)*puVar1 - 7U & 0x1f); local_78 = local_78 + 1) {
        *local_3c = (undefined1)local_6c;
        local_68 = local_68 + 1;
        local_3c = local_3c + 1;
      }
      puVar1 = puVar1 + 1;
      piVar2 = piVar2 + 1;
    }
    local_34 = local_20;
    local_74 = 0;
    do {
      *local_34 = 0;
      local_74 = local_74 + 1;
      local_34 = local_34 + 1;
    } while (local_74 < 0x10);
    local_78 = 0;
    local_30 = &DAT_0078c096;
    do {
      *local_30 = 8;
      local_78 = local_78 + 1;
      local_30 = local_30 + 2;
      local_10 = local_10 + 1;
    } while (local_78 < 0x90);
    puVar3 = &DAT_0078c096 + local_78 * 2;
    for (; local_78 < 0x100; local_78 = local_78 + 1) {
      *puVar3 = 9;
      puVar3 = puVar3 + 2;
      local_e = local_e + 1;
    }
    puVar3 = &DAT_0078c096 + local_78 * 2;
    for (; local_78 < 0x118; local_78 = local_78 + 1) {
      *puVar3 = 7;
      puVar3 = puVar3 + 2;
      local_12 = local_12 + 1;
    }
    puVar3 = &DAT_0078c096 + local_78 * 2;
    for (; local_78 < 0x120; local_78 = local_78 + 1) {
      *puVar3 = 8;
      puVar3 = puVar3 + 2;
      local_10 = local_10 + 1;
    }
    FUN_004a079c(&DAT_0078c094,0x11f,local_20);
    local_78 = 0;
    local_24 = &DAT_0078c516;
    do {
      *local_24 = 5;
      uVar4 = FUN_004a2c20(local_78,5);
      local_24[-1] = uVar4;
      local_78 = local_78 + 1;
      local_24 = local_24 + 2;
    } while (local_78 < 0x1e);
    DAT_007778ac = 1;
  }
  return;
}

