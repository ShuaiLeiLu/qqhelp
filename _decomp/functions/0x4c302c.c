// rea decompile_all
// name: FUN_004c302c
// address: 0x4c302c
// body: available
// range: 0x4c302c-0x4c3a26 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c3065 (push 0x4c3a27 followed by fs-segment stack chaining); handler 0x4c3a27 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c302c(int *param_1,undefined4 param_2,char param_3,int param_4,undefined4 *param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  HDC hdc;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  int **ppiVar14;
  undefined4 *in_FS_OFFSET;
  byte bVar15;
  int *apiStackY_1860 [7];
  int aiStackY_1844 [502];
  int *apiStackY_106c [7];
  int aiStackY_1050 [996];
  int *piVar16;
  int *piVar17;
  int iVar18;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  int local_84;
  int *apiStack_80 [6];
  int local_68;
  int local_64 [3];
  short local_58;
  short local_56;
  ushort local_52;
  int local_4c;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  char local_39;
  int *local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  char local_9;
  int local_8;
  
  bVar15 = 0;
  ppiVar14 = apiStack_80 + 3;
  for (iVar11 = 0xe; iVar11 != 0; iVar11 = iVar11 + -1) {
    *ppiVar14 = (int *)*param_5;
    param_5 = param_5 + 1;
    ppiVar14 = ppiVar14 + 1;
  }
  puStack_94 = (undefined1 *)0x4c305a;
  local_9 = param_3;
  local_8 = param_2;
  FUN_0040604c(apiStack_80 + 3,PTR_DAT_004b5dc4);
  puStack_98 = &LAB_004c3a27;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  puStack_94 = (undefined1 *)(local_64 + 0x18);
  iVar11 = (**(code **)(*param_1 + 0x2c))();
  if (((1 < iVar11) && (iVar11 = (**(code **)(*param_1 + 0x20))(), 1 < iVar11)) && (local_4c != 0))
  {
    local_28 = (int)local_48;
    local_2c = (int)local_46;
    local_30 = (int)local_44;
    local_34 = (int)local_42;
    iVar11 = (**(code **)(*param_1 + 0x2c))();
    if (iVar11 < local_28 + local_30) {
      iVar11 = (**(code **)(*param_1 + 0x2c))();
      uVar12 = (local_28 + local_30) - iVar11;
      iVar11 = (int)uVar12 >> 1;
      if (iVar11 < 0) {
        iVar11 = iVar11 + (uint)((uVar12 & 1) != 0);
      }
      local_28 = local_28 - iVar11;
      local_30 = local_30 - iVar11;
      uVar12 = (**(code **)(*param_1 + 0x2c))();
      uVar12 = uVar12 & 0x80000001;
      if ((int)uVar12 < 0) {
        uVar12 = (uVar12 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar12) {
        local_30 = local_30 + -1;
      }
      if (local_28 < 0) {
        local_28 = 0;
      }
      if (local_30 < 0) {
        local_30 = 0;
      }
    }
    iVar11 = (**(code **)(*param_1 + 0x20))();
    if (iVar11 < local_2c + local_34) {
      iVar11 = (**(code **)(*param_1 + 0x20))();
      uVar12 = (local_2c + local_34) - iVar11;
      iVar11 = (int)uVar12 >> 1;
      if (iVar11 < 0) {
        iVar11 = iVar11 + (uint)((uVar12 & 1) != 0);
      }
      local_2c = local_2c - iVar11;
      local_34 = local_34 - iVar11;
      uVar12 = (**(code **)(*param_1 + 0x20))();
      uVar12 = uVar12 & 0x80000001;
      if ((int)uVar12 < 0) {
        uVar12 = (uVar12 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar12) {
        local_34 = local_34 + -1;
      }
      if (local_2c < 0) {
        local_2c = 0;
      }
      if (local_34 < 0) {
        local_34 = 0;
      }
    }
    if (local_58 < 1) {
      local_58 = 1;
      uVar2 = (**(code **)(*apiStack_80[3] + 0x20))();
      piVar16 = &local_84;
      uVar3 = (**(code **)(*apiStack_80[3] + 0x2c))();
      FUN_0042742c(0,0,uVar3,piVar16,uVar2);
      local_68 = local_84;
      local_64[(uint)bVar15 * -2] = (int)apiStack_80[(uint)bVar15 * -2];
      local_64[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1] =
           (int)apiStack_80[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1];
      (local_64 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1] =
           (int)(apiStack_80 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1];
    }
    if (local_58 <= param_4) {
      param_4 = local_58 + -1;
    }
    local_20 = FUN_0055aa54(&local_68,0);
    local_20 = local_20 / (int)local_58;
    if (local_56 == 0) {
      local_1c = FUN_0055aa68(&local_68,0);
      local_24 = 0;
    }
    else {
      local_24 = FUN_0055aa68(&local_68,0);
      local_24 = local_24 / (local_56 + 1);
      local_1c = local_24;
    }
    iVar11 = (local_20 - local_48) - (int)local_44;
    if (iVar11 < 0) {
      iVar11 = 0;
    }
    local_14 = (local_1c - local_46) - (int)local_42;
    if (local_14 < 0) {
      local_14 = 0;
    }
    local_18 = (int)((longlong)local_20 * (longlong)param_4) + local_68;
    if (apiStack_80[3] == (int *)0x0) {
      local_38 = *(int **)(local_4c + 0x7a80);
    }
    else {
      local_38 = apiStack_80[3];
    }
    if ((local_52 & 1) == 1) {
      local_39 = '\x01';
      iVar18 = 3;
      FUN_0043b8dc(param_1,(int)((ulonglong)((longlong)local_20 * (longlong)param_4) >> 0x20));
      hdc = (HDC)FUN_00436ed0();
      SetStretchBltMode(hdc,iVar18);
    }
    else {
      local_39 = '\0';
    }
    iVar13 = local_28 + -1;
    FUN_004c2a28(0,0,iVar13,1,apiStack_80 + 3,local_8,param_1,local_64[0] + local_2c + -1,
                 local_18 + local_28 + -1,local_64[0],local_18,local_2c + -1);
    iVar4 = (**(code **)(*param_1 + 0x20))();
    iVar4 = iVar4 + -1;
    iVar5 = (local_64[0] + local_1c) - local_34;
    iVar6 = local_48 + local_18 + -1;
    iVar7 = local_64[0] + local_1c + -1;
    ppiVar14 = apiStack_80 + 3;
    uVar2 = 1;
    iVar18 = local_8;
    piVar16 = param_1;
    iVar10 = local_18;
    iVar8 = (**(code **)(*param_1 + 0x20))();
    FUN_004c2a28(0,iVar8 - local_34,iVar13,uVar2,ppiVar14,iVar18,piVar16,iVar7,iVar6,iVar5,iVar10,
                 iVar4);
    if (0 < local_14) {
      local_10 = local_2c;
      if (local_39 == '\0') {
        while (iVar18 = (**(code **)(*param_1 + 0x20))(), local_10 < (iVar18 - local_14) - local_34)
        {
          FUN_004c2a28(0,local_10,local_28 + -1,0,apiStack_80 + 3,local_8,param_1,
                       local_64[0] + local_2c + local_14 + -1,local_68 + local_18 + local_28 + -1,
                       local_64[0] + local_2c,local_18,local_10 + local_14 + -1);
          local_10 = local_10 + local_14;
        }
        iVar18 = (**(code **)(*param_1 + 0x20))();
        if (local_10 < iVar18 - local_34) {
          iVar18 = (**(code **)(*param_1 + 0x20))();
          FUN_004c2a28(0,local_10,local_28 + -1,0,apiStack_80 + 3,local_8,param_1,
                       local_64[0] + local_2c + local_14 + -1,local_18 + local_28 + -1,
                       local_64[0] + local_2c,local_18,(iVar18 - local_34) + -1);
        }
      }
      else {
        iVar18 = (**(code **)(*param_1 + 0x20))();
        FUN_00526110(0,local_10,local_28,0,local_24,local_38,param_1,local_14,local_28,
                     local_64[0] + local_2c,local_18,(iVar18 - local_34) - local_2c);
      }
    }
    iVar18 = local_28;
    if (0 < iVar11) {
      if (local_39 == '\0') {
        for (; iVar10 = (**(code **)(*param_1 + 0x2c))(), iVar18 < (iVar10 - iVar11) - local_30;
            iVar18 = iVar18 + iVar11) {
          FUN_004c2a28(iVar18,0,iVar11 + iVar18 + -1,0,apiStack_80 + 3,local_8,param_1,
                       local_64[0] + local_2c + -1,local_18 + iVar11 + local_28 + -1,local_64[0],
                       local_18 + local_28,local_2c + -1);
        }
        iVar10 = (**(code **)(*param_1 + 0x2c))();
        if (iVar18 < iVar10 - local_30) {
          iVar5 = local_2c + -1;
          iVar6 = local_18 + local_28;
          iVar7 = local_18 + iVar11 + local_28 + -1;
          iVar8 = local_64[0] + local_2c + -1;
          ppiVar14 = apiStack_80 + 3;
          uVar2 = 0;
          iVar10 = local_8;
          piVar16 = param_1;
          iVar4 = local_64[0];
          iVar13 = (**(code **)(*param_1 + 0x2c))();
          FUN_004c2a28(iVar18,0,(iVar13 - local_30) + -1,uVar2,ppiVar14,iVar10,piVar16,iVar8,iVar7,
                       iVar4,iVar6,iVar5);
        }
      }
      else {
        iVar8 = local_18 + local_28;
        uVar2 = 0;
        iVar10 = local_24;
        piVar16 = local_38;
        piVar17 = param_1;
        iVar4 = local_2c;
        iVar5 = iVar11;
        iVar6 = local_64[0];
        iVar7 = local_2c;
        iVar13 = (**(code **)(*param_1 + 0x2c))();
        FUN_00526110(iVar18,0,(iVar13 - local_30) - iVar18,uVar2,iVar10,piVar16,piVar17,iVar4,iVar5,
                     iVar6,iVar8,iVar7);
      }
    }
    iVar18 = local_28;
    if (0 < iVar11) {
      if (local_39 == '\0') {
        for (; iVar10 = (**(code **)(*param_1 + 0x2c))(), iVar18 < (iVar10 - iVar11) - local_30;
            iVar18 = iVar18 + iVar11) {
          iVar4 = (**(code **)(*param_1 + 0x20))();
          iVar4 = iVar4 + -1;
          iVar5 = local_18 + local_28;
          iVar6 = (local_64[0] + local_1c) - local_34;
          iVar7 = local_18 + iVar11 + local_28 + -1;
          iVar8 = local_64[0] + local_1c + -1;
          ppiVar14 = apiStack_80 + 3;
          uVar2 = 0;
          iVar10 = local_8;
          piVar16 = param_1;
          iVar13 = (**(code **)(*param_1 + 0x20))();
          FUN_004c2a28(iVar18,iVar13 - local_34,iVar11 + iVar18 + -1,uVar2,ppiVar14,iVar10,piVar16,
                       iVar8,iVar7,iVar6,iVar5,iVar4);
        }
        iVar10 = (**(code **)(*param_1 + 0x2c))();
        if (iVar18 < iVar10 - local_30) {
          iVar4 = (**(code **)(*param_1 + 0x20))();
          iVar4 = iVar4 + -1;
          iVar5 = local_18 + local_28;
          iVar6 = (local_64[0] + local_1c) - local_34;
          iVar7 = local_18 + iVar11 + local_28 + -1;
          iVar8 = local_64[0] + local_1c + -1;
          ppiVar14 = apiStack_80 + 3;
          uVar2 = 0;
          iVar10 = local_8;
          piVar16 = param_1;
          iVar13 = (**(code **)(*param_1 + 0x2c))();
          iVar13 = iVar13 - local_30;
          iVar9 = (**(code **)(*param_1 + 0x20))();
          FUN_004c2a28(iVar18,iVar9 - local_34,iVar13 + -1,uVar2,ppiVar14,iVar10,piVar16,iVar8,iVar7
                       ,iVar6,iVar5,iVar4);
        }
      }
      else {
        iVar7 = local_18 + local_28;
        iVar8 = (local_64[0] + local_1c) - local_34;
        uVar2 = 0;
        iVar10 = local_24;
        piVar16 = local_38;
        piVar17 = param_1;
        iVar4 = local_34;
        iVar5 = iVar11;
        iVar6 = local_34;
        iVar13 = (**(code **)(*param_1 + 0x2c))();
        iVar13 = iVar13 - local_30;
        iVar9 = (**(code **)(*param_1 + 0x20))();
        FUN_00526110(iVar18,iVar9 - local_34,iVar13 - iVar18,uVar2,iVar10,piVar16,piVar17,iVar4,
                     iVar5,iVar8,iVar7,iVar6);
      }
    }
    if (0 < local_14) {
      local_10 = local_2c;
      if (local_39 == '\0') {
        while (iVar18 = (**(code **)(*param_1 + 0x20))(), local_10 < (iVar18 - local_14) - local_34)
        {
          iVar10 = local_10 + local_14 + -1;
          iVar4 = (local_18 + local_20) - local_30;
          iVar5 = local_64[0] + local_2c;
          iVar13 = local_18 + local_20 + -1;
          iVar6 = local_64[0] + local_14 + local_2c + -1;
          ppiVar14 = apiStack_80 + 3;
          uVar2 = 0;
          iVar18 = local_8;
          piVar16 = param_1;
          iVar7 = (**(code **)(*param_1 + 0x2c))();
          iVar8 = (**(code **)(*param_1 + 0x2c))();
          FUN_004c2a28(iVar8 - local_30,local_10,iVar7 + -1,uVar2,ppiVar14,iVar18,piVar16,iVar6,
                       iVar13,iVar5,iVar4,iVar10);
          local_10 = local_10 + local_14;
        }
        iVar18 = (**(code **)(*param_1 + 0x20))();
        if (local_10 < iVar18 - local_34) {
          iVar18 = (**(code **)(*param_1 + 0x20))();
          iVar10 = (iVar18 - local_34) + -1;
          iVar4 = (local_18 + local_20) - local_30;
          iVar5 = local_64[0] + local_2c;
          iVar6 = local_18 + local_20 + -1;
          iVar7 = local_64[0] + local_14 + local_2c + -1;
          ppiVar14 = apiStack_80 + 3;
          uVar2 = 0;
          iVar18 = local_8;
          piVar16 = param_1;
          iVar8 = (**(code **)(*param_1 + 0x2c))();
          iVar13 = (**(code **)(*param_1 + 0x2c))();
          FUN_004c2a28(iVar13 - local_30,local_10,iVar8 + -1,uVar2,ppiVar14,iVar18,piVar16,iVar7,
                       iVar6,iVar5,iVar4,iVar10);
        }
      }
      else {
        iVar18 = (**(code **)(*param_1 + 0x20))();
        iVar5 = (iVar18 - local_34) - local_10;
        iVar6 = local_18 + iVar11 + local_28;
        iVar7 = local_64[0] + local_2c;
        uVar2 = 0;
        iVar18 = local_24;
        piVar16 = local_38;
        piVar17 = param_1;
        iVar10 = local_14;
        iVar4 = local_30;
        iVar8 = (**(code **)(*param_1 + 0x2c))();
        FUN_00526110(iVar8 - local_30,local_10,local_30,uVar2,iVar18,piVar16,piVar17,iVar10,iVar4,
                     iVar7,iVar6,iVar5);
      }
    }
    iVar10 = (**(code **)(*param_1 + 0x20))();
    iVar10 = iVar10 + -1;
    iVar4 = (local_18 + local_20) - local_30;
    iVar5 = (local_64[0] + local_1c) - local_34;
    iVar9 = local_18 + local_20 + -1;
    iVar6 = local_64[0] + local_1c + -1;
    ppiVar14 = apiStack_80 + 3;
    uVar2 = 1;
    iVar18 = local_8;
    piVar16 = param_1;
    iVar7 = (**(code **)(*param_1 + 0x2c))();
    iVar8 = (**(code **)(*param_1 + 0x20))();
    iVar8 = iVar8 - local_34;
    iVar13 = (**(code **)(*param_1 + 0x2c))();
    FUN_004c2a28(iVar13 - local_30,iVar8,iVar7 + -1,uVar2,ppiVar14,iVar18,piVar16,iVar6,iVar9,iVar5,
                 iVar4,iVar10);
    iVar4 = local_2c + -1;
    iVar5 = (local_18 + local_20) - local_30;
    iVar6 = local_18 + local_20 + -1;
    iVar7 = local_64[0] + local_2c + -1;
    ppiVar14 = apiStack_80 + 3;
    uVar2 = 1;
    iVar18 = local_8;
    piVar16 = param_1;
    iVar10 = local_64[0];
    iVar8 = (**(code **)(*param_1 + 0x2c))();
    iVar13 = (**(code **)(*param_1 + 0x2c))();
    FUN_004c2a28(iVar13 - local_30,0,iVar8 + -1,uVar2,ppiVar14,iVar18,piVar16,iVar7,iVar6,iVar10,
                 iVar5,iVar4);
    if (((local_9 != '\0') && ((local_52 & 4) == 4)) && ((0 < local_14 && (0 < iVar11)))) {
      if (local_39 == '\0') {
        local_10 = local_2c;
        while (iVar10 = (**(code **)(*param_1 + 0x20))(), iVar18 = local_28,
              local_10 < (iVar10 - local_14) - local_34) {
          for (; iVar10 = (**(code **)(*param_1 + 0x2c))(), iVar18 < (iVar10 - iVar11) - local_30;
              iVar18 = iVar18 + iVar11) {
            FUN_004c2a28(iVar18,local_10,iVar11 + iVar18 + -1,0,apiStack_80 + 3,local_8,param_1,
                         local_64[0] + local_14 + local_2c + -1,local_18 + iVar11 + local_28 + -1,
                         local_64[0] + local_2c,local_18 + local_28,local_10 + local_14 + -1);
          }
          iVar10 = (**(code **)(*param_1 + 0x2c))();
          if (iVar18 < iVar10 - local_30) {
            iVar4 = local_10 + local_14 + -1;
            iVar5 = local_18 + local_28;
            iVar6 = local_64[0] + local_2c;
            iVar7 = local_18 + iVar11 + local_28 + -1;
            iVar8 = local_64[0] + local_14 + local_2c + -1;
            ppiVar14 = apiStack_80 + 3;
            uVar2 = 0;
            iVar10 = local_8;
            piVar16 = param_1;
            iVar13 = (**(code **)(*param_1 + 0x2c))();
            FUN_004c2a28(iVar18,local_10,(iVar13 - local_30) + -1,uVar2,ppiVar14,iVar10,piVar16,
                         iVar8,iVar7,iVar6,iVar5,iVar4);
          }
          local_10 = local_10 + local_14;
        }
        iVar10 = (**(code **)(*param_1 + 0x20))();
        if (local_10 < iVar10 - local_34) {
          for (; iVar10 = (**(code **)(*param_1 + 0x2c))(), iVar18 < (iVar10 - iVar11) - local_30;
              iVar18 = iVar18 + iVar11) {
            iVar10 = (**(code **)(*param_1 + 0x20))();
            FUN_004c2a28(iVar18,local_10,iVar11 + iVar18 + -1,0,apiStack_80 + 3,local_8,param_1,
                         local_64[0] + local_14 + local_2c + -1,local_18 + iVar11 + local_28 + -1,
                         local_64[0] + local_2c,local_18 + local_28 + -1,(iVar10 - local_34) + -1);
          }
          iVar10 = (**(code **)(*param_1 + 0x2c))();
          if (iVar18 < iVar10 - local_30) {
            iVar10 = (**(code **)(*param_1 + 0x20))();
            iVar10 = (iVar10 - local_34) + -1;
            iVar4 = local_18 + local_28 + -1;
            iVar5 = local_64[0] + local_2c;
            iVar8 = iVar11 + local_18 + local_28 + -1;
            iVar6 = local_64[0] + local_14 + local_2c + -1;
            ppiVar14 = apiStack_80 + 3;
            uVar2 = 0;
            iVar11 = local_8;
            iVar7 = (**(code **)(*param_1 + 0x2c))();
            FUN_004c2a28(iVar18,local_10,(iVar7 - local_30) + -1,uVar2,ppiVar14,iVar11,param_1,iVar6
                         ,iVar8,iVar5,iVar4,iVar10);
          }
        }
      }
      else {
        iVar18 = (**(code **)(*param_1 + 0x20))();
        iVar4 = (iVar18 - local_34) - local_2c;
        iVar5 = local_18 + local_28;
        iVar6 = local_64[0] + local_2c;
        uVar2 = 1;
        iVar18 = local_24;
        piVar16 = local_38;
        iVar10 = local_14;
        iVar7 = (**(code **)(*param_1 + 0x2c))();
        FUN_00526110(local_28,local_2c,(iVar7 - local_30) - local_28,uVar2,iVar18,piVar16,param_1,
                     iVar10,iVar11,iVar6,iVar5,iVar4);
      }
    }
  }
  puVar1 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = &LAB_004c3a2e;
  puStack_98 = (undefined1 *)0x4c3a26;
  FUN_00405f08(apiStack_80 + 3,PTR_DAT_004b5dc4,puVar1);
  return;
}

