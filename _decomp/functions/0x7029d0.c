// rea decompile_all
// name: FUN_007029d0
// address: 0x7029d0
// body: available
// range: 0x7029d0-0x702b7a inclusive
// range: 0x702b85-0x702be0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x702a0d (push 0x702be1 followed by fs-segment stack chaining); handler 0x702be1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x702a1b (push 0x702b7b followed by fs-segment stack chaining); handler 0x702b7b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007029d0(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined *puVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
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
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_88 = (undefined1 *)0x702a02;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_00702be1;
  local_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_90;
  puStack_98 = &LAB_00702b7b;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  if (*(char *)(param_1 + 0x154) == '\0') {
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    puStack_94 = local_64 + 0x60;
    puStack_88 = local_64 + 0x60;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_Unlock_00702c34,
                 s_http___farm_qzone_qq_com_cgi_bin_00702bf8);
    if (param_2 != 0) {
      local_40 = param_2 >> 0x1f;
      local_44 = param_2;
      FUN_006ebda4(DAT_0078dc08,CONCAT22((short)(param_2 >> 0x1f),0xf8),local_64,&local_8,1);
      iVar2 = FUN_004058e0(&DAT_00702c44,local_8);
      if (0 < iVar2) {
        FUN_0072bc60(param_1,1);
        FUN_006d28f8(PTR_DAT_006cc754,&DAT_00702c58,0xff);
      }
      FUN_00405b74(&local_68,local_8);
      FUN_005e5b04(local_68,&local_c);
      iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_code_00702ca4);
      if ((extraout_EDX == 0) && (iVar2 == 1)) {
        local_10 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,param_2);
        if (local_10 != 0) {
          *(undefined1 *)(local_10 + 0x44) = 0;
          puVar5 = &DAT_00702cb8;
          uVar4 = *(undefined4 *)(local_10 + 4);
          puVar3 = &DAT_00702ccc;
          FUN_0040565c(&local_74,3);
          FUN_00405b74(&local_70,local_74);
          (**(code **)(*local_c + 0x4c))(local_c,u_money_00702ce0,&local_78,&local_70,puVar3,uVar4);
          FUN_00405ba0(puVar5,local_78);
          FUN_00405564(&local_6c,local_70);
          FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
        }
      }
    }
    puVar1 = puStack_94;
    *in_FS_OFFSET = uStack_9c;
    puStack_94 = (undefined1 *)0x702b8d;
    FUN_00407300(&local_c,uStack_9c,puVar1);
  }
  else {
    *in_FS_OFFSET = uStack_9c;
    puStack_94 = local_64 + 0x60;
    puStack_88 = local_64 + 0x60;
  }
  puVar1 = puStack_88;
  *in_FS_OFFSET = local_90;
  puStack_88 = &LAB_00702be8;
  puStack_8c = (undefined1 *)0x702ba2;
  FUN_004059e8(&local_78,local_90,puVar1);
  puStack_8c = (undefined1 *)0x702baa;
  FUN_004052dc(&local_74);
  puStack_8c = (undefined1 *)0x702bb2;
  FUN_004059e8(&local_70);
  puStack_8c = (undefined1 *)0x702bba;
  FUN_004052dc(&local_6c);
  puStack_8c = (undefined1 *)0x702bc2;
  FUN_004059e8(&local_68);
  puStack_8c = (undefined1 *)0x702bd0;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x702bd8;
  FUN_00407300(&local_c);
  puStack_8c = (undefined1 *)0x702be0;
  FUN_004052dc(&local_8);
  return;
}

