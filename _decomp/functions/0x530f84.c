// rea decompile_all
// name: FUN_00530f84
// address: 0x530f84
// body: available
// range: 0x530f84-0x5312e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00530f84(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  HWND pHVar7;
  uint uVar8;
  int iVar9;
  HWND pHVar10;
  RECT *lprcUpdate;
  HRGN pHVar11;
  BOOL bRedraw;
  UINT UVar12;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  HRGN local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined1 local_28 [4];
  int local_24;
  undefined1 local_18 [8];
  
  if (*(char *)(param_1 + 0x68) != '\0') {
    cVar1 = FUN_00530ba8(param_1);
    if (((((cVar1 == '\0') && (*(int *)(param_1 + 0xcc) < 1)) &&
         ((*(int *)(param_1 + 0x280) == 0 || (*(int *)(*(int *)(param_1 + 0x264) + 0x248) != 0))))
        && (((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01' ||
             (*(int *)PTR_DAT_007872e8 == 0)) || (*(int *)(*(int *)PTR_DAT_007872e8 + 0xcc) < 1))))
       && ((*(uint *)(param_1 + 0x244) & 0x80) != 0x80)) {
      if (*(int *)(param_1 + 0x270) == 0) {
        iVar2 = FUN_00472e74(PTR_PTR_004701fc,1,*(undefined4 *)PTR_DAT_007870d0);
        *(int *)(param_1 + 0x270) = iVar2;
        *(undefined4 *)(iVar2 + 0xc) = 0x100;
        *(int *)(iVar2 + 700) = param_1;
        *(undefined1 **)(iVar2 + 0x2b8) = &LAB_0053babc;
        *(undefined4 *)(param_1 + 0x278) = *(undefined4 *)(iVar2 + 0x38);
        *(undefined4 *)(param_1 + 0x27c) = *(undefined4 *)(iVar2 + 0x3c);
        iVar2 = *(int *)(param_1 + 0x270);
        *(int *)(iVar2 + 0x3c) = param_1;
        *(undefined1 **)(iVar2 + 0x38) = &LAB_0053bbc4;
        FUN_00474648(iVar2,0);
      }
      FUN_00473cc8(*(undefined4 *)(param_1 + 0x270),0);
      if (*(int *)(param_1 + 0x280) == 0) {
        iVar2 = *(int *)(param_1 + 0x264);
        iVar5 = *(int *)(iVar2 + 0x4c);
        local_44 = *(int *)(iVar2 + 0x44);
        local_40 = *(int *)(iVar2 + 0x40);
        iVar2 = *(int *)(iVar2 + 0x48);
        pHVar11 = CreateRectRgn(0,0,iVar2,iVar5);
        uVar6 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        FUN_0051cd08(uVar6,&local_38);
        local_3c = CreateRectRgn(local_38,local_34,local_30,local_2c);
        CombineRgn(pHVar11,pHVar11,local_3c,4);
        DeleteObject(local_3c);
        bRedraw = 0;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x270));
        SetWindowRgn(pHVar7,pHVar11,bRedraw);
      }
      else {
        iVar3 = FUN_0053a60c(param_1);
        iVar4 = FUN_00539f1c(param_1);
        iVar9 = iVar3 * iVar4 + 1;
        iVar5 = FUN_00539e28(param_1);
        iVar2 = *(int *)(*(int *)(param_1 + 0x264) + 0x44);
        FUN_0053d1fc(param_1,local_28);
        local_44 = FUN_0053092c(*(undefined4 *)(param_1 + 0x280));
        local_44 = (((iVar5 + iVar2) - iVar9) - local_24) - local_44;
        iVar2 = *(int *)(param_1 + 0x264);
        uVar6 = FUN_00460b1c(iVar2);
        local_40 = FUN_00530800(uVar6,*(undefined4 *)(param_1 + 0x280),0);
        local_40 = local_40 + *(int *)(iVar2 + 0x40);
        iVar2 = *(int *)(param_1 + 0x264);
        uVar6 = FUN_00460b1c(iVar2);
        iVar5 = FUN_00530800(uVar6,*(undefined4 *)(param_1 + 0x280),0);
        iVar2 = *(int *)(iVar2 + 0x48) + iVar5 * -2;
        iVar5 = 0;
        if (iVar9 != 0) {
          iVar5 = iVar3 * iVar4 + 2;
        }
      }
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') {
        if (*(int *)PTR_DAT_007872e8 != 0) {
          iVar2 = FUN_0051ce6c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264),1,1);
          iVar2 = iVar2 + *(int *)(*(int *)(param_1 + 0x264) + 0x44) + 2;
          uVar6 = *(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264);
          iVar5 = FUN_0051ce6c(uVar6,CONCAT31((int3)((uint)*(int *)(param_1 + 0x264) >> 8),3),1);
          FUN_00407b80(iVar5 + *(int *)(*(int *)(param_1 + 0x264) + 0x40) + 2,iVar2,local_18);
          FUN_00459cc8(uVar6,local_18,&local_4c);
        }
        UVar12 = 0x658;
        iVar5 = FUN_0053a448(param_1);
        iVar2 = *(int *)(*(int *)(param_1 + 0x264) + 0x48);
        pHVar10 = (HWND)0x0;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x270));
        SetWindowPos(pHVar7,pHVar10,local_4c,local_48,iVar2,iVar5,UVar12);
      }
      else {
        iVar3 = -0x14;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar8 = GetWindowLongA(pHVar7,iVar3);
        if ((uVar8 & 8) == 8) {
          UVar12 = 0x658;
          pHVar10 = (HWND)0xffffffff;
          iVar3 = local_40;
          iVar4 = local_44;
          pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x270));
          SetWindowPos(pHVar7,pHVar10,iVar3,iVar4,iVar2,iVar5,UVar12);
        }
        else {
          UVar12 = 0x658;
          pHVar10 = (HWND)0x0;
          iVar3 = local_40;
          iVar4 = local_44;
          pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x270));
          SetWindowPos(pHVar7,pHVar10,iVar3,iVar4,iVar2,iVar5,UVar12);
        }
      }
      UVar12 = 0x501;
      pHVar11 = (HRGN)0x0;
      lprcUpdate = (RECT *)0x0;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x270));
      RedrawWindow(pHVar7,lprcUpdate,pHVar11,UVar12);
    }
  }
  return;
}

