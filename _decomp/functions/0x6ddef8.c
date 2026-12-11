// rea decompile_all
// name: FUN_006ddef8
// address: 0x6ddef8
// body: available
// range: 0x6ddef8-0x6de198 inclusive
// range: 0x6de1a3-0x6de25c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ddf15 (push 0x6de25d followed by fs-segment stack chaining); handler 0x6de25d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ddf23 (push 0x6de199 followed by fs-segment stack chaining); handler 0x6de199 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ddef8(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int *extraout_EDX;
  int *extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int *extraout_EDX_02;
  int *extraout_EDX_03;
  undefined4 unaff_EBX;
  int iVar5;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int *local_54;
  undefined4 local_50;
  int *local_4c;
  int *local_48;
  undefined4 local_44;
  int *local_40;
  int *local_3c;
  undefined4 local_38;
  int *local_34;
  int *local_30;
  undefined4 *local_2c;
  int *local_28;
  int *local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  int local_8;
  
  local_1c = (int *)((int)register0x00000010 + -4);
  local_28 = (int *)((int)register0x00000010 + -4);
  iVar4 = 10;
  do {
    local_8 = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = &DAT_006de25d;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &DAT_006de199;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (int *)0x6ddf31;
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  local_34 = (int *)0x6ddf3b;
  uVar2 = FUN_00589780(uVar2,s_gameVIPJson_006de278);
  local_34 = (int *)0x6ddf43;
  FUN_00589674(uVar2,(int)register0x00000010 + -0x10);
  local_34 = (int *)0x6ddf4e;
  FUN_00405564(&local_8,unaff_EBX);
  local_34 = (int *)0x6ddf59;
  FUN_00405b74((int)register0x00000010 + -0x14,local_8);
  local_34 = (int *)0x6ddf64;
  FUN_005e5b04(unaff_ESI,&local_c);
  local_34 = (int *)0x6ddf71;
  FUN_005e5b04(&DAT_006de288,(int)register0x00000010 + -0x18);
  local_34 = (int *)0x6ddf7e;
  FUN_00407318(&DAT_0078dbdc,unaff_EDI);
  local_34 = (int *)0x6ddf89;
  iVar4 = (**(code **)(*local_c + 0x90))();
  iVar4 = *(int *)(iVar4 + 8);
  if (-1 < iVar4 + -1) {
    iVar5 = 0;
    do {
      local_34 = (int *)0x6ddfa3;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_34 = (int *)0x6ddfad;
      FUN_005ecadc(uVar2,iVar5,&local_1c);
      local_34 = (int *)0x6ddfba;
      local_38 = (**(code **)(*local_1c + 0x34))(local_1c,u_mucao_006de294);
      local_3c = (int *)0x6ddfc7;
      local_34 = extraout_EDX;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_3c = (int *)0x6ddfd1;
      FUN_005ecadc(uVar2,iVar5,&local_24);
      local_3c = (int *)0x6ddfe1;
      (**(code **)(*local_24 + 0x4c))(local_24,&PTR_LAB_006de2a4,&local_20);
      local_3c = (int *)0x6ddfee;
      FUN_00405ba0(&local_20,u__mucao_006de2b0);
      local_3c = (int *)0x6ddffb;
      (**(code **)(*DAT_0078dbdc + 0x38))(DAT_0078dbdc,local_20);
      local_3c = (int *)0x6de006;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_3c = (int *)0x6de010;
      FUN_005ecadc(uVar2,iVar5,&local_28);
      local_3c = (int *)0x6de01d;
      local_40 = (int *)(**(code **)(*local_28 + 0x34))(local_28,u_help_highAnimal_006de2c4);
      local_44 = 0x6de02a;
      local_3c = extraout_EDX_00;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_44 = 0x6de034;
      FUN_005ecadc(uVar2,iVar5,&local_30);
      local_44 = 0x6de044;
      (**(code **)(*local_30 + 0x4c))(local_30,&PTR_LAB_006de2a4,&local_2c);
      local_44 = 0x6de051;
      FUN_00405ba0(&local_2c,u__help_highAnimal_006de2e8);
      local_44 = 0x6de05e;
      (**(code **)(*DAT_0078dbdc + 0x38))(DAT_0078dbdc,local_2c);
      local_44 = 0x6de069;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_44 = 0x6de073;
      FUN_005ecadc(uVar2,iVar5,&local_34);
      local_44 = 0x6de080;
      local_48 = (int *)(**(code **)(*local_34 + 0x34))(local_34,u_speed_highAnimal_006de310);
      local_4c = (int *)0x6de08d;
      local_44 = extraout_EDX_01;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_4c = (int *)0x6de097;
      FUN_005ecadc(uVar2,iVar5,&local_3c);
      local_4c = (int *)0x6de0a7;
      (**(code **)(*local_3c + 0x4c))(local_3c,&PTR_LAB_006de2a4,&local_38);
      local_4c = (int *)0x6de0b4;
      FUN_00405ba0(&local_38,u__speed_highAnimal_006de338);
      local_4c = (int *)0x6de0c1;
      (**(code **)(*DAT_0078dbdc + 0x38))(DAT_0078dbdc,local_38);
      local_4c = (int *)0x6de0cc;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_4c = (int *)0x6de0d6;
      FUN_005ecadc(uVar2,iVar5,&local_40);
      local_4c = (int *)0x6de0e3;
      local_50 = (**(code **)(*local_40 + 0x34))(local_40,u_help_flybird_006de360);
      local_54 = (int *)0x6de0f0;
      local_4c = extraout_EDX_02;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_54 = (int *)0x6de0fa;
      FUN_005ecadc(uVar2,iVar5,&local_48);
      local_54 = (int *)0x6de10a;
      (**(code **)(*local_48 + 0x4c))(local_48,&PTR_LAB_006de2a4,&local_44);
      local_54 = (int *)0x6de117;
      FUN_00405ba0(&local_44,u__help_flybird_006de380);
      local_54 = (int *)0x6de124;
      (**(code **)(*DAT_0078dbdc + 0x38))(DAT_0078dbdc,local_44);
      local_54 = (int *)0x6de12f;
      uVar2 = (**(code **)(*local_c + 0x90))();
      local_54 = (int *)0x6de139;
      FUN_005ecadc(uVar2,iVar5,&local_4c);
      local_54 = (int *)0x6de146;
      uVar2 = (**(code **)(*local_4c + 0x34))(local_4c,u_flybird_idle_006de3a0);
      local_54 = extraout_EDX_03;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar5,&local_54,uVar2);
      (**(code **)(*local_54 + 0x4c))(local_54,&PTR_LAB_006de2a4,&local_50);
      FUN_00405ba0(&local_50,u__flybird_idle_006de3c0);
      (**(code **)(*DAT_0078dbdc + 0x38))(DAT_0078dbdc,local_50);
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  piVar1 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = (int *)&LAB_006de267;
  local_20 = (undefined4 *)0x6de1b8;
  FUN_00407300(&local_54,local_24,piVar1);
  local_20 = (undefined4 *)0x6de1c0;
  FUN_004059e8(&local_50);
  local_20 = (undefined4 *)0x6de1d3;
  FUN_00405f54(&local_4c,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6de1db;
  FUN_004059e8(&local_44);
  local_20 = (undefined4 *)0x6de1ee;
  FUN_00405f54(&local_40,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6de1f6;
  FUN_004059e8(&local_38);
  local_20 = (undefined4 *)0x6de209;
  FUN_00405f54(&local_34,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6de211;
  FUN_004059e8(&local_2c);
  local_20 = (undefined4 *)0x6de224;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6de22c;
  FUN_004059e8(&local_20);
  local_20 = (undefined4 *)0x6de23f;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,2);
  local_20 = (undefined4 *)0x6de24c;
  FUN_00405a00((int)register0x00000010 + -0x14,2);
  local_20 = (undefined4 *)0x6de254;
  FUN_00407300(&local_c);
  local_20 = (undefined4 *)0x6de25c;
  FUN_004052dc(&local_8);
  return;
}

