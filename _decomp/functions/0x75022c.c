// rea decompile_all
// name: FUN_0075022c
// address: 0x75022c
// body: available
// range: 0x75022c-0x75057c inclusive
// range: 0x750587-0x750694 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75025b (push 0x750695 followed by fs-segment stack chaining); handler 0x750695 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75026d (push 0x75057d followed by fs-segment stack chaining); handler 0x75057d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075022c(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined *extraout_EDX;
  int unaff_EBX;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  int *local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  int *local_bc;
  int *local_b8;
  int *local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  int *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  int *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  int local_4c;
  undefined4 *local_48;
  undefined1 *puStack_44;
  int iStack_40;
  undefined *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_1c;
  int iVar7;
  undefined4 local_c;
  undefined4 uStack_8;
  
  iVar5 = 0x19;
  do {
    uStack_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x750250;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00750695;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uStack_8 = uStack_8 & 0xffffff;
  uVar6 = 1;
  puStack_2c = &LAB_0075057d;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x750286;
  puStack_28 = local_6c + 0x68;
  local_1c = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeRoomMoney_00750700,
               s_https___nc_qzone_qq_com_cgi_bin__007506b4);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  uStack_34 = 1;
  puStack_38 = &local_c;
  puStack_3c = (undefined *)0x7502bf;
  local_4c = param_2;
  local_48 = (undefined4 *)(param_2 >> 0x1f);
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0x42),local_6c);
  puStack_3c = (undefined *)0x7502ca;
  FUN_00405b74(&local_70,local_c);
  puStack_3c = (undefined *)0x7502d5;
  FUN_005e5b04(local_70,local_6c + 0x58);
  puStack_3c = (undefined *)0x7502e5;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_00750714,&local_74);
  puStack_3c = (undefined *)0x7502f2;
  FUN_00405cb0(local_74,&DAT_00750724);
  if ((bool)uVar6) {
    *(undefined1 *)(param_1 + 0x680) = 1;
    puStack_3c = (undefined *)0x750310;
    uVar4 = (**(code **)(**(int **)PTR_DAT_00786944 + 0x5c))
                      (*(int **)PTR_DAT_00786944,u_roomName_0075072c);
    puStack_3c = (undefined *)0x75031b;
    FUN_005ecadc(uVar4,param_2 + -1,&local_7c);
    puStack_3c = (undefined *)0x750329;
    (**(code **)(*local_7c + 0x8c))(local_7c,&local_78);
    puStack_3c = (undefined *)0x750334;
    FUN_00405564(local_6c + 0x5c,local_78);
    puStack_3c = &DAT_00750748;
    puStack_44 = &LAB_00750760;
    local_48 = (undefined4 *)0x750351;
    iStack_40 = unaff_EBX;
    FUN_0040565c(&local_88,3);
    local_48 = (undefined4 *)0x75035f;
    FUN_00405b74(&local_84,local_88);
    local_48 = &local_84;
    local_4c = 0x750370;
    FUN_0040d0a8(param_2,&local_98);
    local_4c = 0x750381;
    FUN_00405b74(&local_94,local_98);
    local_4c = 0x750398;
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))(*(int **)(param_1 + 0x698),local_94,&local_90)
    ;
    local_4c = 0x7503ae;
    (**(code **)(*local_90 + 0x4c))(local_90,u_giftnum_0075077c,&local_8c);
    puVar1 = local_48;
    local_48 = (undefined4 *)0x7503ba;
    FUN_00405ba0(puVar1,local_8c);
    local_48 = (undefined4 *)0x7503c5;
    FUN_00405564(&local_80,local_84);
    local_48 = (undefined4 *)0x7503d7;
    FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
    local_48 = (undefined4 *)0x0;
    local_4c = 0;
    uStack_50 = 0x7503e8;
    FUN_0040d0a8(param_2,&local_a4);
    uStack_50 = 0x7503f9;
    FUN_00405b74(&local_a0,local_a4);
    uStack_50 = 0x750410;
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))(*(int **)(param_1 + 0x698),local_a0,&local_9c)
    ;
    uStack_50 = 0x750420;
    (**(code **)(*local_9c + 0x38))(local_9c,u_vistorid_00750790);
    uStack_50 = 0;
    uStack_54 = 0;
    local_58 = 0x750431;
    FUN_0040d0a8(param_2,&local_b0);
    local_58 = 0x750442;
    FUN_00405b74(&local_ac,local_b0);
    local_58 = 0x750459;
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))(*(int **)(param_1 + 0x698),local_ac,&local_a8)
    ;
    local_58 = 0x750469;
    (**(code **)(*local_a8 + 0x38))(local_a8,u_roomstatus_007507a8);
    local_58 = 0x75047f;
    (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
              (*(int **)(param_1 + 0x698),u_room_007507c4,&local_b4);
    local_58 = 0x75048d;
    iVar5 = (**(code **)(*local_b4 + 0x90))();
    if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
      iVar7 = 0;
      local_1c = *(undefined1 **)(iVar5 + 8);
      do {
        puStack_3c = (undefined *)0x7504ba;
        (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                  (*(int **)(param_1 + 0x698),u_room_007507c4,&local_bc);
        puStack_3c = (undefined *)0x7504c8;
        uVar4 = (**(code **)(*local_bc + 0x90))();
        puStack_3c = (undefined *)0x7504d6;
        FUN_005ecadc(uVar4,iVar7,&local_b8);
        puStack_3c = (undefined *)0x7504e6;
        iStack_40 = (**(code **)(*local_b8 + 0x34))(local_b8,u_roomid_007507d4);
        if ((undefined *)(param_2 >> 0x1f) == extraout_EDX && param_2 == iStack_40) {
          puStack_3c = (undefined *)0x750505;
          FUN_0040d0a8(param_2,&local_c8);
          puStack_3c = (undefined *)0x750516;
          FUN_00405b74(&local_c4,local_c8);
          puStack_3c = (undefined *)0x75052d;
          (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                    (*(int **)(param_1 + 0x698),local_c4,&local_c0);
          puStack_3c = (undefined *)local_c0;
          iStack_40 = 0x75054a;
          (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                    (*(int **)(param_1 + 0x698),u_room_007507c4,&local_cc);
          iStack_40 = 0x750558;
          uVar4 = (**(code **)(*local_cc + 0x90))();
          puVar2 = puStack_3c;
          puStack_3c = (undefined *)0x750561;
          FUN_005ecb80(uVar4,iVar7,puVar2);
          break;
        }
        iVar7 = iVar7 + 1;
        local_1c = local_1c + -1;
        puStack_3c = extraout_EDX;
      } while (local_1c != (undefined1 *)0x0);
    }
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
  }
  iVar5 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x75058f;
  FUN_00407300(local_6c + 0x58,puStack_38,iVar5);
  puVar3 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0075069f;
  puStack_28 = (undefined1 *)0x7505a7;
  FUN_00407300(&local_cc,puStack_2c,puVar3);
  puStack_28 = (undefined1 *)0x7505b2;
  FUN_004052dc(&local_c8);
  puStack_28 = (undefined1 *)0x7505bd;
  FUN_004059e8(&local_c4);
  puStack_28 = (undefined1 *)0x7505d3;
  FUN_00405f54(&local_c0,PTR_DAT_005e53f8,4);
  puStack_28 = (undefined1 *)0x7505de;
  FUN_004052dc(&local_b0);
  puStack_28 = (undefined1 *)0x7505e9;
  FUN_004059e8(&local_ac);
  puStack_28 = (undefined1 *)0x7505f4;
  FUN_00407300(&local_a8);
  puStack_28 = (undefined1 *)0x7505ff;
  FUN_004052dc(&local_a4);
  puStack_28 = (undefined1 *)0x75060a;
  FUN_004059e8(&local_a0);
  puStack_28 = (undefined1 *)0x750615;
  FUN_00407300(&local_9c);
  puStack_28 = (undefined1 *)0x750620;
  FUN_004052dc(&local_98);
  puStack_28 = (undefined1 *)0x75062b;
  FUN_004059e8(&local_94);
  puStack_28 = (undefined1 *)0x750636;
  FUN_00407300(&local_90);
  puStack_28 = (undefined1 *)0x750641;
  FUN_004059e8(&local_8c);
  puStack_28 = (undefined1 *)0x75064c;
  FUN_004052dc(&local_88);
  puStack_28 = (undefined1 *)0x750654;
  FUN_004059e8(&local_84);
  puStack_28 = (undefined1 *)0x75065c;
  FUN_004052dc(&local_80);
  puStack_28 = (undefined1 *)0x750664;
  FUN_00407300(&local_7c);
  puStack_28 = (undefined1 *)0x750671;
  FUN_00405a00(&local_78,3);
  puStack_28 = (undefined1 *)0x75067f;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x750687;
  FUN_00407300(local_6c + 0x58);
  puStack_28 = (undefined1 *)0x750694;
  FUN_00405300(local_6c + 0x5c,2);
  return;
}

