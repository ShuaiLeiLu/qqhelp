// rea decompile_all
// name: FUN_0074ca24
// address: 0x74ca24
// body: available
// range: 0x74ca24-0x74ce1d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74ca52 (push 0x74ce1e followed by fs-segment stack chaining); handler 0x74ce1e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074ca24(undefined4 param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int unaff_EBX;
  int iVar7;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 local_ac;
  int *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined1 local_7c [8];
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int local_5c;
  int local_58;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined *puStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined *puStack_30;
  undefined4 *local_2c;
  int *local_28;
  int *local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  int iVar9;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar6 = 0x15;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_1c = (undefined1 *)0x74ca47;
  local_8 = param_1;
  FUN_00405e38(local_7c,PTR_DAT_006cc4e0);
  local_20 = &DAT_0074ce1e;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (int *)0x74ca69;
  local_1c = local_7c + 0x78;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BeikeExchangeYouji_0074ce34);
  uVar8 = cVar3 == '\0';
  if (!(bool)uVar8) {
    local_28 = (int *)0x74ca87;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCBuLingExchangeHome_0074ceac,
                 s_https___nc_qzone_qq_com_cgi_bin__0074ce64);
    local_74 = 0;
    local_70 = 0;
    local_6c = 0;
    local_68 = 0;
    local_28 = (int *)0x1;
    local_2c = &local_c;
    puStack_30 = (undefined *)0x74cab8;
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0x3c),local_7c);
    puStack_30 = (undefined *)0x74cac3;
    FUN_00405b74(&local_80,local_c);
    puStack_30 = (undefined *)0x74cace;
    FUN_005e5b04(local_80,local_7c + 100);
    puStack_30 = (undefined *)0x74cade;
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_ecode_0074cec8,&local_84);
    local_28 = (int *)0x74caeb;
    FUN_00405cb0(local_84,&DAT_0074ced8);
    if ((bool)uVar8) {
      local_28 = (int *)0x74cafe;
      local_20 = (undefined4 *)(**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_beike_0074cee0);
      local_28 = (int *)0x74cb0e;
      iVar6 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_list_0074cef0);
      iVar6 = *(int *)(iVar6 + 8);
      if (-1 < iVar6 + -1) {
        iVar7 = 0;
        do {
          local_28 = (int *)0x74cb2a;
          uVar4 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_list_0074cef0);
          local_28 = (int *)0x74cb34;
          FUN_005ecadc(uVar4,iVar7,&local_24);
          local_28 = (int *)0x74cb41;
          iVar5 = (**(code **)(*local_24 + 0x34))(local_24,u_itemtype_0074cf00);
          if ((extraout_EDX == 0) && (iVar5 == 3)) {
            local_28 = (int *)0x74cb60;
            iVar5 = (**(code **)(*local_24 + 0x34))(local_24,u_buylimit_0074cf18);
            if ((extraout_EDX_00 == 0) && (iVar5 == 0)) {
              local_28 = (int *)0x74cb7f;
              iVar5 = (**(code **)(*local_24 + 0x34))(local_24,u_itemid_0074cf30);
              if (iVar5 - 0x1eU < 3) {
                local_28 = (int *)0x74cb98;
                local_2c = (undefined4 *)(**(code **)(*local_24 + 0x34))(local_24,u_exnum_0074cf44);
                uVar8 = (int)local_20 >> 0x1f == extraout_EDX_01;
                if ((bool)uVar8) {
                  uVar8 = local_20 == local_2c;
                  if (local_2c <= local_20) {
LAB_0074cbb9:
                    local_28 = (int *)0x74cbcf;
                    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCBuLingExchange_0074cf9c,
                                 s_https___nc_qzone_qq_com_cgi_bin__0074cf58);
                    local_5c = iVar7 + 1;
                    local_58 = local_5c >> 0x1f;
                    local_28 = (int *)0x1;
                    local_2c = &local_c;
                    puStack_30 = (undefined *)0x74cbee;
                    FUN_006ebda4(local_8,CONCAT22((short)(local_5c >> 0x1f),0x3d),local_7c);
                    puStack_30 = (undefined *)0x74cbfc;
                    FUN_00405b74(&local_88,local_c);
                    puStack_30 = (undefined *)0x74cc0a;
                    FUN_005e5b04(local_88,&local_28);
                    puStack_30 = (undefined *)0x74cc1d;
                    (**(code **)(*local_28 + 0x4c))(local_28,u_ecode_0074cec8,&local_8c);
                    local_28 = (int *)0x74cc2d;
                    FUN_00405cb0(local_8c,&DAT_0074ced8);
                    piVar1 = local_28;
                    if ((bool)uVar8) {
                      iVar5 = *local_28;
                      local_28 = (int *)0x74cc40;
                      iVar5 = (**(code **)(iVar5 + 0x5c))(piVar1,&PTR_DAT_0074cfb4);
                      if (-1 < (int)*(undefined4 **)(iVar5 + 8) + -1) {
                        iVar9 = 0;
                        local_2c = *(undefined4 **)(iVar5 + 8);
                        do {
                          piVar1 = local_28;
                          iVar5 = *local_28;
                          local_28 = (int *)0x74cc64;
                          uVar4 = (**(code **)(iVar5 + 0x5c))(piVar1,&PTR_DAT_0074cfb4);
                          local_28 = (int *)0x74cc72;
                          FUN_005ecadc(uVar4,iVar9,&local_90);
                          local_28 = (int *)0x74cc82;
                          uVar4 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_0074cfc0);
                          local_28 = (int *)0x74cc8a;
                          FUN_0074c964(uVar4,local_7c + 0x6c);
                          local_28 = (int *)&DAT_0074cfd0;
                          puStack_30 = &DAT_0074cfe8;
                          uStack_34 = 0x74cca7;
                          local_2c = (undefined4 *)unaff_EBX;
                          FUN_0040565c(&local_a0,3);
                          uStack_34 = 0x74ccb8;
                          FUN_00405b74(&local_9c,local_a0);
                          uStack_34 = local_9c;
                          uStack_38 = 0x74cccb;
                          uVar4 = (**(code **)(*local_28 + 0x5c))(local_28,&PTR_DAT_0074cfb4);
                          uStack_38 = 0x74ccd9;
                          FUN_005ecadc(uVar4,iVar9,&local_a8);
                          uStack_38 = 0x74ccef;
                          (**(code **)(*local_a8 + 0x4c))(local_a8,&DAT_0074cff0,&local_a4);
                          uStack_38 = local_a4;
                          puStack_3c = &DAT_0074cffc;
                          uStack_40 = 0x74cd0d;
                          (**(code **)(*local_28 + 0x4c))(local_28,u_beike_0074cee0,&local_ac);
                          uStack_40 = local_ac;
                          uStack_44 = 0x74cd23;
                          FUN_00405c68(&local_98,4);
                          local_28 = (int *)0x74cd34;
                          FUN_00405564(&local_94,local_98);
                          local_28 = (int *)0x74cd49;
                          FUN_006d28f8(PTR_DAT_006cc754,local_94,0xff);
                          iVar9 = iVar9 + 1;
                          local_2c = (undefined4 *)((int)local_2c + -1);
                        } while (local_2c != (undefined4 *)0x0);
                      }
                    }
                  }
                }
                else if (extraout_EDX_01 <= (int)local_20 >> 0x1f) goto LAB_0074cbb9;
              }
            }
          }
          iVar7 = iVar7 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
    }
    local_28 = (int *)0x74cd65;
    FUN_00407300(local_7c + 100);
    local_28 = (int *)0x74cd6d;
    FUN_00407300(&local_1c);
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0074ce28;
  local_20 = (undefined4 *)0x74cd85;
  FUN_004059e8(&local_ac,local_24,puVar2);
  local_20 = (undefined4 *)0x74cd90;
  FUN_00407300(&local_a8);
  local_20 = (undefined4 *)0x74cd9b;
  FUN_004059e8(&local_a4);
  local_20 = (undefined4 *)0x74cda6;
  FUN_004052dc(&local_a0);
  local_20 = (undefined4 *)0x74cdb6;
  FUN_00405a00(&local_9c,2);
  local_20 = (undefined4 *)0x74cdc1;
  FUN_004052dc(&local_94);
  local_20 = (undefined4 *)0x74cdcc;
  FUN_00407300(&local_90);
  local_20 = (undefined4 *)0x74cddc;
  FUN_00405a00(&local_8c,4);
  local_20 = (undefined4 *)0x74cdea;
  FUN_00405f08(local_7c,PTR_DAT_006cc4e0);
  local_20 = (undefined4 *)0x74cdfd;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x74ce10;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x74ce1d;
  FUN_00405300(local_7c + 0x6c,2);
  return;
}

