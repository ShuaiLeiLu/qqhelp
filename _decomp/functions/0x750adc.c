// rea decompile_all
// name: FUN_00750adc
// address: 0x750adc
// body: available
// range: 0x750adc-0x750cfa inclusive
// range: 0x750d05-0x750d89 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x750b0a (push 0x750d8a followed by fs-segment stack chaining); handler 0x750d8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x750b1c (push 0x750cfb followed by fs-segment stack chaining); handler 0x750cfb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00750adc(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_EDX;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  undefined4 local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_4c;
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined4 *puStack_3c;
  undefined *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  local_10 = (undefined4 *)0x12;
  do {
    uStack_8 = 0;
    local_10 = (undefined4 *)((int)local_10 + -1);
  } while (local_10 != (undefined4 *)0x0);
  puStack_20 = (undefined1 *)0x750aff;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00750d8a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  uStack_8 = uStack_8 & 0xffffff;
  puStack_30 = &LAB_00750cfb;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined *)0x750b35;
  puStack_2c = local_6c + 0x68;
  puStack_20 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeTalk_00750de8,
               s_https___nc_qzone_qq_com_cgi_bin__00750da4);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  puStack_38 = (undefined *)0x750b64;
  (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
            (*(int **)(param_1 + 0x698),u_room_00750df8,&local_70);
  puStack_38 = (undefined *)0x750b6f;
  iVar2 = (**(code **)(*local_70 + 0x90))();
  iVar2 = *(int *)(iVar2 + 8);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      puStack_38 = (undefined *)0x750b94;
      (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                (*(int **)(param_1 + 0x698),u_room_00750df8,&local_78);
      puStack_38 = (undefined *)0x750b9f;
      uVar3 = (**(code **)(*local_78 + 0x90))();
      puStack_38 = (undefined *)0x750ba9;
      FUN_005ecadc(uVar3,iVar5,&local_74);
      puStack_38 = (undefined *)0x750bb6;
      iVar4 = (**(code **)(*local_74 + 0x34))(local_74,u_roomstatus_00750e08);
      if ((extraout_EDX == 0) && (uVar6 = iVar4 == 1, (bool)uVar6)) {
        puStack_38 = (undefined *)0x750bdb;
        (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                  (*(int **)(param_1 + 0x698),u_room_00750df8,&local_84);
        puStack_38 = (undefined *)0x750be6;
        uVar3 = (**(code **)(*local_84 + 0x90))();
        puStack_38 = (undefined *)0x750bf0;
        FUN_005ecadc(uVar3,iVar5,&local_80);
        puStack_38 = (undefined *)0x750c00;
        (**(code **)(*local_80 + 0x4c))(local_80,u_vistorname_00750e24,&local_7c);
        puStack_38 = (undefined *)0x750c0b;
        FUN_00405564(&local_10,local_7c);
        puStack_38 = (undefined *)0x750c21;
        (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                  (*(int **)(param_1 + 0x698),u_room_00750df8,&local_8c);
        puStack_38 = (undefined *)0x750c2f;
        uVar3 = (**(code **)(*local_8c + 0x90))();
        puStack_38 = (undefined *)0x750c3c;
        FUN_005ecadc(uVar3,iVar5,&local_88);
        puStack_38 = (undefined *)0x750c4c;
        local_4c = (**(code **)(*local_88 + 0x34))(local_88,u_vistorid_00750e40);
        puStack_38 = (undefined *)0x1;
        puStack_3c = &local_c;
        puStack_40 = (undefined *)0x750c66;
        FUN_006ebda4(param_1,CONCAT22(extraout_var,0x44),local_6c);
        puStack_40 = (undefined *)0x750c74;
        FUN_00405b74(&local_90,local_c);
        puStack_40 = (undefined *)0x750c82;
        FUN_005e5b04(local_90,local_6c + 0x58);
        puStack_40 = (undefined *)0x750c95;
        (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00750e58,&local_94);
        puStack_38 = (undefined *)0x750ca5;
        FUN_00405cb0(local_94,&DAT_00750e68);
        if ((bool)uVar6) {
          uStack_8 = CONCAT13(1,(undefined3)uStack_8);
          puStack_38 = &DAT_00750e74;
          puStack_3c = local_10;
          puStack_40 = &DAT_00750e8c;
          uStack_44 = 0x750cc8;
          FUN_0040565c(&local_98,3);
          puStack_38 = (undefined *)0x750cdd;
          FUN_006d28f8(PTR_DAT_006cc754,local_98,0xff);
          *in_FS_OFFSET = uStack_34;
          goto LAB_00750d0d;
        }
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x750d0d;
  FUN_00407300(local_6c + 0x58,uStack_34,puVar1);
LAB_00750d0d:
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00750d91;
  puStack_24 = (undefined1 *)0x750d25;
  FUN_004052dc(&local_98,uStack_28,puVar1);
  puStack_24 = (undefined1 *)0x750d35;
  FUN_00405a00(&local_94,2);
  puStack_24 = (undefined1 *)0x750d4b;
  FUN_00405f54(&local_8c,PTR_DAT_005e53f8,4);
  puStack_24 = (undefined1 *)0x750d53;
  FUN_004059e8(&local_7c);
  puStack_24 = (undefined1 *)0x750d66;
  FUN_00405f54(&local_78,PTR_DAT_005e53f8,3);
  puStack_24 = (undefined1 *)0x750d74;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = (undefined1 *)0x750d7c;
  FUN_00407300(local_6c + 0x58);
  puStack_24 = (undefined1 *)0x750d89;
  FUN_00405300(&local_10,2);
  return;
}

