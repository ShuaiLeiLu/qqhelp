// rea decompile_all
// name: FUN_007548a0
// address: 0x7548a0
// body: available
// range: 0x7548a0-0x754cd8 inclusive
// range: 0x754ce0-0x754ded inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7548bf (push 0x754dee followed by fs-segment stack chaining); handler 0x754dee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7548d5 (push 0x754cd9 followed by fs-segment stack chaining); handler 0x754cd9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007548a0(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int extraout_EDX;
  int iVar7;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int *in_FS_OFFSET;
  undefined4 local_9c;
  undefined4 local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int *local_70;
  int *local_6c;
  undefined4 local_68;
  undefined4 local_64;
  int *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int *local_54;
  undefined4 local_50;
  undefined4 local_4c;
  int *local_48;
  undefined4 local_44;
  undefined4 local_40;
  int *local_3c;
  uint local_38;
  int local_34;
  int local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  int *local_1c;
  int local_c;
  int iStack_8;
  
  local_1c = (int *)((int)register0x00000010 + -4);
  iVar6 = 0x13;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = &DAT_00754dee;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = (int *)0x7548c7;
  iVar6 = FUN_006ebd64();
  local_2c = (int *)&LAB_00754cd9;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  if (*(char *)(iVar6 + 8) == '\0') {
    local_34 = 0x7548ea;
    local_28 = (int *)((int)register0x00000010 + -4);
    FUN_00404cfc();
LAB_00754ce0:
    piVar1 = local_1c;
    *in_FS_OFFSET = (int)local_24;
    local_1c = (int *)&LAB_00754df8;
    local_20 = (int *)0x754cf8;
    FUN_004052dc(&local_9c,local_24,piVar1);
    local_20 = (int *)0x754d03;
    FUN_004059e8(&local_98);
    local_20 = (int *)0x754d0e;
    FUN_00407300(&local_94);
    local_20 = (int *)0x754d19;
    FUN_004052dc(&local_90);
    local_20 = (int *)0x754d24;
    FUN_004059e8(&local_8c);
    local_20 = (int *)0x754d2f;
    FUN_00407300(&local_88);
    local_20 = (int *)0x754d37;
    FUN_004052dc(&local_84);
    local_20 = (int *)0x754d3f;
    FUN_004059e8(&local_80);
    local_20 = (int *)0x754d47;
    FUN_00407300(&local_7c);
    local_20 = (int *)0x754d4f;
    FUN_004052dc(&local_78);
    local_20 = (int *)0x754d57;
    FUN_004059e8(&local_74);
    local_20 = (int *)0x754d6a;
    FUN_00405f54(&local_70,PTR_DAT_005e53f8,2);
    local_20 = (int *)0x754d72;
    FUN_004052dc(&local_68);
    local_20 = (int *)0x754d7a;
    FUN_004059e8(&local_64);
    local_20 = (int *)0x754d82;
    FUN_00407300(&local_60);
    local_20 = (int *)0x754d8a;
    FUN_004052dc(&local_5c);
    local_20 = (int *)0x754d92;
    FUN_004059e8(&local_58);
    local_20 = (int *)0x754d9a;
    FUN_00407300(&local_54);
    local_20 = (int *)0x754da2;
    FUN_004052dc(&local_50);
    local_20 = (int *)0x754daa;
    FUN_004059e8(&local_4c);
    local_20 = (int *)0x754db2;
    FUN_00407300(&local_48);
    local_20 = (int *)0x754dba;
    FUN_004052dc(&local_44);
    local_20 = (int *)0x754dc2;
    FUN_004059e8(&local_40);
    local_20 = (int *)0x754dca;
    FUN_00407300(&local_3c);
    local_20 = (int *)0x754dd2;
    FUN_004052dc(&local_38);
    local_20 = (int *)0x754dda;
    FUN_004059e8(&local_34);
    local_20 = (int *)0x754ded;
    FUN_00405f54(&local_30,PTR_DAT_005e53f8,6);
    return;
  }
  if (*(char *)(iVar6 + 9) == '\0') {
    local_34 = 0x754b2a;
    local_28 = (int *)((int)register0x00000010 + -4);
    iVar2 = (**(code **)(**(int **)(param_1 + 0x69c) + 0x5c))
                      (*(int **)(param_1 + 0x69c),&DAT_00754e94);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      local_c = 0;
      do {
        local_34 = 0x754b51;
        uVar3 = (**(code **)(**(int **)(param_1 + 0x69c) + 0x5c))
                          (*(int **)(param_1 + 0x69c),&DAT_00754e94);
        local_34 = 0x754b5c;
        FUN_005ecadc(uVar3,local_c,&local_6c);
        local_34 = 0x754b69;
        uVar3 = (**(code **)(*local_6c + 0x34))(local_6c,u_npc_id_00754ea0);
        local_34 = 0x754b75;
        FUN_0040d0a8(uVar3,&local_78);
        local_34 = 0x754b80;
        FUN_00405b74(&local_74,local_78);
        local_34 = 0x754b91;
        (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                  (*(int **)(param_1 + 0x69c),local_74,&local_70);
        local_34 = 0x754b9e;
        local_38 = (**(code **)(*local_70 + 0x34))(local_70,u_npc_power_00754e4c);
        iVar4 = (int)*(uint *)(param_1 + 0x6a0) >> 0x1f;
        if (iVar4 == extraout_EDX_02) {
          if (*(uint *)(param_1 + 0x6a0) <= local_38) goto LAB_00754c02;
LAB_00754bba:
          local_34 = 0x754bc4;
          FUN_0040d0a8(uVar3,&local_84);
          local_34 = 0x754bcf;
          FUN_00405b74(&local_80,local_84);
          local_34 = 0x754be0;
          (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                    (*(int **)(param_1 + 0x69c),local_80,&local_7c);
          local_34 = 0x754bed;
          uVar5 = (**(code **)(*local_7c + 0x34))(local_7c,u_favor_lv_00754e64);
          if (extraout_EDX_03 == 0) {
            if (uVar5 < 100) goto LAB_00754c02;
          }
          else if (extraout_EDX_03 < 0) goto LAB_00754c02;
        }
        else {
          if (extraout_EDX_02 < iVar4) goto LAB_00754bba;
LAB_00754c02:
          local_34 = 0x754c0f;
          FUN_0040d0a8(uVar3,&local_90);
          local_34 = 0x754c20;
          FUN_00405b74(&local_8c,local_90);
          local_34 = 0x754c37;
          (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                    (*(int **)(param_1 + 0x69c),local_8c,&local_88);
          local_34 = 0x754c47;
          uVar5 = (**(code **)(*local_88 + 0x34))(local_88,&PTR_DAT_00754e7c);
          local_34 = 0x754c57;
          FUN_0040d0a8(uVar3,&local_9c);
          local_34 = 0x754c68;
          FUN_00405b74(&local_98,local_9c);
          local_34 = 0x754c7f;
          (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                    (*(int **)(param_1 + 0x69c),local_98,&local_94);
          local_34 = 0x754c8f;
          local_38 = (**(code **)(*local_94 + 0x34))(local_94,u_npc_power_00754e4c);
          local_34 = extraout_EDX_04;
          if ((int)uVar5 >> 0x1f == extraout_EDX_04) {
            if (uVar5 < local_38) {
LAB_00754ca8:
              local_34 = 0x754cb1;
              FUN_00404cfc(extraout_EDX_04,local_38);
              goto LAB_00754ce0;
            }
          }
          else if ((int)uVar5 >> 0x1f < extraout_EDX_04) goto LAB_00754ca8;
        }
        local_c = local_c + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  else {
    local_34 = 0x75490f;
    local_28 = (int *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
              (*(int **)(param_1 + 0x698),u_room_00754e08,&local_1c);
    local_34 = 0x75491a;
    iVar2 = (**(code **)(*local_1c + 0x90))();
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      local_c = 0;
      do {
        local_34 = 0x754944;
        (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                  (*(int **)(param_1 + 0x698),u_room_00754e08,&local_24);
        local_34 = 0x75494f;
        uVar3 = (**(code **)(*local_24 + 0x90))();
        local_34 = 0x75495a;
        FUN_005ecadc(uVar3,local_c,&local_20);
        local_34 = 0x754967;
        iVar4 = (**(code **)(*local_20 + 0x34))(local_20,u_roomstatus_00754e18);
        if (iVar4 == 1) {
          local_34 = 0x754981;
          (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                    (*(int **)(param_1 + 0x698),u_room_00754e08,&local_2c);
          local_34 = 0x75498c;
          uVar3 = (**(code **)(*local_2c + 0x90))();
          local_34 = 0x754997;
          FUN_005ecadc(uVar3,local_c,&local_28);
          local_34 = 0x7549a4;
          iVar4 = (**(code **)(*local_28 + 0x34))(local_28,u_vistorid_00754e34);
          if (0 < iVar4) {
            local_34 = 0x7549b8;
            FUN_0040d0a8(iVar4,&local_38);
            local_34 = 0x7549c3;
            FUN_00405b74(&local_34,local_38);
            iVar7 = local_34;
            local_34 = 0x7549d4;
            (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                      (*(int **)(param_1 + 0x69c),iVar7,&local_30);
            if (local_30 != 0) {
              local_34 = 0x7549e8;
              FUN_0040d0a8(iVar4,&local_44);
              local_34 = 0x7549f3;
              FUN_00405b74(&local_40,local_44);
              local_34 = 0x754a04;
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_40,&local_3c);
              local_34 = 0x754a11;
              local_38 = (**(code **)(*local_3c + 0x34))(local_3c,u_npc_power_00754e4c);
              iVar7 = (int)*(uint *)(param_1 + 0x6a0) >> 0x1f;
              if (iVar7 == extraout_EDX) {
                if (local_38 < *(uint *)(param_1 + 0x6a0)) {
LAB_00754a2d:
                  local_34 = 0x754a37;
                  FUN_0040d0a8(iVar4,&local_50);
                  local_34 = 0x754a42;
                  FUN_00405b74(&local_4c,local_50);
                  local_34 = 0x754a53;
                  (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                            (*(int **)(param_1 + 0x69c),local_4c,&local_48);
                  local_34 = 0x754a60;
                  uVar5 = (**(code **)(*local_48 + 0x34))(local_48,u_favor_lv_00754e64);
                  if (extraout_EDX_00 == 0) {
                    if (uVar5 < 100) goto LAB_00754a75;
                  }
                  else if (extraout_EDX_00 < 0) goto LAB_00754a75;
                  goto LAB_00754b05;
                }
              }
              else if (extraout_EDX < iVar7) goto LAB_00754a2d;
LAB_00754a75:
              local_34 = 0x754a7f;
              FUN_0040d0a8(iVar4,&local_5c);
              local_34 = 0x754a8a;
              FUN_00405b74(&local_58,local_5c);
              local_34 = 0x754a9b;
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_58,&local_54);
              local_34 = 0x754aa8;
              uVar5 = (**(code **)(*local_54 + 0x34))(local_54,&PTR_DAT_00754e7c);
              local_34 = 0x754ab5;
              FUN_0040d0a8(iVar4,&local_68);
              local_34 = 0x754ac0;
              FUN_00405b74(&local_64,local_68);
              local_34 = 0x754ad1;
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_64,&local_60);
              local_34 = 0x754ade;
              local_38 = (**(code **)(*local_60 + 0x34))(local_60,u_npc_power_00754e4c);
              local_34 = extraout_EDX_01;
              if ((int)uVar5 >> 0x1f == extraout_EDX_01) {
                if (uVar5 < local_38) {
LAB_00754af7:
                  local_34 = 0x754b00;
                  FUN_00404cfc(extraout_EDX_01,local_38);
                  goto LAB_00754ce0;
                }
              }
              else if ((int)uVar5 >> 0x1f < extraout_EDX_01) goto LAB_00754af7;
            }
          }
        }
LAB_00754b05:
        local_c = local_c + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  piVar1 = local_28;
  *in_FS_OFFSET = local_30;
  local_28 = (int *)0x754ce0;
  local_2c = (int *)0x754cd8;
  FUN_004043ac(iVar6,local_30,piVar1);
  return;
}

