// rea decompile_all
// name: FUN_0052112c
// address: 0x52112c
// body: available
// range: 0x52112c-0x5212a2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052112c(int param_1,HWND param_2,int *param_3)

{
  WPARAM WVar1;
  LRESULT LVar2;
  int iVar3;
  int x2;
  HRGN hrgnDst;
  HRGN pHVar4;
  HDC hDC;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined2 extraout_var;
  LPARAM LVar8;
  int iStack_14;
  
  if (*(char *)(param_1 + 0x3d) == '\0') {
    if ((*PTR_DAT_00786cb0 != '\0') && (param_3 != (int *)0x0)) {
      LVar8 = 0;
      WVar1 = FUN_00408bc8(0,8);
      LVar2 = SendMessageA(param_2,0xa100,WVar1,LVar8);
      if (LVar2 == 0) {
        LVar8 = 0;
        WVar1 = FUN_00408bc8(0,CONCAT22(extraout_var,0xe));
        SendMessageA(param_2,0xa100,WVar1,LVar8);
        *(undefined1 *)(param_1 + 0x3d) = 1;
        iStack_14 = FUN_00406858(*(undefined4 *)(param_1 + 0x30));
        iVar3 = (**(code **)(*param_3 + 0x20))();
        x2 = (**(code **)(*param_3 + 0x2c))();
        hrgnDst = CreateRectRgn(0,0,x2,iVar3);
        if (iStack_14 < 1) {
          pHVar4 = CreateRectRgn(0,0,1,1);
          CombineRgn(hrgnDst,hrgnDst,pHVar4,4);
          DeleteObject(pHVar4);
        }
        else if (-1 < iStack_14 + -1) {
          iVar3 = 0;
          do {
            pHVar4 = CreateRectRgn(*(int *)(*(int *)(param_1 + 0x30) + iVar3 * 0x10),
                                   *(int *)(*(int *)(param_1 + 0x30) + 4 + iVar3 * 0x10),
                                   *(int *)(*(int *)(param_1 + 0x30) + 8 + iVar3 * 0x10),
                                   *(int *)(*(int *)(param_1 + 0x30) + 0xc + iVar3 * 0x10));
            CombineRgn(hrgnDst,hrgnDst,pHVar4,4);
            DeleteObject(pHVar4);
            iVar3 = iVar3 + 1;
            iStack_14 = iStack_14 + -1;
          } while (iStack_14 != 0);
        }
        SetWindowRgn(param_2,hrgnDst,-1);
        hDC = GetWindowDC(param_2);
        uVar5 = (**(code **)(*param_3 + 0x2c))();
        uVar6 = (**(code **)(*param_3 + 0x20))();
        FUN_0043b8dc(param_3);
        uVar7 = FUN_00436ed0();
        FUN_00510a34(hDC,0,0,3,0,0,uVar7,uVar6,uVar5);
        ReleaseDC(param_2,hDC);
      }
    }
    *(undefined1 *)(param_1 + 0x3d) = 0;
  }
  return;
}

