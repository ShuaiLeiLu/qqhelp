// rea decompile_all
// name: FUN_004cc160
// address: 0x4cc160
// body: available
// range: 0x4cc160-0x4cc3b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cc160(int param_1,int *param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  cVar1 = FUN_004cc008(param_1);
  if (cVar1 == '\0') {
    FUN_00407b64(0,0,0,param_2,0);
  }
  else {
    if (*(char *)(param_1 + 0x24f) == '\x02') {
      iVar4 = *(int *)(param_1 + 0x48) + -0x10;
    }
    else {
      iVar4 = *(int *)(param_1 + 0x48);
    }
    if (*(char *)(param_1 + 0x24f) == '\x01') {
      iVar4 = *(int *)(*(int *)(param_1 + 0x27c) + 0x10) + *(int *)(param_1 + 0x250);
      *param_2 = iVar4;
      param_2[2] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x34);
      iVar4 = *(int *)(param_1 + 0x250);
      param_2[1] = iVar4;
      param_2[3] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x30);
    }
    else {
      cVar1 = *(char *)(param_1 + 0x264);
      if (cVar1 == '\0') {
        iVar4 = *(int *)(*(int *)(param_1 + 0x27c) + 0x10) + *(int *)(param_1 + 0x250);
        *param_2 = iVar4;
        param_2[2] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x34);
        uVar2 = *(int *)(param_1 + 0x4c) - *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        iVar4 = (int)uVar2 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar2 & 1) != 0);
        }
        param_2[1] = iVar4;
        param_2[3] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x30);
      }
      else if (cVar1 == '\x01') {
        iVar4 = (iVar4 - *(int *)(*(int *)(param_1 + 0x27c) + 4)) - *(int *)(param_1 + 0x250);
        param_2[2] = iVar4;
        *param_2 = iVar4 - *(int *)(*(int *)(param_1 + 0x260) + 0x34);
        uVar2 = *(int *)(param_1 + 0x4c) - *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        iVar4 = (int)uVar2 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar2 & 1) != 0);
        }
        param_2[1] = iVar4;
        param_2[3] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x30);
      }
      else if (cVar1 == '\x02') {
        iVar3 = *(int *)(*(int *)(param_1 + 0x27c) + 8) + *(int *)(param_1 + 0x250);
        param_2[1] = iVar3;
        param_2[3] = iVar3 + *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        uVar2 = iVar4 - *(int *)(*(int *)(param_1 + 0x260) + 0x34);
        iVar4 = (int)uVar2 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar2 & 1) != 0);
        }
        *param_2 = iVar4;
        param_2[2] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x34);
      }
      else if (cVar1 == '\x03') {
        iVar3 = (*(int *)(param_1 + 0x4c) - *(int *)(*(int *)(param_1 + 0x27c) + 8)) -
                *(int *)(param_1 + 0x250);
        param_2[3] = iVar3;
        param_2[1] = iVar3 - *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        uVar2 = iVar4 - *(int *)(*(int *)(param_1 + 0x260) + 0x34);
        iVar4 = (int)uVar2 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar2 & 1) != 0);
        }
        *param_2 = iVar4;
        param_2[2] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x34);
      }
      else {
        uVar2 = *(int *)(param_1 + 0x4c) - *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        iVar3 = (int)uVar2 >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
        }
        param_2[1] = iVar3;
        param_2[3] = iVar3 + *(int *)(*(int *)(param_1 + 0x260) + 0x30);
        uVar2 = iVar4 - *(int *)(*(int *)(param_1 + 0x260) + 0x34);
        iVar4 = (int)uVar2 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar2 & 1) != 0);
        }
        *param_2 = iVar4;
        param_2[2] = iVar4 + *(int *)(*(int *)(param_1 + 0x260) + 0x34);
      }
    }
  }
  iVar4 = FUN_004cbb90(param_1);
  if (iVar4 != 2) {
    return;
  }
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x218),0);
  if (cVar1 != '\0') {
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    if (iVar4 == 0) {
      return;
    }
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) == '\0') {
      return;
    }
  }
  FUN_00407c24(param_2,1,1);
  return;
}

