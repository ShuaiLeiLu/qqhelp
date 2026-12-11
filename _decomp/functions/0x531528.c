// rea decompile_all
// name: FUN_00531528
// address: 0x531528
// body: available
// range: 0x531528-0x5317b2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00531528(int param_1,char param_2)

{
  char cVar1;
  HWND pHVar2;
  BOOL BVar3;
  LRESULT LVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  HRGN pHVar10;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  tagRECT local_20;
  
  if (((*(char *)(param_1 + 0x68) != '\0') &&
      (cVar1 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264)), cVar1 != '\0')) &&
     (*(char *)(param_1 + 0x237) == '\0')) {
    cVar1 = FUN_005314f0(param_1);
    if (cVar1 == '\0') {
      pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      BVar3 = IsIconic(pHVar2);
      if (BVar3 == 0) {
        FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        cVar1 = FUN_005314d8();
        if (cVar1 == '\0') {
          return;
        }
      }
    }
    if (*(char *)(param_1 + 0x4a) == '\0') {
      lParam = 0;
      wParam = 0x41a2;
      Msg = 0xbc4d;
      pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      LVar4 = SendMessageA(pHVar2,Msg,wParam,lParam);
      if (LVar4 == 0x41a2) {
        return;
      }
    }
    iVar6 = *(int *)(param_1 + 0x264);
    if ((*(int *)(iVar6 + 0x30) == 0) || (*(char *)(iVar6 + 0x9b) != '\x01')) {
      *(undefined1 *)(param_1 + 0x248) = 1;
      if (*(int *)(param_1 + 0x280) == 0) {
        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        BVar3 = IsZoomed(pHVar2);
        if (((BVar3 == 0) || (*(int *)(*(int *)(*(int *)(param_1 + 0x264) + 0x74) + 0xc) != 0)) ||
           ((*(int *)(*(int *)(*(int *)(param_1 + 0x264) + 0x74) + 8) != 0 ||
            (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01')))) {
          pHVar10 = (HRGN)FUN_005317b4(param_1,0,0);
        }
        else {
          FUN_00407b64(0,0,*(undefined4 *)(*(int *)(param_1 + 0x264) + 0x48),&local_20,
                       *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x4c));
          uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar6 = FUN_00530854(uVar5,*(undefined4 *)(param_1 + 0x280),0);
          iVar6 = -iVar6;
          uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar8 = FUN_00530800(uVar5,*(undefined4 *)(param_1 + 0x280),0);
          InflateRect(&local_20,-iVar8,iVar6);
          pHVar10 = CreateRectRgn(local_20.left,local_20.top,local_20.right,local_20.bottom);
        }
      }
      else {
        uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        iVar6 = FUN_00530800(uVar5,*(undefined4 *)(param_1 + 0x280),0);
        if (*(char *)(param_1 + 0x220) == '\0') {
          uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar8 = FUN_00530854(uVar5,*(undefined4 *)(param_1 + 0x280),0);
          iVar9 = FUN_00530868(*(undefined4 *)(param_1 + 0x264));
          uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar7 = FUN_00530800(uVar5,*(undefined4 *)(param_1 + 0x280),0);
          iVar7 = iVar8 + iVar9 + iVar7;
        }
        else {
          uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar7 = FUN_00530800(uVar5,*(undefined4 *)(param_1 + 0x280),0);
          iVar8 = FUN_00530868(*(undefined4 *)(param_1 + 0x264));
          iVar7 = iVar7 + iVar8;
        }
        pHVar10 = CreateRectRgn(iVar6,iVar7,*(int *)(*(int *)(param_1 + 0x264) + 0x48) - iVar6,
                                *(int *)(*(int *)(param_1 + 0x264) + 0x4c) - iVar6);
      }
      *(undefined1 *)(param_1 + 0x30) = 0;
      iVar6 = -(uint)(param_2 != '\0');
      pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SetWindowRgn(pHVar2,pHVar10,iVar6);
      *(undefined1 *)(param_1 + 0x248) = 0;
    }
    else {
      BVar3 = 0;
      pHVar10 = (HRGN)0x0;
      pHVar2 = (HWND)FUN_00460b1c(iVar6);
      SetWindowRgn(pHVar2,pHVar10,BVar3);
    }
  }
  return;
}

