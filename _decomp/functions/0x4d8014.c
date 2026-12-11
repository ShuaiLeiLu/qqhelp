// rea decompile_all
// name: FUN_004d8014
// address: 0x4d8014
// body: available
// range: 0x4d8014-0x4d80fd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d8014(undefined4 param_1,int param_2,undefined4 param_3,int *param_4,int param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 local_50 [36];
  int local_2c;
  int local_28;
  int iStack_24;
  int iStack_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_2c = *param_4;
  local_28 = param_4[1];
  iStack_24 = param_4[2];
  iStack_20 = param_4[3];
  local_c = param_3;
  local_8 = param_1;
  cVar1 = FUN_005606c0(param_5,param_2);
  if (cVar1 != '\0') {
    local_18 = FUN_0055aa54(*(int *)(param_5 + 0x788c) + 0xc + param_2 * 0x38,0);
    local_18 = local_18 / (int)*(short *)(*(int *)(param_5 + 0x788c) + 0x1c + param_2 * 0x38);
    local_1c = FUN_0055aa68(*(int *)(param_5 + 0x788c) + 0xc + param_2 * 0x38,0);
    local_1c = local_1c / (*(short *)(*(int *)(param_5 + 0x788c) + 0x1e + param_2 * 0x38) + 1);
    iVar2 = FUN_0055aa54(&local_2c,0);
    local_14 = iVar2 - local_18 >> 1;
    if (local_14 < 0) {
      local_14 = local_14 + (uint)((iVar2 - local_18 & 1U) != 0);
    }
    local_14 = local_14 + local_2c;
    iVar2 = FUN_0055aa68(&local_2c,0);
    local_10 = iVar2 - local_1c >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((iVar2 - local_1c & 1U) != 0);
    }
    local_10 = local_10 + local_28;
    uVar3 = 1;
    iVar2 = *(int *)(param_5 + 0x788c) + param_2 * 0x38;
    FUN_0055af0c(local_8,0,0,local_50);
    FUN_00525ecc(local_8,&local_14,local_c,local_50,iVar2,uVar3);
  }
  return;
}

