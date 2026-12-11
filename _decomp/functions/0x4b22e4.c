// rea decompile_all
// name: FUN_004b22e4
// address: 0x4b22e4
// body: available
// range: 0x4b22e4-0x4b2594 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_004b22e4(uint param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  
  param_1 = ~param_1;
  for (; (param_3 != 0 && (((uint)param_2 & 3) != 0)); param_2 = (uint *)((int)param_2 + 1)) {
    param_1 = *(uint *)(&DAT_007788a8 + (((byte)*param_2 ^ param_1) & 0xff) * 4) ^ param_1 >> 8;
    param_3 = param_3 - 1;
  }
  for (; 0x1f < param_3; param_3 = param_3 - 0x20) {
    param_1 = param_1 ^ *param_2;
    uVar1 = *(uint *)(&DAT_007794a8 + (param_1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (param_1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (param_1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (param_1 >> 0x18) * 4) ^ param_2[1];
    uVar1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4) ^ param_2[2];
    uVar1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4) ^ param_2[3];
    uVar1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4) ^ param_2[4];
    uVar1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4) ^ param_2[5];
    uVar1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4) ^ param_2[6];
    uVar1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
            *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4) ^ param_2[7];
    param_2 = param_2 + 8;
    param_1 = *(uint *)(&DAT_007794a8 + (uVar1 & 0xff) * 4) ^
              *(uint *)(&DAT_007790a8 + (uVar1 >> 8 & 0xff) * 4) ^
              *(uint *)(&DAT_00778ca8 + (uVar1 >> 0x10 & 0xff) * 4) ^
              *(uint *)(&DAT_007788a8 + (uVar1 >> 0x18) * 4);
  }
  for (; 3 < param_3; param_3 = param_3 - 4) {
    param_1 = param_1 ^ *param_2;
    param_2 = param_2 + 1;
    param_1 = *(uint *)(&DAT_007794a8 + (param_1 & 0xff) * 4) ^
              *(uint *)(&DAT_007790a8 + (param_1 >> 8 & 0xff) * 4) ^
              *(uint *)(&DAT_00778ca8 + (param_1 >> 0x10 & 0xff) * 4) ^
              *(uint *)(&DAT_007788a8 + (param_1 >> 0x18) * 4);
  }
  for (; param_3 != 0; param_3 = param_3 - 1) {
    uVar1 = *param_2;
    param_2 = (uint *)((int)param_2 + 1);
    param_1 = *(uint *)(&DAT_007788a8 + (((byte)uVar1 ^ param_1) & 0xff) * 4) ^ param_1 >> 8;
  }
  return ~param_1;
}

