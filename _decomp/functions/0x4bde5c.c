// rea decompile_all
// name: FUN_004bde5c
// address: 0x4bde5c
// body: available
// range: 0x4bde5c-0x4bdf57 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004bde5c(int param_1,undefined4 *param_2,undefined4 param_3,byte param_4,int param_5,
                 undefined2 *param_6)

{
  byte bVar1;
  undefined2 uVar2;
  uint uVar3;
  byte local_16;
  byte local_15;
  byte *local_10;
  
  local_10 = (byte *)*param_2;
  uVar3 = 0x80;
  bVar1 = *(byte *)(param_1 + 5);
  local_15 = ~(('\x01' << (8 - bVar1 & 0x1f)) - 1U);
  local_16 = 8;
  for (; param_5 != 0; param_5 = param_5 + -1) {
    if ((param_4 & (byte)uVar3) != 0) {
      local_16 = local_16 - bVar1;
      uVar2 = FUN_004b934c((*local_10 & local_15) >> (local_16 & 0x1f),0xffff,
                           ('\x01' << (bVar1 & 0x1f)) + -1);
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        *param_6 = uVar2;
      }
      else {
        *param_6 = CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8));
      }
      if (local_16 == 0) {
        local_16 = 8;
        local_10 = local_10 + 1;
      }
      local_15 = local_15 << (8 - bVar1 & 0x1f) | local_15 >> (bVar1 & 0x1f);
    }
    uVar3 = (uint)(byte)((byte)(uVar3 >> 1) | (byte)(uVar3 << 7));
    param_6 = param_6 + 1;
  }
  return;
}

