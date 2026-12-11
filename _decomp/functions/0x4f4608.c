// rea decompile_all
// name: FUN_004f4608
// address: 0x4f4608
// body: available
// range: 0x4f4608-0x4f478b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004f4608(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  iVar1 = FUN_0043db50(*(int *)(param_1 + 0x9c) + -1,0);
  if (*(int *)(param_1 + 0x98) - *(int *)(param_1 + 0x94) == iVar1) {
    iVar1 = *(int *)(param_1 + 0xac);
    if (*(char *)(iVar1 + 0x208) == '\0') {
      iVar6 = (int)*(uint *)(iVar1 + 0x48) >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((*(uint *)(iVar1 + 0x48) & 1) != 0);
      }
    }
    else {
      iVar6 = (int)*(uint *)(iVar1 + 0x4c) >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((*(uint *)(iVar1 + 0x4c) & 1) != 0);
      }
    }
  }
  else if (*(char *)(*(int *)(param_1 + 0xac) + 0x208) == '\0') {
    iVar1 = FUN_004f4168(param_1);
    uVar2 = FUN_004f4a34(param_1);
    iVar3 = (int)uVar2 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
    }
    iVar4 = FUN_004f4168(param_1);
    iVar6 = *(int *)(*(int *)(param_1 + 0xac) + 0x48);
    iVar5 = FUN_004f4a34(param_1);
    iVar5 = (iVar6 + iVar4 * -2) - iVar5;
    FUN_0043db50(*(int *)(param_1 + 0x9c) + -1,0,extraout_ECX,iVar5,(float10)iVar5);
    iVar6 = FUN_004034f4();
    iVar6 = iVar1 + iVar3 + iVar6;
  }
  else {
    iVar1 = FUN_004f4168(param_1);
    uVar2 = FUN_004f4a34(param_1);
    iVar3 = (int)uVar2 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
    }
    iVar4 = FUN_004f4168(param_1);
    iVar6 = *(int *)(*(int *)(param_1 + 0xac) + 0x4c);
    iVar5 = FUN_004f4a34(param_1);
    iVar5 = (iVar6 + iVar4 * -2) - iVar5;
    FUN_0043db50(*(int *)(param_1 + 0x9c) + -1,0,extraout_ECX_00,iVar5,(float10)iVar5);
    iVar6 = FUN_004034f4();
    iVar6 = iVar1 + iVar3 + iVar6;
  }
  return iVar6;
}

