// rea decompile_all
// name: FUN_005f10b0
// address: 0x5f10b0
// body: available
// range: 0x5f10b0-0x5f129b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f10b0(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  if (param_1[5] != 0xca) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x14;
    *(int *)(iVar1 + 0x18) = param_1[5];
    (**(code **)*param_1)();
  }
  if ((uint)param_1[0xd] < (uint)(param_1[0xc] * 8)) {
    if ((uint)param_1[0xd] < (uint)(param_1[0xc] * 4)) {
      if ((uint)param_1[0xd] < (uint)(param_1[0xc] * 2)) {
        param_1[0x1c] = param_1[7];
        param_1[0x1d] = param_1[8];
        param_1[0x4f] = 8;
      }
      else {
        iVar1 = FUN_005fabc8(param_1[7],2);
        param_1[0x1c] = iVar1;
        iVar1 = FUN_005fabc8(param_1[8],2);
        param_1[0x1d] = iVar1;
        param_1[0x4f] = 4;
      }
    }
    else {
      iVar1 = FUN_005fabc8(param_1[7],4);
      param_1[0x1c] = iVar1;
      iVar1 = FUN_005fabc8(param_1[8],4);
      param_1[0x1d] = iVar1;
      param_1[0x4f] = 2;
    }
  }
  else {
    iVar1 = FUN_005fabc8(param_1[7],8);
    param_1[0x1c] = iVar1;
    iVar1 = FUN_005fabc8(param_1[8],8);
    param_1[0x1d] = iVar1;
    param_1[0x4f] = 1;
  }
  iVar1 = param_1[0x36];
  for (iVar5 = 0; iVar5 < param_1[9]; iVar5 = iVar5 + 1) {
    for (iVar2 = param_1[0x4f];
        ((iVar2 < 8 && (*(int *)(iVar1 + 8) * iVar2 * 2 <= param_1[0x4d] * param_1[0x4f])) &&
        (*(int *)(iVar1 + 0xc) * iVar2 * 2 <= param_1[0x4e] * param_1[0x4f])); iVar2 = iVar2 * 2) {
    }
    *(int *)(iVar1 + 0x24) = iVar2;
    iVar1 = iVar1 + 0x54;
  }
  iVar1 = param_1[0x36];
  for (iVar5 = 0; iVar5 < param_1[9]; iVar5 = iVar5 + 1) {
    uVar3 = FUN_005fabc8(*(int *)(iVar1 + 8) * *(int *)(iVar1 + 0x24) * param_1[7],
                         param_1[0x4d] << 3);
    *(undefined4 *)(iVar1 + 0x28) = uVar3;
    uVar3 = FUN_005fabc8(*(int *)(iVar1 + 0xc) * *(int *)(iVar1 + 0x24) * param_1[8],
                         param_1[0x4e] << 3);
    *(undefined4 *)(iVar1 + 0x2c) = uVar3;
    iVar1 = iVar1 + 0x54;
  }
  iVar1 = param_1[0xb];
  if (iVar1 == 1) {
    param_1[0x1e] = 1;
    uVar4 = 0;
  }
  else {
    uVar4 = iVar1 - 4;
    if (iVar1 - 2U < 2) {
      param_1[0x1e] = 3;
    }
    else {
      bVar6 = uVar4 < 2;
      uVar4 = iVar1 - 6;
      if (bVar6) {
        param_1[0x1e] = 4;
      }
      else {
        param_1[0x1e] = param_1[9];
      }
    }
  }
  if (param_1[0x15] == 0) {
    iVar1 = param_1[0x1e];
  }
  else {
    iVar1 = 1;
  }
  param_1[0x1f] = iVar1;
  iVar1 = FUN_005f1020(param_1,iVar1,uVar4);
  if (iVar1 == 0) {
    param_1[0x20] = 1;
  }
  else {
    param_1[0x20] = param_1[0x4e];
  }
  return;
}

