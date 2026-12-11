// rea decompile_all
// name: FUN_0040fdc8
// address: 0x40fdc8
// body: available
// range: 0x40fdc8-0x40ff16 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0040fdc8(short *param_1,ushort *param_2,short *param_3,undefined2 *param_4,
                 undefined4 param_5,undefined4 param_6)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  short sVar7;
  undefined1 local_20 [4];
  int local_1c;
  short local_14;
  ushort local_12;
  short *local_10;
  ushort *local_c;
  short *local_8;
  
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040fa88(local_20,param_2,param_3,param_5,param_6);
  if (local_1c < 1) {
    *local_8 = 0;
    *local_c = 0;
    *local_10 = 0;
    *param_4 = 0;
    uVar5 = 0;
  }
  else {
    iVar6 = local_1c % 7 + 1;
    *param_4 = (short)iVar6;
    sVar7 = 1;
    for (local_1c = local_1c + -1; 0x23ab0 < local_1c; local_1c = local_1c + -0x23ab1) {
      sVar7 = sVar7 + 400;
    }
    FUN_0040c724(local_1c,CONCAT22((short)((uint)iVar6 >> 0x10),0x8eac),&local_14,&local_12);
    if (local_14 == 4) {
      local_14 = 3;
      local_12 = local_12 + 0x8eac;
    }
    sVar1 = local_14 * 100;
    FUN_0040c724(local_12,CONCAT22(extraout_var,0x5b5),&local_14,&local_12);
    sVar2 = local_14 * 4;
    FUN_0040c724(local_12,CONCAT22(extraout_var_00,0x16d),&local_14,&local_12);
    if (local_14 == 4) {
      local_14 = 3;
      local_12 = local_12 + 0x16d;
    }
    sVar7 = sVar7 + sVar1 + sVar2 + local_14;
    uVar5 = FUN_0040fc8c(sVar7);
    uVar3 = 1;
    for (; uVar4 = (uint)uVar3,
        *(ushort *)(&DAT_00775826 + uVar4 * 2 + (uVar5 & 0xff) * 0x18) <= local_12;
        local_12 = local_12 - *(ushort *)(&DAT_00775826 + uVar4 * 2 + (uVar5 & 0xff) * 0x18)) {
      uVar3 = uVar3 + 1;
    }
    *local_8 = sVar7;
    *local_c = uVar3;
    *local_10 = local_12 + 1;
  }
  return uVar5;
}

