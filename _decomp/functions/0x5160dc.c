// rea decompile_all
// name: FUN_005160dc
// address: 0x5160dc
// body: available
// range: 0x5160dc-0x51631f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005160dc(int param_1,int *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int y1;
  int iVar11;
  int iVar12;
  DWORD DVar13;
  int iStack_18;
  int iStack_14;
  
  if (param_3 != (int *)0x0) {
    iVar2 = (**(code **)(*param_3 + 0x2c))();
    iVar3 = (**(code **)(*param_3 + 0x20))();
    if ((iVar2 != 0) && (iVar3 != 0)) {
      *(undefined4 *)(param_1 + 0x28) = 0;
      *(undefined4 *)(param_1 + 0x2c) = 0;
      *(undefined4 *)(param_1 + 0x30) = 0;
      *(undefined4 *)(param_1 + 0x34) = 0;
      cVar1 = FUN_00404544(param_3,PTR_LAB_00434d90);
      if (cVar1 == '\0') {
        cVar1 = FUN_00404544(param_3,PTR_PTR_004b5bfc);
        if (cVar1 != '\0') {
          pHVar5 = (HDC)FUN_00436ed0(param_1);
          iVar4 = SaveDC(pHVar5);
          iVar8 = param_2[3];
          iVar6 = param_2[2];
          iVar10 = param_2[1];
          iVar12 = *param_2;
          pHVar5 = (HDC)FUN_00436ed0(param_1);
          IntersectClipRect(pHVar5,iVar12,iVar10,iVar6,iVar8);
          iVar8 = FUN_0055aa54(param_2,0);
          iVar6 = FUN_0055aa68(param_2,0);
          if (-1 < iVar8 / iVar2) {
            iStack_18 = iVar8 / iVar2 + 1;
            iVar8 = 0;
            do {
              if (-1 < iVar6 / iVar3) {
                iStack_14 = iVar6 / iVar3 + 1;
                iVar10 = 0;
                do {
                  FUN_00436824(param_1,*param_2 + iVar8 * iVar2,param_2[1] + iVar10 * iVar3,param_3)
                  ;
                  iVar10 = iVar10 + 1;
                  iStack_14 = iStack_14 + -1;
                } while (iStack_14 != 0);
              }
              iVar8 = iVar8 + 1;
              iStack_18 = iStack_18 + -1;
            } while (iStack_18 != 0);
          }
          pHVar5 = (HDC)FUN_00436ed0(param_1);
          RestoreDC(pHVar5,iVar4);
        }
      }
      else {
        for (iVar8 = *param_2; iVar8 < param_2[2] - iVar2; iVar8 = iVar8 + iVar2) {
          for (iVar6 = param_2[1]; iVar6 < param_2[3] - iVar3; iVar6 = iVar6 + iVar3) {
            DVar13 = 0xcc0020;
            y1 = 0;
            iVar11 = 0;
            FUN_0043b8dc(param_3);
            pHVar5 = (HDC)FUN_00436ed0();
            iVar10 = iVar8;
            iVar12 = iVar6;
            iVar4 = iVar2;
            iVar9 = iVar3;
            pHVar7 = (HDC)FUN_00436ed0(param_1);
            BitBlt(pHVar7,iVar10,iVar12,iVar4,iVar9,pHVar5,iVar11,y1,DVar13);
          }
          DVar13 = 0xcc0020;
          iVar11 = 0;
          iVar9 = 0;
          FUN_0043b8dc(param_3);
          pHVar5 = (HDC)FUN_00436ed0();
          iVar4 = param_2[3] - iVar6;
          iVar10 = iVar8;
          iVar12 = iVar2;
          pHVar7 = (HDC)FUN_00436ed0(param_1);
          BitBlt(pHVar7,iVar10,iVar6,iVar12,iVar4,pHVar5,iVar9,iVar11,DVar13);
        }
        for (iVar2 = param_2[1]; iVar2 < param_2[3] - iVar3; iVar2 = iVar2 + iVar3) {
          DVar13 = 0xcc0020;
          iVar11 = 0;
          iVar9 = 0;
          FUN_0043b8dc(param_3);
          pHVar5 = (HDC)FUN_00436ed0();
          iVar4 = param_2[2] - iVar8;
          iVar6 = iVar8;
          iVar10 = iVar2;
          iVar12 = iVar3;
          pHVar7 = (HDC)FUN_00436ed0(param_1);
          BitBlt(pHVar7,iVar6,iVar10,iVar4,iVar12,pHVar5,iVar9,iVar11,DVar13);
        }
        DVar13 = 0xcc0020;
        iVar12 = 0;
        iVar10 = 0;
        FUN_0043b8dc(param_3);
        pHVar5 = (HDC)FUN_00436ed0();
        iVar3 = param_2[3] - iVar2;
        iVar6 = param_2[2] - iVar8;
        pHVar7 = (HDC)FUN_00436ed0(param_1);
        BitBlt(pHVar7,iVar8,iVar2,iVar6,iVar3,pHVar5,iVar10,iVar12,DVar13);
      }
    }
  }
  return;
}

