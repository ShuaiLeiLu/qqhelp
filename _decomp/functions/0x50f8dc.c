// rea decompile_all
// name: FUN_0050f8dc
// address: 0x50f8dc
// body: available
// range: 0x50f8dc-0x510312 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050f8dc(undefined4 param_1,undefined4 param_2,int *param_3,char param_4,char param_5,
                 int *param_6,undefined4 *param_7,int *param_8,int *param_9)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int cy;
  HDC pHVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  DWORD DVar15;
  int local_14;
  int local_10;
  
  iVar1 = FUN_0043da8c(*param_8,*param_7);
  iVar2 = FUN_0043da8c(param_8[2],param_7[2]);
  iVar3 = FUN_0043da8c(param_8[1],param_7[1]);
  cy = FUN_0043da8c(param_8[3],param_7[3]);
  iVar14 = 3;
  FUN_0043b8dc(param_1);
  pHVar4 = (HDC)FUN_00436ed0();
  SetStretchBltMode(pHVar4,iVar14);
  DVar15 = 0xcc0020;
  iVar14 = param_9[1];
  iVar9 = *param_9;
  FUN_0043b8dc(param_2);
  pHVar4 = (HDC)FUN_00436ed0();
  iVar10 = *param_8;
  iVar6 = param_3[1];
  iVar7 = *param_3;
  iVar8 = iVar3;
  FUN_0043b8dc(param_1);
  pHVar5 = (HDC)FUN_00436ed0();
  BitBlt(pHVar5,iVar7,iVar6,iVar10,iVar8,pHVar4,iVar9,iVar14,DVar15);
  if (param_8[1] != iVar3) {
    DVar15 = 0xcc0020;
    iVar6 = param_9[1] + iVar3;
    iVar14 = *param_9;
    FUN_0043b8dc(param_2);
    pHVar4 = (HDC)FUN_00436ed0();
    iVar7 = param_8[1] - iVar3;
    iVar8 = param_3[1] + iVar3;
    iVar9 = *param_3;
    iVar10 = iVar1;
    FUN_0043b8dc(param_1);
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(pHVar5,iVar9,iVar8,iVar10,iVar7,pHVar4,iVar14,iVar6,DVar15);
  }
  DVar15 = 0xcc0020;
  iVar7 = param_9[3] - cy;
  iVar14 = *param_9;
  FUN_0043b8dc(param_2);
  pHVar4 = (HDC)FUN_00436ed0();
  iVar9 = *param_8;
  iVar8 = param_3[3] - cy;
  iVar10 = *param_3;
  iVar6 = cy;
  FUN_0043b8dc(param_1);
  pHVar5 = (HDC)FUN_00436ed0();
  BitBlt(pHVar5,iVar10,iVar8,iVar9,iVar6,pHVar4,iVar14,iVar7,DVar15);
  if (param_8[3] != cy) {
    DVar15 = 0xcc0020;
    iVar6 = param_9[3] - param_8[3];
    iVar14 = *param_9;
    FUN_0043b8dc(param_2);
    pHVar4 = (HDC)FUN_00436ed0();
    iVar7 = param_8[3] - cy;
    iVar8 = param_3[3] - param_8[3];
    iVar9 = *param_3;
    iVar10 = iVar1;
    FUN_0043b8dc(param_1);
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(pHVar5,iVar9,iVar8,iVar10,iVar7,pHVar4,iVar14,iVar6,DVar15);
  }
  DVar15 = 0xcc0020;
  iVar14 = param_9[1];
  iVar7 = param_9[2] - param_8[2];
  FUN_0043b8dc(param_2);
  pHVar4 = (HDC)FUN_00436ed0();
  iVar9 = param_8[2];
  iVar10 = param_3[1];
  iVar8 = param_3[2] - param_8[2];
  iVar6 = iVar3;
  FUN_0043b8dc(param_1);
  pHVar5 = (HDC)FUN_00436ed0();
  BitBlt(pHVar5,iVar8,iVar10,iVar9,iVar6,pHVar4,iVar7,iVar14,DVar15);
  if (param_8[1] != iVar3) {
    DVar15 = 0xcc0020;
    iVar9 = param_9[1] + iVar3;
    iVar10 = param_9[2] - iVar2;
    FUN_0043b8dc(param_2);
    pHVar4 = (HDC)FUN_00436ed0();
    iVar6 = param_8[1] - iVar3;
    iVar7 = param_3[1] + iVar3;
    iVar8 = param_3[2] - iVar2;
    iVar14 = iVar2;
    FUN_0043b8dc(param_1);
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(pHVar5,iVar8,iVar7,iVar14,iVar6,pHVar4,iVar10,iVar9,DVar15);
  }
  DVar15 = 0xcc0020;
  iVar10 = param_9[3] - cy;
  iVar6 = param_9[2] - param_8[2];
  FUN_0043b8dc(param_2);
  pHVar4 = (HDC)FUN_00436ed0();
  iVar14 = param_8[2];
  iVar7 = param_3[3] - cy;
  iVar8 = param_3[2] - param_8[2];
  iVar9 = cy;
  FUN_0043b8dc(param_1);
  pHVar5 = (HDC)FUN_00436ed0();
  BitBlt(pHVar5,iVar8,iVar7,iVar14,iVar9,pHVar4,iVar6,iVar10,DVar15);
  if (param_8[2] != cy) {
    DVar15 = 0xcc0020;
    iVar9 = param_9[3] - param_8[3];
    iVar10 = param_9[2] - iVar2;
    FUN_0043b8dc(param_2);
    pHVar4 = (HDC)FUN_00436ed0();
    iVar6 = param_8[3] - cy;
    iVar7 = param_3[3] - param_8[3];
    iVar8 = param_3[2] - iVar2;
    iVar14 = iVar2;
    FUN_0043b8dc(param_1);
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(pHVar5,iVar8,iVar7,iVar14,iVar6,pHVar4,iVar10,iVar9,DVar15);
  }
  iVar14 = FUN_0055aa54(param_9,1);
  iVar14 = FUN_0043db50(0,(iVar14 - param_8[2]) - *param_8);
  iVar9 = FUN_0055aa68(param_9,1);
  iVar9 = FUN_0043db50(0,(iVar9 - param_8[3]) - param_8[1]);
  if (iVar9 != 0) {
    if (*param_6 == 0) {
      iVar10 = *param_3;
      for (local_14 = param_3[1] + param_8[1]; local_14 < (param_3[3] - param_8[3]) - iVar9;
          local_14 = local_14 + iVar9) {
        DVar15 = 0xcc0020;
        iVar11 = param_9[1] + param_8[1];
        iVar6 = *param_9;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar7 = iVar10;
        iVar8 = local_14;
        iVar13 = iVar1;
        iVar12 = iVar9;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,iVar7,iVar8,iVar13,iVar12,pHVar4,iVar6,iVar11,DVar15);
      }
      if (local_14 < param_3[3] - param_8[3]) {
        DVar15 = 0xcc0020;
        iVar7 = param_9[1] + param_8[1];
        iVar6 = *param_9;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar8 = (param_3[3] - param_8[3]) - local_14;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,iVar10,local_14,iVar1,iVar8,pHVar4,iVar6,iVar7,DVar15);
      }
    }
    else if (*param_6 == 1) {
      iVar8 = ((param_9[3] - param_9[1]) - param_8[1]) - param_8[3];
      DVar15 = 0xcc0020;
      iVar13 = param_9[1] + param_8[1];
      iVar10 = *param_9;
      iVar7 = iVar1;
      FUN_0043b8dc(param_2);
      pHVar4 = (HDC)FUN_00436ed0();
      iVar12 = ((param_3[3] - param_3[1]) - param_8[1]) - param_8[3];
      iVar11 = param_3[1] + param_8[1];
      iVar6 = *param_3;
      FUN_0043b8dc(param_1);
      pHVar5 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar5,iVar6,iVar11,iVar1,iVar12,pHVar4,iVar10,iVar13,iVar7,iVar8,DVar15);
    }
  }
  if (iVar14 != 0) {
    if (param_6[1] == 0) {
      iVar10 = param_3[1];
      for (local_10 = *param_3 + *param_8; local_10 < (param_3[2] - param_8[2]) - iVar14;
          local_10 = local_10 + iVar14) {
        DVar15 = 0xcc0020;
        iVar6 = param_9[1];
        iVar12 = *param_9 + *param_8;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar7 = local_10;
        iVar8 = iVar10;
        iVar1 = iVar14;
        iVar13 = iVar3;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,iVar7,iVar8,iVar1,iVar13,pHVar4,iVar12,iVar6,DVar15);
      }
      if (local_10 < param_3[2] - param_8[2]) {
        DVar15 = 0xcc0020;
        iVar6 = param_9[1];
        iVar7 = *param_9 + *param_8;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar8 = (param_3[2] - param_8[2]) - local_10;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,local_10,iVar10,iVar8,iVar3,pHVar4,iVar7,iVar6,DVar15);
      }
    }
    else if (param_6[1] == 1) {
      DVar15 = 0xcc0020;
      iVar8 = ((param_9[2] - *param_9) - *param_8) - param_8[2];
      iVar10 = param_9[1];
      iVar1 = *param_9 + *param_8;
      iVar7 = iVar3;
      FUN_0043b8dc(param_2);
      pHVar4 = (HDC)FUN_00436ed0();
      iVar13 = ((param_3[2] - *param_3) - *param_8) - param_8[2];
      iVar6 = param_3[1];
      iVar12 = *param_3 + *param_8;
      FUN_0043b8dc(param_1);
      pHVar5 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar5,iVar12,iVar6,iVar13,iVar3,pHVar4,iVar1,iVar10,iVar8,iVar7,DVar15);
    }
  }
  if (iVar9 != 0) {
    if (param_6[2] == 0) {
      iVar10 = param_3[2] - iVar2;
      for (local_14 = param_3[1] + param_8[1]; local_14 < (param_3[3] - param_8[3]) - iVar9;
          local_14 = local_14 + iVar9) {
        DVar15 = 0xcc0020;
        iVar3 = param_9[1] + param_8[1];
        iVar13 = param_9[2] - iVar2;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar6 = iVar10;
        iVar7 = local_14;
        iVar8 = iVar2;
        iVar1 = iVar9;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,iVar6,iVar7,iVar8,iVar1,pHVar4,iVar13,iVar3,DVar15);
      }
      if (local_14 < param_3[3] - param_8[3]) {
        DVar15 = 0xcc0020;
        iVar6 = param_9[1] + param_8[1];
        iVar7 = param_9[2] - iVar2;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar8 = (param_3[3] - param_8[3]) - local_14;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,iVar10,local_14,iVar2,iVar8,pHVar4,iVar7,iVar6,DVar15);
      }
    }
    else if (param_6[2] == 1) {
      DVar15 = 0xcc0020;
      iVar6 = ((param_9[3] - param_9[1]) - param_8[3]) - param_8[1];
      iVar7 = param_9[1] + param_8[1];
      iVar8 = param_9[2] - iVar2;
      iVar10 = iVar2;
      FUN_0043b8dc(param_2);
      pHVar4 = (HDC)FUN_00436ed0();
      iVar1 = ((param_3[3] - param_3[1]) - param_8[3]) - param_8[1];
      iVar3 = param_3[1] + param_8[1];
      iVar13 = param_3[2] - iVar2;
      FUN_0043b8dc(param_1);
      pHVar5 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar5,iVar13,iVar3,iVar2,iVar1,pHVar4,iVar8,iVar7,iVar10,iVar6,DVar15);
    }
  }
  if (iVar14 != 0) {
    if (param_6[3] == 0) {
      iVar10 = param_3[3] - cy;
      for (local_10 = *param_3 + *param_8; local_10 < (param_3[2] - param_8[2]) - iVar14;
          local_10 = local_10 + iVar14) {
        DVar15 = 0xcc0020;
        iVar2 = param_9[3] - cy;
        iVar3 = *param_9 + *param_8;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar6 = local_10;
        iVar7 = iVar10;
        iVar8 = iVar14;
        iVar1 = cy;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,iVar6,iVar7,iVar8,iVar1,pHVar4,iVar3,iVar2,DVar15);
      }
      if (local_10 < param_3[2] - param_8[2]) {
        DVar15 = 0xcc0020;
        iVar6 = param_9[3] - cy;
        iVar7 = *param_9 + *param_8;
        FUN_0043b8dc(param_2);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar8 = (param_3[2] - param_8[2]) - local_10;
        FUN_0043b8dc(param_1);
        pHVar5 = (HDC)FUN_00436ed0();
        BitBlt(pHVar5,local_10,iVar10,iVar8,cy,pHVar4,iVar7,iVar6,DVar15);
      }
    }
    else if (param_6[3] == 1) {
      DVar15 = 0xcc0020;
      iVar6 = ((param_9[2] - *param_9) - param_8[2]) - *param_8;
      iVar7 = param_9[3] - cy;
      iVar8 = *param_9 + *param_8;
      iVar10 = cy;
      FUN_0043b8dc(param_2);
      pHVar4 = (HDC)FUN_00436ed0();
      iVar1 = ((param_3[2] - *param_3) - param_8[2]) - *param_8;
      iVar2 = param_3[3] - cy;
      iVar3 = *param_3 + *param_8;
      FUN_0043b8dc(param_1);
      pHVar5 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar5,iVar3,iVar2,iVar1,cy,pHVar4,iVar8,iVar7,iVar6,iVar10,DVar15);
    }
  }
  if (param_4 != '\0') {
    if (param_5 == '\0') {
      if ((iVar9 != 0) && (iVar14 != 0)) {
        for (local_10 = *param_3 + *param_8; local_10 < (param_3[2] - param_8[2]) - iVar14;
            local_10 = local_10 + iVar14) {
          for (local_14 = param_3[1] + param_8[1]; local_14 < (param_3[3] - param_8[3]) - iVar9;
              local_14 = local_14 + iVar9) {
            DVar15 = 0xcc0020;
            iVar1 = param_9[1] + param_8[1];
            iVar2 = *param_9 + *param_8;
            FUN_0043b8dc(param_2);
            pHVar4 = (HDC)FUN_00436ed0();
            iVar10 = local_10;
            iVar6 = local_14;
            iVar7 = iVar14;
            iVar8 = iVar9;
            FUN_0043b8dc(param_1);
            pHVar5 = (HDC)FUN_00436ed0();
            BitBlt(pHVar5,iVar10,iVar6,iVar7,iVar8,pHVar4,iVar2,iVar1,DVar15);
          }
          if (local_14 < param_3[3] - param_8[3]) {
            DVar15 = 0xcc0020;
            iVar7 = param_9[1] + param_8[1];
            iVar8 = *param_9 + *param_8;
            FUN_0043b8dc(param_2);
            pHVar4 = (HDC)FUN_00436ed0();
            iVar1 = (param_3[3] - param_8[3]) - local_14;
            iVar10 = local_10;
            iVar6 = iVar14;
            FUN_0043b8dc(param_1);
            pHVar5 = (HDC)FUN_00436ed0();
            BitBlt(pHVar5,iVar10,local_14,iVar6,iVar1,pHVar4,iVar8,iVar7,DVar15);
          }
        }
        if (local_10 < param_3[2] - param_8[2]) {
          for (local_14 = param_3[1] + param_8[1]; local_14 < (param_3[3] - param_8[3]) - iVar9;
              local_14 = local_14 + iVar9) {
            DVar15 = 0xcc0020;
            iVar7 = param_9[1] + param_8[1];
            iVar8 = *param_9 + *param_8;
            FUN_0043b8dc(param_2);
            pHVar4 = (HDC)FUN_00436ed0();
            iVar1 = (param_3[2] - param_8[2]) - local_10;
            iVar14 = local_10;
            iVar10 = local_14;
            iVar6 = iVar9;
            FUN_0043b8dc(param_1);
            pHVar5 = (HDC)FUN_00436ed0();
            BitBlt(pHVar5,iVar14,iVar10,iVar1,iVar6,pHVar4,iVar8,iVar7,DVar15);
          }
          if (local_14 < param_3[3] - param_8[3]) {
            DVar15 = 0xcc0020;
            iVar14 = param_9[1] + param_8[1];
            iVar9 = *param_9 + *param_8;
            FUN_0043b8dc(param_2);
            pHVar4 = (HDC)FUN_00436ed0();
            iVar10 = (param_3[3] - param_8[3]) - local_14;
            iVar6 = (param_3[2] - param_8[2]) - local_10;
            FUN_0043b8dc(param_1);
            pHVar5 = (HDC)FUN_00436ed0();
            BitBlt(pHVar5,local_10,local_14,iVar6,iVar10,pHVar4,iVar9,iVar14,DVar15);
          }
        }
      }
    }
    else if (param_5 == '\x01') {
      DVar15 = 0xcc0020;
      iVar14 = ((param_9[3] - param_9[1]) - param_8[3]) - param_8[1];
      iVar9 = ((param_9[2] - *param_9) - param_8[2]) - *param_8;
      iVar10 = param_9[1] + param_8[1];
      iVar6 = *param_9 + *param_8;
      FUN_0043b8dc(param_2);
      pHVar4 = (HDC)FUN_00436ed0();
      iVar7 = ((param_3[3] - param_3[1]) - param_8[3]) - param_8[1];
      iVar8 = ((param_3[2] - *param_3) - param_8[2]) - *param_8;
      iVar1 = param_3[1] + param_8[1];
      iVar2 = *param_3 + *param_8;
      FUN_0043b8dc(param_1);
      pHVar5 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar5,iVar2,iVar1,iVar8,iVar7,pHVar4,iVar6,iVar10,iVar9,iVar14,DVar15);
    }
  }
  return;
}

