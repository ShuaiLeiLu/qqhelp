// rea decompile_all
// name: FUN_004b6854
// address: 0x4b6854
// body: available
// range: 0x4b6854-0x4b727c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004b6854(int *param_1,int *param_2,int param_3,undefined1 param_4,uint param_5,int *param_6
                 ,int *param_7)

{
  undefined1 *puVar1;
  uint uVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  BOOL BVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  HDC pHVar11;
  int iVar12;
  HDC pHVar13;
  uint uVar14;
  LONG LVar15;
  int cy;
  LONG LVar16;
  RECT *pRVar17;
  LONG LVar18;
  DWORD DVar19;
  RECT local_c4;
  RECT local_b4;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  uint local_88;
  int local_84;
  undefined1 local_7d;
  uint local_7c;
  undefined4 local_78;
  uint local_74;
  undefined4 local_70;
  double local_6c;
  double local_64;
  double local_5c;
  double local_54;
  float local_48;
  float local_44;
  float local_40;
  int local_3c;
  int local_38;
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
  int local_c;
  int *local_8;
  
  local_c4.left = *param_6;
  local_c4.top = param_6[1];
  local_c4.right = param_6[2];
  local_c4.bottom = param_6[3];
  local_b4.left = *param_2;
  local_b4.top = param_2[1];
  local_b4.right = param_2[2];
  local_b4.bottom = param_2[3];
  local_c = param_3;
  local_8 = param_1;
  BVar6 = IsRectEmpty(&local_b4);
  if (BVar6 == 0) {
    iVar7 = (**(code **)(*local_8 + 0x2c))();
    if (iVar7 < local_b4.right) {
      local_b4.right = (**(code **)(*local_8 + 0x2c))();
    }
    iVar7 = (**(code **)(*local_8 + 0x20))();
    if (iVar7 < local_b4.bottom) {
      local_b4.bottom = (**(code **)(*local_8 + 0x20))();
    }
    if (local_b4.left < 0) {
      local_b4.left = 0;
    }
    if (local_b4.top < 0) {
      local_b4.top = 0;
    }
    local_78 = CONCAT13(param_4,(undefined3)local_78);
    local_7d = param_4;
    BVar6 = IsRectEmpty(&local_c4);
    if (BVar6 != 0) {
      uVar8 = (**(code **)(*param_7 + 0x20))();
      pRVar17 = &local_c4;
      uVar9 = (**(code **)(*param_7 + 0x2c))();
      FUN_0042742c(0,0,uVar9,pRVar17,uVar8);
    }
    local_38 = FUN_0055aa54(&local_c4,1);
    local_3c = FUN_0055aa68(&local_c4,1);
    iVar7 = (**(code **)(*param_7 + 0x20))();
    if (iVar7 + -1 < local_c4.top + local_3c) {
      iVar7 = (**(code **)(*param_7 + 0x20))();
      local_3c = (iVar7 + -1) - local_c4.top;
    }
    iVar7 = (**(code **)(*param_7 + 0x2c))();
    if (iVar7 + -1 < local_c4.left + local_38) {
      iVar7 = (**(code **)(*param_7 + 0x2c))();
      local_38 = (iVar7 + -1) - local_c4.left;
    }
    if ((-1 < local_3c) && (-1 < local_38)) {
      iVar7 = FUN_00406858(local_c);
      local_84 = iVar7 + -1;
      if (-1 < local_84) {
        if (*(int *)(local_c + 9) == 0) {
          local_8c = local_b4.top;
          if (-1 < local_84) {
            local_24 = 0;
            local_9c = iVar7;
            do {
              iVar7 = local_8c;
              local_70 = *(uint *)(local_c + local_24 * 0x11);
              local_74 = *(uint *)(local_c + 4 + local_24 * 0x11);
              local_88 = (uint)*(byte *)(local_c + 8 + local_24 * 0x11);
              iVar10 = FUN_0055aa68(&local_b4,0);
              local_8c = (int)(iVar10 * local_88) / 100 + iVar7;
              if (local_24 == local_84) {
                uVar8 = (**(code **)(*local_8 + 0x20))();
                local_8c = FUN_0043da8c(local_b4.bottom,uVar8);
                local_8c = local_8c + -1;
              }
              else {
                uVar8 = (**(code **)(*local_8 + 0x20))();
                iVar10 = FUN_0043da8c(local_b4.bottom,uVar8);
                local_8c = FUN_0043da8c(local_8c,iVar10 + -1);
              }
              if (0 < local_8c - iVar7) {
                local_40 = (float)(local_70 & 0xff);
                local_44 = (float)(local_70 >> 8 & 0xff);
                local_48 = (float)(local_70 >> 0x10 & 0xff);
                if ((local_24 == local_84) ||
                   (iVar10 = (**(code **)(*local_8 + 0x20))(), iVar10 + -1 < local_8c)) {
                  iVar10 = (**(code **)(*local_8 + 0x20))();
                  local_8c = FUN_0043da8c(local_b4.bottom + -1,iVar10 + -1);
                }
                local_34 = local_8c - iVar7;
                if (local_34 == 0) {
                  return;
                }
                local_54 = (double)(int)((local_74 & 0xff) - (local_70 & 0xff)) / (double)local_34;
                local_5c = (double)(int)((local_74 >> 8 & 0xff) - (local_70 >> 8 & 0xff)) /
                           (double)local_34;
                local_64 = (double)(int)((local_74 >> 0x10 & 0xff) - (local_70 >> 0x10 & 0xff)) /
                           (double)local_34;
                cVar4 = FUN_0050b4d0(local_8,&local_10,&local_94);
                if (cVar4 == '\0') {
                  return;
                }
                cVar4 = FUN_0050b4d0(param_7,&local_1c,&local_98);
                if (cVar4 == '\0') {
                  return;
                }
                if (iVar7 <= local_8c) {
                  local_a0 = (local_8c - iVar7) + 1;
                  local_90 = iVar7;
                  do {
                    uVar5 = FUN_00403500();
                    local_78._0_3_ = CONCAT12(uVar5,(ushort)local_78);
                    uVar5 = FUN_00403500();
                    local_78._0_2_ = CONCAT11(uVar5,(undefined1)local_78);
                    bVar3 = FUN_00403500();
                    uVar2 = local_78;
                    local_78 = CONCAT31(local_78._1_3_,bVar3);
                    local_18 = local_94 * local_90 + local_10;
                    local_20 = (local_90 % local_3c + local_c4.top) * local_98 + local_1c;
                    if (local_b4.left <= local_b4.right + -1) {
                      local_a4 = ((local_b4.right + -1) - local_b4.left) + 1;
                      LVar15 = local_b4.left;
                      do {
                        local_7c = *(uint *)(local_20 + (LVar15 % local_38 + local_c4.left) * 4);
                        puVar1 = (undefined1 *)(local_18 + LVar15 * 4);
                        uVar14 = uVar2 >> 0x10 & 0xff;
                        puVar1[2] = (char)(((local_7c >> 0x10 & 0xff) - uVar14) * (param_5 & 0xff) +
                                           uVar14 * 0x100 >> 8);
                        uVar14 = uVar2 >> 8 & 0xff;
                        puVar1[1] = (char)(((local_7c >> 8 & 0xff) - uVar14) * (param_5 & 0xff) +
                                           uVar14 * 0x100 >> 8);
                        *puVar1 = (char)(((local_7c & 0xff) - (uint)bVar3) * (param_5 & 0xff) +
                                         (uint)bVar3 * 0x100 >> 8);
                        puVar1[3] = param_4;
                        LVar15 = LVar15 + 1;
                        local_a4 = local_a4 + -1;
                      } while (local_a4 != 0);
                    }
                    local_40 = local_40 + (float)local_54;
                    local_44 = local_44 + (float)local_5c;
                    local_48 = local_48 + (float)local_64;
                    local_90 = local_90 + 1;
                    local_a0 = local_a0 + -1;
                  } while (local_a0 != 0);
                }
              }
              local_24 = local_24 + 1;
              local_9c = local_9c + -1;
            } while (local_9c != 0);
          }
        }
        else if (((*(int *)(local_c + 9) == 1) &&
                 (cVar4 = FUN_0050b4d0(local_8,&local_10,&local_94), cVar4 != '\0')) &&
                (cVar4 = FUN_0050b4d0(param_7,&local_1c,&local_98), cVar4 != '\0')) {
          iVar7 = FUN_0055aa54(&local_b4,0);
          local_6c = (double)((float)iVar7 / _DAT_004b7280);
          local_14 = local_94 * local_b4.top + local_10;
          if (-1 < local_84) {
            local_9c = local_84 + 1;
            local_24 = 0;
            LVar15 = local_b4.left;
            do {
              local_70 = *(uint *)(local_c + local_24 * 0x11);
              local_74 = *(uint *)(local_c + 4 + local_24 * 0x11);
              local_88 = (uint)*(byte *)(local_c + 8 + local_24 * 0x11);
              uVar8 = FUN_00403500();
              if (local_24 == local_84) {
                uVar8 = (**(code **)(*local_8 + 0x2c))();
                iVar7 = FUN_0043da8c(local_b4.right,uVar8);
                iVar7 = iVar7 + -1;
              }
              else {
                uVar9 = (**(code **)(*local_8 + 0x2c))();
                iVar7 = FUN_0043da8c(local_b4.right,uVar9);
                iVar7 = FUN_0043da8c(uVar8,iVar7 + -1);
              }
              if (0 < iVar7 - LVar15) {
                local_30 = iVar7 - LVar15;
                local_40 = (float)(local_70 & 0xff);
                local_44 = (float)local_70._1_1_;
                local_48 = (float)local_70._2_1_;
                local_54 = (double)(int)((local_74 & 0xff) - (local_70 & 0xff)) / (double)local_30;
                local_5c = (double)(int)((local_74 >> 8 & 0xff) - (uint)local_70._1_1_) /
                           (double)local_30;
                local_64 = (double)(int)((local_74 >> 0x10 & 0xff) - (uint)local_70._2_1_) /
                           (double)local_30;
                if (LVar15 <= iVar7) {
                  local_a0 = (iVar7 - LVar15) + 1;
                  do {
                    uVar5 = FUN_00403500();
                    local_78._0_3_ = CONCAT12(uVar5,(ushort)local_78);
                    uVar5 = FUN_00403500();
                    local_78._0_2_ = CONCAT11(uVar5,(undefined1)local_78);
                    uVar5 = FUN_00403500();
                    local_78 = CONCAT31(local_78._1_3_,uVar5);
                    *(uint *)(local_14 + LVar15 * 4) = local_78;
                    local_40 = local_40 + (float)local_54;
                    local_44 = local_44 + (float)local_5c;
                    local_48 = local_48 + (float)local_64;
                    LVar15 = LVar15 + 1;
                    local_a0 = local_a0 + -1;
                  } while (local_a0 != 0);
                }
              }
              local_24 = local_24 + 1;
              local_9c = local_9c + -1;
              LVar15 = iVar7;
            } while (local_9c != 0);
          }
          uVar8 = FUN_0055aa68(&local_b4,1);
          local_2c = FUN_0043da8c(local_3c,uVar8);
          local_2c = local_2c + -1;
          iVar7 = local_b4.top + 1;
          if (iVar7 <= local_2c + local_b4.top) {
            local_9c = ((local_2c + local_b4.top) - iVar7) + 1;
            do {
              local_18 = local_94 * iVar7 + local_10;
              if (local_b4.left <= local_b4.right + -1) {
                local_a0 = ((local_b4.right + -1) - local_b4.left) + 1;
                LVar15 = local_b4.left;
                do {
                  local_7c = *(uint *)((iVar7 % local_3c + local_c4.top) * local_98 + local_1c +
                                      (LVar15 % local_38 + local_c4.left) * 4);
                  uVar2 = *(uint *)(local_14 + LVar15 * 4);
                  puVar1 = (undefined1 *)(local_18 + LVar15 * 4);
                  local_78._2_1_ = (byte)(uVar2 >> 0x10);
                  puVar1[2] = (char)(((local_7c >> 0x10 & 0xff) - (uint)local_78._2_1_) *
                                     (param_5 & 0xff) + (uint)local_78._2_1_ * 0x100 >> 8);
                  local_78._1_1_ = (byte)(uVar2 >> 8);
                  puVar1[1] = (char)(((local_7c >> 8 & 0xff) - (uint)local_78._1_1_) *
                                     (param_5 & 0xff) + (uint)local_78._1_1_ * 0x100 >> 8);
                  *puVar1 = (char)(((local_7c & 0xff) - (uVar2 & 0xff)) * (param_5 & 0xff) +
                                   (uVar2 & 0xff) * 0x100 >> 8);
                  puVar1[3] = param_4;
                  LVar15 = LVar15 + 1;
                  local_a0 = local_a0 + -1;
                  local_78 = uVar2;
                } while (local_a0 != 0);
              }
              iVar7 = iVar7 + 1;
              local_9c = local_9c + -1;
            } while (local_9c != 0);
          }
          local_20 = (local_b4.top % local_3c + local_c4.top) * local_98 + local_1c;
          if (local_b4.left <= local_b4.right + -1) {
            local_9c = ((local_b4.right + -1) - local_b4.left) + 1;
            LVar15 = local_b4.left;
            do {
              local_7c = *(uint *)(local_20 + (LVar15 % local_38 + local_c4.left) * 4);
              uVar2 = *(uint *)(local_14 + LVar15 * 4);
              local_78._2_1_ = (byte)(uVar2 >> 0x10);
              local_78._3_1_ = (undefined1)(uVar2 >> 0x18);
              local_78._1_1_ = (byte)(uVar2 >> 8);
              local_78._0_1_ = (undefined1)uVar2;
              local_78._0_2_ =
                   CONCAT11((char)(((local_7c >> 8 & 0xff) - (uint)local_78._1_1_) *
                                   (param_5 & 0xff) + (uint)local_78._1_1_ * 0x100 >> 8),
                            (undefined1)local_78);
              local_78 = CONCAT22(CONCAT11(local_78._3_1_,
                                           (char)(((local_7c >> 0x10 & 0xff) - (uint)local_78._2_1_)
                                                  * (param_5 & 0xff) + (uint)local_78._2_1_ * 0x100
                                                 >> 8)),(ushort)local_78);
              uVar14 = (uint)(ushort)local_78;
              local_78 = CONCAT31(local_78._1_3_,
                                  (char)(((local_7c & 0xff) - (uVar14 & 0xff)) * (param_5 & 0xff) +
                                         (uVar2 & 0xff) * 0x100 >> 8));
              *(uint *)(local_14 + LVar15 * 4) = local_78;
              LVar15 = LVar15 + 1;
              local_9c = local_9c + -1;
            } while (local_9c != 0);
          }
          iVar7 = local_b4.top + local_2c;
          local_28 = FUN_0055aa54(&local_b4,0);
          if (0 < local_28) {
            for (; iVar7 < (local_b4.bottom + -1) - local_2c; iVar7 = iVar7 + local_2c) {
              DVar19 = 0xcc0020;
              LVar16 = local_b4.left;
              LVar18 = local_b4.top;
              FUN_0043b8dc(local_8);
              pHVar11 = (HDC)FUN_00436ed0();
              LVar15 = local_b4.left;
              iVar10 = iVar7;
              iVar12 = local_28;
              cy = local_2c;
              FUN_0043b8dc(local_8);
              pHVar13 = (HDC)FUN_00436ed0();
              BitBlt(pHVar13,LVar15,iVar10,iVar12,cy,pHVar11,LVar16,LVar18,DVar19);
            }
          }
          if (iVar7 < local_b4.bottom) {
            DVar19 = 0xcc0020;
            LVar16 = local_b4.left;
            LVar18 = local_b4.top;
            FUN_0043b8dc(local_8);
            pHVar11 = (HDC)FUN_00436ed0();
            iVar12 = local_b4.bottom - iVar7;
            LVar15 = local_b4.left;
            iVar10 = local_28;
            FUN_0043b8dc(local_8);
            pHVar13 = (HDC)FUN_00436ed0();
            BitBlt(pHVar13,LVar15,iVar7,iVar10,iVar12,pHVar11,LVar16,LVar18,DVar19);
          }
        }
      }
    }
  }
  return;
}

