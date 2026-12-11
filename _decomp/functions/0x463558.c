// rea decompile_all
// name: FUN_00463558
// address: 0x463558
// body: available
// range: 0x463558-0x4636fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00463558(int param_1,int param_2,int param_3,char param_4,undefined1 param_5)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = FUN_00462980(PTR_LAB_004569e0,1,param_1);
  *(undefined1 *)(iVar1 + 0x10) = param_5;
  if (param_3 == 0) {
    FUN_00462f1c(iVar1,*(undefined4 *)(param_1 + 0x68));
    uVar2 = FUN_00462ef4(*(undefined4 *)(param_1 + 100));
    *(undefined4 *)(param_1 + 0x68) = uVar2;
    *(undefined1 *)(param_1 + 0x48) = param_5;
    *(undefined4 *)(param_1 + 0x40) = 0;
    *(undefined4 *)(param_1 + 0x44) = 0x3fe00000;
    if (param_4 == '\0') {
      *(int *)(iVar1 + 8) = param_2;
      iVar4 = *(int *)(param_1 + 100);
      *(int *)(iVar4 + 0x14) = iVar1;
      *(int *)(iVar4 + 0x18) = param_2;
      *(int *)(param_2 + 0xc) = iVar4;
      *(int *)(param_2 + 0x14) = iVar1;
      *(int *)(param_1 + 100) = iVar1;
      FUN_004632ac(param_1,*(undefined4 *)(iVar1 + 8));
      uVar3 = FUN_00462ef4(*(undefined4 *)(param_1 + 100));
      iVar4 = (int)uVar3 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
      }
      *(int *)(param_1 + 0x4c) = iVar4;
      FUN_004632ac(param_1,*(undefined4 *)(iVar1 + 8));
      uVar3 = FUN_00462ef4(*(undefined4 *)(param_1 + 100));
      iVar4 = (int)uVar3 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
      }
      FUN_00462f1c(param_2,iVar4);
    }
    else {
      *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(param_1 + 100);
      iVar4 = *(int *)(param_1 + 100);
      *(int *)(iVar4 + 0x14) = iVar1;
      *(int *)(iVar4 + 0xc) = param_2;
      *(int *)(param_2 + 0x18) = iVar4;
      *(int *)(param_2 + 0x14) = iVar1;
      *(int *)(param_1 + 100) = iVar1;
      FUN_004632ac(param_1,*(undefined4 *)(iVar1 + 8));
    }
    FUN_004632ac(param_1,0);
  }
  else {
    uVar2 = FUN_00462ef4(param_3);
    FUN_00462f1c(iVar1,uVar2);
    *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(param_3 + 0x14);
    iVar4 = *(int *)(param_3 + 0x18);
    *(int *)(iVar1 + 0x18) = iVar4;
    if (iVar4 != 0) {
      *(int *)(iVar4 + 0xc) = iVar1;
    }
    iVar4 = *(int *)(param_3 + 0xc);
    *(int *)(iVar1 + 0xc) = iVar4;
    if (iVar4 != 0) {
      *(int *)(iVar4 + 0x18) = iVar1;
    }
    if (param_3 == *(int *)(*(int *)(iVar1 + 0x14) + 8)) {
      *(int *)(*(int *)(iVar1 + 0x14) + 8) = iVar1;
    }
    *(int *)(param_2 + 0x14) = iVar1;
    *(int *)(param_3 + 0x14) = iVar1;
    if (param_4 == '\0') {
      *(int *)(iVar1 + 8) = param_2;
      *(int *)(param_3 + 0x18) = param_2;
      *(undefined4 *)(param_3 + 0xc) = 0;
      *(int *)(param_2 + 0xc) = param_3;
    }
    else {
      *(int *)(iVar1 + 8) = param_3;
      *(undefined4 *)(param_3 + 0x18) = 0;
      *(int *)(param_3 + 0xc) = param_2;
      *(int *)(param_2 + 0x18) = param_3;
    }
  }
  FUN_00462bdc(iVar1);
  FUN_00462f70(iVar1);
  FUN_004632ac(param_1,0);
  return;
}

