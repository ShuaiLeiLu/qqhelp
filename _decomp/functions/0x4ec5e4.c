// rea decompile_all
// name: FUN_004ec5e4
// address: 0x4ec5e4
// body: available
// range: 0x4ec5e4-0x4ec61e inclusive
// range: 0x4ec666-0x4ec998 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ec5e4(int param_1,int *param_2)

{
  char cVar1;
  BOOL BVar2;
  int iVar3;
  tagRECT tStack_5c;
  tagPAINTSTRUCT local_4c;
  
  iVar3 = *(int *)(param_1 + 0x6c);
  if (iVar3 == 0) goto switchD_004ec618_caseD_0;
  if (*param_2 != 0xa100) {
    cVar1 = FUN_0056e41c(iVar3,0);
    if (cVar1 != '\0') {
      iVar3 = *param_2;
      if (iVar3 < 0x86) {
        if (iVar3 == 0x85) {
          return;
        }
        if (iVar3 == 0xf) {
          InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,-1);
          BeginPaint(*(HWND *)(param_1 + 0x54),&local_4c);
          EndPaint(*(HWND *)(param_1 + 0x54),&local_4c);
          if (*(int *)(param_1 + 0x78) == 0) {
            return;
          }
          if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) == '\0') {
            RedrawWindow(*(HWND *)(*(int *)(param_1 + 0x78) + 0x54),(RECT *)0x0,(HRGN)0x0,0x501);
            return;
          }
          return;
        }
        if ((iVar3 == 0x14) && (BVar2 = IsWindowVisible(*(HWND *)(param_1 + 0x54)), BVar2 != 0)) {
          if (*PTR_PTR_007867a0 == '\0') {
            FUN_004ec228(param_1,param_2);
          }
          FUN_004ee480(param_1);
          param_2[3] = 1;
          return;
        }
      }
      else {
        if (iVar3 == 0x317) {
          FUN_004ee480(param_1);
          FUN_004ec228(param_1,param_2);
          if (*(int *)(param_1 + 0x78) == 0) {
            return;
          }
          if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) == '\0') {
            RedrawWindow(*(HWND *)(*(int *)(param_1 + 0x78) + 0x54),(RECT *)0x0,(HRGN)0x0,0x501);
            return;
          }
          return;
        }
        if (iVar3 == 0x130c) {
          SendMessageA(*(HWND *)(param_1 + 0x54),0xb,0,0);
          FUN_004e54ec(param_1,param_2);
          SendMessageA(*(HWND *)(param_1 + 0x54),0xb,1,0);
          return;
        }
      }
    }
    goto switchD_004ec618_caseD_0;
  }
  switch(*(undefined2 *)((int)param_2 + 6)) {
  default:
    goto switchD_004ec618_caseD_0;
  case 1:
    iVar3 = FUN_0056d940(iVar3);
    if (iVar3 == param_2[2]) {
      FUN_0056ef4c(param_2,*(undefined4 *)(param_1 + 0x6c));
    }
    FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),*(undefined4 *)(param_1 + 0x54),
                 param_2);
    break;
  case 2:
    iVar3 = FUN_0056d940(iVar3);
    if (iVar3 == param_2[2]) {
      FUN_0056ef4c(param_2,*(undefined4 *)(param_1 + 0x6c));
      FUN_004ee480(param_1);
      FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),*(undefined4 *)(param_1 + 0x54),
                   param_2);
      InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,-1);
      RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x787);
    }
    else {
      FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),*(undefined4 *)(param_1 + 0x54),
                   param_2);
    }
    break;
  case 3:
    iVar3 = FUN_0056d940(iVar3);
    if (iVar3 == param_2[2]) {
      FUN_0056ef4c(param_2,*(undefined4 *)(param_1 + 0x6c));
      InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,-1);
      FUN_004ee480(param_1);
    }
    FUN_004d6034(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),*(undefined4 *)(param_1 + 0x54),
                 param_2);
    break;
  case 6:
    cVar1 = FUN_0056e41c(iVar3,0);
    if (cVar1 != '\0') {
      *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x28) = 0;
      InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,-1);
      return;
    }
    goto switchD_004ec618_caseD_0;
  case 7:
    param_2[3] = 1;
    break;
  case 10:
    cVar1 = FUN_0056e41c(iVar3,0);
    if (cVar1 != '\0') {
      param_2[3] = (uint)*(byte *)(*(int *)(param_1 + 0x6c) + 0x28);
      return;
    }
    goto switchD_004ec618_caseD_0;
  case 0x1b:
    iVar3 = FUN_0056d940(iVar3);
    param_2[3] = iVar3;
    break;
  case 0x22:
    cVar1 = FUN_0056e41c(iVar3,0);
    if (cVar1 != '\0') {
      FUN_0056ef4c(param_2,*(undefined4 *)(param_1 + 0x6c));
      return;
    }
switchD_004ec618_caseD_0:
    FUN_004e54ec(param_1,param_2);
    if ((*(int *)(param_1 + 0x6c) != 0) &&
       (cVar1 = FUN_0056e41c(*(int *)(param_1 + 0x6c),0), cVar1 != '\0')) {
      iVar3 = *param_2;
      if (iVar3 == 5) {
        FUN_004ee480(param_1);
        GetWindowRect(*(HWND *)(param_1 + 0x54),&tStack_5c);
        iVar3 = FUN_0055aa54(&tStack_5c,0);
        if ((iVar3 < *(int *)(param_1 + 0x1c)) ||
           (iVar3 = FUN_0055aa68(&tStack_5c,0), iVar3 < *(int *)(param_1 + 0x20))) {
          RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x471);
        }
      }
      else if (iVar3 == 0x130c) {
        RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x481);
      }
      else if (iVar3 == 0xb02c) {
        FUN_004ee480(param_1);
      }
    }
  }
  return;
}

