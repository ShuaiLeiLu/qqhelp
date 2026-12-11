// rea decompile_all
// name: FUN_004cb7b4
// address: 0x4cb7b4
// body: available
// range: 0x4cb7b4-0x4cba1e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cb7b4(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int local_1c;
  int local_18;
  int local_14 [2];
  
  FUN_004cb4f8(param_1,&local_1c);
  if (*(char *)(param_1 + 0x24f) == '\x02') {
    iVar5 = *(int *)(param_1 + 0x48) + -0x10;
  }
  else {
    iVar5 = *(int *)(param_1 + 0x48);
  }
  if (*(char *)(param_1 + 0x24f) == '\x01') {
    FUN_004cb478(param_1,1,local_14);
    *param_2 = local_14[0] + *(int *)(param_1 + 0x250) + 6;
    param_2[2] = iVar5 - *(int *)(param_1 + 0x250);
    iVar5 = *(int *)(param_1 + 0x250);
    param_2[1] = iVar5;
    param_2[3] = iVar5 + local_18;
  }
  else {
    cVar1 = FUN_004cc008(param_1);
    if ((cVar1 == '\0') || (*(char *)(param_1 + 0x264) == '\x04')) {
      iVar2 = iVar5 - local_1c >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((iVar5 - local_1c & 1U) != 0);
      }
      *param_2 = iVar2 + -1;
      param_2[2] = iVar2 + -1 + local_1c + 2;
      uVar4 = *(int *)(param_1 + 0x4c) - local_18;
      iVar5 = (int)uVar4 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
      }
      param_2[1] = iVar5;
      param_2[3] = *(int *)(param_1 + 0x4c) - iVar5;
    }
    else {
      cVar1 = *(char *)(param_1 + 0x264);
      if (cVar1 == '\0') {
        *param_2 = *(int *)(*(int *)(param_1 + 0x27c) + 0x10) + *(int *)(param_1 + 0x250) +
                   *(int *)(*(int *)(param_1 + 0x260) + 0x34) +
                   *(int *)(*(int *)(param_1 + 0x27c) + 4);
        param_2[2] = iVar5 - *(int *)(param_1 + 0x250);
        uVar4 = *(int *)(param_1 + 0x4c) - local_18;
        iVar5 = (int)uVar4 >> 1;
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
        }
        param_2[1] = iVar5;
        param_2[3] = *(int *)(param_1 + 0x4c) - iVar5;
      }
      else if (cVar1 == '\x01') {
        param_2[2] = iVar5 - (*(int *)(*(int *)(param_1 + 0x27c) + 4) + *(int *)(param_1 + 0x250) +
                              *(int *)(*(int *)(param_1 + 0x260) + 0x34) +
                             *(int *)(*(int *)(param_1 + 0x27c) + 0x10));
        *param_2 = *(int *)(param_1 + 0x250);
        uVar4 = *(int *)(param_1 + 0x4c) - local_18;
        iVar5 = (int)uVar4 >> 1;
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar4 & 1) != 0);
        }
        param_2[1] = iVar5;
        param_2[3] = *(int *)(param_1 + 0x4c) - iVar5;
      }
      else if (cVar1 == '\x02') {
        param_2[1] = *(int *)(*(int *)(param_1 + 0x27c) + 0xc) + *(int *)(param_1 + 0x250) * 2 +
                     *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        iVar2 = *(int *)(param_1 + 0x4c) - *(int *)(param_1 + 0x250);
        param_2[3] = iVar2;
        uVar4 = (iVar2 - param_2[1]) - local_18;
        iVar2 = (int)uVar4 >> 1;
        if (iVar2 < 0) {
          iVar2 = iVar2 + (uint)((uVar4 & 1) != 0);
        }
        param_2[1] = param_2[1] + iVar2;
        param_2[3] = param_2[1] + local_18;
        *param_2 = *(int *)(param_1 + 0x250);
        param_2[2] = iVar5 - *(int *)(param_1 + 0x250);
      }
      else {
        iVar3 = *(int *)(param_1 + 0x4c) -
                (*(int *)(*(int *)(param_1 + 0x27c) + 8) + *(int *)(param_1 + 0x250) +
                 *(int *)(*(int *)(param_1 + 0x260) + 0x30) +
                *(int *)(*(int *)(param_1 + 0x27c) + 0xc));
        param_2[3] = iVar3;
        iVar2 = *(int *)(*(int *)(param_1 + 0x27c) + 0xc);
        uVar4 = (iVar3 - iVar2) - local_18;
        iVar3 = (int)uVar4 >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((uVar4 & 1) != 0);
        }
        param_2[1] = iVar3 + iVar2;
        param_2[3] = param_2[1] + local_18;
        *param_2 = *(int *)(param_1 + 0x250);
        param_2[2] = iVar5 - *(int *)(param_1 + 0x250);
      }
    }
  }
  iVar5 = FUN_004cbb90(param_1);
  if (iVar5 != 2) {
    return;
  }
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x218),0);
  if (cVar1 != '\0') {
    iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    if (iVar5 == 0) {
      return;
    }
    iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    if (*(char *)(*(int *)(iVar5 + 0xbc) + 5) == '\0') {
      return;
    }
  }
  FUN_00407c24(param_2,1,1);
  return;
}

