// rea decompile_all
// name: FUN_0070b704
// address: 0x70b704
// body: available
// range: 0x70b704-0x70b8d1 inclusive
// range: 0x70b8dc-0x70b92c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70b742 (push 0x70b92d followed by fs-segment stack chaining); handler 0x70b92d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70b750 (push 0x70b8d2 followed by fs-segment stack chaining); handler 0x70b8d2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070b704(undefined4 *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_3c;
  int local_38;
  int *local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_84 = (undefined1 *)0x70b737;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0070b92d;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_94 = &LAB_0070b8d2;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  puStack_90 = local_5c + 0x58;
  puStack_84 = local_5c + 0x58;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoExchangeDQ_0070b940);
  if (cVar2 != '\0') {
    iVar4 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
    (**(code **)(iVar4 + 0x34))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoExchangeDQEdt_0070b964,iVar4,10000000,0
              );
    uVar3 = FUN_004063fc();
    if (extraout_EDX == *(int *)(DAT_0078dc08 + 0x44)) {
      if (*(uint *)(DAT_0078dc08 + 0x40) < uVar3) {
LAB_0070b7ac:
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCExchangeDQ_0070b9d8,
                     s_http___farm_qzone_qq_com_cgi_bin_0070b990);
        local_4c = 0;
        local_48 = 0;
        local_54 = 0;
        local_50 = 0;
        uVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoExchangeDQBox_0070b9ec);
        local_3c = uVar3 + 1;
        local_38 = extraout_EDX_00 + (uint)(0xfffffffe < uVar3);
        FUN_006ebda4(param_1,CONCAT22((short)((uint)local_38 >> 0x10),0xde),local_5c,&local_8,1);
        FUN_00405b74(&local_60,local_8);
        FUN_005e5b04(local_60,&local_c);
        iVar4 = (**(code **)(*local_c + 0x34))(local_c,u_code_0070ba14);
        if ((extraout_EDX_01 == 0) && (iVar4 == 1)) {
          (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoExchangeDQEdt_0070b964,&local_6c,
                     &DAT_0070ba24);
          (**(code **)(*local_c + 0x4c))
                    (local_c,u_add_coupon_0070ba54,&local_70,&DAT_0070ba34,local_6c);
          (**(code **)(*local_c + 0x4c))
                    (local_c,u_cost_money_0070ba80,&local_74,&DAT_0070ba70,local_70);
          uVar5 = local_74;
          FUN_00405c68(&local_68,6);
          FUN_00405564(&local_64,local_68);
          FUN_006d28f8(PTR_DAT_006cc754,local_64,0xff,uVar5);
          (**(code **)*param_1)(param_1,0);
        }
        puVar1 = puStack_90;
        *in_FS_OFFSET = uStack_98;
        puStack_90 = (undefined1 *)0x70b8e4;
        FUN_00407300(&local_c,uStack_98,puVar1);
        goto LAB_0070b8e4;
      }
    }
    else if (*(int *)(DAT_0078dc08 + 0x44) < extraout_EDX) goto LAB_0070b7ac;
  }
  *in_FS_OFFSET = uStack_98;
LAB_0070b8e4:
  puVar1 = puStack_84;
  *in_FS_OFFSET = uStack_8c;
  puStack_84 = &LAB_0070b934;
  puStack_88 = (undefined1 *)0x70b8fe;
  FUN_00405a00(&local_74,4,puVar1);
  puStack_88 = (undefined1 *)0x70b906;
  FUN_004052dc(&local_64);
  puStack_88 = (undefined1 *)0x70b90e;
  FUN_004059e8(&local_60);
  puStack_88 = (undefined1 *)0x70b91c;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x70b924;
  FUN_00407300(&local_c);
  puStack_88 = (undefined1 *)0x70b92c;
  FUN_004052dc(&local_8);
  return;
}

