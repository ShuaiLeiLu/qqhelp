// rea decompile_all
// name: FUN_004bdd34
// address: 0x4bdd34
// body: available
// range: 0x4bdd34-0x4bde5b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_004bdd34(int param_1,undefined4 *param_2,undefined4 param_3,byte param_4,uint param_5,
                 byte *param_6)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined2 uVar7;
  uint uVar5;
  uint uVar6;
  undefined2 uVar8;
  undefined4 unaff_EBX;
  byte local_14;
  byte local_12;
  char local_11;
  undefined2 *local_10;
  
  local_10 = (undefined2 *)*param_2;
  local_12 = 0x80;
  bVar1 = *(byte *)(param_1 + 6);
  uVar5 = CONCAT31((int3)((uint)unaff_EBX >> 8),bVar1);
  iVar3 = (byte)('\x01' << (8 - bVar1 & 0x1f)) - 1;
  bVar2 = (byte)iVar3;
  uVar4 = CONCAT31((int3)((uint)iVar3 >> 8),'\x01' << (bVar1 & 0x1f)) - 1;
  local_14 = 8 - bVar1;
  uVar6 = CONCAT31((int3)(uVar4 >> 8),local_14);
  while (param_5 != 0) {
    if ((param_4 & local_12) != 0) {
      uVar8 = (undefined2)(uVar5 >> 0x10);
      uVar7 = (undefined2)((uint)local_10 >> 0x10);
      if ((*(byte *)(param_1 + 0x140) & 4) == 0) {
        local_11 = FUN_004b934c(CONCAT22(uVar7,*local_10),uVar4 & 0xff,CONCAT22(uVar8,0xffff));
      }
      else {
        local_11 = FUN_004b934c(CONCAT22(uVar7,CONCAT11((char)*local_10,
                                                        (char)((ushort)*local_10 >> 8))),
                                uVar4 & 0xff,CONCAT22(uVar8,0xffff));
      }
      *param_6 = local_11 << (local_14 & 0x1f) | *param_6 & bVar2;
      local_10 = local_10 + 1;
    }
    local_12 = local_12 >> 1 | local_12 << 7;
    bVar2 = bVar2 << (8 - bVar1 & 0x1f) | bVar2 >> (bVar1 & 0x1f);
    if (local_14 == 0) {
      local_14 = 8 - bVar1;
    }
    else {
      local_14 = local_14 - bVar1;
    }
    param_5 = param_5 - 1;
    uVar5 = (uint)(8 / (ulonglong)bVar1);
    uVar6 = param_5 / uVar5;
    if (param_5 % uVar5 == 0) {
      param_6 = param_6 + 1;
    }
  }
  return uVar6;
}

