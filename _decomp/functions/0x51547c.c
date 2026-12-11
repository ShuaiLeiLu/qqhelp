// rea decompile_all
// name: FUN_0051547c
// address: 0x51547c
// body: available
// range: 0x51547c-0x51584a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051547c(int *param_1,int *param_2,int param_3,char param_4,int *param_5,int param_6,
                 int *param_7,int param_8)

{
  int *piVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int *local_54;
  int *local_50;
  int local_4c;
  undefined4 local_48;
  undefined4 local_44;
  int local_40;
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
  int local_8;
  
  local_70 = *param_7;
  local_6c = param_7[1];
  local_68 = param_7[2];
  local_64 = param_7[3];
  if (local_6c < 0) {
    local_6c = 0;
  }
  local_8 = param_3;
  iVar4 = (**(code **)(*param_2 + 0x20))();
  if (iVar4 + -1 < local_64) {
    local_64 = (**(code **)(*param_2 + 0x20))();
    local_64 = local_64 + -1;
  }
  if (local_70 < 0) {
    local_70 = 0;
  }
  iVar4 = (**(code **)(*param_2 + 0x2c))();
  if (iVar4 + -1 < local_68) {
    local_68 = (**(code **)(*param_2 + 0x2c))();
    local_68 = local_68 + -1;
  }
  local_2c = FUN_0055aa68(&local_70,0);
  local_30 = FUN_0055aa54(&local_70,0);
  local_3c = (**(code **)(*param_1 + 0x20))();
  local_3c = local_3c + -1;
  local_40 = (**(code **)(*param_1 + 0x2c))();
  local_40 = local_40 + -1;
  uVar5 = FUN_0043b8dc(param_1);
  local_44 = FUN_00436e38(uVar5,0,0);
  cVar3 = FUN_0050b4d0(param_2,&local_c,&local_1c);
  if ((cVar3 != '\0') && (cVar3 = FUN_0050b4d0(param_1,&local_14,&local_20), cVar3 != '\0')) {
    if ((param_4 == '\0') || (((char)param_5[8] == '\0' || (*param_5 == 0)))) {
      local_28 = local_6c;
      if ((char)param_5[8] == '\0') {
        local_48 = CONCAT13(local_44._3_1_,
                            CONCAT21(CONCAT11((char)param_5[3],*(undefined1 *)((int)param_5 + 0xd)),
                                     *(undefined1 *)((int)param_5 + 0xe)));
        if (-1 < local_2c) {
          local_4c = local_2c + 1;
          do {
            if ((param_8 <= local_3c) && (-1 < param_8)) {
              local_24 = local_70;
              if (-1 < local_30) {
                iVar7 = local_30 + 1;
                iVar4 = local_8;
                do {
                  if ((iVar4 <= local_40) && (-1 < iVar4)) {
                    piVar1 = (int *)(local_1c * local_28 + local_c + local_24 * 4);
                    piVar2 = (int *)(local_20 * param_8 + local_14 + iVar4 * 4);
                    if (*piVar1 == param_6) {
                      *piVar2 = local_48;
                    }
                    else {
                      *piVar2 = *piVar1;
                    }
                  }
                  iVar4 = iVar4 + 1;
                  local_24 = local_24 + 1;
                  iVar7 = iVar7 + -1;
                } while (iVar7 != 0);
              }
            }
            param_8 = param_8 + 1;
            local_28 = local_28 + 1;
            local_4c = local_4c + -1;
          } while (local_4c != 0);
        }
      }
      else if (-1 < local_2c) {
        local_4c = local_2c + 1;
        do {
          if ((param_8 <= local_3c) && (-1 < param_8)) {
            local_24 = local_70;
            if (-1 < local_30) {
              iVar7 = local_30 + 1;
              iVar4 = local_8;
              do {
                if ((iVar4 <= local_40) && (-1 < iVar4)) {
                  piVar1 = (int *)(local_1c * local_28 + local_c + local_24 * 4);
                  if (*piVar1 != param_6) {
                    *(int *)(local_20 * param_8 + local_14 + iVar4 * 4) = *piVar1;
                  }
                }
                iVar4 = iVar4 + 1;
                local_24 = local_24 + 1;
                iVar7 = iVar7 + -1;
              } while (iVar7 != 0);
            }
          }
          param_8 = param_8 + 1;
          local_28 = local_28 + 1;
          local_4c = local_4c + -1;
        } while (local_4c != 0);
      }
    }
    else {
      local_34 = (**(code **)(*(int *)*param_5 + 0x20))();
      local_38 = (**(code **)(*(int *)*param_5 + 0x2c))();
      local_28 = local_6c;
      if (param_1 == (int *)*param_5) {
        if (-1 < local_2c) {
          local_4c = local_2c + 1;
          do {
            if ((param_8 <= local_3c) && (-1 < param_8)) {
              local_24 = local_70;
              if (-1 < local_30) {
                iVar7 = local_30 + 1;
                iVar4 = local_8;
                do {
                  if ((iVar4 <= local_40) && (-1 < iVar4)) {
                    piVar1 = (int *)(local_1c * local_28 + local_c + local_24 * 4);
                    piVar2 = (int *)(local_20 * param_8 + local_14 + iVar4 * 4);
                    if (*piVar1 != param_6) {
                      *piVar2 = *piVar1;
                      *(undefined1 *)((int)piVar2 + 3) = 0xff;
                    }
                  }
                  iVar4 = iVar4 + 1;
                  local_24 = local_24 + 1;
                  iVar7 = iVar7 + -1;
                } while (iVar7 != 0);
              }
            }
            param_8 = param_8 + 1;
            local_28 = local_28 + 1;
            local_4c = local_4c + -1;
          } while (local_4c != 0);
        }
      }
      else if (-1 < local_2c) {
        local_4c = local_2c + 1;
        do {
          if ((param_8 <= local_3c) && (-1 < param_8)) {
            local_10 = local_1c * local_28 + local_c;
            local_18 = local_20 * param_8 + local_14;
            local_24 = local_70;
            if (-1 < local_30) {
              iVar7 = local_30 + 1;
              iVar4 = local_8;
              do {
                if ((local_40 < iVar4) || (iVar4 < 0)) {
LAB_0051566f:
                  iVar4 = iVar4 + 1;
                  local_24 = local_24 + 1;
                }
                else {
                  local_50 = (int *)(local_10 + local_24 * 4);
                  local_54 = (int *)(local_18 + iVar4 * 4);
                  if (*local_50 != param_6) {
                    *local_54 = *local_50;
                    goto LAB_0051566f;
                  }
                  if (param_5[2] + param_8 < local_34) {
                    if ((local_38 <= param_5[1] + iVar4) || (param_5[2] + param_8 < 0)) break;
                    if (-1 < param_5[1] + iVar4) {
                      iVar6 = FUN_00522d20(*param_5,param_5[1] + iVar4,param_5[2] + param_8);
                      *local_54 = iVar6;
                      goto LAB_0051566f;
                    }
                  }
                }
                iVar7 = iVar7 + -1;
              } while (iVar7 != 0);
            }
          }
          param_8 = param_8 + 1;
          local_28 = local_28 + 1;
          local_4c = local_4c + -1;
        } while (local_4c != 0);
      }
    }
  }
  return;
}

