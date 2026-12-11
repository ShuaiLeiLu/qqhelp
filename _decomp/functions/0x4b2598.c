// rea decompile_all
// name: FUN_004b2598
// address: 0x4b2598
// body: available
// range: 0x4b2598-0x4b28ce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004b2598(uint param_1,byte *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  
  uVar2 = ~((param_1 >> 0x18) + (param_1 >> 8 & 0xff00) + (param_1 & 0xff00) * 0x100 +
           param_1 * 0x1000000);
  for (; (param_3 != 0 && (((uint)param_2 & 3) != 0)); param_2 = param_2 + 1) {
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 >> 0x18 ^ (uint)*param_2) * 4) ^ uVar2 << 8;
    param_3 = param_3 - 1;
  }
  puVar3 = (uint *)(param_2 + -4);
  for (; 0x1f < param_3; param_3 = param_3 - 0x20) {
    uVar2 = uVar2 ^ puVar3[1];
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ puVar3[2];
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ puVar3[3];
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ puVar3[4];
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ puVar3[5];
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ puVar3[6];
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ puVar3[7];
    puVar3 = puVar3 + 8;
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4) ^ *puVar3;
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4);
  }
  for (; 3 < param_3; param_3 = param_3 - 4) {
    puVar3 = puVar3 + 1;
    uVar2 = uVar2 ^ *puVar3;
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 & 0xff) * 4) ^
            *(uint *)(&DAT_00779ca8 + (uVar2 >> 8 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a0a8 + (uVar2 >> 0x10 & 0xff) * 4) ^
            *(uint *)(&DAT_0077a4a8 + (uVar2 >> 0x18) * 4);
  }
  puVar3 = puVar3 + 1;
  for (; param_3 != 0; param_3 = param_3 - 1) {
    uVar1 = *puVar3;
    puVar3 = (uint *)((int)puVar3 + 1);
    uVar2 = *(uint *)(&DAT_007798a8 + (uVar2 >> 0x18 ^ (uint)(byte)uVar1) * 4) ^ uVar2 << 8;
  }
  uVar2 = ~uVar2;
  return (uVar2 >> 0x18) + (uVar2 >> 8 & 0xff00) + (uVar2 & 0xff00) * 0x100 + uVar2 * 0x1000000;
}

