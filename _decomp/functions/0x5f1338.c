// rea decompile_all
// name: FUN_005f1338
// address: 0x5f1338
// body: available
// range: 0x5f1338-0x5f154b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005f135c) */

void FUN_005f1338(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = param_1[0x69];
  FUN_005f10b0(param_1);
  FUN_005f129c(param_1);
  *(undefined4 *)(iVar1 + 0xc) = 0;
  uVar3 = FUN_005f1020(param_1);
  *(undefined4 *)(iVar1 + 0x10) = uVar3;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  if ((param_1[0x15] == 0) || (param_1[0x10] == 0)) {
    param_1[0x19] = 0;
    param_1[0x1a] = 0;
    param_1[0x1b] = 0;
  }
  if (param_1[0x15] != 0) {
    if (param_1[0x11] != 0) {
      *(undefined4 *)(*param_1 + 0x14) = 0x2f;
      (**(code **)*param_1)();
    }
    if (param_1[0x1e] == 3) {
      if (param_1[0x22] == 0) {
        if (param_1[0x17] == 0) {
          param_1[0x19] = 1;
        }
        else {
          param_1[0x1b] = 1;
        }
      }
      else {
        param_1[0x1a] = 1;
      }
    }
    else {
      param_1[0x19] = 1;
      param_1[0x1a] = 0;
      param_1[0x1b] = 0;
      param_1[0x22] = 0;
    }
    if (param_1[0x19] != 0) {
      FUN_005f475c(param_1);
      *(int *)(iVar1 + 0x14) = param_1[0x73];
    }
    if ((param_1[0x1b] != 0) || (param_1[0x1a] != 0)) {
      FUN_005f59d0(param_1);
      *(int *)(iVar1 + 0x18) = param_1[0x73];
    }
  }
  if (param_1[0x11] == 0) {
    if (*(int *)(iVar1 + 0x10) == 0) {
      FUN_005f39dc(param_1);
      FUN_005f7d00(param_1);
    }
    else {
      FUN_005f3580(param_1);
    }
    FUN_005f74b8(param_1,param_1[0x1b]);
  }
  FUN_005f77a0(param_1);
  if (param_1[0x38] == 0) {
    if (param_1[0x37] == 0) {
      FUN_005f2fd4(param_1);
    }
    else {
      FUN_005f2414(param_1);
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 1;
    (**(code **)*param_1)();
  }
  if ((*(int *)(param_1[0x6d] + 0x10) == 0) && (param_1[0x10] == 0)) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  FUN_005f7144(param_1,uVar3);
  if (param_1[0x11] == 0) {
    FUN_005f60e8(param_1,0);
  }
  (**(code **)(param_1[1] + 0x18))();
  (**(code **)(param_1[0x6d] + 8))();
  if (((param_1[2] != 0) && (param_1[0x10] == 0)) && (*(int *)(param_1[0x6d] + 0x10) != 0)) {
    if (param_1[0x37] == 0) {
      iVar4 = param_1[9];
    }
    else {
      iVar4 = param_1[9] * 3 + 2;
    }
    iVar2 = param_1[2];
    *(undefined4 *)(iVar2 + 4) = 0;
    *(int *)(iVar2 + 8) = param_1[0x50] * iVar4;
    *(undefined4 *)(iVar2 + 0xc) = 0;
    if (param_1[0x1b] == 0) {
      uVar3 = 2;
    }
    else {
      uVar3 = 3;
    }
    *(undefined4 *)(param_1[2] + 0x10) = uVar3;
    *(int *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + 1;
  }
  return;
}

