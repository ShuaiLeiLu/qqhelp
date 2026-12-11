// rea decompile_all
// name: FUN_00664b8c
// address: 0x664b8c
// body: available
// range: 0x664b8c-0x6653b2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x664bc1 (push 0x6653b3 followed by fs-segment stack chaining); handler 0x6653b3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00664b8c(int *param_1,int param_2,int *param_3,ushort param_4)

{
  char cVar1;
  int iVar2;
  HDC pHVar3;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  HDC pHVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  uint uVar10;
  undefined4 *in_FS_OFFSET;
  int iVar11;
  int iVar12;
  LONG y;
  int *piVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  DWORD DVar16;
  undefined4 uVar17;
  tagRECT *ptVar18;
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 local_8c [8];
  undefined1 local_84 [16];
  undefined4 local_74;
  undefined1 local_70 [4];
  int local_6c;
  int local_68;
  tagRECT local_4c;
  tagRECT local_3c;
  undefined4 local_2c;
  int local_28;
  int local_24;
  undefined4 local_20;
  int local_1c;
  char local_15;
  HDC local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_a4 = local_70 + 0x6c;
  local_94 = 0;
  local_90 = 0;
  local_74 = 0;
  local_3c.left = *param_3;
  local_3c.top = param_3[1];
  local_3c.right = param_3[2];
  local_3c.bottom = param_3[3];
  puStack_a8 = &LAB_006653b3;
  uStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ac;
  puVar14 = local_70 + 0x6c;
  if (param_2 < 0) goto LAB_0066538d;
  local_14 = (HDC)0x964;
  cVar1 = FUN_0045a80c(param_1);
  if (cVar1 != '\0') {
    local_14 = (HDC)((uint)local_14 | 0x20002);
  }
  (**(code **)(*(int *)param_1[0x86] + 0xc))((int *)param_1[0x86],param_2,&local_74);
  local_2c = FUN_0040579c(local_74);
  local_10 = (**(code **)(*(int *)param_1[0x86] + 0x14))();
  local_15 = (param_4 & 1) != 0;
  cVar1 = FUN_0056e41c(param_1[0xa9],0);
  if (cVar1 == '\0') {
    (**(code **)(**(int **)(param_1[0x8a] + 0xc) + 8))(*(int **)(param_1[0x8a] + 0xc),param_1[0x1a])
    ;
    if (local_15 == '\0') {
      uVar8 = FUN_004358a0(param_1[0x1c]);
      uVar9 = FUN_004358a0(*(undefined4 *)(param_1[0x1a] + 0x18));
      FUN_00435d60(*(undefined4 *)(param_1[0x8a] + 0xc),uVar9);
    }
    else {
      uVar8 = FUN_004358a0(0xff00000d);
      uVar9 = FUN_004358a0(0xff00000e);
      FUN_00435d60(*(undefined4 *)(param_1[0x8a] + 0xc),uVar9);
    }
    uVar9 = FUN_00436ed0(param_1[0x8a]);
    FUN_00510860(uVar9,&local_3c,uVar8);
    FUN_0043652c(*(undefined4 *)(param_1[0x8a] + 0x14),uVar8);
    if (*(short *)((int)param_1 + 0x252) == 0) {
      InflateRect(&local_3c,-1,0);
      puVar14 = puStack_a4;
      if (-1 < param_2) {
        iVar2 = (**(code **)(*(int *)param_1[0x86] + 0x14))();
        puVar14 = puStack_a4;
        if (param_2 < iVar2) {
          FUN_00436648(*(undefined4 *)(param_1[0x8a] + 0x14),1);
          pHVar3 = local_14;
          (**(code **)(*(int *)param_1[0x86] + 0xc))
                    ((int *)param_1[0x86],param_2,&local_94,local_14);
          uVar8 = local_94;
          uVar9 = FUN_00436ed0(param_1[0x8a]);
          FUN_00510dcc(uVar9,uVar8,&local_3c,pHVar3);
          puVar14 = puStack_a4;
          if ((param_4 & 0x10) != 0) {
            InflateRect(&local_3c,1,0);
            ptVar18 = &local_3c;
            pHVar3 = (HDC)FUN_00436ed0(param_1[0x8a]);
            DrawFocusRect(pHVar3,ptVar18);
            puVar14 = puStack_a4;
          }
        }
      }
    }
    else {
      (*(code *)param_1[0x94])
                (param_1[0x95],param_1,param_2,CONCAT22((short)((uint)&local_3c >> 0x10),param_4),
                 &local_3c);
      puVar14 = puStack_a4;
      if ((param_4 & 0x10) != 0) {
        InflateRect(&local_3c,1,0);
        ptVar18 = &local_3c;
        pHVar3 = (HDC)FUN_00436ed0(param_1[0x8a]);
        DrawFocusRect(pHVar3,ptVar18);
        puVar14 = puStack_a4;
      }
    }
    goto LAB_0066538d;
  }
  iVar2 = FUN_0055aa54(&local_3c,1);
  local_24 = FUN_0055aa68(&local_3c,1);
  puVar14 = puStack_a4;
  if ((iVar2 < 1) || (local_24 < 1)) goto LAB_0066538d;
  local_8 = (int *)FUN_00515d88(iVar2,local_24);
  FUN_0055af0c(*(undefined4 *)(param_1[0xa9] + 0x4c),2,2,local_70);
  if ((param_1[0x8b] == 0) && ((param_1[0xab] != 0 && (*(int *)(param_1[0xab] + 0x7c) != 0)))) {
    local_28 = *(int *)(*(int *)(param_1[0xab] + 0x7c) + 0x39);
  }
  else {
    local_28 = 0;
  }
  if ((param_4 & 0x400) == 0) {
    DVar16 = 0xcc0020;
    pHVar3 = (HDC)(local_3c.top + local_68);
    iVar2 = (local_3c.left + local_6c) - local_28;
    FUN_0043b8dc(*(undefined4 *)(param_1[0xa9] + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    iVar5 = (**(code **)(*local_8 + 0x20))();
    iVar6 = (**(code **)(*local_8 + 0x2c))();
    iVar12 = 0;
    iVar11 = 0;
    FUN_0043b8dc(local_8);
    pHVar7 = (HDC)FUN_00436ed0();
    BitBlt(pHVar7,iVar11,iVar12,iVar6,iVar5,pHVar4,iVar2,(int)pHVar3,DVar16);
  }
  else {
    DVar16 = 0xcc0020;
    pHVar3 = (HDC)(local_3c.top + local_68);
    iVar2 = local_3c.left + local_6c + local_28 * -2;
    FUN_0043b8dc(*(undefined4 *)(param_1[0xa9] + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    iVar5 = (**(code **)(*local_8 + 0x20))();
    iVar6 = (**(code **)(*local_8 + 0x2c))();
    iVar12 = 0;
    iVar11 = 0;
    FUN_0043b8dc(local_8);
    pHVar7 = (HDC)FUN_00436ed0();
    BitBlt(pHVar7,iVar11,iVar12,iVar6,iVar5,pHVar4,iVar2,(int)pHVar3,DVar16);
  }
  if (*(short *)((int)param_1 + 0x252) == 0) {
    if (local_15 == '\0') {
      local_c = -1;
    }
    else {
      uVar8 = FUN_0056d940(param_1[0xa9]);
      local_c = FUN_00566eac(uVar8,s_SELECTION_006653cc);
      if (local_c < 0) {
        uVar8 = (**(code **)(*local_8 + 0x20))();
        puVar14 = local_84;
        uVar9 = (**(code **)(*local_8 + 0x2c))();
        FUN_0042742c(0,0,uVar9,puVar14,uVar8);
        puVar14 = local_84;
        uVar8 = FUN_0056d940(param_1[0xa9]);
        pHVar3 = (HDC)FUN_00560698(uVar8,1);
        FUN_0043b8dc(local_8);
        uVar8 = FUN_00436ed0();
        FUN_00510860(uVar8,puVar14,pHVar3);
      }
      else {
        uVar17 = 1;
        pHVar3 = (HDC)(uint)((param_4 & 0x10) != 0);
        uVar8 = (**(code **)(*local_8 + 0x20))();
        puVar14 = local_84;
        uVar9 = (**(code **)(*local_8 + 0x2c))();
        FUN_0042742c(0,0,uVar9,puVar14,uVar8);
        puVar14 = local_84;
        FUN_00407b80(local_3c.left,local_3c.top,local_8c,puVar14,pHVar3,uVar17);
        puVar15 = local_8c;
        piVar13 = local_8;
        uVar8 = FUN_0056d940(param_1[0xa9]);
        FUN_0050e9fc(local_c,s_SELECTION_006653cc,local_70,0xffffffff,0xffffffff,uVar8,piVar13,
                     puVar15,puVar14,pHVar3,uVar17);
      }
    }
    if ((-1 < param_2) && (param_2 < local_10)) {
      iVar2 = FUN_0043b8dc(local_8);
      (**(code **)(**(int **)(iVar2 + 0xc) + 8))(*(int **)(iVar2 + 0xc),param_1[0x1a]);
      uVar8 = (**(code **)(*local_8 + 0x20))();
      ptVar18 = &local_4c;
      uVar9 = (**(code **)(*local_8 + 0x2c))();
      FUN_0042742c(0,0,uVar9,ptVar18,uVar8);
      InflateRect(&local_4c,-1,0);
      if (local_c == -1) {
        if (local_15 == '\0') {
          if (*(char *)(param_1[0xa9] + 0xc) == '\0') {
            cVar1 = FUN_0056d5dc(param_1[0xa9]);
            if (cVar1 != '\0') {
              iVar2 = FUN_0056d940(param_1[0xa9]);
              if (1 < *(int *)(*(int *)(iVar2 + 0x7894) + 8 + *(int *)(param_1[0xa9] + 0x34) * 300))
              {
                iVar2 = FUN_0056d940(param_1[0xa9]);
                uVar8 = *(undefined4 *)
                         (*(int *)(iVar2 + 0x7894) + 0x48 + *(int *)(param_1[0xa9] + 0x34) * 300);
                iVar2 = FUN_0043b8dc(local_8);
                FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),uVar8);
                goto LAB_006650f6;
              }
            }
            iVar2 = FUN_0056d940(param_1[0xa9]);
            uVar8 = *(undefined4 *)
                     (*(int *)(iVar2 + 0x7894) + 0x10 + *(int *)(param_1[0xa9] + 0x34) * 300);
            iVar2 = FUN_0043b8dc(local_8);
            FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),uVar8);
          }
          else {
            iVar2 = FUN_0043b8dc(local_8);
            FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),*(undefined4 *)(param_1[0x1a] + 0x18));
          }
        }
        else {
          uVar8 = FUN_0056d940(param_1[0xa9]);
          uVar8 = FUN_005606ac(uVar8,(param_4 & 0x10) != 0);
          iVar2 = FUN_0043b8dc(local_8);
          FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),uVar8);
        }
