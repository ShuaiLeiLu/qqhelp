// rea decompile_all
// name: FUN_004eac50
// address: 0x4eac50
// body: available
// range: 0x4eac50-0x4eae09 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004eac50(int *param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int aiStack_20 [4];
  
  (**(code **)(*param_1 + 0x24))(param_1,&iStack_34);
  if (*(int *)(param_1[0x1b] + 0x44) == 0) {
    if (iStack_34 == 0) {
      FUN_00407b64(0,0,0,param_2,0);
    }
    else {
      (**(code **)(*param_1 + 0x28))(param_1,aiStack_20);
      param_2[2] = aiStack_20[0] + -2;
      *param_2 = (aiStack_20[0] + -2) - iStack_34;
      uVar3 = FUN_004e6d18(param_1);
      iVar5 = param_1[8] - iStack_30 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((param_1[8] - iStack_30 & 1U) != 0);
      }
      iVar5 = (uVar3 & 0x7f) + iVar5;
      param_2[1] = iVar5;
      param_2[3] = iVar5 + iStack_30;
    }
  }
  else {
    iVar6 = 0;
    iVar5 = 0;
    FUN_00407b64(0,0,0,param_2,0);
    FUN_004e6f80(param_1,&iStack_2c);
    if ((iStack_34 < 1) || (param_1[2] == 0)) {
      iVar2 = 0;
    }
    else {
      iVar2 = 1;
    }
    iVar2 = iVar2 * *(int *)(*(int *)(param_1[0x1b] + 0x44) + 0x224);
    uVar3 = ((param_1[7] - iStack_34) - iStack_2c) - iVar2;
    iStack_24 = (int)uVar3 >> 1;
    if (iStack_24 < 0) {
      iStack_24 = iStack_24 + (uint)((uVar3 & 1) != 0);
    }
    uVar3 = ((param_1[8] - iStack_30) - iStack_28) - iVar2;
    iVar4 = (int)uVar3 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
    }
    cVar1 = *(char *)(*(int *)(param_1[0x1b] + 0x44) + 0x222);
    if (cVar1 == '\0') {
      iVar5 = param_1[8] - iStack_30 >> 1;
      iVar6 = iStack_24;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((param_1[8] - iStack_30 & 1U) != 0);
      }
    }
    else if (cVar1 == '\x01') {
      uVar3 = (param_1[7] - iStack_34) + iVar2 + iStack_2c;
      iVar6 = (int)uVar3 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((uVar3 & 1) != 0);
      }
      iVar5 = param_1[8] - iStack_30 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((param_1[8] - iStack_30 & 1U) != 0);
      }
    }
    else if (cVar1 == '\x02') {
      iVar6 = param_1[7] - iStack_34 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((param_1[7] - iStack_34 & 1U) != 0);
      }
      iVar5 = iVar4;
      iVar6 = iVar6 + 1;
    }
    else if (cVar1 == '\x03') {
      iVar6 = param_1[7] - iStack_34 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((param_1[7] - iStack_34 & 1U) != 0);
      }
      iVar5 = (param_1[8] - iVar4) - iStack_30;
      iVar6 = iVar6 + 1;
    }
    iVar2 = (**(code **)(*param_1 + 0x1c))();
    if ((iVar2 == 2) &&
       ((cVar1 = FUN_0056e41c(param_1[0x1b],0), cVar1 == '\0' ||
        ((iVar2 = FUN_0056d940(param_1[0x1b]), iVar2 != 0 &&
         (iVar2 = FUN_0056d940(param_1[0x1b]), *(char *)(*(int *)(iVar2 + 0xbc) + 5) != '\0')))))) {
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + 1;
    }
    FUN_00407b64(iVar6,iVar5,iStack_34 + iVar6,param_2,iStack_30 + iVar5);
  }
  return;
}

