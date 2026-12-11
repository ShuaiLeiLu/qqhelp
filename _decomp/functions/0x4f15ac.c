// rea decompile_all
// name: FUN_004f15ac
// address: 0x4f15ac
// body: available
// range: 0x4f15ac-0x4f17aa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f15ac(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  int iStack_18;
  int iStack_14;
  
  iVar4 = *(int *)(param_1 + 4);
  FUN_004f1f78(param_1,&iStack_18);
  iVar2 = FUN_004f1848(param_1);
  if ((iVar2 == 2) &&
     ((cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x1c),0), cVar1 == '\0' ||
      ((iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x1c)), iVar2 != 0 &&
       (iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x1c)),
       *(char *)(*(int *)(iVar2 + 0xbc) + 5) != '\0')))))) {
    bVar6 = 1;
  }
  else {
    bVar6 = 0;
  }
  piVar3 = (int *)FUN_004859d4(iVar4);
  cVar1 = (**(code **)(*piVar3 + 0x1c))();
  if (cVar1 == '\0') {
    FUN_004f1bcc(param_1,param_2);
    cVar1 = *(char *)(iVar4 + 0x173);
    if (cVar1 == '\0') {
      *param_2 = param_2[2] + *(int *)(iVar4 + 0x174);
      uVar5 = *(int *)(iVar4 + 0x4c) - iStack_14;
      iVar4 = (int)uVar5 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
      }
      param_2[1] = iVar4;
    }
    else if (cVar1 == '\x01') {
      *param_2 = (*param_2 - *(int *)(iVar4 + 0x174)) - iStack_18;
      uVar5 = *(int *)(iVar4 + 0x4c) - iStack_14;
      iVar4 = (int)uVar5 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
      }
      param_2[1] = iVar4;
    }
    else if (cVar1 == '\x02') {
      uVar5 = *(int *)(iVar4 + 0x48) - iStack_18;
      iVar2 = (int)uVar5 >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
      }
      *param_2 = iVar2;
      param_2[1] = (param_2[3] + *(int *)(iVar4 + 0x174)) - (uint)bVar6;
    }
    else if (cVar1 == '\x03') {
      uVar5 = *(int *)(iVar4 + 0x48) - iStack_18;
      iVar2 = (int)uVar5 >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
      }
      *param_2 = iVar2;
      param_2[1] = (param_2[1] - *(int *)(iVar4 + 0x174)) - iStack_14;
    }
  }
  else {
    iVar2 = *(int *)(iVar4 + 0x17c);
    if (iVar2 == -1) {
      uVar5 = *(int *)(iVar4 + 0x48) - iStack_18;
      iVar2 = (int)uVar5 >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
      }
      *param_2 = iVar2;
      uVar5 = *(int *)(iVar4 + 0x4c) - iStack_14;
      iVar4 = (int)uVar5 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
      }
      param_2[1] = iVar4;
    }
    else {
      cVar1 = *(char *)(iVar4 + 0x173);
      if (cVar1 == '\0') {
        *param_2 = iVar2;
        uVar5 = *(int *)(iVar4 + 0x4c) - iStack_14;
        iVar4 = (int)uVar5 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
        }
        param_2[1] = iVar4;
      }
      else if (cVar1 == '\x01') {
        *param_2 = (*(int *)(iVar4 + 0x48) - iVar2) - iStack_18;
        uVar5 = *(int *)(iVar4 + 0x4c) - iStack_14;
        iVar4 = (int)uVar5 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
        }
        param_2[1] = iVar4;
      }
      else if (cVar1 == '\x02') {
        uVar5 = *(int *)(iVar4 + 0x48) - iStack_18;
        iVar2 = (int)uVar5 >> 1;
        if (iVar2 < 0) {
          iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
        }
        *param_2 = iVar2;
        param_2[1] = *(int *)(iVar4 + 0x17c);
      }
      else if (cVar1 == '\x03') {
        uVar5 = *(int *)(iVar4 + 0x48) - iStack_18;
        iVar2 = (int)uVar5 >> 1;
        if (iVar2 < 0) {
          iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
        }
        *param_2 = iVar2;
        param_2[1] = (*(int *)(iVar4 + 0x4c) - *(int *)(iVar4 + 0x17c)) - iStack_14;
      }
    }
  }
  param_2[2] = *param_2 + iStack_18;
  param_2[3] = param_2[1] + iStack_14;
  if (bVar6 != 0) {
    FUN_00407c24(param_2,1,1);
  }
  return;
}

