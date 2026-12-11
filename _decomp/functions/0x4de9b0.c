// rea decompile_all
// name: FUN_004de9b0
// address: 0x4de9b0
// body: available
// range: 0x4de9b0-0x4decfb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004de9b0(int param_1,int *param_2)

{
  undefined1 uVar1;
  char cVar2;
  int nSavedDC;
  int iVar3;
  int iVar4;
  int iVar5;
  BOOL BVar6;
  bool bVar7;
  undefined1 local_12b [8];
  undefined1 local_123 [19];
  byte local_110 [256];
  
  iVar5 = *param_2;
  if (iVar5 == 0x14) {
    uVar1 = FUN_0056d954(*(undefined4 *)(param_1 + 0x6c));
    *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x28) = uVar1;
    param_2[3] = 1;
  }
  else {
    if (iVar5 == 0x115) {
      if (((short)param_2[1] == 4) &&
         (cVar2 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                               s_DataSource_004ded04), cVar2 != '\0')) {
        if (4 < *(short *)((int)param_2 + 6)) {
          *(short *)((int)param_2 + 6) = *(short *)((int)param_2 + 6);
        }
        iVar5 = *(int *)(param_1 + 0x80);
        *(undefined4 *)(iVar5 + 0x25) = 0x1c;
        *(undefined4 *)(iVar5 + 0x29) = 0x17;
        cVar2 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),s_DataSource_004ded04)
        ;
        if (cVar2 == '\0') {
          *(int *)(*(int *)(param_1 + 0x80) + 0x39) = *(int *)(*(int *)(param_1 + 0x80) + 0x3d) + 1;
        }
        else {
          *(undefined4 *)(*(int *)(param_1 + 0x80) + 0x39) =
               *(undefined4 *)(*(int *)(param_1 + 0x80) + 0x3d);
        }
        SetScrollInfo(*(HWND *)(param_1 + 0x54),1,(LPCSCROLLINFO)(*(int *)(param_1 + 0x80) + 0x25),0
                     );
      }
      if (((short)param_2[1] == 5) &&
         (cVar2 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                               s_DataSource_004ded04), cVar2 != '\0')) {
        iVar5 = *(int *)(param_1 + 0x80);
        *(undefined4 *)(iVar5 + 0x25) = 0x1c;
        *(undefined4 *)(iVar5 + 0x29) = 0x17;
        *(undefined4 *)(iVar5 + 0x39) = *(undefined4 *)(iVar5 + 0x3d);
        SetScrollInfo(*(HWND *)(param_1 + 0x54),1,(LPCSCROLLINFO)(iVar5 + 0x25),0);
      }
      if (((short)param_2[1] == 8) &&
         (cVar2 = FUN_0055afe0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),
                               s_DataSource_004ded04), cVar2 != '\0')) {
        FUN_004042fc(**(undefined4 **)(*(int *)(param_1 + 0x6c) + 0x44),local_110);
        bVar7 = local_110[0] == 0xffffffff;
        FUN_00403a3c(local_110,s_TwwDBGrid_004ded10);
        if (!bVar7) {
          FUN_004dacd0(*(undefined4 *)(param_1 + 0x54),0x115,4,
                       *(undefined4 *)(*(int *)(param_1 + 0x80) + 0x3d));
        }
      }
    }
    else if (iVar5 == 0x202) {
      if (*(char *)(*(int *)(param_1 + 0x80) + 0x24) != '\0') {
        FUN_00517da0(local_12b);
        FUN_004d7cb0(param_1,*(undefined4 *)(param_1 + 0x54),local_123);
        cVar2 = FUN_00407b88(local_123,local_12b);
        if (cVar2 != '\0') {
          iVar5 = FUN_004db140(param_1,*(undefined4 *)(param_1 + 0x54),0xffffffff,param_2[2]);
          param_2[3] = iVar5;
          return;
        }
      }
    }
    else if (iVar5 == 0x317) {
      FUN_004dc100(param_1,param_2);
      nSavedDC = SaveDC((HDC)param_2[1]);
      FUN_00458aec(param_2[1],*(undefined4 *)(param_1 + 0x88),*(undefined4 *)(param_1 + 0x88));
      iVar3 = FUN_004d7ad8(*(undefined4 *)(param_1 + 0x7c),1,0);
      iVar3 = iVar3 * (uint)*(byte *)(*(int *)(param_1 + 0x7c) + 0x24);
      iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
      iVar3 = (iVar5 + *(int *)(param_1 + 0x88) * -2) - iVar3;
      iVar5 = *(int *)(param_1 + 0x80);
      iVar4 = FUN_004d7ad8(iVar5,1,0);
      iVar4 = iVar4 * (uint)*(byte *)(iVar5 + 0x24);
      iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
      IntersectClipRect((HDC)param_2[1],0,0,(iVar5 + *(int *)(param_1 + 0x88) * -2) - iVar4,iVar3);
      SendMessageA(*(HWND *)(param_1 + 0x54),0xf,param_2[1],param_2[2]);
      RestoreDC((HDC)param_2[1],nSavedDC);
      return;
    }
    FUN_004dc100(param_1,param_2);
    iVar5 = *param_2;
    if (iVar5 == 0xf) {
      FUN_004d6f10(param_1,1);
    }
    else if (iVar5 == 0x47) {
      BVar6 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
      if (BVar6 != 0) {
        SendMessageA(*(HWND *)(param_1 + 0x54),0x85,0,0);
      }
    }
    else if ((((iVar5 == 0xa100) && (*(short *)((int)param_2 + 6) == 2)) &&
             (iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c)), iVar5 == param_2[2])) &&
            ((*(int *)(*(int *)(param_1 + 0x6c) + 0x44) != 0 &&
             (cVar2 = FUN_00404544(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),DAT_007750d8),
             cVar2 != '\0')))) {
      iVar5 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
      uVar1 = *(undefined1 *)(iVar5 + 0x254);
      FUN_004b8360(iVar5,0);
      FUN_004b8360(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),uVar1);
    }
  }
  return;
}

