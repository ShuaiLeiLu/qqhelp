// rea decompile_all
// name: FUN_006c1f50
// address: 0x6c1f50
// body: available
// range: 0x6c1f50-0x6c23e6 inclusive
// range: 0x6c2402-0x6c242b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c1f7c (push 0x6c2498 followed by fs-segment stack chaining); handler 0x6c2498 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c1f8a (push 0x6c243d followed by fs-segment stack chaining); handler 0x6c243d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c1fa7 (push 0x6c242c followed by fs-segment stack chaining); handler 0x6c242c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c202b (push 0x6c23e7 followed by fs-segment stack chaining); handler 0x6c23e7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c1f50(int param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 *in_FS_OFFSET;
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
  undefined1 *local_2c;
  int *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar5 = 10;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (undefined1 *)0x6c1f71;
  FUN_0040578c(param_2);
  local_24 = &LAB_006c2498;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &DAT_006c243d;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (int *)0x6c1f99;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = FUN_0040437c(PTR_PTR_00426744,1);
  local_3c = &DAT_006c242c;
  local_40 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = (int *)0x6c1fb5;
  local_38 = (int *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_24,param_2);
  local_44 = (int *)0x6c1fc0;
  FUN_005e5b04(local_24,&local_c);
  local_44 = (int *)0x6c1fcb;
  iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 4));
  local_44 = (int *)0x6c1fda;
  iVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
  local_44 = (int *)(*(int *)(iVar3 + 8) + iVar5);
  local_48 = (int *)0x6c1ff6;
  FUN_00406a34(param_1 + 4,PTR_DAT_006c1258,1);
  local_10 = 0;
  local_44 = (int *)0x6c200b;
  iVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
  iVar3 = *(int *)(iVar3 + 8) + iVar5 + -1;
  if (iVar5 <= iVar3) {
    local_20 = (undefined1 *)((iVar3 - iVar5) + 1);
    do {
      local_48 = (int *)&LAB_006c23e7;
      local_4c = (int *)*in_FS_OFFSET;
      *in_FS_OFFSET = &local_4c;
      local_50 = (int *)0x6c2038;
      local_44 = (int *)((int)register0x00000010 + -4);
      uVar4 = FUN_0040c77c(0x158);
      *(undefined4 *)(*(int *)(param_1 + 4) + iVar5 * 4) = uVar4;
      local_50 = (int *)0x6c2051;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c205c;
      FUN_005ecadc(uVar4,local_10,&local_28);
      local_50 = (int *)0x6c2069;
      uVar4 = (**(code **)(*local_28 + 0x34))(local_28,&DAT_006c24bc);
      **(undefined4 **)(*(int *)(param_1 + 4) + iVar5 * 4) = uVar4;
      local_50 = (int *)0x6c2084;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c208f;
      FUN_005ecadc(uVar4,local_10,&local_30);
      local_50 = (int *)0x6c209f;
      (**(code **)(*local_30 + 0x4c))(local_30,u_name_006c24c8,&local_2c);
      local_50 = (int *)0x6c20b6;
      FUN_00405564(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x10,local_2c);
      local_50 = (int *)0x6c20c3;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c20ce;
      FUN_005ecadc(uVar4,local_10,&local_34);
      local_50 = (int *)0x6c20db;
      uVar4 = (**(code **)(*local_34 + 0x34))(local_34,u_isRed_006c24d8);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x18) = uVar4;
      iVar3 = *(int *)(*(int *)(param_1 + 4) + iVar5 * 4);
      iVar1 = *(int *)(iVar3 + 0x18);
      if (iVar1 == 3) {
        *(undefined4 *)(iVar3 + 0x18) = 4;
      }
      else if (iVar1 == 4) {
        *(undefined4 *)(iVar3 + 0x18) = 8;
      }
      else if (iVar1 == 5) {
        *(undefined4 *)(iVar3 + 0x18) = 0x10;
      }
      else if (iVar1 == 6) {
        *(undefined4 *)(iVar3 + 0x18) = 0x20;
      }
      else if (6 < iVar1) {
        *(undefined4 *)(iVar3 + 0x18) = 99;
      }
      iVar3 = *(int *)(*(int *)(param_1 + 4) + iVar5 * 4);
      if (*(int *)(iVar3 + 0x18) == 99) {
        local_50 = (int *)0x6c215f;
        FUN_004055e8(iVar3 + 0x10,&DAT_006c24ec,*(undefined4 *)(iVar3 + 0x10));
      }
      local_50 = (int *)0x6c216c;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c2177;
      FUN_005ecadc(uVar4,local_10,&local_38);
      local_50 = (int *)0x6c2184;
      uVar4 = (**(code **)(*local_38 + 0x34))(local_38,&PTR_LAB_006c24fc);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x5c) = uVar4;
      local_50 = (int *)0x6c21a0;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c21ab;
      FUN_005ecadc(uVar4,local_10,&local_3c);
      local_50 = (int *)0x6c21b8;
      uVar4 = (**(code **)(*local_3c + 0x34))(local_3c,&PTR_LAB_006c2508);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x14) = uVar4;
      local_50 = (int *)0x6c21d4;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c21df;
      FUN_005ecadc(uVar4,local_10,&local_40);
      local_50 = (int *)0x6c21ec;
      iVar3 = (**(code **)(*local_40 + 0x34))(local_40,u_isFood_006c2514);
      if ((extraout_EDX == 0) && (iVar3 == 1)) {
        *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x24) = 1;
      }
      local_50 = (int *)0x6c2213;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c221e;
      FUN_005ecadc(uVar4,local_10,&local_44);
      local_50 = (int *)0x6c222b;
      iVar3 = (**(code **)(*local_44 + 0x34))(local_44,&PTR_s_pbuy_0073002c_0x3d_006c2528);
      if ((extraout_EDX_00 == 0) && (iVar3 == 1)) {
        *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x26) = 1;
      }
      local_50 = (int *)0x6c2252;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c225d;
      FUN_005ecadc(uVar4,local_10,&local_48);
      local_50 = (int *)0x6c226a;
      iVar3 = (**(code **)(*local_48 + 0x34))(local_48,u_isLock_006c2540);
      if ((extraout_EDX_01 == 0) && (iVar3 == 1)) {
        *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x27) = 1;
      }
      local_50 = (int *)0x6c2291;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c229c;
      FUN_005ecadc(uVar4,local_10,&local_4c);
      local_50 = (int *)0x6c22a9;
      iVar3 = (**(code **)(*local_4c + 0x34))(local_4c,u_isVIP_006c2554);
      if ((extraout_EDX_02 == 0) && (iVar3 == 1)) {
        *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x7e) = 1;
      }
      local_50 = (int *)0x6c22d0;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c22db;
      FUN_005ecadc(uVar4,local_10,&local_50);
      piVar2 = local_50;
      iVar3 = *local_50;
      local_50 = (int *)0x6c22e8;
      iVar3 = (**(code **)(iVar3 + 0x34))(piVar2,u_isYouji_006c2564);
      if ((extraout_EDX_03 == 0) && (iVar3 == 1)) {
        *(undefined1 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x80) = 1;
      }
      local_50 = (int *)0x6c2312;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c231d;
      FUN_005ecadc(uVar4,local_10,&local_54);
      local_50 = (int *)0x6c232a;
      uVar4 = (**(code **)(*local_54 + 0x34))(local_54,u_harvestNum_006c2578);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x58) = uVar4;
      local_50 = (int *)0x6c2346;
      uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_crops_006c24ac);
      local_50 = (int *)0x6c2351;
      FUN_005ecadc(uVar4,local_10,&local_58);
      local_50 = (int *)0x6c235e;
      uVar4 = (**(code **)(*local_58 + 0x34))(local_58,&PTR_LAB_006c2594);
      *(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x134) = uVar4;
      local_50 = (int *)0x6c238b;
      FUN_00405330(*(int *)(*(int *)(param_1 + 4) + iVar5 * 4) + 0x148,&DAT_006c25a4);
      iVar3 = *(int *)(*(int *)(param_1 + 4) + iVar5 * 4);
      *(undefined4 *)(iVar3 + 0x138) = 0xffffffff;
      *(undefined4 *)(iVar3 + 0x13c) = 0xffffffff;
      local_54 = (int *)0x6c23b1;
      local_50 = (int *)((int)register0x00000010 + -4);
      FUN_006c1c84();
      iVar3 = *(int *)(*(int *)(param_1 + 4) + iVar5 * 4);
      if (((*(char *)(iVar3 + 0x80) != '\0') && (*(int *)(iVar3 + 0x14) == 0)) &&
         (*(int *)(iVar3 + 0x74) < 0x7080)) {
        *(undefined1 *)(iVar3 + 0x25) = 1;
      }
      local_10 = local_10 + 1;
      *in_FS_OFFSET = local_4c;
      iVar5 = iVar5 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != (undefined1 *)0x0);
  }
  local_44 = (int *)0x6c2416;
  FUN_006c2e80(param_1);
  piVar2 = local_38;
  *in_FS_OFFSET = local_40;
  local_38 = (int *)&LAB_006c2433;
  local_3c = (int *)0x6c242b;
  FUN_004043ac(local_8,local_40,piVar2);
  return;
}

