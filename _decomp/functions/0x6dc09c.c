// rea decompile_all
// name: FUN_006dc09c
// address: 0x6dc09c
// body: available
// range: 0x6dc09c-0x6dc284 inclusive
// range: 0x6dc28f-0x6dc315 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc0c4 (push 0x6dc316 followed by fs-segment stack chaining); handler 0x6dc316 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc0d2 (push 0x6dc285 followed by fs-segment stack chaining); handler 0x6dc285 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dc09c(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 *extraout_EDX;
  int *extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int *unaff_EBX;
  int iVar6;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  int *local_28;
  undefined4 local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 8;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x6dc0b9;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = &DAT_006dc316;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_006dc285;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x6dc0e0;
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74((int)register0x00000010 + -0x18,local_8);
  local_34 = (undefined1 *)0x6dc0eb;
  FUN_005e5b04(unaff_EDI,&local_c);
  local_34 = (undefined1 *)0x6dc0fb;
  (**(code **)(*local_c + 0x24))(local_c,u_xiaotanLevelCfg_006dc32c,&local_1c);
  local_34 = (undefined1 *)0x6dc106;
  FUN_00407318(&local_c,local_1c);
  local_34 = (undefined1 *)0x6dc113;
  FUN_005e5b04(&DAT_006dc350,&local_20);
  local_34 = (undefined1 *)0x6dc120;
  FUN_00407318(&DAT_0078dbf0,local_20);
  local_34 = (undefined1 *)0x6dc12b;
  iVar5 = (**(code **)(*local_c + 0x90))();
  iVar5 = *(int *)(iVar5 + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      local_34 = (undefined1 *)0x6dc145;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_34 = (undefined1 *)0x6dc14f;
      FUN_005ecadc(uVar4,iVar6,&local_28);
      local_34 = (undefined1 *)0x6dc15f;
      (**(code **)(*local_28 + 0x4c))(local_28,u_level_006dc35c,&local_24);
      local_34 = (undefined1 *)0x6dc16a;
      FUN_00405564((int)register0x00000010 + -0x14,local_24);
      local_34 = (undefined1 *)0x6dc177;
      FUN_005e5b04(&DAT_006dc350,&local_2c);
      local_34 = local_2c;
      local_38 = (int *)0x6dc186;
      FUN_00405b74(&local_30,unaff_ESI);
      puVar3 = local_34;
      local_34 = (undefined1 *)0x6dc194;
      (**(code **)(*DAT_0078dbf0 + 0x28))(DAT_0078dbf0,local_30,puVar3);
      local_34 = (undefined1 *)0x6dc19f;
      FUN_00405b74(&local_34,unaff_ESI);
      puVar3 = local_34;
      local_34 = (undefined1 *)0x6dc1af;
      (**(code **)(*DAT_0078dbf0 + 0x24))(DAT_0078dbf0,puVar3,(int)register0x00000010 + -0x10);
      local_34 = (undefined1 *)0x6dc1ba;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_34 = (undefined1 *)0x6dc1c4;
      FUN_005ecadc(uVar4,iVar6,&local_38);
      local_34 = (undefined1 *)0x6dc1d1;
      local_38 = (int *)(**(code **)(*local_38 + 0x34))(local_38,u_coupon_006dc36c);
      local_3c = (int *)0x6dc1e0;
      local_34 = extraout_EDX;
      (**(code **)(*unaff_EBX + 0x38))(unaff_EBX,u_coupon_006dc36c);
      local_3c = (int *)0x6dc1eb;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_3c = (int *)0x6dc1f5;
      FUN_005ecadc(uVar4,iVar6,&local_3c);
      piVar2 = local_3c;
      iVar1 = *local_3c;
      local_3c = (int *)0x6dc202;
      local_40 = (int *)(**(code **)(iVar1 + 0x34))(piVar2,u_friendTimes_006dc380);
      local_44 = (int *)0x6dc211;
      (**(code **)(*unaff_EBX + 0x38))(unaff_EBX,u_friendTimes_006dc380);
      local_44 = (int *)0x6dc21c;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_44 = (int *)0x6dc226;
      FUN_005ecadc(uVar4,iVar6,&local_40);
      local_44 = (int *)0x6dc233;
      uVar4 = (**(code **)(*local_40 + 0x34))(local_40,u_shelfnum_006dc39c);
      local_44 = extraout_EDX_00;
      (**(code **)(*unaff_EBX + 0x38))(unaff_EBX,u_shelfnum_006dc39c,*unaff_EBX,uVar4);
      uVar4 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar4,iVar6,&local_44);
      uVar4 = (**(code **)(*local_44 + 0x34))(local_44,u_strangerTimes_006dc3b4);
      (**(code **)(*unaff_EBX + 0x38))
                (unaff_EBX,u_strangerTimes_006dc3b4,*unaff_EBX,uVar4,extraout_EDX_01);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006dc320;
  local_20 = (undefined4 *)0x6dc2af;
  FUN_00405f54(&local_44,PTR_DAT_005e53f8,4);
  local_20 = (undefined4 *)0x6dc2bc;
  FUN_00405a00(&local_34,2);
  local_20 = (undefined4 *)0x6dc2cf;
  FUN_00405f54(&local_2c,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6dc2d7;
  FUN_004059e8(&local_24);
  local_20 = (undefined4 *)0x6dc2ea;
  FUN_00405f54(&local_20,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6dc2f2;
  FUN_004059e8((int)register0x00000010 + -0x18);
  local_20 = (undefined4 *)0x6dc2fa;
  FUN_004052dc((int)register0x00000010 + -0x14);
  local_20 = (undefined4 *)0x6dc30d;
  FUN_00405f54((int)register0x00000010 + -0x10,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6dc315;
  FUN_004052dc(&local_8);
  return;
}