LAB_006650f6:
        iVar2 = FUN_0043b8dc(local_8);
        FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
        pHVar4 = local_14;
        FUN_0043b8dc(local_8);
        uVar8 = FUN_00436ed0();
        FUN_004054d4(&local_90,local_2c);
        pHVar3 = (HDC)0x665137;
        FUN_00510dcc(uVar8,local_90,&local_4c,pHVar4);
      }
      else {
        ptVar18 = &local_4c;
        uVar10 = (uint)((param_4 & 0x10) != 0);
        iVar2 = local_c;
        pHVar3 = local_14;
        uVar8 = FUN_0056d940(param_1[0xa9]);
        uVar9 = FUN_0043b8dc(local_8);
        FUN_00511c24(uVar9,local_2c,1,uVar8,uVar10,iVar2,pHVar3,ptVar18);
      }
      if (((param_4 & 0x10) != 0) && (local_c < 0)) {
        InflateRect(&local_4c,1,0);
        ptVar18 = &local_4c;
        FUN_0043b8dc(local_8);
        pHVar3 = (HDC)FUN_00436ed0();
        DrawFocusRect(pHVar3,ptVar18);
      }
    }
    ptVar18 = (tagRECT *)0x6651a2;
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      puVar14 = local_70;
      FUN_00407b80(local_3c.left,local_3c.top,local_8c,puVar14);
      FUN_00523ca8(local_8,*(undefined1 *)((int)param_1 + 0x2aa),param_1[0xc],local_8c,puVar14);
    }
  }
  else {
    local_20 = FUN_00436ed0(param_1[0x8a]);
    FUN_0043b8dc(local_8);
    uVar8 = FUN_00436ed0();
    FUN_00436f50(param_1[0x8a],uVar8);
    FUN_0043b8dc(local_8);
    FUN_004369bc();
    pHVar3 = (HDC)FUN_00436ed0(param_1[0x8a]);
    local_1c = SaveDC(pHVar3);
    uVar8 = FUN_00436ed0(param_1[0x8a]);
    FUN_00458aec(uVar8,-local_3c.left,-local_3c.top);
    if (local_15 == '\0') {
      FUN_0043652c(*(undefined4 *)(param_1[0x8a] + 0x14),param_1[0x1c]);
      FUN_00435d60(*(undefined4 *)(param_1[0x8a] + 0xc),*(undefined4 *)(param_1[0x1a] + 0x18));
    }
    else {
      uVar8 = FUN_0056d940(param_1[0xa9]);
      uVar8 = FUN_00560698(uVar8,(param_4 & 0x10) != 0);
      FUN_0043652c(*(undefined4 *)(param_1[0x8a] + 0x14),uVar8);
      uVar8 = FUN_0056d940(param_1[0xa9]);
      uVar8 = FUN_005606ac(uVar8,(param_4 & 0x10) != 0);
      FUN_00435d60(*(undefined4 *)(param_1[0x8a] + 0xc),uVar8);
    }
    ptVar18 = &local_3c;
    pHVar3 = (HDC)CONCAT22((short)((uint)ptVar18 >> 0x10),param_4);
    (*(code *)param_1[0x94])(param_1[0x95],param_1,param_2);
    uVar8 = FUN_00436ed0(param_1[0x8a]);
    FUN_00458aec(uVar8,local_3c.left,local_3c.top);
    iVar2 = local_1c;
    pHVar4 = (HDC)FUN_00436ed0(param_1[0x8a]);
    RestoreDC(pHVar4,iVar2);
    FUN_0043b8dc(local_8);
    FUN_00436da4();
    FUN_00436f50(param_1[0x8a],local_20);
  }
  iVar11 = 0xcc0020;
  pHVar7 = (HDC)0x0;
  iVar6 = 0;
  FUN_0043b8dc(local_8);
  FUN_00436ed0();
  (**(code **)(*local_8 + 0x20))();
  iVar2 = (**(code **)(*local_8 + 0x2c))();
  iVar5 = local_3c.left - local_28;
  y = local_3c.top;
  pHVar4 = (HDC)FUN_00436ed0(param_1[0x8a]);
  BitBlt(pHVar4,iVar5,y,iVar2,iVar6,pHVar7,iVar11,(int)pHVar3,(DWORD)ptVar18);
  FUN_00414340(&local_8);
  puVar14 = puStack_a4;
LAB_0066538d:
  puStack_a4 = puVar14;
  puVar14 = puStack_a4;
  *in_FS_OFFSET = uStack_ac;
  puStack_a4 = &LAB_006653ba;
  puStack_a8 = (undefined1 *)0x6653aa;
  FUN_00405300(&local_94,2,puVar14);
  puStack_a8 = (undefined1 *)0x6653b2;
  FUN_004052dc(&local_74);
  return;
}

