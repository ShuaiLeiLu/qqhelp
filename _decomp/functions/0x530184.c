// rea decompile_all
// name: FUN_00530184
// address: 0x530184
// body: available
// range: 0x530184-0x530579 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00530184(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  HWND pHVar4;
  HWND hWnd;
  uint uVar5;
  undefined4 uVar6;
  int Y;
  RECT *lprcUpdate;
  int cx;
  HRGN hrgnUpdate;
  int cy;
  char cVar7;
  UINT UVar8;
  int local_1c;
  undefined4 uStack_18;
  
  if ((*(uint *)(param_1 + 0x244) & 0x80) != 0x80) {
    uVar6 = 0;
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0),param_2,param_3,(char)param_2);
    if (*(char *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x24) + 6) != '\0') {
      *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x80;
      if (*(int *)(param_1 + 0x230) != 0) {
        FUN_00414340(param_1 + 0x230);
      }
      iVar2 = FUN_004b789c(PTR_PTR_0052f02c,1,param_1,1);
      *(int *)(param_1 + 0x230) = iVar2;
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
        *(undefined4 *)(iVar2 + 0x58) = 0;
        *(undefined4 *)(iVar2 + 0x5c) = 0x406fe000;
      }
      else {
        *(double *)(iVar2 + 0x58) = (double)*(byte *)(*(int *)(param_1 + 0x264) + 0x2e1);
      }
      *(undefined4 *)(*(int *)(param_1 + 0x230) + 0x68) = *(undefined4 *)(param_1 + 0x280);
      uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      iVar2 = *(int *)(param_1 + 0x230);
      *(undefined4 *)(iVar2 + 0x6c) = uVar3;
      if (*(char *)(param_1 + 0x84) == '\0') {
        *(undefined1 *)(iVar2 + 0x50) = 0xff;
      }
      else {
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        *(undefined1 *)(*(int *)(param_1 + 0x230) + 0x50) =
             *(undefined1 *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x24) + 8);
      }
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (*(ushort *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x24) + 4) < 0xd) {
        *(double *)(*(int *)(param_1 + 0x230) + 0x60) =
             (double)(int)(0xff - (uint)*(byte *)(*(int *)(param_1 + 0x230) + 0x50));
      }
      else {
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        local_1c = 0xff - (uint)*(byte *)(*(int *)(param_1 + 0x230) + 0x50);
        *(double *)(*(int *)(param_1 + 0x230) + 0x60) =
             (double)((float)local_1c /
                     ((float)*(ushort *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x24) + 4) /
                     _DAT_0053057c));
      }
      cVar7 = '\b';
      FUN_004b7838(*(undefined4 *)(param_1 + 0x230),0xc);
      if (*(int *)(param_1 + 0x280) == 0) {
        if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
          FUN_00460b1c(*(int *)(param_1 + 0x264));
          uVar6 = FUN_0052f7e0();
          iVar2 = -0x14;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          uVar5 = GetWindowLongA(pHVar4,iVar2);
          if ((uVar5 & 0x80000) != 0x80000) {
            iVar2 = -0x14;
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            uVar5 = GetWindowLongA(pHVar4,iVar2);
            uVar5 = uVar5 | 0x80000;
            iVar2 = -0x14;
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            SetWindowLongA(pHVar4,iVar2,uVar5);
          }
          cVar7 = '\x02';
          FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          (**(code **)PTR_DAT_00786dcc)();
          UVar8 = 0x185;
          hrgnUpdate = (HRGN)0x0;
          lprcUpdate = (RECT *)0x0;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          RedrawWindow(pHVar4,lprcUpdate,hrgnUpdate,UVar8);
          iVar2 = 0;
          pHVar4 = (HWND)FUN_00460b1c(uVar6);
          ShowWindow(pHVar4,iVar2);
        }
        FUN_004b7828(*(undefined4 *)(param_1 + 0x230),1);
        if (cVar7 != '\0') {
          FUN_0045b388(*(undefined4 *)(param_1 + 0x264),0x112,0xf012,0);
        }
      }
      else {
        FUN_0054afdc(*(int *)(param_1 + 0x280),0,0xff);
        if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) != '\0') {
          FUN_00460b1c(*(int *)(param_1 + 0x264));
          (**(code **)PTR_DAT_00786dcc)();
        }
        *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 1;
        UVar8 = 0x60b;
        cy = 0;
        cx = 0;
        Y = 0;
        iVar2 = 0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
        hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowPos(hWnd,pHVar4,iVar2,Y,cx,cy,UVar8);
        iVar2 = -0x14;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar5 = GetWindowLongA(pHVar4,iVar2);
        if ((uVar5 & 0x80000) != 0x80000) {
          iVar2 = -0x14;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          uVar5 = GetWindowLongA(pHVar4,iVar2);
          uVar5 = uVar5 | 0x80000;
          iVar2 = -0x14;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SetWindowLongA(pHVar4,iVar2,uVar5);
        }
        cVar7 = '\0';
        uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        FUN_0052f6bc(uVar3,0,0);
        FUN_004b7828(*(undefined4 *)(param_1 + 0x230),1);
        FUN_00407b80(0xffffffff,0xffffffff,&local_1c);
        iVar2 = *(int *)(param_1 + 0x280);
        *(int *)(iVar2 + 0xc) = local_1c;
        *(undefined4 *)(iVar2 + 0x10) = uStack_18;
        FUN_0045b388(*(undefined4 *)(iVar2 + 0x18),0x112,0xf012,0);
        if ((*(int *)(*(int *)(param_1 + 0x280) + 0xc) != -1) &&
           (*(int *)(*(int *)(param_1 + 0x280) + 0x10) != -1)) {
          iVar2 = *(int *)(*(int *)(param_1 + 0x280) + 0x10);
          if ((iVar2 < 0) && (5 < *(int *)PTR_DAT_00786a64)) {
            piVar1 = *(int **)(*(int *)(param_1 + 0x280) + 0x18);
            (**(code **)(*piVar1 + 0x84))
                      (piVar1,*(undefined4 *)(*(int *)(param_1 + 0x280) + 0xc),iVar2,piVar1[0x13],
                       piVar1[0x12]);
          }
        }
      }
      if (cVar7 != '\0') {
        FUN_0052fe60(param_1,uVar6);
      }
    }
  }
  return;
}

