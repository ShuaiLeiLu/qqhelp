// rea decompile_all
// name: FUN_0049fc1c
// address: 0x49fc1c
// body: available
// range: 0x49fc1c-0x49fde2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_0049fc1c(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined1 local_4e4 [32];
  undefined1 *local_4c4;
  undefined4 local_4c0;
  undefined4 *local_4bc;
  undefined4 local_4ac [288];
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 *local_24;
  undefined4 *local_20;
  undefined4 *local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 *local_8;
  
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if (DAT_00777690 == 0) {
    local_18 = 0x212;
    local_4c4 = &LAB_0049fbe4;
    local_4bc = &local_18;
    local_4c0 = 0;
    local_1c = local_4ac;
    local_14 = 0;
    do {
      *local_1c = 8;
      local_14 = local_14 + 1;
      local_1c = local_1c + 1;
    } while (local_14 < 0x90);
    local_20 = local_4ac + local_14;
    for (; local_14 < 0x100; local_14 = local_14 + 1) {
      *local_20 = 9;
      local_20 = local_20 + 1;
    }
    local_24 = local_4ac + local_14;
    for (; local_14 < 0x118; local_14 = local_14 + 1) {
      *local_24 = 7;
      local_24 = local_24 + 1;
    }
    local_28 = local_4ac + local_14;
    for (; local_14 < 0x120; local_14 = local_14 + 1) {
      *local_28 = 8;
      local_28 = local_28 + 1;
    }
    DAT_0078c084 = 7;
    FUN_0049f4e4(local_4ac,0x120,0x101,local_4e4,&DAT_0078c084,&DAT_0078c08c,&DAT_00777524,
                 &DAT_007774a8);
    local_2c = local_4ac;
    local_14 = 0;
    do {
      *local_2c = 5;
      local_14 = local_14 + 1;
      local_2c = local_2c + 1;
    } while (local_14 < 0x1e);
    DAT_0078c088 = 5;
    FUN_0049f4e4(local_4ac,0x1e,0,local_4e4,&DAT_0078c088,&DAT_0078c090,&DAT_00777618,&DAT_007775a0)
    ;
    DAT_00777690 = 1;
  }
  *local_8 = DAT_0078c084;
  *local_c = DAT_0078c088;
  *local_10 = DAT_0078c08c;
  *param_4 = DAT_0078c090;
  return 0;
}

