// rea decompile_all
// name: FUN_00539f1c
// address: 0x539f1c
// body: available
// range: 0x539f1c-0x53a02c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00539f1c(int param_1)

{
  HMENU hMenu;
  HWND pHVar1;
  BOOL BVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  UINT uItem;
  tagRECT *ptVar7;
  tagRECT tStack_20;
  
  ptVar7 = &tStack_20;
  iVar6 = *(int *)(param_1 + 0x268);
  if (iVar6 == -1) {
    iVar3 = *(int *)(param_1 + 0x264);
    if ((*(int *)(iVar3 + 0x248) == 0) || (*(char *)(iVar3 + 0x22b) == '\x01')) {
      iVar6 = 0;
    }
    else {
      iVar6 = 1;
      uItem = 0;
      hMenu = (HMENU)(**(code **)(**(int **)(*(int *)(param_1 + 0x264) + 0x248) + 0x34))();
      pHVar1 = (HWND)FUN_00460b1c(iVar3);
      BVar2 = GetMenuItemRect(pHVar1,hMenu,uItem,ptVar7);
      ptVar7 = &tStack_20;
      if (BVar2 == 0) {
        iVar6 = 0;
      }
      else {
        pHVar1 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        GetClientRect(pHVar1,ptVar7);
        if (*(int *)(param_1 + 0x23c) == 0) {
          iVar3 = 0;
        }
        else if (*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x7c) + 0x24) == '\0') {
          iVar3 = 0;
        }
        else {
          iVar3 = GetSystemMetrics(3);
        }
        iVar4 = FUN_0055aa68(&tStack_20,0);
        iVar4 = (*(int *)(*(int *)(param_1 + 0x264) + 0x44) +
                *(int *)(*(int *)(param_1 + 0x264) + 0x4c)) - iVar4;
        iVar5 = FUN_005322d8(param_1,0);
        iVar3 = ((iVar4 - iVar5) - iVar3) + *(int *)(*(int *)(param_1 + 0x264) + 0x16c) * -2;
        if (tStack_20.bottom < iVar3) {
          iVar6 = GetSystemMetrics(0xf);
          iVar6 = (iVar3 - tStack_20.bottom) / (iVar6 + -2) + 1;
        }
        *(int *)(param_1 + 0x268) = iVar6;
      }
    }
  }
  return iVar6;
}

