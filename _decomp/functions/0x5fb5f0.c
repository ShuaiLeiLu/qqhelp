// rea decompile_all
// name: FUN_005fb5f0
// address: 0x5fb5f0
// body: available
// range: 0x5fb5f0-0x5fb805 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fb5f0(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int local_10;
  
  iVar1 = param_1[0xe];
  if (param_1[5] != 100) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x14;
    *(int *)(iVar2 + 0x18) = param_1[5];
    (**(code **)*param_1)();
  }
  if ((iVar1 == 3) && (param_1[0xf] == 3)) {
    local_10 = 10;
  }
  else if (iVar1 < 5) {
    local_10 = iVar1 * 4 + 2;
  }
  else {
    local_10 = iVar1 * 6;
  }
  if ((param_1[0x5b] == 0) || (param_1[0x5c] < local_10)) {
    if (local_10 < 0xb) {
      iVar2 = 10;
    }
    else {
      iVar2 = local_10;
    }
    param_1[0x5c] = iVar2;
    iVar2 = (**(code **)param_1[1])(param_1,0,iVar2 * 0x24);
    param_1[0x5b] = iVar2;
  }
  iVar2 = param_1[0x5b];
  param_1[0x2a] = iVar2;
  param_1[0x29] = local_10;
  if ((iVar1 == 3) && (param_1[0xf] == 3)) {
    uVar3 = FUN_005fb5a4(iVar2,3,0,1);
    uVar3 = FUN_005fb540(uVar3,0,1,2,0,5);
    uVar3 = FUN_005fb540(uVar3,2,1,1,0,0x3f);
    uVar3 = FUN_005fb540(uVar3,1,1,1,0,0x3f);
    uVar3 = FUN_005fb540(uVar3,0,6,2,0,0x3f);
    uVar3 = FUN_005fb540(uVar3,0,1,1,2,0x3f);
    uVar3 = FUN_005fb5a4(uVar3,3,1,0);
    uVar3 = FUN_005fb540(uVar3,2,1,0,1,0x3f);
    uVar3 = FUN_005fb540(uVar3,1,1,0,1,0x3f);
    FUN_005fb540(uVar3,0,1,0,1,0x3f);
  }
  else {
    uVar3 = FUN_005fb5a4(iVar2,iVar1,0,1);
    uVar3 = FUN_005fb568(uVar3,iVar1,1,2,0,5);
    uVar3 = FUN_005fb568(uVar3,iVar1,6,2,0,0x3f);
    uVar3 = FUN_005fb568(uVar3,iVar1,1,1,2,0x3f);
    uVar3 = FUN_005fb5a4(uVar3,iVar1,1,0);
    FUN_005fb568(uVar3,iVar1,1,0,1,0x3f);
  }
  return;
}

