// rea decompile_all
// name: FUN_006c14e0
// address: 0x6c14e0
// body: available
// range: 0x6c14e0-0x6c1a6f inclusive
// range: 0x6c1a7a-0x6c1a97 inclusive
// range: 0x6c1aa2-0x6c1af2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c150b (push 0x6c1af3 followed by fs-segment stack chaining); handler 0x6c1af3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c1519 (push 0x6c1a98 followed by fs-segment stack chaining); handler 0x6c1a98 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c157b (push 0x6c1a70 followed by fs-segment stack chaining); handler 0x6c1a70 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006c14e0(int param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  undefined4 local_24;
  int *local_20;
  undefined4 local_1c;
  int *piVar5;
  int local_c;
  undefined4 local_8;
  
  iVar3 = 0xd;
  do {
    local_8 = (int *)0x0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_1c = (undefined1 *)0x6c1500;
  FUN_0040578c(param_2);
  local_20 = &DAT_006c1af3;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &DAT_006c1a98;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (int *)0x6c1527;
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_1c,param_2);
  local_34 = (int *)0x6c1532;
  FUN_005e5b04(local_1c,&local_8);
  local_34 = (int *)0x6c153f;
  iVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
  piVar5 = *(int **)(iVar3 + 8);
  local_38 = (int *)0x6c1559;
  local_34 = piVar5;
  FUN_00406a34(param_1 + 8,PTR_DAT_006c12cc,1);
  if (-1 < (int)piVar5 + -1) {
    local_c = 0;
    do {
      local_38 = (int *)&LAB_006c1a70;
      local_3c = (int *)*in_FS_OFFSET;
      *in_FS_OFFSET = &local_3c;
      local_40 = (int *)0x6c1588;
      local_34 = (int *)((int)register0x00000010 + -4);
      uVar2 = FUN_0040c77c(0x70);
      *(undefined4 *)(*(int *)(param_1 + 8) + local_c * 4) = uVar2;
      local_40 = (int *)0x6c15a1;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c15ac;
      FUN_005ecadc(uVar2,local_c,&local_20);
      local_40 = (int *)0x6c15b9;
      uVar2 = (**(code **)(*local_20 + 0x34))(local_20,&DAT_006c1b20);
      **(undefined4 **)(*(int *)(param_1 + 8) + local_c * 4) = uVar2;
      local_40 = (int *)0x6c15d4;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c15df;
      FUN_005ecadc(uVar2,local_c,&local_28);
      local_40 = (int *)0x6c15ef;
      (**(code **)(*local_28 + 0x4c))(local_28,u_crop_name_006c1b2c,&local_24);
      local_40 = (int *)0x6c1606;
      FUN_00405564(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 4,local_24);
      local_44 = (int *)0x6c160c;
      local_40 = (int *)((int)register0x00000010 + -4);
      uVar2 = FUN_006c1384();
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x18) = uVar2;
      local_40 = (int *)0x6c1629;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1634;
      FUN_005ecadc(uVar2,local_c,&local_2c);
      local_40 = (int *)0x6c1641;
      uVar2 = (**(code **)(*local_2c + 0x34))(local_2c,u_show_006c1b44);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x1c) = uVar2;
      local_40 = (int *)0x6c165d;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1668;
      FUN_005ecadc(uVar2,local_c,&local_30);
      local_40 = (int *)0x6c1675;
      iVar3 = (**(code **)(*local_30 + 0x34))(local_30,u_show_006c1b44);
      if (extraout_EDX == 0) {
        bVar4 = iVar3 != 0;
      }
      else {
        bVar4 = 0 < extraout_EDX;
      }
      *(bool *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x45) = bVar4;
      local_40 = (int *)0x6c16a1;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c16ac;
      FUN_005ecadc(uVar2,local_c,&local_34);
      local_40 = (int *)0x6c16b9;
      uVar2 = (**(code **)(*local_34 + 0x34))(local_34,&PTR_LAB_006c1b54);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 8) = uVar2;
      local_40 = (int *)0x6c16d5;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c16e0;
      FUN_005ecadc(uVar2,local_c,&local_38);
      local_40 = (int *)0x6c16ed;
      uVar2 = (**(code **)(*local_38 + 0x34))(local_38,u_sale_006c1b70);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x20) = uVar2;
      local_40 = (int *)0x6c1709;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1714;
      FUN_005ecadc(uVar2,local_c,&local_3c);
      local_40 = (int *)0x6c1721;
      uVar2 = (**(code **)(*local_3c + 0x34))(local_3c,u_price_006c1b80);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x24) = uVar2;
      local_40 = (int *)0x6c173d;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1748;
      FUN_005ecadc(uVar2,local_c,&local_40);
      piVar1 = local_40;
      iVar3 = *local_40;
      local_40 = (int *)0x6c1755;
      uVar2 = (**(code **)(iVar3 + 0x34))(piVar1,u_coupon_price_006c1b90);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x28) = uVar2;
      iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
      if (0 < *(int *)(iVar3 + 0x28)) {
        *(undefined1 *)(iVar3 + 100) = 1;
        iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
        local_40 = (int *)0x6c1796;
        FUN_004055e8(iVar3 + 4,&DAT_006c1bb4,*(undefined4 *)(iVar3 + 4));
        iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
        *(undefined4 *)(iVar3 + 0x24) = *(undefined4 *)(iVar3 + 0x28);
        iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
        if (*(int *)(iVar3 + 0x1c) == 1) {
          *(undefined1 *)(iVar3 + 0x45) = 1;
        }
      }
      local_40 = (int *)0x6c17cb;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c17d6;
      FUN_005ecadc(uVar2,local_c,&local_44);
      local_40 = (int *)0x6c17e3;
      uVar2 = (**(code **)(*local_44 + 0x34))(local_44,&DAT_006c1bc0);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x2c) = uVar2;
      local_40 = (int *)0x6c17ff;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c180a;
      FUN_005ecadc(uVar2,local_c,&local_48);
      local_40 = (int *)0x6c1817;
      uVar2 = (**(code **)(*local_48 + 0x34))(local_48,u_output_006c1bcc);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x30) = uVar2;
      local_40 = (int *)0x6c1833;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c183e;
      FUN_005ecadc(uVar2,local_c,&local_4c);
      local_40 = (int *)0x6c184b;
      uVar2 = (**(code **)(*local_4c + 0x34))(local_4c,u_lock_money_006c1be0);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x34) = uVar2;
      local_40 = (int *)0x6c1867;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1872;
      FUN_005ecadc(uVar2,local_c,&local_50);
      local_40 = (int *)0x6c187f;
      uVar2 = (**(code **)(*local_50 + 0x34))(local_50,&PTR_LAB_006f006f_1_006c1bfc);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x38) = uVar2;
      local_40 = (int *)0x6c189b;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c18a6;
      FUN_005ecadc(uVar2,local_c,&local_54);
      local_40 = (int *)0x6c18b3;
      uVar2 = (**(code **)(*local_54 + 0x34))(local_54,u_pool_lv_006c1c14);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x3c) = uVar2;
      local_40 = (int *)0x6c18cf;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c18da;
      FUN_005ecadc(uVar2,local_c,&local_58);
      local_40 = (int *)0x6c18e7;
      uVar2 = (**(code **)(*local_58 + 0x34))(local_58,u_compose_006c1c28);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x40) = uVar2;
      local_40 = (int *)0x6c1903;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c190e;
      FUN_005ecadc(uVar2,local_c,&local_5c);
      local_40 = (int *)0x6c191b;
      uVar2 = (**(code **)(*local_5c + 0x34))(local_5c,&PTR_LAB_006f006f_1_006c1c3c);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x68) = uVar2;
      local_40 = (int *)0x6c1937;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1942;
      FUN_005ecadc(uVar2,local_c,&local_60);
      local_40 = (int *)0x6c194f;
      iVar3 = (**(code **)(*local_60 + 0x34))(local_60,u_xiYou_006c1c54);
      *(bool *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x65) =
           extraout_EDX_00 == 0 && iVar3 == 1;
      local_40 = (int *)0x6c1976;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c1981;
      FUN_005ecadc(uVar2,local_c,&local_64);
      local_40 = (int *)0x6c198e;
      iVar3 = (**(code **)(*local_64 + 0x34))(local_64,u_g_opt_006c1c64);
      *(bool *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x46) =
           extraout_EDX_01 == 0 && iVar3 == 1;
      local_40 = (int *)0x6c19b5;
      uVar2 = (**(code **)(*local_8 + 0x5c))(local_8,u_fish_info_006c1b08);
      local_40 = (int *)0x6c19c0;
      FUN_005ecadc(uVar2,local_c,&local_68);
      local_40 = (int *)0x6c19cd;
      uVar2 = (**(code **)(*local_68 + 0x34))(local_68,u_score_006c1c74);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + local_c * 4) + 0x60) = uVar2;
      iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
      if (*(int *)(iVar3 + 0x60) == 0) {
        *(undefined4 *)(iVar3 + 0x60) = 10;
      }
      iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
      *(double *)(iVar3 + 0x48) =
           (double)((float)(*(int *)(iVar3 + 0x30) * *(int *)(iVar3 + 0x20) - *(int *)(iVar3 + 0x24)
                           ) / ((float)*(int *)(iVar3 + 0x14) / _DAT_006c1c80));
      iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
      *(double *)(iVar3 + 0x50) =
           (double)((float)(*(int *)(iVar3 + 0x30) * *(int *)(iVar3 + 0x20)) /
                   ((float)*(int *)(iVar3 + 0x14) / _DAT_006c1c80));
      iVar3 = *(int *)(*(int *)(param_1 + 8) + local_c * 4);
      *(double *)(iVar3 + 0x58) =
           (double)((float)*(int *)(iVar3 + 0x2c) / ((float)*(int *)(iVar3 + 0x14) / _DAT_006c1c80))
      ;
      *in_FS_OFFSET = local_3c;
      local_c = local_c + 1;
      piVar5 = (int *)((int)piVar5 + -1);
    } while (piVar5 != (int *)0x0);
  }
  local_34 = (int *)0x6c1a8e;
  FUN_006c39dc(param_1);
  piVar5 = local_28;
  *in_FS_OFFSET = local_30;
  local_28 = (int *)0x6c1aaa;
  FUN_00407300(&local_8,local_30,piVar5);
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006c1afa;
  local_20 = (int *)0x6c1aca;
  FUN_00405f54(&local_68,PTR_DAT_005e53f8,0x11);
  local_20 = (int *)0x6c1ad2;
  FUN_004059e8(&local_24);
  local_20 = (int *)0x6c1ada;
  FUN_00407300(&local_20);
  local_20 = (int *)0x6c1ae2;
  FUN_004059e8(&local_1c);
  local_20 = (int *)0x6c1aea;
  FUN_004052dc((int)register0x00000010 + -0x14);
  local_20 = (int *)0x6c1af2;
  FUN_00407300(&local_8);
  return;
}

