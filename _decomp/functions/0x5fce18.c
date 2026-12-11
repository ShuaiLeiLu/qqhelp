// rea decompile_all
// name: FUN_005fce18
// address: 0x5fce18
// body: available
// range: 0x5fce18-0x5fcfb2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fce18(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = param_1[0x52];
  iVar2 = *(int *)(iVar1 + 0x14);
  if (iVar2 == 0) {
    FUN_005fcb7c(param_1);
    FUN_005fcc6c(param_1);
    if (param_1[0x2b] == 0) {
      (**(code **)param_1[0x57])();
      (**(code **)param_1[0x58])();
      (**(code **)param_1[0x54])(param_1,0);
    }
    (**(code **)param_1[0x59])();
    (**(code **)param_1[0x5a])(param_1,param_1[0x2d]);
    if (*(int *)(iVar1 + 0x1c) < 2) {
      uVar3 = 0;
    }
    else {
      uVar3 = 3;
    }
    (**(code **)param_1[0x55])(param_1,uVar3);
    (**(code **)param_1[0x53])(param_1,0);
    if (param_1[0x2d] == 0) {
      *(undefined4 *)(iVar1 + 0xc) = 1;
    }
    else {
      *(undefined4 *)(iVar1 + 0xc) = 0;
    }
  }
  else {
    if (iVar2 == 1) {
      FUN_005fcb7c(param_1);
      FUN_005fcc6c(param_1);
      if (((param_1[0x4e] != 0) || (param_1[0x50] == 0)) || (param_1[0x2c] != 0)) {
        (**(code **)param_1[0x5a])(param_1,1);
        (**(code **)param_1[0x55])(param_1,2);
        *(undefined4 *)(iVar1 + 0xc) = 0;
        goto LAB_005fcf8d;
      }
      *(undefined4 *)(iVar1 + 0x14) = 2;
      *(int *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 1;
    }
    else if (iVar2 != 2) {
      *(undefined4 *)(*param_1 + 0x14) = 0x30;
      (**(code **)*param_1)();
      goto LAB_005fcf8d;
    }
    if (param_1[0x2d] == 0) {
      FUN_005fcb7c(param_1);
      FUN_005fcc6c(param_1);
    }
    (**(code **)param_1[0x5a])(param_1,0);
    (**(code **)param_1[0x55])(param_1,2);
    if (*(int *)(iVar1 + 0x20) == 0) {
      (**(code **)(param_1[0x56] + 4))();
    }
    (**(code **)(param_1[0x56] + 8))();
    *(undefined4 *)(iVar1 + 0xc) = 0;
  }
LAB_005fcf8d:
  *(uint *)(iVar1 + 0x10) = (uint)(*(int *)(iVar1 + 0x1c) + -1 == *(int *)(iVar1 + 0x18));
  iVar2 = param_1[2];
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + 0xc) = *(undefined4 *)(iVar1 + 0x18);
    *(undefined4 *)(iVar2 + 0x10) = *(undefined4 *)(iVar1 + 0x1c);
  }
  return;
}

