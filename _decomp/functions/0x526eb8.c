// rea decompile_all
// name: FUN_00526eb8
// address: 0x526eb8
// body: available
// range: 0x526eb8-0x52763b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00526eb8(int param_1,int param_2,int param_3,char param_4,int param_5,int param_6,
                 int *param_7,int *param_8,int param_9,int param_10,int param_11,int param_12,
                 int param_13)

{
  byte *pbVar1;
  byte *pbVar2;
  uint uVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  HDC pHVar10;
  HDC pHVar11;
  int xDest;
  int yDest;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  DWORD DVar18;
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
  
  if (((((-1 < param_1) && (-1 < param_2)) && (-1 < param_3)) && ((0 < param_13 && (0 < param_3))))
     && ((local_10 = param_3, local_c = param_2, local_8 = param_1,
         iVar7 = (**(code **)(*param_8 + 0x20))(), 1 < iVar7 &&
         (iVar7 = (**(code **)(*param_8 + 0x2c))(), 1 < iVar7)))) {
    if (param_6 == 0) {
      DVar18 = 0xcc0020;
      FUN_0043b8dc(param_7);
      pHVar10 = (HDC)FUN_00436ed0();
      iVar7 = local_8;
      iVar13 = local_c;
      iVar16 = local_10;
      FUN_0043b8dc(param_8);
      pHVar11 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar11,iVar7,iVar13,iVar16,param_13,pHVar10,param_12,param_11,param_10,param_9,
                 DVar18);
    }
    else {
      iVar7 = (**(code **)(*param_7 + 0x2c))();
      if (param_12 + param_10 <= iVar7) {
        iVar7 = (**(code **)(*param_7 + 0x20))();
        if (param_11 + param_9 <= iVar7) {
          if (((param_4 == '\0') || (param_10 != 1)) || (param_9 != 1)) {
            local_18 = (int *)FUN_0043b30c(PTR_LAB_00434d90,
                                           CONCAT31((int3)((uint)(param_11 + param_9) >> 8),1));
            FUN_0043c8ec(local_18,7);
            (**(code **)(*local_18 + 0x40))(local_18,local_10);
            (**(code **)(*local_18 + 0x34))(local_18,param_13);
            local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
            FUN_0043c8ec(local_14,7);
            (**(code **)(*local_14 + 0x40))(local_14,local_10);
            (**(code **)(*local_14 + 0x34))(local_14,param_13);
            if (((((local_10 < param_10) && (param_13 == param_9)) ||
                 ((param_10 == local_10 && (param_13 < param_9)))) || (param_4 != '\0')) &&
               ((1 < local_10 && (1 < param_13)))) {
              local_1c = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
              FUN_0043c8ec(local_1c,7);
              uVar8 = FUN_0043db50(param_10,2);
              (**(code **)(*local_1c + 0x40))(local_1c,uVar8);
              uVar8 = FUN_0043db50(param_9,2);
              (**(code **)(*local_1c + 0x34))(local_1c,uVar8);
              DVar18 = 0xcc0020;
              iVar16 = param_12;
              iVar17 = param_11;
              FUN_0043b8dc(param_7);
              pHVar10 = (HDC)FUN_00436ed0();
              iVar15 = 0;
              iVar12 = 0;
              iVar7 = param_10;
              iVar13 = param_9;
              FUN_0043b8dc(local_1c);
              pHVar11 = (HDC)FUN_00436ed0();
              BitBlt(pHVar11,iVar12,iVar15,iVar7,iVar13,pHVar10,iVar16,iVar17,DVar18);
              if (param_10 == 1) {
                DVar18 = 0xcc0020;
                iVar15 = 0;
                iVar12 = 0;
                FUN_0043b8dc(local_1c);
                pHVar10 = (HDC)FUN_00436ed0();
                iVar17 = 1;
                iVar16 = 0;
                iVar13 = 1;
                iVar7 = param_9;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                BitBlt(pHVar11,iVar13,iVar16,iVar17,iVar7,pHVar10,iVar12,iVar15,DVar18);
              }
              if (param_9 == 1) {
                DVar18 = 0xcc0020;
                iVar15 = 0;
                iVar12 = 0;
                FUN_0043b8dc(local_1c);
                pHVar10 = (HDC)FUN_00436ed0();
                iVar17 = 1;
                iVar16 = 1;
                iVar13 = 0;
                iVar7 = param_10;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                BitBlt(pHVar11,iVar13,iVar16,iVar7,iVar17,pHVar10,iVar12,iVar15,DVar18);
              }
              FUN_00517834(local_1c,local_18,local_10);
              DVar18 = 0xcc0020;
              param_11 = param_11 + param_6;
              FUN_0043b8dc(param_7);
              pHVar10 = (HDC)FUN_00436ed0();
              iVar17 = 0;
              iVar16 = 0;
              iVar7 = param_10;
              iVar13 = param_9;
              FUN_0043b8dc(local_1c);
              pHVar11 = (HDC)FUN_00436ed0();
              BitBlt(pHVar11,iVar16,iVar17,iVar7,iVar13,pHVar10,param_12,param_11,DVar18);
              if (param_10 == 1) {
                DVar18 = 0xcc0020;
                iVar15 = 0;
                iVar12 = 0;
                FUN_0043b8dc(local_1c);
                pHVar10 = (HDC)FUN_00436ed0();
                iVar17 = 1;
                iVar16 = 0;
                iVar13 = 1;
                iVar7 = param_9;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                BitBlt(pHVar11,iVar13,iVar16,iVar17,iVar7,pHVar10,iVar12,iVar15,DVar18);
              }
              if (param_9 == 1) {
                DVar18 = 0xcc0020;
                iVar12 = 0;
                iVar17 = 0;
                FUN_0043b8dc(local_1c);
                pHVar10 = (HDC)FUN_00436ed0();
                iVar16 = 1;
                iVar13 = 1;
                iVar7 = 0;
                FUN_0043b8dc(local_1c);
                pHVar11 = (HDC)FUN_00436ed0();
                BitBlt(pHVar11,iVar7,iVar13,param_10,iVar16,pHVar10,iVar17,iVar12,DVar18);
              }
              FUN_00517834(local_1c,local_14,local_10,0,2,param_13);
              FUN_004043ac(local_1c);
            }
            else {
              DVar18 = 0xcc0020;
              iVar16 = param_12;
              iVar17 = param_11;
              iVar12 = param_10;
              iVar15 = param_9;
              FUN_0043b8dc(param_7);
              pHVar10 = (HDC)FUN_00436ed0();
              yDest = 0;
              xDest = 0;
              iVar7 = local_10;
              iVar13 = param_13;
              FUN_0043b8dc(local_18);
              pHVar11 = (HDC)FUN_00436ed0();
              StretchBlt(pHVar11,xDest,yDest,iVar7,iVar13,pHVar10,iVar16,iVar17,iVar12,iVar15,DVar18
                        );
              DVar18 = 0xcc0020;
              param_11 = param_11 + param_6;
              FUN_0043b8dc(param_7);
              pHVar10 = (HDC)FUN_00436ed0();
              iVar17 = 0;
              iVar16 = 0;
              iVar7 = local_10;
              iVar13 = param_13;
              FUN_0043b8dc(local_14);
              pHVar11 = (HDC)FUN_00436ed0();
              StretchBlt(pHVar11,iVar16,iVar17,iVar7,iVar13,pHVar10,param_12,param_11,param_10,
                         param_9,DVar18);
            }
            local_4c = 0;
            iVar7 = (**(code **)(*param_8 + 0x20))();
            if (iVar7 < local_c + param_13) {
              param_13 = (**(code **)(*param_8 + 0x20))();
              param_13 = param_13 - local_c;
            }
            iVar7 = (**(code **)(*param_8 + 0x2c))();
            if (iVar7 < local_8 + local_10) {
              local_10 = (**(code **)(*param_8 + 0x2c))();
              local_10 = local_10 - local_8;
            }
            cVar4 = FUN_0050b4d0(local_18,&local_30,&local_3c);
            if ((((cVar4 != '\0') &&
                 (cVar4 = FUN_0050b4d0(local_14,&local_24,&local_38), cVar4 != '\0')) &&
                (cVar4 = FUN_0050b4d0(param_8,&local_20,&local_40), cVar4 != '\0')) &&
               (iVar7 = param_13 + local_c + -1, local_c <= iVar7)) {
              local_58 = (iVar7 - local_c) + 1;
              local_48 = local_c;
              do {
                local_28 = local_40 * local_48 + local_20;
                local_34 = local_3c * local_4c + local_30;
                local_2c = local_38 * local_4c + local_24;
                iVar7 = 0;
                iVar13 = local_8 + local_10 + -1;
                if (local_8 <= iVar13) {
                  iVar13 = (iVar13 - local_8) + 1;
                  local_44 = local_8;
                  do {
                    pbVar1 = (byte *)(local_28 + local_44 * 4);
                    pbVar2 = (byte *)(local_34 + iVar7 * 4);
                    bVar6 = *(byte *)(local_2c + 2 + iVar7 * 4);
                    if (bVar6 == 0) {
                      *(undefined4 *)pbVar1 = *(undefined4 *)pbVar2;
                      pbVar1[3] = 0xff;
                    }
                    else if (bVar6 != 0xff) {
                      bVar5 = (byte)((0xff - (uint)bVar6) * param_5 >> 8);
                      bVar6 = FUN_0043da8c(0xff - (uint)bVar5,pbVar1[3]);
                      pbVar1[2] = (byte)((uint)pbVar1[2] * (uint)bVar6 +
                                         (uint)pbVar2[2] * (uint)bVar5 >> 8);
                      pbVar1[1] = (byte)((uint)pbVar1[1] * (uint)bVar6 +
                                         (uint)pbVar2[1] * (uint)bVar5 >> 8);
                      *pbVar1 = (byte)((uint)*pbVar1 * (uint)bVar6 + (uint)*pbVar2 * (uint)bVar5 >>
                                      8);
                      bVar6 = FUN_0043db50(pbVar1[3],
                                           0xff - (uint)*(byte *)(local_2c + 2 + iVar7 * 4));
                      pbVar1[3] = bVar6;
                    }
                    iVar7 = iVar7 + 1;
                    local_44 = local_44 + 1;
                    iVar13 = iVar13 + -1;
                  } while (iVar13 != 0);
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
            iVar7 = (**(code **)(*param_7 + 0x20))();
            if (((param_11 + param_6 < iVar7) &&
                (cVar4 = FUN_0050b4d0(param_7,&local_30,&local_3c), cVar4 != '\0')) &&
               (cVar4 = FUN_0050b4d0(param_8,&local_20,&local_40), cVar4 != '\0')) {
              local_34 = local_3c * param_11 + local_30;
              local_2c = (param_11 + param_6) * local_3c + local_30;
              uVar3 = *(uint *)(local_34 + param_12 * 4);
              bVar6 = *(byte *)(local_2c + 2 + param_12 * 4);
              local_50 = CONCAT13(bVar6,(int3)uVar3);
              if (bVar6 == 0) {
                uVar8 = FUN_005239a0(local_50);
                uVar14 = 0xff;
                FUN_00407b64(local_8,local_c,local_8 + local_10,auStack_5e + -0xe,param_13 + local_c
                            );
                FUN_005239c8(param_8,auStack_5e + -0xe,uVar8,uVar14);
              }
              else if ((bVar6 != 0xff) && (iVar7 = param_13 + local_c + -1, local_c <= iVar7)) {
                local_58 = (iVar7 - local_c) + 1;
                local_48 = local_c;
                do {
                  local_28 = local_40 * local_48 + local_20;
                  iVar7 = local_8 + local_10 + -1;
                  if (local_8 <= iVar7) {
                    iVar7 = (iVar7 - local_8) + 1;
                    local_44 = local_8;
                    do {
                      pbVar1 = (byte *)(local_28 + local_44 * 4);
                      bVar5 = (byte)((0xff - (uint)bVar6) * param_5 >> 8);
                      uVar9 = (uint)(byte)(-bVar5 - 1);
                      pbVar1[2] = (byte)(pbVar1[2] * uVar9 +
                                         ((uVar3 & 0xff0000) >> 0x10) * (uint)bVar5 >> 8);
                      pbVar1[1] = (byte)(pbVar1[1] * uVar9 + ((uVar3 & 0xff00) >> 8) * (uint)bVar5
                                        >> 8);
                      *pbVar1 = (byte)(*pbVar1 * uVar9 + (uVar3 & 0xff) * (uint)bVar5 >> 8);
                      bVar5 = FUN_0043db50(pbVar1[3],0xff - (uint)bVar6);
                      pbVar1[3] = bVar5;
                      local_44 = local_44 + 1;
                      iVar7 = iVar7 + -1;
                    } while (iVar7 != 0);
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

