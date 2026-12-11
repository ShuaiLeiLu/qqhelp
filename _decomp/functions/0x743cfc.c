// rea decompile_all
// name: FUN_00743cfc
// address: 0x743cfc
// body: available
// range: 0x743cfc-0x743fbf inclusive
// range: 0x743ff0-0x744142 inclusive
// range: 0x74414d-0x7441cb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x743d2a (push 0x7441cc followed by fs-segment stack chaining); handler 0x7441cc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x743d38 (push 0x744143 followed by fs-segment stack chaining); handler 0x744143 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00743cfc(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  undefined4 local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int iVar10;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)&DAT_00000013;
  do {
    local_8 = 0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  local_20 = (undefined1 *)0x743d1f;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  local_24 = &LAB_007441cc;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar9 = 1;
  puStack_30 = &LAB_00744143;
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_34;
  iStack_38 = 0x743d51;
  puStack_2c = local_74 + 0x70;
  local_20 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBShopHome_00744220,
               s_http___nc__s_qq_com_cgi_bin_cgi__007441e4);
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_54 = 2;
  local_50 = 0;
  iStack_38 = 1;
  puStack_3c = &local_8;
  uStack_40 = 0x743d8f;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x92),local_74);
  uStack_40 = 0x743d9a;
  FUN_00405b74(&local_78,local_8);
  uStack_40 = 0x743da5;
  FUN_005e5b04(local_78,&local_10);
  uStack_40 = 0x743db5;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00744234,&local_7c);
  uStack_40 = 0x743dc2;
  FUN_00405cb0(local_7c,&DAT_00744244);
  if ((bool)uVar9) {
    uStack_40 = 0x743dd5;
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_0074424c);
    *(undefined4 *)(param_1 + 0x23c) = uVar3;
    uStack_40 = 0x743de7;
    FUN_0040d0a8(uVar3,&local_84);
    uStack_40 = 0x743df7;
    FUN_004055e8(&local_80,&DAT_0074425c,local_84);
    uStack_40 = 0x743e09;
    FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
    if (*(char *)(DAT_0078dc08 + 0x140) != '\0') {
      *in_FS_OFFSET = (int)puStack_3c;
      goto LAB_00744155;
    }
    uStack_40 = 0x743e38;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_HBAutoShopBuy_00744270);
    if (cVar2 != '\0') {
      uStack_40 = 0x743e4d;
      iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
      if (-1 < (int)(*(undefined1 **)(iVar4 + 8) + -1)) {
        iVar10 = 0;
        local_24 = *(undefined1 **)(iVar4 + 8);
        do {
          uStack_40 = 0x743e71;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
          uStack_40 = 0x743e7f;
          FUN_005ecadc(uVar3,iVar10,&local_88);
          uStack_40 = 0x743e8f;
          uVar3 = (**(code **)(*local_88 + 0x34))(local_88,u_itemId_007442a8);
          uStack_40 = 0x743e9f;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
          uStack_40 = 0x743ead;
          FUN_005ecadc(uVar5,iVar10,&local_90);
          uStack_40 = 0x743ec3;
          (**(code **)(*local_90 + 0x4c))(local_90,u_name_007442bc,&local_8c);
          uStack_40 = 0x743ed1;
          FUN_00405564(&local_c,local_8c);
          uStack_40 = 0x743ede;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
          uStack_40 = 0x743eec;
          FUN_005ecadc(uVar5,iVar10,&local_94);
          uStack_40 = 0x743efc;
          local_20 = (undefined1 *)(**(code **)(*local_94 + 0x34))(local_94,&DAT_007442cc);
          uStack_40 = 0x743f0c;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
          uStack_40 = 0x743f1a;
          FUN_005ecadc(uVar5,iVar10,&local_98);
          uStack_40 = 0x743f2a;
          iVar6 = (**(code **)(*local_98 + 0x34))(local_98,u_price_007442d8);
          uStack_40 = 0x743f39;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
          uStack_40 = 0x743f47;
          FUN_005ecadc(uVar5,iVar10,&local_9c);
          uStack_40 = 0x743f57;
          iVar4 = (**(code **)(*local_9c + 0x34))(local_9c,u_buyTimes_007442e8);
          uStack_40 = 0x743f67;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_itemList_00744290);
          uStack_40 = 0x743f75;
          FUN_005ecadc(uVar5,iVar10,&local_a0);
          uStack_40 = 0x743f85;
          puVar7 = (undefined4 *)(**(code **)(*local_a0 + 0x34))(local_a0,u_buyTimesLimit_00744300);
          if (((int)puVar7 <= iVar4) || (*(int *)(param_1 + 0x23c) < iVar6)) goto LAB_0074412d;
          uStack_40 = 0x743fb0;
          iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_HBAutoShopBuyEdt_00744320);
          uVar9 = iVar8 == 0xb;
          switch(iVar8) {
          case 0:
            puStack_34 = (undefined1 *)0x743ffd;
            FUN_004056e8(local_c,&DAT_0074434c);
            if (!(bool)uVar9) goto LAB_0074412d;
            break;
          case 1:
            puStack_34 = (undefined1 *)0x744015;
            iVar8 = FUN_004058e0(&LAB_0074435c,local_c);
            if (iVar8 == 0) goto LAB_0074412d;
            break;
          case 2:
            puStack_34 = (undefined1 *)0x74402f;
            FUN_004056e8(local_c,&LAB_00744370);
            goto joined_r0x00744047;
          case 3:
            puStack_34 = (undefined1 *)0x744047;
            FUN_004056e8(local_c,&DAT_00744384);
joined_r0x00744047:
            if ((bool)uVar9) break;
            goto LAB_0074412d;
          case 4:
            puStack_34 = (undefined1 *)0x74405f;
            FUN_004056e8(local_c,&DAT_00744398);
            goto joined_r0x00744077;
          case 5:
            puStack_34 = (undefined1 *)0x744077;
            FUN_004056e8(local_c,&LAB_007443ac);
joined_r0x00744077:
            if ((bool)uVar9) break;
            goto LAB_0074412d;
          case 6:
            puStack_34 = (undefined1 *)0x74408f;
            FUN_004056e8(local_c,&LAB_007443c0);
            goto joined_r0x007440a7;
          case 7:
            puStack_34 = (undefined1 *)0x7440a7;
            FUN_004056e8(local_c,&LAB_007443d4);
joined_r0x007440a7:
            if ((bool)uVar9) break;
            goto LAB_0074412d;
          case 8:
            puStack_34 = (undefined1 *)0x7440bc;
            FUN_004056e8(local_c,&LAB_007443e8);
            goto joined_r0x007440cd;
          case 9:
            puStack_34 = (undefined1 *)0x7440cd;
            FUN_004056e8(local_c,&DAT_007443fc);
joined_r0x007440cd:
            if ((bool)uVar9) break;
            goto LAB_0074412d;
          case 10:
            puStack_34 = (undefined1 *)0x7440de;
            FUN_004056e8(local_c,&DAT_00744410);
            goto joined_r0x007440ef;
          case 0xb:
            puStack_34 = (undefined1 *)0x7440ef;
            FUN_004056e8(local_c,&DAT_00744424);
joined_r0x007440ef:
            if ((bool)uVar9) break;
            goto LAB_0074412d;
          }
          while ((iVar4 < (int)puVar7 && (iVar6 <= *(int *)(param_1 + 0x23c)))) {
            iVar4 = iVar4 + 1;
            puStack_34 = local_20;
            uStack_40 = 0x744109;
            puStack_3c = puVar7;
            iStack_38 = iVar6;
            FUN_00744430(param_1,uVar3,local_c);
            if ((*(int *)(param_1 + 0x23c) < iVar6) || ((int)puVar7 <= iVar4)) {
              *in_FS_OFFSET = (int)puStack_30;
              goto LAB_00744155;
            }
          }
LAB_0074412d:
          iVar10 = iVar10 + 1;
          local_24 = local_24 + -1;
        } while (local_24 != (undefined1 *)0x0);
      }
    }
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  puStack_34 = (undefined1 *)0x744155;
  FUN_00407300(&local_10,puStack_3c,puVar1);
LAB_00744155:
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_007441d3;
  puStack_2c = (undefined1 *)0x744178;
  FUN_00405f54(&local_a0,PTR_DAT_005e53f8,5);
  puStack_2c = (undefined1 *)0x744183;
  FUN_004059e8(&local_8c);
  puStack_2c = (undefined1 *)0x74418e;
  FUN_00407300(&local_88);
  puStack_2c = (undefined1 *)0x74419b;
  FUN_00405300(&local_84,2);
  puStack_2c = (undefined1 *)0x7441a8;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x7441b6;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x7441be;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x7441cb;
  FUN_00405300(&local_c,2);
  return;
}

