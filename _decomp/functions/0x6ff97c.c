// rea decompile_all
// name: FUN_006ff97c
// address: 0x6ff97c
// body: available
// range: 0x6ff97c-0x6ffc10 inclusive
// range: 0x6ffc1b-0x6ffc8a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ff9dd (push 0x6ffc8b followed by fs-segment stack chaining); handler 0x6ffc8b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ff9ef (push 0x6ffc11 followed by fs-segment stack chaining); handler 0x6ffc11 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ff97c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 extraout_EDX_02;
  int *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uVar6;
  code *pcVar7;
  int *in_stack_fffffe94;
  int iStack_15c;
  undefined1 *puStack_158;
  undefined1 *puStack_154;
  int iStack_150;
  undefined1 *puStack_14c;
  undefined1 *puStack_148;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_124 [5];
  undefined1 local_11f;
  undefined1 local_11e;
  undefined1 local_118 [16];
  undefined1 local_108 [164];
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_14;
  int local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_138 = 0;
  local_134 = 0;
  local_130 = 0;
  local_12c = 0;
  local_128 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_148 = (undefined1 *)0x6ff9c1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_148 = (undefined1 *)0x6ff9d2;
  FUN_00405e38(local_124,PTR_DAT_0040c508);
  puStack_14c = &LAB_006ffc8b;
  iStack_150 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_150;
  local_5 = 0;
  puStack_158 = &LAB_006ffc11;
  iStack_15c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_15c;
  puStack_154 = local_64 + 0x60;
  puStack_148 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetMyFarm_006ffce8,
               s_http___nc__s_qq_com_cgi_bin_cgi__006ffca4);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  FUN_006ebda4(param_1,0,local_64);
  FUN_00405b74(&local_128,local_c);
  FUN_005e5b04(local_128,&local_14);
  iVar2 = FUN_004058e0(&DAT_006ffcfc,local_c);
  if (iVar2 < 1) {
    iVar2 = (**(code **)(*local_14 + 0x34))(local_14,u_ecode_006ffda4);
    if ((extraout_EDX == -1) && (iVar2 == -0x2711)) {
      local_5 = 1;
      FUN_004055e8(&local_130,&LAB_006ffd94,local_c);
      FUN_006d28f8(PTR_DAT_006cc754,local_130,0xff);
    }
    else {
      iVar2 = (**(code **)(*local_14 + 0x34))(local_14,u_ecode_006ffda4);
      if ((extraout_EDX_00 == -1) && (iVar2 == -0x4e21)) {
        local_5 = 1;
        FUN_004055e8(&local_134,&LAB_006ffd94,local_c);
        FUN_006d28f8(PTR_DAT_006cc754,local_134,0xff);
      }
      else {
        iVar2 = (**(code **)(*local_14 + 0x34))(local_14,u_user_uId_006ffdb4);
        if (extraout_EDX_01 != 0 || iVar2 != 0) {
          uVar4 = (**(code **)(*local_14 + 0x34))(local_14,u_user_uId_006ffdb4);
          *(undefined4 *)(param_1 + 0x20) = uVar4;
          *(undefined4 *)(param_1 + 0x24) = extraout_EDX_02;
          (**(code **)(*local_14 + 0x4c))(local_14,u_nick_006ffdcc,&local_138);
          FUN_00405564(PTR_DAT_00787200,local_138);
        }
      }
    }
  }
  else {
    in_stack_fffffe94 = &local_10;
    FUN_00582b5c(local_c,&DAT_006ffd5c,&LAB_006ffd44,in_stack_fffffe94,1);
    if (local_10 != 0) {
      FUN_00405374(local_118,s_yyyy_mm_dd_006ffd6c);
      local_11f = 0x2d;
      FUN_00405374(local_108,s_HH_MM_SS_006ffd80);
      local_11e = 0x3a;
      uVar4 = *(undefined4 *)PTR_DAT_00786710;
      pcVar7 = FUN_00765e04;
      uVar6 = 0;
      uVar5 = 0;
      FUN_006e7914(PTR_DAT_006cc700);
      FUN_00411b34(local_10,local_124);
      uVar3 = FUN_004ad598();
      FUN_00582888(uVar3,0,0,uVar5,uVar6,pcVar7,uVar4);
    }
    local_5 = 1;
    FUN_004055e8(&local_12c,&LAB_006ffd94,local_c);
    FUN_006d28f8(PTR_DAT_006cc754,local_12c,0xff);
  }
  *in_FS_OFFSET = (int)in_stack_fffffe94;
  FUN_00407300(&local_14,in_stack_fffffe94,&local_c);
  puVar1 = puStack_158;
  *in_FS_OFFSET = 1;
  puStack_158 = &LAB_006ffc92;
  iStack_15c = 0x6ffc3b;
  FUN_004059e8(&local_138,1,puVar1);
  iStack_15c = 0x6ffc4b;
  FUN_00405300(&local_134,3);
  iStack_15c = 0x6ffc56;
  FUN_004059e8(&local_128);
  iStack_15c = 0x6ffc67;
  FUN_00405f08(local_124,PTR_DAT_0040c508);
  iStack_15c = 0x6ffc75;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  iStack_15c = 0x6ffc7d;
  FUN_00407300(&local_14);
  iStack_15c = 0x6ffc8a;
  FUN_00405300(&local_10,2);
  return;
}

