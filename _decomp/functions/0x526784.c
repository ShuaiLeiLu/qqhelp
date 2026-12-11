// rea decompile_all
// name: FUN_00526784
// address: 0x526784
// body: available
// range: 0x526784-0x526eb7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00526784(int param_1,int param_2,int param_3,char param_4,int param_5,int *param_6,
                 int *param_7,int param_8,int param_9,int param_10,int param_11,int param_12)

{
  byte *pbVar1;
  byte *pbVar2;
  uint uVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  HDC pHVar11;
  HDC pHVar12;
  int xDest;
  int yDest;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  DWORD DVar19;
  undefined1 auStack_5e [6];
  int local_58;
  undefined4 local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int *local_1c;
  int *local_18;
  int *local_14;
  int local_10;
  int local_c;
  int local_8;
  
  if (((((-1 < param_1) && (-1 < param_2)) && (-1 < param_3)) && ((0 < param_12 && (0 < param_3))))
     && ((local_10 = param_3, local_c = param_2, local_8 = param_1,
         iVar8 = (**(code **)(*param_7 + 0x20))(), 1 < iVar8 &&
         (iVar8 = (**(code **)(*param_7 + 0x2c))(), 1 < iVar8)))) {
    if (param_5 == 0) {
      DVar19 = 0xcc0020;
      FUN_0043b8dc(param_6);
      pHVar11 = (HDC)FUN_00436ed0();
      iVar8 = local_8;
      iVar14 = local_c;
      iVar17 = local_10;
      FUN_0043b8dc(param_7);
      pHVar12 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar12,iVar8,iVar14,iVar17,param_12,pHVar11,param_11,param_10,param_9,param_8,
                 DVar19);
    }
    else {
      iVar8 = (**(code **)(*param_6 + 0x2c))();
      if (param_11 + param_9 <= iVar8) {
        iVar8 = (**(code **)(*param_6 + 0x20))();
        if (param_10 + param_8 <= iVar8) {
          if (((param_4 == '\0') || (param_9 != 1)) || (param_8 != 1)) {
            local_18 = (int *)FUN_0043b30c(PTR_LAB_00434d90,
                                           CONCAT31((int3)((uint)(param_10 + param_8) >> 8),1));
            FUN_0043c8ec(local_18,7);
            (**(code **)(*local_18 + 0x40))(local_18,local_10);
            (**(code **)(*local_18 + 0x34))(local_18,param_12);
            local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
            FUN_0043c8ec(local_14,7);
            (**(code **)(*local_14 + 0x40))(local_14,local_10);
            (**(code **)(*local_14 + 0x34))(local_14,param_12);
            if (((((local_10 < param_9) && (param_12 == param_8)) ||
                 ((param_9 == local_10 && (param_12 < param_8)))) || (param_4 != '\0')) &&
               ((1 < local_10 && (1 < param_12)))) {
              local_1c = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
              FUN_0043c8ec(local_1c,7);
              uVar9 = FUN_0043db50(param_9,2);
              (**(code **)(*local_1c + 0x40))(local_1c,uVar9);
              uVar9 = FUN_0043db50(param_8,2);
              (**(code **)(*local_1c + 0x34))(local_1c,uVar9);
              DVar19 = 0xcc0020;
              iVar17 = param_11;
              iVar18 = param_10;
              FUN_0043b8dc(param_6);
              pHVar11 = (HDC)FUN_00436ed0();
              iVar16 = 0;
              iVar13 = 0;
              iVar8 = param_9;
              iVar14 = param_8;
              FUN_0043b8dc(local_1c);
              pHVar12 = (HDC)FUN_00436ed0();
              BitBlt(pHVar12,iVar13,iVar16,iVar8,iVar14,pHVar11,iVar17,iVar18,DVar19);
              if (param_9 == 1) {
                DVar19 = 0xcc0020;
                iVar16 = 0;
                iVar13 = 0;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                iVar18 = 1;
                iVar17 = 0;
                iVar14 = 1;
                iVar8 = param_8;
                FUN_0043b8dc(local_1c);
                pHVar12 = (HDC)FUN_00436ed0();
                BitBlt(pHVar12,iVar14,iVar17,iVar18,iVar8,pHVar11,iVar13,iVar16,DVar19);
              }
              if (param_8 == 1) {
                DVar19 = 0xcc0020;
                iVar16 = 0;
                iVar13 = 0;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                iVar18 = 1;
                iVar17 = 1;
                iVar14 = 0;
                iVar8 = param_9;
                FUN_0043b8dc(local_1c);
                pHVar12 = (HDC)FUN_00436ed0();
                BitBlt(pHVar12,iVar14,iVar17,iVar8,iVar18,pHVar11,iVar13,iVar16,DVar19);
              }
              FUN_00517834(local_1c,local_18,local_10);
              DVar19 = 0xcc0020;
              param_10 = param_10 + param_5;
              FUN_0043b8dc(param_6);
              pHVar11 = (HDC)FUN_00436ed0();
              iVar18 = 0;
              iVar17 = 0;
              iVar8 = param_9;
              iVar14 = param_8;
              FUN_0043b8dc(local_1c);
              pHVar12 = (HDC)FUN_00436ed0();
              BitBlt(pHVar12,iVar17,iVar18,iVar8,iVar14,pHVar11,param_11,param_10,DVar19);
              if (param_9 == 1) {
                DVar19 = 0xcc0020;
                iVar16 = 0;
                iVar13 = 0;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                iVar18 = 1;
                iVar17 = 0;
                iVar14 = 1;
                iVar8 = param_8;
                FUN_0043b8dc(local_1c);
                pHVar12 = (HDC)FUN_00436ed0();
                BitBlt(pHVar12,iVar14,iVar17,iVar18,iVar8,pHVar11,iVar13,iVar16,DVar19);
              }
              if (param_8 == 1) {
                DVar19 = 0xcc0020;
                iVar13 = 0;
                iVar18 = 0;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                iVar17 = 1;
                iVar14 = 1;
                iVar8 = 0;
                FUN_0043b8dc(local_1c);
                pHVar12 = (HDC)FUN_00436ed0();
                BitBlt(pHVar12,iVar8,iVar14,param_9,iVar17,pHVar11,iVar18,iVar13,DVar19);
              }
              FUN_00517834(local_1c,local_14,local_10,0,2,param_12);
              FUN_004043ac(local_1c);
            }
            else {
              DVar19 = 0xcc0020;
              iVar17 = param_11;
              iVar18 = param_10;
              iVar13 = param_9;
              iVar16 = param_8;
              FUN_0043b8dc(param_6);
              pHVar11 = (HDC)FUN_00436ed0();
              yDest = 0;
              xDest = 0;
              iVar8 = local_10;
              iVar14 = param_12;
              FUN_0043b8dc(local_18);
              pHVar12 = (HDC)FUN_00436ed0();
              StretchBlt(pHVar12,xDest,yDest,iVar8,iVar14,pHVar11,iVar17,iVar18,iVar13,iVar16,DVar19
                        );
              DVar19 = 0xcc0020;
              param_10 = param_10 + param_5;
              FUN_0043b8dc(param_6);
              pHVar11 = (HDC)FUN_00436ed0();
              iVar18 = 0;
              iVar17 = 0;
              iVar8 = local_10;
              iVar14 = param_12;
              FUN_0043b8dc(local_14);
              pHVar12 = (HDC)FUN_00436ed0();
              StretchBlt(pHVar12,iVar17,iVar18,iVar8,iVar14,pHVar11,param_11,param_10,param_9,
                         param_8,DVar19);
            }
            local_4c = 0;
            iVar8 = (**(code **)(*param_7 + 0x20))();
            if (iVar8 < local_c + param_12) {
              param_12 = (**(code **)(*param_7 + 0x20))();
              param_12 = param_12 - local_c;
            }
            cVar4 = FUN_0050b4d0(local_18,&local_30,&local_3c);
            if ((((cVar4 != '\0') &&
                 (cVar4 = FUN_0050b4d0(local_14,&local_24,&local_38), cVar4 != '\0')) &&
                (cVar4 = FUN_0050b4d0(param_7,&local_20,&local_40), cVar4 != '\0')) &&
               (iVar8 = param_12 + local_c + -1, local_c <= iVar8)) {
              local_58 = (iVar8 - local_c) + 1;
              local_48 = local_c;
              do {
                local_28 = local_40 * local_48 + local_20;
                local_34 = local_3c * local_4c + local_30;
                local_2c = local_38 * local_4c + local_24;
                iVar8 = 0;
                iVar14 = local_8 + local_10 + -1;
                if (local_8 <= iVar14) {
                  iVar14 = (iVar14 - local_8) + 1;
                  local_44 = local_8;
                  do {
                    pbVar1 = (byte *)(local_28 + local_44 * 4);
                    pbVar2 = (byte *)(local_34 + iVar8 * 4);
                    cVar4 = *(char *)(local_2c + 2 + iVar8 * 4);
                    if (cVar4 == '\0') {
                      *(undefined4 *)pbVar1 = *(undefined4 *)pbVar2;
                      pbVar1[3] = 0xff;
                    }
                    else if (cVar4 != -1) {
                      bVar7 = FUN_0043da8c(*(undefined1 *)(local_2c + 2 + iVar8 * 4),pbVar1[3]);
                      bVar5 = -bVar7 - 1;
                      pbVar1[2] = (byte)((uint)pbVar1[2] * (uint)bVar7 +
                                         (uint)pbVar2[2] * (uint)bVar5 >> 8);
                      pbVar1[1] = (byte)((uint)pbVar1[1] * (uint)bVar7 +
                                         (uint)pbVar2[1] * (uint)bVar5 >> 8);
                      *pbVar1 = (byte)((uint)*pbVar1 * (uint)bVar7 + (uint)*pbVar2 * (uint)bVar5 >>
                                      8);
                      bVar7 = FUN_0043db50(pbVar1[3],
                                           0xff - (uint)*(byte *)(local_2c + 2 + iVar8 * 4));
                      pbVar1[3] = bVar7;
                    }
                    iVar8 = iVar8 + 1;
                    local_44 = local_44 + 1;
                    iVar14 = iVar14 + -1;
                  } while (iVar14 != 0);
                }
                local_4c = local_4c + 1;
                local_48 = local_48 + 1;
                local_58 = local_58 + -1;
              } while (local_58 != 0);
            }
            FUN_004043ac(local_14);
            FUN_004043ac(local_18);
          }
          else {
            iVar8 = (**(code **)(*param_6 + 0x20))();
            if (((param_10 + param_5 < iVar8) &&
                (cVar4 = FUN_0050b4d0(param_6,&local_30,&local_3c), cVar4 != '\0')) &&
               (cVar4 = FUN_0050b4d0(param_7,&local_20,&local_40), cVar4 != '\0')) {
              local_34 = local_3c * param_10 + local_30;
              local_2c = (param_10 + param_5) * local_3c + local_30;
              uVar3 = *(uint *)(local_34 + param_11 * 4);
              bVar7 = *(byte *)(local_2c + 2 + param_11 * 4);
              local_50 = CONCAT13(bVar7,(int3)uVar3);
              if (bVar7 == 0) {
                uVar9 = FUN_005239a0(local_50);
                uVar15 = 0xff;
                FUN_00407b64(local_8,local_c,local_8 + local_10,auStack_5e + -0xe,param_12 + local_c
                            );
                FUN_005239c8(param_7,auStack_5e + -0xe,uVar9,uVar15);
              }
              else if ((bVar7 != 0xff) && (iVar8 = param_12 + local_c + -1, local_c <= iVar8)) {
                local_58 = (iVar8 - local_c) + 1;
                local_48 = local_c;
                do {
                  local_28 = local_40 * local_48 + local_20;
                  iVar8 = local_8 + local_10 + -1;
                  if (local_8 <= iVar8) {
                    iVar8 = (iVar8 - local_8) + 1;
                    local_44 = local_8;
                    do {
                      pbVar1 = (byte *)(local_28 + local_44 * 4);
                      bVar5 = FUN_0043da8c(bVar7,pbVar1[3]);
                      bVar6 = -bVar5 - 1;
                      uVar10 = (uint)bVar5;
                      pbVar1[2] = (byte)(pbVar1[2] * uVar10 +
                                         ((uVar3 & 0xff0000) >> 0x10) * (uint)bVar6 >> 8);
                      pbVar1[1] = (byte)(pbVar1[1] * uVar10 + ((uVar3 & 0xff00) >> 8) * (uint)bVar6
                                        >> 8);
                      *pbVar1 = (byte)(*pbVar1 * uVar10 + (uVar3 & 0xff) * (uint)bVar6 >> 8);
                      bVar5 = FUN_0043db50(pbVar1[3],0xff - (uint)bVar7);
                      pbVar1[3] = bVar5;
                      local_44 = local_44 + 1;
                      iVar8 = iVar8 + -1;
                    } while (iVar8 != 0);
                  }
                  local_48 = local_48 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
              }
            }
          }
        }
      }
    }
  }
  return;
}

