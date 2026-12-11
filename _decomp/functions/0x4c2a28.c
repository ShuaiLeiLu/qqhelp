// rea decompile_all
// name: FUN_004c2a28
// address: 0x4c2a28
// body: available
// range: 0x4c2a28-0x4c3029 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c2a28(int param_1,int param_2,int param_3,char param_4,int *param_5,HRGN param_6,
                 int *param_7,int param_8,int param_9,int param_10,int param_11,int param_12)

{
  byte *pbVar1;
  byte *pbVar2;
  uint uVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  byte *local_50;
  int local_4c;
  uint local_48;
  HRGN local_44;
  int local_40;
  int local_3c;
  uint local_38;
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
  int local_8;
  
  if (((((-1 < param_1) && (-1 < param_3)) && (-1 < param_2)) &&
      ((-1 < param_12 &&
       (local_10 = param_3, local_c = param_2, local_8 = param_1,
       iVar5 = (**(code **)(*param_7 + 0x20))(), 1 < iVar5)))) &&
     ((iVar5 = (**(code **)(*param_7 + 0x2c))(), 1 < iVar5 && (param_5[10] != 0)))) {
    if (*param_5 == 0) {
      piVar8 = *(int **)(param_5[10] + 0x7a80);
    }
    else {
      piVar8 = (int *)*param_5;
    }
    cVar4 = FUN_0050b4d0(piVar8,&local_20,&local_28);
    if ((cVar4 != '\0') && (cVar4 = FUN_0050b4d0(param_7,&local_14,&local_2c), cVar4 != '\0')) {
      if (*(short *)((int)param_5 + 0x1e) == 1) {
        local_38 = FUN_0055aa68(param_5 + 3,0);
        local_40 = (**(code **)(*piVar8 + 0x20))();
        local_40 = local_40 + -1;
        local_3c = (int)local_38 >> 1;
        if (local_3c < 0) {
          local_3c = local_3c + (uint)((local_38 & 1) != 0);
        }
        iVar5 = (**(code **)(*param_7 + 0x20))();
        uVar6 = FUN_0043da8c(param_12 - local_c,iVar5 - local_c);
        uVar6 = FUN_0043da8c(uVar6,local_40 - param_10);
        iVar5 = FUN_0043da8c(param_8 - param_10,uVar6);
        local_34 = FUN_0043da8c(local_10 - local_8,param_9 - param_11);
        FUN_0042742c(0xffffffff,0,0,&local_60,0);
        if (param_4 == '\0') {
          if (-1 < iVar5) {
            local_4c = iVar5 + 1;
            local_30 = 0;
            do {
              if (-1 < local_34) {
                iVar7 = local_34 + 1;
                iVar5 = 0;
                do {
                  uVar3 = *(uint *)((param_10 + local_3c + local_30) * local_28 + local_20 +
                                   (param_11 + iVar5) * 4);
                  pbVar1 = (byte *)((local_c + local_30) * local_2c + local_14 +
                                   (local_8 + iVar5) * 4);
                  pbVar2 = (byte *)((param_10 + local_30) * local_28 + local_20 +
                                   (param_11 + iVar5) * 4);
                  pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)pbVar2[2]) * (uVar3 >> 0x10 & 0xff) +
                                     (uint)pbVar2[2] * 0x100 >> 8);
                  pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)pbVar2[1]) * (uVar3 >> 8 & 0xff) +
                                     (uint)pbVar2[1] * 0x100 >> 8);
                  *pbVar1 = (byte)(((uint)*pbVar1 - (uint)*pbVar2) * (uVar3 & 0xff) +
                                   (uint)*pbVar2 * 0x100 >> 8);
                  iVar5 = iVar5 + 1;
                  iVar7 = iVar7 + -1;
                } while (iVar7 != 0);
              }
              local_30 = local_30 + 1;
              local_4c = local_4c + -1;
            } while (local_4c != 0);
          }
        }
        else if (-1 < iVar5) {
          local_4c = iVar5 + 1;
          local_30 = 0;
          do {
            local_24 = (param_10 + local_30) * local_28 + local_20;
            local_18 = (local_c + local_30) * local_2c + local_14;
            local_1c = (param_10 + local_3c + local_30) * local_28 + local_20;
            if (-1 < local_34) {
              iVar7 = local_34 + 1;
              iVar5 = 0;
              do {
                pbVar1 = (byte *)(local_24 + (param_11 + iVar5) * 4);
                if (*(int *)pbVar1 == 0xff00ff) {
                  if (param_6 != (HRGN)0x0) {
                    if (local_60 == -1) {
                      local_60 = local_8 + iVar5;
                      local_58 = local_60 + 1;
                      local_5c = local_c + local_30;
                      local_54 = local_5c + 1;
                    }
                    else {
                      local_58 = local_58 + 1;
                    }
                  }
                }
                else {
                  if ((local_60 != -1) && (param_6 != (HRGN)0x0)) {
                    local_44 = CreateRectRgn(local_60,local_5c,local_58,local_54);
                    CombineRgn(param_6,param_6,local_44,3);
                    DeleteObject(local_44);
                    local_60 = -1;
                  }
                  local_50 = (byte *)(local_18 + (local_8 + iVar5) * 4);
                  local_48 = *(uint *)(local_1c + (param_11 + iVar5) * 4);
                  local_50[2] = (byte)(((uint)local_50[2] - (uint)pbVar1[2]) *
                                       (local_48 >> 0x10 & 0xff) + (uint)pbVar1[2] * 0x100 >> 8);
                  local_50[1] = (byte)(((uint)local_50[1] - (uint)pbVar1[1]) *
                                       (local_48 >> 8 & 0xff) + (uint)pbVar1[1] * 0x100 >> 8);
                  *local_50 = (byte)(((uint)*local_50 - (uint)*pbVar1) * (local_48 & 0xff) +
                                     (uint)*pbVar1 * 0x100 >> 8);
                }
                iVar5 = iVar5 + 1;
                iVar7 = iVar7 + -1;
              } while (iVar7 != 0);
            }
            if ((local_60 != -1) && (param_6 != (HRGN)0x0)) {
              local_44 = CreateRectRgn(local_60,local_5c,local_58,local_54);
              CombineRgn(param_6,param_6,local_44,4);
              DeleteObject(local_44);
              local_60 = -1;
            }
            local_30 = local_30 + 1;
            local_4c = local_4c + -1;
          } while (local_4c != 0);
        }
      }
      else {
        iVar5 = (**(code **)(*param_7 + 0x20))();
        uVar6 = FUN_0043da8c(param_12 - local_c,iVar5 - local_c);
        iVar5 = FUN_0043da8c(param_8 - param_10,uVar6);
        local_34 = FUN_0043da8c(local_10 - local_8,param_9 - param_11);
        FUN_0042742c(0xffffffff,0,0,&local_60,0);
        if (param_4 == '\0') {
          if (-1 < iVar5) {
            local_4c = iVar5 + 1;
            local_30 = 0;
            do {
              if (-1 < local_34) {
                iVar7 = local_34 + 1;
                iVar5 = 0;
                do {
                  *(undefined4 *)
                   ((local_c + local_30) * local_2c + local_14 + (local_8 + iVar5) * 4) =
                       *(undefined4 *)
                        ((param_10 + local_30) * local_28 + local_20 + (param_11 + iVar5) * 4);
                  iVar5 = iVar5 + 1;
                  iVar7 = iVar7 + -1;
                } while (iVar7 != 0);
              }
              local_30 = local_30 + 1;
              local_4c = local_4c + -1;
            } while (local_4c != 0);
          }
        }
        else if (-1 < iVar5) {
          local_4c = iVar5 + 1;
          local_30 = 0;
          do {
            local_24 = (param_10 + local_30) * local_28 + local_20;
            local_18 = (local_c + local_30) * local_2c + local_14;
            if (-1 < local_34) {
              iVar7 = local_34 + 1;
              iVar5 = 0;
              do {
                piVar8 = (int *)(local_24 + (param_11 + iVar5) * 4);
                if (*piVar8 == *(int *)PTR_DAT_00787244) {
                  if (param_6 != (HRGN)0x0) {
                    if (local_60 == -1) {
                      local_60 = local_8 + iVar5;
                      local_58 = local_60 + 1;
                      local_5c = local_c + local_30;
                      local_54 = local_5c + 1;
                    }
                    else {
                      local_58 = local_58 + 1;
                    }
                  }
                }
                else {
                  if ((local_60 != -1) && (param_6 != (HRGN)0x0)) {
                    local_44 = CreateRectRgn(local_60,local_5c,local_58,local_54);
                    CombineRgn(param_6,param_6,local_44,3);
                    DeleteObject(local_44);
                    local_60 = -1;
                  }
                  *(int *)(local_18 + (local_8 + iVar5) * 4) = *piVar8;
                }
                iVar5 = iVar5 + 1;
                iVar7 = iVar7 + -1;
              } while (iVar7 != 0);
            }
            if ((local_60 != -1) && (param_6 != (HRGN)0x0)) {
              local_44 = CreateRectRgn(local_60,local_5c,local_58,local_54);
              CombineRgn(param_6,param_6,local_44,4);
              DeleteObject(local_44);
              local_60 = -1;
            }
            local_30 = local_30 + 1;
            local_4c = local_4c + -1;
          } while (local_4c != 0);
        }
      }
    }
  }
  return;
}

