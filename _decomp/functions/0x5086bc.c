// rea decompile_all
// name: FUN_005086bc
// address: 0x5086bc
// body: available
// range: 0x5086bc-0x5092cf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5086e6 (push 0x5092d0 followed by fs-segment stack chaining); handler 0x5092d0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005086bc(int *param_1,int param_2,uint param_3,HDC param_4)

{
  byte bVar1;
  char cVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  HGDIOBJ pvVar8;
  HDC pHVar9;
  int *piVar10;
  int iVar11;
  HDC hdc;
  uint uVar12;
  uint uVar13;
  undefined4 uVar14;
  undefined4 *in_FS_OFFSET;
  int iVar15;
  int iVar16;
  undefined4 *puVar17;
  LONG x1;
  tagRECT *ptVar18;
  LONG y1;
  undefined1 *puVar19;
  undefined4 uVar20;
  UINT UVar21;
  DWORD DVar22;
  UINT UVar23;
  undefined4 uStack_f0;
  undefined1 *puStack_ec;
  undefined1 *puStack_e8;
  undefined4 local_d8;
  undefined1 local_d4 [19];
  undefined4 local_c1;
  undefined4 local_bd;
  undefined1 local_b1 [16];
  undefined1 local_a1 [16];
  undefined1 local_91 [16];
  undefined1 local_81 [24];
  undefined4 local_69;
  byte local_61;
  tagRECT local_60;
  tagRECT local_50;
  tagRECT local_40;
  undefined1 local_30 [4];
  int local_2c;
  byte local_21;
  uint local_20;
  undefined4 local_1c;
  HGDIOBJ local_18;
  int local_14;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  uint local_c;
  undefined4 local_8;
  
  puStack_e8 = local_30 + 0x2c;
  local_d8 = 0;
  local_1c = 0;
  puStack_ec = &LAB_005092d0;
  uStack_f0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_f0;
  puVar19 = local_30 + 0x2c;
  local_c = param_3;
  local_8 = param_2;
  if (-1 < param_2) {
    local_21 = FUN_005081c4(param_1,param_2,0);
    piVar3 = (int *)FUN_00490fa4(param_1,local_8);
    FUN_00490fa4(param_1,local_8);
    uVar4 = FUN_00490638();
    FUN_00490484(param_1,uVar4,&local_50);
    if ((local_c == 0) || (puVar19 = puStack_e8, -1 < local_50.left)) {
      if (local_21 == 0) {
        if ((local_c == 2) && (*(char *)((int)param_1 + 0x225) == '\0')) {
          InflateRect(&local_50,2,2);
        }
      }
      else if (*(byte *)((int)param_1 + 0x226) < 2) {
        InflateRect(&local_50,-3,-1);
      }
      else {
        InflateRect(&local_50,-1,-3);
      }
      uVar4 = FUN_0055aa68(&local_50,0);
      uVar5 = FUN_0055aa54(&local_50,0);
      piVar6 = (int *)FUN_00515d88(uVar5,uVar4);
      uVar4 = FUN_0043b8dc(piVar6);
      FUN_00436dcc(uVar4,param_1[0x1a]);
      iVar7 = FUN_0043b8dc(piVar6);
      pvVar8 = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(iVar7 + 0xc));
      FUN_0043b8dc(piVar6);
      pHVar9 = (HDC)FUN_00436ed0();
      SelectObject(pHVar9,pvVar8);
      if ((*(char *)((int)param_1 + 0x2ad) != '\0') &&
         (piVar10 = (int *)FUN_00505448(param_1), piVar3 == piVar10)) {
        iVar7 = FUN_0043b8dc(piVar6);
        bVar1 = FUN_00436020(*(undefined4 *)(iVar7 + 0xc));
        uVar12 = (uint)(bVar1 | DAT_005092e0);
        iVar7 = FUN_0043b8dc(piVar6);
        FUN_0043602c(*(undefined4 *)(iVar7 + 0xc),uVar12);
      }
      iVar7 = FUN_0043b8dc(piVar6);
      FUN_00436648(*(undefined4 *)(iVar7 + 0x14),1);
      uVar4 = (**(code **)(*piVar6 + 0x20))();
      ptVar18 = &local_40;
      uVar5 = (**(code **)(*piVar6 + 0x2c))();
      FUN_00407b64(0,0,uVar5,ptVar18,uVar4);
      puVar19 = puStack_e8;
      if ((char)piVar3[0x84] != '\0') {
        cVar2 = FUN_0051d444();
        if (cVar2 == '\0') {
          FUN_0043b8dc(piVar6);
          uVar4 = FUN_00436ed0();
          FUN_00510860(uVar4,&local_40,param_1[0x1c]);
          if (local_21 == 0) {
            if (*(char *)((int)param_1 + 0x225) == '\0') {
              uVar12 = ~*(uint *)(&DAT_0077ae1c + (uint)*(byte *)((int)param_1 + 0x226) * 4) & 0xf;
              UVar21 = 5;
              ptVar18 = &local_40;
              FUN_0043b8dc(piVar6);
              pHVar9 = (HDC)FUN_00436ed0();
              DrawEdge(pHVar9,ptVar18,UVar21,uVar12);
            }
            else if (*(char *)((int)param_1 + 0x225) == '\x01') {
              if (local_c < 2) {
                UVar23 = 0xf;
                UVar21 = 5;
                ptVar18 = &local_40;
                FUN_0043b8dc(piVar6);
                pHVar9 = (HDC)FUN_00436ed0();
                DrawEdge(pHVar9,ptVar18,UVar21,UVar23);
              }
              else if (local_c == 2) {
                UVar23 = 0xf;
                UVar21 = 10;
                ptVar18 = &local_40;
                FUN_0043b8dc(piVar6);
                pHVar9 = (HDC)FUN_00436ed0();
                DrawEdge(pHVar9,ptVar18,UVar21,UVar23);
              }
            }
            else {
              if (6 < local_50.left) {
                FUN_00407b64(local_50.left + -6,local_50.top,local_50.left,&local_60,local_50.bottom
                            );
                DrawEdge(param_4,&local_60,6,1);
              }
              if (local_c == 1) {
                uVar4 = FUN_004358a0(0xff000010);
                uVar20 = 1;
                uVar5 = FUN_004358a0(0xffffff);
                uVar14 = FUN_0043b8dc(piVar6);
                FUN_00450f00(uVar14,&local_40,uVar5,uVar20,uVar4);
              }
              else if (local_c == 2) {
                uVar4 = FUN_004358a0(0xff000016);
                FUN_0043b8dc(piVar6);
                uVar5 = FUN_00436ed0();
                FUN_00510860(uVar5,&local_40,uVar4);
                UVar23 = 0xf;
                UVar21 = 10;
                ptVar18 = &local_40;
                FUN_0043b8dc(piVar6);
                pHVar9 = (HDC)FUN_00436ed0();
                DrawEdge(pHVar9,ptVar18,UVar21,UVar23);
              }
            }
          }
          else if ((char)piVar3[0x8c] == '\x01') {
            if (local_c - 1 < 2) {
              iVar7 = (**(code **)(*piVar6 + 0x20))();
              iVar7 = iVar7 + -1;
              puVar19 = local_d4;
              iVar11 = (**(code **)(*piVar6 + 0x2c))();
              FUN_00407b64(1,1,iVar11 + -1,puVar19,iVar7);
              puVar19 = local_d4;
              FUN_0043b8dc(piVar6);
              uVar4 = FUN_00436ed0();
              FUN_00510860(uVar4,puVar19,0xff00001d);
              iVar7 = FUN_0043b8dc(piVar6);
              FUN_00435d60(*(undefined4 *)(iVar7 + 0xc),0xff00000e);
            }
          }
          else if (local_c == 1) {
            uVar4 = FUN_004358a0(0xff000010);
            uVar20 = 1;
            uVar5 = FUN_004358a0(0xffffff);
            uVar14 = FUN_0043b8dc(piVar6);
            FUN_00450f00(uVar14,&local_40,uVar5,uVar20,uVar4);
          }
          else if (local_c == 2) {
            uVar4 = FUN_004358a0(0xffffff);
            uVar20 = 1;
            uVar5 = FUN_004358a0(0xff000010);
            uVar14 = FUN_0043b8dc(piVar6);
            FUN_00450f00(uVar14,&local_40,uVar5,uVar20,uVar4);
          }
        }
        else {
          if (local_21 == 0) {
            if (*(char *)((int)param_1 + 0x225) == '\0') {
              if (*(char *)((int)param_1 + 0x226) == '\0') {
                if (local_c == 0) {
                  local_d = 2;
                }
                else if (local_c == 1) {
                  local_d = 3;
                }
                else {
                  local_d = 4;
                }
                FUN_00442808(*(undefined4 *)PTR_DAT_007874bc,local_d,local_30);
              }
              else if (local_c == 0) {
                local_e = 4;
                FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,4,local_30);
              }
              else if (local_c == 1) {
                local_e = 3;
                FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,3,local_30);
              }
              else if (local_c == 2) {
                local_d = 0x2a;
                FUN_00442808(*(undefined4 *)PTR_DAT_007874bc,0x2a,local_30);
              }
              cVar2 = *(char *)((int)param_1 + 0x226);
              if (cVar2 == '\0') {
                ptVar18 = &local_40;
                uVar5 = 0;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_30,uVar5,ptVar18);
              }
              else if (cVar2 == '\x01') {
                uVar4 = (**(code **)(*piVar6 + 0x20))();
                puVar19 = local_d4;
                uVar5 = (**(code **)(*piVar6 + 0x2c))();
                FUN_00407b64(0,0xfffffffa,uVar5,puVar19,uVar4);
                puVar19 = local_d4;
                uVar5 = 0;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_30,uVar5,puVar19);
              }
              else if (cVar2 == '\x02') {
                uVar4 = (**(code **)(*piVar6 + 0x20))();
                puVar19 = local_d4;
                iVar7 = (**(code **)(*piVar6 + 0x2c))();
                FUN_00407b64(0,0,iVar7 + 6,puVar19,uVar4);
                puVar19 = local_d4;
                uVar5 = 0;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_30,uVar5,puVar19);
              }
              else if (cVar2 == '\x03') {
                uVar4 = (**(code **)(*piVar6 + 0x20))();
                puVar19 = local_d4;
                uVar5 = (**(code **)(*piVar6 + 0x2c))();
                FUN_00407b64(0xfffffffa,0,uVar5,puVar19,uVar4);
                puVar19 = local_d4;
                uVar5 = 0;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_30,uVar5,puVar19);
              }
              local_2c = -1;
            }
            else if (*(char *)((int)param_1 + 0x225) == '\x01') {
              if (local_c == 0) {
                local_f = 2;
              }
              else if (local_c == 1) {
                local_f = 3;
              }
              else {
                local_f = 4;
              }
              FUN_004426f8(*(undefined4 *)PTR_DAT_007874bc,local_f,local_30);
            }
            else {
              if (6 < local_50.left) {
                FUN_00407b64(local_50.left + -6,local_50.top,local_50.left,&local_60,local_50.bottom
                            );
                DrawEdge(param_4,&local_60,6,1);
              }
              if (local_c == 0) {
                uVar4 = (**(code **)(*piVar6 + 0x20))();
                puVar19 = local_d4;
                uVar5 = (**(code **)(*piVar6 + 0x2c))();
                FUN_00407b64(0,0,uVar5,puVar19,uVar4);
                puVar19 = local_d4;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_00510860(uVar4,puVar19,param_1[0x1c]);
                local_e = 2;
              }
              else if (local_c == 1) {
                uVar4 = (**(code **)(*piVar6 + 0x20))();
                puVar19 = local_d4;
                uVar5 = (**(code **)(*piVar6 + 0x2c))();
                FUN_00407b64(0,0,uVar5,puVar19,uVar4);
                puVar19 = local_d4;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_00510860(uVar4,puVar19,param_1[0x1c]);
                local_e = 3;
              }
              else {
                local_e = 4;
              }
              FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,local_e,local_30);
            }
          }
          else {
            if (local_c == 0) {
              DVar22 = 0xcc0020;
              pHVar9 = param_4;
              x1 = local_50.left;
              y1 = local_50.top;
              iVar7 = (**(code **)(*piVar6 + 0x20))();
              iVar11 = (**(code **)(*piVar6 + 0x2c))();
              iVar16 = 0;
              iVar15 = 0;
              FUN_0043b8dc(piVar6);
              hdc = (HDC)FUN_00436ed0();
              BitBlt(hdc,iVar15,iVar16,iVar11,iVar7,pHVar9,x1,y1,DVar22);
            }
            else {
              uVar4 = (**(code **)(*piVar6 + 0x20))();
              puVar19 = local_d4;
              uVar5 = (**(code **)(*piVar6 + 0x2c))();
              FUN_00407b64(0,0,uVar5,puVar19,uVar4);
              puVar19 = local_d4;
              FUN_0043b8dc(piVar6);
              uVar4 = FUN_00436ed0();
              FUN_00510860(uVar4,puVar19,param_1[0x1c]);
            }
            if ((char)piVar3[0x8c] == '\x01') {
              if (local_c == 0) {
                iVar7 = FUN_0043b8dc(piVar6);
                FUN_00435d60(*(undefined4 *)(iVar7 + 0xc),0xff000007);
              }
              else if (local_c - 1 < 2) {
                iVar7 = (**(code **)(*piVar6 + 0x20))();
                iVar7 = iVar7 + -1;
                puVar19 = local_d4;
                iVar11 = (**(code **)(*piVar6 + 0x2c))();
                FUN_00407b64(1,1,iVar11 + -1,puVar19,iVar7);
                puVar19 = local_d4;
                FUN_0043b8dc(piVar6);
                uVar4 = FUN_00436ed0();
                FUN_00510860(uVar4,puVar19,0xff00001d);
                iVar7 = FUN_0043b8dc(piVar6);
                FUN_00435d60(*(undefined4 *)(iVar7 + 0xc),0xff00000e);
              }
              local_2c = -1;
            }
            else {
              if (local_c == 0) {
                local_e = 2;
              }
              else if (local_c == 1) {
                local_e = 3;
              }
              else {
                local_e = 4;
              }
              FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,local_e,local_30);
            }
          }
          if (local_2c != -1) {
            ptVar18 = &local_40;
            uVar5 = 0;
            FUN_0043b8dc(piVar6);
            uVar4 = FUN_00436ed0();
            FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_30,uVar5,ptVar18);
          }
        }
        if (*(char *)((int)param_1 + 0x21a) == '\0') {
          local_20 = 0x8024;
          cVar2 = FUN_0045a80c(param_1);
          if (cVar2 != '\0') {
            local_20 = local_20 | 0x20100;
          }
          FUN_0045a1b0(piVar3,&local_1c);
          local_18 = (HGDIOBJ)0x0;
          if ((((byte)(*(char *)((int)param_1 + 0x226) - 2U) < 2) && ((char)param_1[0xab] == '\0'))
             || ((*(byte *)((int)param_1 + 0x226) < 2 && ((char)param_1[0xab] != '\0')))) {
            iVar7 = FUN_0043b8dc(piVar6);
            uVar4 = *(undefined4 *)(iVar7 + 0xc);
            FUN_0043b8dc(piVar6);
            uVar5 = FUN_00436ed0();
            local_18 = (HGDIOBJ)FUN_0050b7c4(uVar5,uVar4,0xfffff574);
          }
          ptVar18 = &local_40;
          uVar13 = (uint)local_21;
          puVar17 = &local_c1;
          uVar12 = local_c;
          uVar4 = FUN_0043b8dc(piVar6);
          FUN_005093a4(param_1,uVar4,piVar3,puVar17,uVar13,uVar12,ptVar18);
          cVar2 = FUN_00407c0c(&local_c1);
          if (cVar2 == '\0') {
            iVar7 = piVar3[0x82];
            cVar2 = (**(code **)(*piVar3 + 0x50))();
            if ((cVar2 == '\0') || (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 == '\0')) {
              uVar5 = 0;
              uVar4 = local_bd;
            }
            else {
              uVar5 = 1;
              uVar4 = local_bd;
            }
            uVar14 = FUN_0043b8dc(piVar6);
            FUN_00467e90(param_1[0x85],uVar14,local_c1,uVar5,iVar7,uVar4);
          }
          cVar2 = (**(code **)(*piVar3 + 0x50))();
          if ((cVar2 == '\0') || (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 == '\0')) {
            iVar7 = FUN_0043b8dc(piVar6);
            FUN_00435d60(*(undefined4 *)(iVar7 + 0xc),0xff000011);
          }
          iVar7 = FUN_0043b8dc(piVar6);
          FUN_00436648(*(undefined4 *)(iVar7 + 0x14),1);
          if (local_18 == (HGDIOBJ)0x0) {
            puStack_e8 = (undefined1 *)0x1;
            puStack_ec = (undefined1 *)0x5090bb;
            puStack_ec = (undefined1 *)FUN_0056d940(param_1[0xa2]);
            uStack_f0 = 0;
            uVar4 = FUN_0040579c(local_1c);
            FUN_005234e0(piVar6,uVar4,1);
          }
          else {
            uVar4 = FUN_0055aa68(local_b1,0);
            uVar5 = FUN_0043b8dc(piVar6);
            FUN_00510d00(uVar5,local_1c,uVar4);
            FUN_00405374(&local_1c,local_d8);
            puStack_e8 = (undefined1 *)0x50907b;
            uVar4 = FUN_0043b8dc(piVar6);
            puStack_e8 = (undefined1 *)0x509089;
            FUN_00510e30(uVar4,local_b1,local_69);
            pvVar8 = local_18;
            FUN_0043b8dc(piVar6);
            pHVar9 = (HDC)FUN_00436ed0();
            puStack_e8 = (undefined1 *)0x50909f;
            SelectObject(pHVar9,pvVar8);
          }
          cVar2 = FUN_00407c0c(local_81);
          if (cVar2 == '\0') {
            iVar7 = FUN_0043b8dc(piVar6);
            FUN_0043624c(*(undefined4 *)(iVar7 + 0x10),0xff000006);
            iVar7 = FUN_0043b8dc(piVar6);
            FUN_0043652c(*(undefined4 *)(iVar7 + 0x14),0xff00000f);
            uVar4 = FUN_0043b8dc(piVar6);
            FUN_004368d0(uVar4,local_81);
          }
          cVar2 = FUN_00407c0c(local_a1);
          if (cVar2 == '\0') {
            FUN_0043b8dc(piVar6);
            uVar4 = FUN_00436ed0();
            FUN_00508590(uVar4,local_a1,(param_1[0xa9] == local_8) + (param_1[0xaa] == local_8));
          }
          cVar2 = FUN_00407c0c(local_91);
          if (cVar2 == '\0') {
            uVar12 = (uint)local_61;
            iVar7 = FUN_0043b8dc(piVar6);
            uVar4 = *(undefined4 *)(*(int *)(iVar7 + 0xc) + 0x18);
            uVar5 = FUN_0043b8dc(piVar6);
            FUN_0050b554(uVar5,uVar4,local_91,uVar12);
          }
        }
        else if (*(short *)((int)param_1 + 0x25a) != 0) {
          FUN_0043b8dc(piVar6);
          uVar4 = FUN_00436ed0();
          FUN_00436f50(param_1[0x82],uVar4);
          pHVar9 = (HDC)FUN_00436ed0(param_1[0x82]);
          local_14 = SaveDC(pHVar9);
          FUN_004369bc(param_1[0x82]);
          uVar4 = FUN_00436ed0(param_1[0x82]);
          FUN_00458aec(uVar4,-local_50.left,-local_50.top);
          ptVar18 = &local_50;
          iVar11 = CONCAT31((int3)((uint)ptVar18 >> 8),local_c != 0);
          uVar4 = FUN_00490638(piVar3);
          (*(code *)param_1[0x96])(param_1[0x97],param_1,uVar4);
          FUN_00436da4(param_1[0x82]);
          iVar7 = local_14;
          pHVar9 = (HDC)FUN_00436ed0(param_1[0x82]);
          RestoreDC(pHVar9,iVar7);
          iVar16 = 0xcc0020;
          pHVar9 = (HDC)0x0;
          iVar15 = 0;
          FUN_0043b8dc(piVar6);
          FUN_00436ed0();
          (**(code **)(*piVar6 + 0x20))();
          iVar7 = (**(code **)(*piVar6 + 0x2c))();
          BitBlt(param_4,local_50.left,local_50.top,iVar7,iVar15,pHVar9,iVar16,iVar11,(DWORD)ptVar18
                );
        }
        DVar22 = 0xcc0020;
        iVar16 = 0;
        iVar15 = 0;
        FUN_0043b8dc(piVar6);
        pHVar9 = (HDC)FUN_00436ed0();
        iVar7 = (**(code **)(*piVar6 + 0x20))();
        iVar11 = (**(code **)(*piVar6 + 0x2c))();
        BitBlt(param_4,local_50.left,local_50.top,iVar11,iVar7,pHVar9,iVar15,iVar16,DVar22);
        FUN_004043ac(piVar6);
        puVar19 = puStack_e8;
      }
    }
  }
  puStack_e8 = puVar19;
  puVar19 = puStack_e8;
  *in_FS_OFFSET = uStack_f0;
  puStack_e8 = &LAB_005092d7;
  puStack_ec = (undefined1 *)0x5092c7;
  FUN_004052dc(&local_d8,uStack_f0,puVar19);
  puStack_ec = (undefined1 *)0x5092cf;
  FUN_004052dc(&local_1c);
  return;
}

