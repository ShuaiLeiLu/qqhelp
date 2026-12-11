// rea decompile_all
// name: FUN_005fc5d0
// address: 0x5fc5d0
// body: available
// range: 0x5fc5d0-0x5fc792 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005fc630) */

void FUN_005fc5d0(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  if ((((param_1[8] == 0) || (param_1[7] == 0)) || (param_1[0xe] < 1)) || (param_1[9] < 1)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x20;
    (**(code **)*param_1)();
  }
  if ((0xffdc < param_1[8]) || (0xffdc < param_1[7])) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x29;
    *(undefined4 *)(iVar3 + 0x18) = 0xffdc;
    (**(code **)*param_1)();
  }
  if (param_1[0xd] != 8) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0xf;
    *(int *)(iVar3 + 0x18) = param_1[0xd];
    (**(code **)*param_1)();
  }
  if (10 < param_1[0xe]) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x1a;
    *(int *)(iVar3 + 0x18) = param_1[0xe];
    *(undefined4 *)(iVar3 + 0x1c) = 10;
    (**(code **)*param_1)();
  }
  param_1[0x39] = 1;
  param_1[0x3a] = 1;
  iVar3 = param_1[0x10];
  for (iVar4 = 0; iVar4 < param_1[0xe]; iVar4 = iVar4 + 1) {
    if (((*(int *)(iVar3 + 8) < 1) || (4 < *(int *)(iVar3 + 8))) ||
       ((*(int *)(iVar3 + 0xc) < 1 || (4 < *(int *)(iVar3 + 0xc))))) {
      *(undefined4 *)(*param_1 + 0x14) = 0x12;
      (**(code **)*param_1)();
    }
    if (*(int *)(iVar3 + 8) < param_1[0x39]) {
      iVar1 = param_1[0x39];
    }
    else {
      iVar1 = *(int *)(iVar3 + 8);
    }
    param_1[0x39] = iVar1;
    if (*(int *)(iVar3 + 0xc) < param_1[0x3a]) {
      iVar1 = param_1[0x3a];
    }
    else {
      iVar1 = *(int *)(iVar3 + 0xc);
    }
    param_1[0x3a] = iVar1;
    iVar3 = iVar3 + 0x54;
  }
  iVar3 = param_1[0x10];
  for (iVar4 = 0; iVar4 < param_1[0xe]; iVar4 = iVar4 + 1) {
    *(int *)(iVar3 + 4) = iVar4;
    *(undefined4 *)(iVar3 + 0x24) = 8;
    uVar2 = FUN_005fabc8(param_1[7] * *(int *)(iVar3 + 8),param_1[0x39] << 3);
    *(undefined4 *)(iVar3 + 0x1c) = uVar2;
    uVar2 = FUN_005fabc8(param_1[8] * *(int *)(iVar3 + 0xc),param_1[0x3a] << 3);
    *(undefined4 *)(iVar3 + 0x20) = uVar2;
    uVar2 = FUN_005fabc8(param_1[7] * *(int *)(iVar3 + 8),param_1[0x39]);
    *(undefined4 *)(iVar3 + 0x28) = uVar2;
    uVar2 = FUN_005fabc8(param_1[8] * *(int *)(iVar3 + 0xc),param_1[0x3a]);
    *(undefined4 *)(iVar3 + 0x2c) = uVar2;
    *(undefined4 *)(iVar3 + 0x30) = 1;
    iVar3 = iVar3 + 0x54;
  }
  iVar3 = FUN_005fabc8(param_1[8],param_1[0x3a] << 3);
  param_1[0x3b] = iVar3;
  return;
}

