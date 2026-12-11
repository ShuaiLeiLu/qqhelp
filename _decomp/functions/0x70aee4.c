// rea decompile_all
// name: FUN_0070aee4
// address: 0x70aee4
// body: available
// range: 0x70aee4-0x70b0c1 inclusive
// range: 0x70b0cc-0x70b12c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70af26 (push 0x70b12d followed by fs-segment stack chaining); handler 0x70b12d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70af34 (push 0x70b0c2 followed by fs-segment stack chaining); handler 0x70b0c2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070aee4(int param_1,int param_2,int param_3)

{
  int iVar1;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined *puVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_2c;
  int local_28;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_7c = 0;
  local_78 = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_8c = (undefined1 *)0x70af1b;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_0070b12d;
  local_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_94;
  puStack_9c = &LAB_0070b0c2;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  if (*(char *)(param_1 + 0x154) == '\0') {
    if (param_3 < 1) {
      *in_FS_OFFSET = uStack_a0;
      puStack_98 = local_64 + 0x60;
      puStack_8c = local_64 + 0x60;
    }
    else {
      puStack_98 = local_64 + 0x60;
      puStack_8c = local_64 + 0x60;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCBuyDQ_0070b180,
                   s_http___farm_qzone_qq_com_cgi_bin_0070b144);
      local_54 = 0;
      local_50 = 0;
      local_5c = 0;
      local_58 = 0;
      local_3c = 0x17;
      local_38 = 0;
      local_40 = param_2 >> 0x1f;
      local_28 = param_3 >> 0x1f;
      local_44 = param_2;
      local_2c = param_3;
      FUN_006ebda4(param_1,CONCAT22((short)(param_3 >> 0x1f),0xd6),local_64,&local_8,1);
      FUN_00405b74(&local_68,local_8);
      FUN_005e5b04(local_68,&local_c);
      iVar1 = (**(code **)(*local_c + 0x34))(local_c,u_code_0070b18c);
      if ((extraout_EDX == 0) && (iVar1 == 1)) {
        local_10 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,param_2);
        if (local_10 != 0) {
          puVar6 = &LAB_0070b1a0;
          uVar5 = *(undefined4 *)(local_10 + 4);
          puVar4 = &DAT_0070b1c4;
          FUN_0040d0a8(param_3,&local_78);
          puVar2 = &DAT_0070b1d0;
          uVar3 = local_78;
          FUN_0040565c(&local_74,5);
          FUN_00405b74(&local_70,local_74);
          (**(code **)(*local_c + 0x4c))
                    (local_c,u_coupon_0070b1dc,&local_7c,&local_70,puVar2,uVar3,puVar4,uVar5);
          FUN_00405ba0(puVar6,local_7c);
          FUN_00405564(&local_6c,local_70);
          FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
        }
      }
      else {
        iVar1 = FUN_004058e0(&DAT_0070b1f4,local_8);
        if (0 < iVar1) {
          FUN_006d28f8(PTR_DAT_006cc754,&DAT_0070b208,0xff);
          FUN_0072bc60(param_1,1);
        }
      }
      puVar6 = puStack_98;
      *in_FS_OFFSET = uStack_a0;
      puStack_98 = (undefined1 *)0x70b0d4;
      FUN_00407300(&local_c,uStack_a0,puVar6);
    }
  }
  else {
    *in_FS_OFFSET = uStack_a0;
    puStack_98 = local_64 + 0x60;
    puStack_8c = local_64 + 0x60;
  }
  puVar6 = puStack_8c;
  *in_FS_OFFSET = local_94;
  puStack_8c = &LAB_0070b134;
  puStack_90 = (undefined1 *)0x70b0e9;
  FUN_004059e8(&local_7c,local_94,puVar6);
  puStack_90 = (undefined1 *)0x70b0f6;
  FUN_00405300(&local_78,2);
  puStack_90 = (undefined1 *)0x70b0fe;
  FUN_004059e8(&local_70);
  puStack_90 = (undefined1 *)0x70b106;
  FUN_004052dc(&local_6c);
  puStack_90 = (undefined1 *)0x70b10e;
  FUN_004059e8(&local_68);
  puStack_90 = (undefined1 *)0x70b11c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x70b124;
  FUN_00407300(&local_c);
  puStack_90 = (undefined1 *)0x70b12c;
  FUN_004052dc(&local_8);
  return;
}

