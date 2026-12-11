// rea decompile_all
// name: FUN_0054d5a0
// address: 0x54d5a0
// body: available
// range: 0x54d5a0-0x54d6f0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054d5a0(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  HWND hWnd;
  int iVar3;
  int *piVar4;
  int *piVar5;
  byte bVar6;
  int aiStackY_17fc [1525];
  tagRECT *lpRect;
  tagRECT local_20;
  
  bVar6 = 0;
  iVar2 = FUN_0052f974();
  if (iVar2 == 0) {
    FUN_00407b64(0,0,0,param_2,0);
  }
  else {
    cVar1 = FUN_00530a60();
    if (cVar1 == '\0') {
      FUN_0054d1dc(param_2);
    }
    else {
      *param_2 = param_2[2];
    }
    lpRect = &local_20;
    if (*param_2 == param_2[2]) {
      hWnd = (HWND)FUN_0052f974();
      GetWindowRect(hWnd,lpRect);
      piVar5 = param_2 + (uint)bVar6 * -2 + 1;
      *param_2 = local_20.left;
      piVar4 = (int *)((int)&local_20 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
      *piVar5 = *(int *)((int)&local_20 + (uint)bVar6 * -8 + 4);
      piVar5[(uint)bVar6 * -2 + 1] = *piVar4;
      (piVar5 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1] = piVar4[(uint)bVar6 * -2 + 1];
      if (local_20.top == 0) {
        if (local_20.left == 0) {
          iVar2 = FUN_0055aa54(&local_20,0);
          iVar3 = FUN_0055aa68(&local_20,0);
          if (iVar3 < iVar2) {
            *(undefined4 *)(param_1 + 0xdc) = 2;
          }
          else {
            *(undefined4 *)(param_1 + 0xdc) = 1;
          }
        }
        else {
          *(undefined4 *)(param_1 + 0xdc) = 4;
        }
      }
      else {
        cVar1 = FUN_0055a91c(local_20.left,0xfffffffc,0);
        if (cVar1 == '\0') {
          *(undefined4 *)(param_1 + 0xdc) = 4;
        }
        else {
          *(undefined4 *)(param_1 + 0xdc) = 8;
        }
      }
      iVar2 = *(int *)(param_1 + 0xdc);
      if (iVar2 == 1) {
        FUN_00407b64(local_20.right,*(undefined4 *)(param_1 + 0xa8),local_20.right,param_2,
                     *(undefined4 *)(param_1 + 0xa8));
      }
      else if (iVar2 == 2) {
        FUN_00407b64(*(undefined4 *)(param_1 + 0xa0),local_20.bottom,*(undefined4 *)(param_1 + 0xa0)
                     ,param_2,local_20.bottom);
      }
      else if (iVar2 == 4) {
        FUN_00407b64(local_20.left,*(undefined4 *)(param_1 + 0xa8),local_20.left,param_2,
                     *(undefined4 *)(param_1 + 0xa8));
      }
      else {
        FUN_00407b64(*(undefined4 *)(param_1 + 0xa0),local_20.top,*(undefined4 *)(param_1 + 0xa0),
                     param_2,local_20.top);
      }
    }
  }
  return;
}

