// rea decompile_all
// name: FUN_00558a40
// address: 0x558a40
// body: available
// range: 0x558a40-0x5590e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x558a67 (push 0x5590e6 followed by fs-segment stack chaining); handler 0x5590e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00558a40(int *param_1,undefined4 param_2,int param_3,int param_4,char *param_5,byte param_6
                 ,ushort param_7,int param_8)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  HGDIOBJ pvVar5;
  HDC pHVar6;
  COLORREF CVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  undefined4 *in_FS_OFFSET;
  int left;
  int top;
  undefined1 *puVar11;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined4 local_64;
  undefined1 local_60 [16];
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_24;
  int local_20;
  int local_1c;
  uint local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_78 = local_60 + 0x5c;
  local_68 = 0;
  local_64 = 0;
  local_20 = 0;
  puStack_7c = &LAB_005590e6;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puVar11 = local_60 + 0x5c;
  local_c = param_3;
  local_8 = param_2;
  if (((*(byte *)(param_1 + 7) & 0x10) == 0) &&
     (puVar11 = local_60 + 0x5c, *(char *)((int)param_1 + 0x215) == '\x03')) {
    if ((*(char *)((int)param_1 + 0x27a) == '\0') || (param_4 == 0)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    puVar11 = local_60 + 0x5c;
    if ((*(short *)((int)param_1 + 0x2ba) != 0) && (puVar11 = local_60 + 0x5c, !bVar1)) {
      uVar4 = CONCAT22((short)((uint)(param_8 + 1) >> 0x10),param_7);
      (*(code *)param_1[0xae])
                (param_1[0xaf],param_2,param_3,param_5,CONCAT31((int3)((uint)uVar4 >> 8),param_6),
                 uVar4,param_8 + 1);
      puVar11 = puStack_78;
      if (*param_5 == '\0') goto LAB_005590bd;
    }
    puStack_78 = puVar11;
    iVar3 = (**(code **)(**(int **)(local_c + 8) + 0x14))();
    puVar11 = puStack_78;
    if (param_8 < iVar3) {
      if ((*(short *)((int)param_1 + 0x302) != 0) && (!bVar1)) {
        (*(code *)param_1[0xc0])
                  (param_1[0xc1],local_8,local_c,param_5,
                   CONCAT22((short)((uint)(param_8 + 1) >> 0x10),param_7),param_8 + 1);
        puVar11 = puStack_78;
        if (*param_5 == '\0') goto LAB_005590bd;
      }
      cVar2 = FUN_0056e41c(param_1[0xe3],0);
      puVar11 = puStack_78;
      if ((cVar2 != '\0') && (param_6 < 2)) {
        FUN_004963e8(local_c,0,&local_30);
        cVar2 = FUN_00407c0c(&local_30);
        puVar11 = puStack_78;
        if (cVar2 == '\0') {
          local_14 = param_8 + 1;
          iVar3 = FUN_00429bc8(param_1[0x8f]);
          if (0 < iVar3) {
            uVar4 = FUN_00429bc8(param_1[0x8f]);
            FUN_00406a34(&local_20,PTR_LAB_00558a1c,1,uVar4);
            uVar4 = FUN_00429bc8(param_1[0x8f]);
            FUN_0043e3c8(param_1[0xdf],uVar4,local_20);
            iVar3 = FUN_00429bc8(param_1[0x8f]);
            if (-1 < iVar3 + -1) {
              iVar10 = 0;
              do {
                if (*(int *)(local_20 + iVar10 * 4) == param_8 + 1) {
                  local_14 = iVar10;
                  break;
                }
                iVar10 = iVar10 + 1;
                iVar3 = iVar3 + -1;
              } while (iVar3 != 0);
            }
          }
          local_50 = FUN_00558938(param_1,local_14);
          local_50 = local_50 + local_30;
          uVar4 = FUN_00460b1c(param_1);
          iVar3 = FUN_0043e5cc(uVar4,param_8 + 1);
          local_48 = iVar3 + local_50 + 4;
          puVar11 = puStack_78;
          if (local_48 != local_50) {
            local_44 = local_24;
            local_4c = local_2c;
            iVar3 = FUN_00496418(local_c,param_8);
            local_40 = local_50;
            local_38 = local_48 + -4;
            local_3c = local_4c;
            local_34 = local_44;
            if (bVar1) {
              FUN_00407c24(&local_40,-local_30,-local_2c);
              local_10 = FUN_0043b8dc(param_4);
            }
            else {
              local_10 = param_1[0x84];
              FUN_00407b64(local_50,local_4c,local_38,local_60,local_44);
              puVar11 = local_60;
              uVar4 = FUN_00436524(*(undefined4 *)(param_1[0x84] + 0x14));
              uVar8 = FUN_00436ed0(local_10);
              FUN_00510860(uVar8,puVar11,uVar4);
            }
            if ((param_1[0x87] != 0) && (iVar3 != -1)) {
              iVar10 = FUN_00467978(param_1[0x87]);
              if (iVar3 < iVar10) {
                uVar9 = (local_34 - local_3c) - *(int *)(param_1[0x87] + 0x30);
                iVar10 = (int)uVar9 >> 1;
                if (iVar10 < 0) {
                  iVar10 = iVar10 + (uint)((uVar9 & 1) != 0);
                }
                FUN_00467e90(param_1[0x87],local_10,local_40 + 1,1,iVar3,iVar10 + local_3c);
                local_40 = local_40 + *(int *)(param_1[0x87] + 0x34) + 2;
              }
            }
            local_40 = local_40 + 3;
            iVar3 = FUN_00495824(param_1[0x8f],local_14);
            local_18 = FUN_0051cb74(param_1,*(undefined1 *)(iVar3 + 0xc));
            local_18 = local_18 | 0x8864;
            if (bVar1) {
              iVar3 = param_1[0xfb];
            }
            else {
              iVar3 = -1;
            }
            if (iVar3 == -1) {
              cVar2 = (**(code **)(*param_1 + 0x50))();
              if ((cVar2 == '\0') && (param_4 != 0)) {
                iVar3 = FUN_0043b8dc(param_4);
                uVar4 = FUN_00515e9c(*(undefined4 *)(*(int *)(iVar3 + 0xc) + 0x18),param_1[0x1c]);
                FUN_00435d60(*(undefined4 *)(local_10 + 0xc),uVar4);
                FUN_00436648(*(undefined4 *)(local_10 + 0x14),1);
              }
              pvVar5 = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(param_1[0x84] + 0xc));
              pHVar6 = (HDC)FUN_00436ed0(local_10);
              SelectObject(pHVar6,pvVar5);
              CVar7 = FUN_004358a0(*(undefined4 *)(*(int *)(param_1[0x84] + 0xc) + 0x18));
              pHVar6 = (HDC)FUN_00436ed0(local_10);
              SetTextColor(pHVar6,CVar7);
              iVar3 = FUN_00436524(*(undefined4 *)(local_10 + 0x14));
              if (iVar3 == param_1[0x1c]) {
                iVar3 = 1;
                pHVar6 = (HDC)FUN_00436ed0(local_10);
                SetBkMode(pHVar6,iVar3);
              }
              else {
                CVar7 = FUN_00436524(*(undefined4 *)(local_10 + 0x14));
                pHVar6 = (HDC)FUN_00436ed0(local_10);
                SetBkColor(pHVar6,CVar7);
                iVar3 = 2;
                pHVar6 = (HDC)FUN_00436ed0(local_10);
                SetBkMode(pHVar6,iVar3);
              }
              uVar9 = local_18;
              (**(code **)(**(int **)(local_c + 8) + 0xc))
                        (*(int **)(local_c + 8),param_8,&local_64,local_18);
              uVar4 = local_64;
              uVar8 = FUN_00436ed0(local_10);
              FUN_00510dcc(uVar8,uVar4,&local_40,uVar9);
            }
            else if (param_4 != 0) {
              if (*(char *)(param_1[0xe3] + 0xc) == '\0') {
                if (bVar1) {
                  cVar2 = FUN_004045b4(param_1);
                  if ((cVar2 == '\0') && ((param_7 & 0x10) == 0)) {
                    uVar4 = 0;
                  }
                  else {
                    uVar4 = 1;
                  }
                  uVar8 = FUN_0056d940(param_1[0xe3]);
                  uVar4 = FUN_005606ac(uVar8,uVar4);
                  iVar3 = FUN_0043b8dc(param_4);
                  FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),uVar4);
                  if (*(short *)((int)param_1 + 0x302) != 0) {
                    uVar4 = FUN_00436ed0(param_1[0x84]);
                    FUN_0043b8dc(param_4);
                    uVar8 = FUN_00436ed0();
                    FUN_00436f50(param_1[0x84],uVar8);
                    iVar3 = FUN_0043b8dc(param_4);
                    FUN_00435d60(*(undefined4 *)(param_1[0x84] + 0xc),
                                 *(undefined4 *)(*(int *)(iVar3 + 0xc) + 0x18));
                    FUN_0043b8dc(param_4);
                    FUN_004369bc();
                    pHVar6 = (HDC)FUN_00436ed0(param_1[0x84]);
                    local_1c = SaveDC(pHVar6);
                    uVar8 = FUN_00436ed0(param_1[0x84]);
                    FUN_00458aec(uVar8,0,-local_4c);
                    top = 0;
                    left = 0;
                    iVar3 = local_48;
                    iVar10 = local_44;
                    pHVar6 = (HDC)FUN_00436ed0(param_1[0x84]);
                    IntersectClipRect(pHVar6,left,top,iVar3,iVar10);
                    (*(code *)param_1[0xc0])
                              (param_1[0xc1],local_8,local_c,param_5,
                               CONCAT22((short)((uint)(param_8 + 1) >> 0x10),param_7),param_8 + 1);
                    iVar3 = local_1c;
                    pHVar6 = (HDC)FUN_00436ed0(param_1[0x84]);
                    RestoreDC(pHVar6,iVar3);
                    FUN_00436f50(param_1[0x84],uVar4);
                    FUN_0043b8dc(param_4);
                    FUN_00436da4();
                    puVar11 = puStack_78;
                    if (*param_5 == '\0') goto LAB_005590bd;
                    iVar3 = FUN_0043b8dc(param_4);
                    if (*(int *)(*(int *)(iVar3 + 0xc) + 0x18) ==
                        *(int *)(*(int *)(param_1[0x84] + 0xc) + 0x18)) {
                      iVar3 = FUN_0043b8dc(param_4);
                      pvVar5 = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(iVar3 + 0xc));
                      FUN_0043b8dc(param_4);
                      pHVar6 = (HDC)FUN_00436ed0();
                      SelectObject(pHVar6,pvVar5);
                    }
                    else {
                      pvVar5 = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(param_1[0x84] + 0xc));
                      FUN_0043b8dc(param_4);
                      pHVar6 = (HDC)FUN_00436ed0();
                      SelectObject(pHVar6,pvVar5);
                    }
                    iVar3 = 1;
                    pHVar6 = (HDC)FUN_00436ed0(local_10);
                    SetBkMode(pHVar6,iVar3);
                  }
                }
                else {
                  iVar3 = FUN_0043b8dc(param_4);
                  FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),*(undefined4 *)(param_1[0x1a] + 0x18));
                }
              }
              else {
                iVar3 = FUN_0043b8dc(param_4);
                FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),
                             *(undefined4 *)(*(int *)(param_1[0x84] + 0xc) + 0x18));
              }
              cVar2 = (**(code **)(*param_1 + 0x50))();
              if (cVar2 == '\0') {
                iVar3 = FUN_0043b8dc(param_4);
                uVar4 = FUN_00515e9c(*(undefined4 *)(*(int *)(iVar3 + 0xc) + 0x18),param_1[0x1c]);
                iVar3 = FUN_0043b8dc(param_4);
                FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),uVar4);
              }
              iVar3 = FUN_0043b8dc(param_4);
              FUN_00436648(*(undefined4 *)(iVar3 + 0x14),1);
              uVar9 = local_18;
              (**(code **)(**(int **)(local_c + 8) + 0xc))
                        (*(int **)(local_c + 8),param_8,&local_68,local_18);
              uVar4 = local_68;
              FUN_0043b8dc(param_4);
              uVar8 = FUN_00436ed0();
              FUN_00510dcc(uVar8,uVar4,&local_40,uVar9);
            }
            *param_5 = '\0';
            puVar11 = puStack_78;
          }
        }
      }
    }
  }
LAB_005590bd:
  puStack_78 = puVar11;
  puVar11 = puStack_78;
  *in_FS_OFFSET = uStack_80;
  puStack_78 = &LAB_005590ed;
  puStack_7c = (undefined1 *)0x5590d7;
  FUN_00405300(&local_68,2,puVar11);
  puStack_7c = (undefined1 *)0x5590e5;
  FUN_00406b60(&local_20,PTR_LAB_00558a1c);
  return;
}

