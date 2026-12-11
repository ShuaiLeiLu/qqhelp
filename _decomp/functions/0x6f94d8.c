// rea decompile_all
// name: FUN_006f94d8
// address: 0x6f94d8
// body: available
// range: 0x6f94d8-0x6f975c inclusive
// range: 0x6f9767-0x6f97bc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f9518 (push 0x6f97bd followed by fs-segment stack chaining); handler 0x6f97bd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f952f (push 0x6f975d followed by fs-segment stack chaining); handler 0x6f975d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006f9634) */

void FUN_006f94d8(int param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined4 local_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [32];
  int local_4c;
  int local_48;
  int local_34;
  int local_30;
  int local_1c;
  int local_18;
  int *local_14;
  undefined4 local_10;
  char local_9;
  undefined4 local_8;
  
  local_80 = 0;
  local_78 = 0;
  local_7c = 0;
  local_74 = 0;
  local_70 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_90 = (undefined1 *)0x6f950d;
  local_8 = param_2;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_006f97bd;
  local_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_98;
  local_9 = '\0';
  local_18 = 0;
  puStack_a0 = &LAB_006f975d;
  uStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a4;
  local_48 = local_8 >> 0x1f;
  local_4c = local_8;
  if (*(char *)(param_1 + 0x154) == '\0') {
    if (param_3 < 1) {
      *in_FS_OFFSET = uStack_a4;
      puStack_9c = local_6c + 0x68;
      puStack_90 = local_6c + 0x68;
    }
    else {
      puStack_9c = local_6c + 0x68;
      puStack_90 = local_6c + 0x68;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BuySeed_006f982c,
                   s_http___farm__s_qq_com_cgi_bin_cg_006f97d8);
      if (10000 < param_3) {
        local_18 = param_3 + -10000;
        param_3 = 10000;
      }
      local_1c = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,local_8);
      if (local_1c == 0) {
        *in_FS_OFFSET = uStack_a4;
      }
      else if (*(char *)(local_1c + 0x154) == '\0') {
        local_30 = param_3 >> 0x1f;
        local_34 = param_3;
        FUN_006ebda4(param_1,CONCAT22((short)(param_3 >> 0x1f),1),local_6c,&local_10,1);
        FUN_00405b74(&local_70,local_10);
        FUN_005e5b04(local_70,&local_14);
        (**(code **)(*local_14 + 0x34))(local_14,u_ecode_006f9838);
        if ((extraout_EDX == 0) || (-1 < extraout_EDX)) {
          local_9 = '\x01';
        }
        else {
          local_34 = 1;
          local_30 = 0;
          FUN_006ebda4(param_1,1,local_6c,&local_10,1);
          FUN_00405b74(&local_74,local_10);
          FUN_005e5b04(local_74,&local_14);
          FUN_0072bc60(DAT_0078dc08,1);
          FUN_0040d0a8(local_8,&local_7c);
          FUN_0040565c(&local_78,3);
          FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
          if ((*(char *)(local_1c + 0x7e) == '\0') ||
             (iVar2 = FUN_004058e0(&DAT_006f98a4,local_10), iVar2 != 0)) {
            if (*(char *)(local_1c + 0x7f) != '\0') {
              (**(code **)(*local_14 + 0x4c))(local_14,u_direction_006f98fc,&local_80);
              iVar2 = FUN_00405d80(&DAT_006f9914,local_80);
              if (0 < iVar2) {
                FUN_006d28f8(PTR_DAT_006cc754,&DAT_006f9934,0xff);
              }
            }
          }
          else {
            FUN_006d28f8(PTR_DAT_006cc754,&DAT_006f98c4,0xff);
          }
        }
        FUN_006d2aac(PTR_DAT_006cc754,1,local_6c,local_14);
        if (local_9 != '\0') {
          FUN_006f94d8(param_1,local_8,local_18);
        }
        puVar1 = puStack_9c;
        *in_FS_OFFSET = uStack_a4;
        puStack_9c = (undefined1 *)0x6f976f;
        FUN_00407300(&local_14,uStack_a4,puVar1);
      }
      else {
        FUN_0070b24c(param_1,local_8,param_3);
        FUN_006f94d8(param_1,local_8,local_18);
        *in_FS_OFFSET = uStack_a4;
      }
    }
  }
  else {
    *in_FS_OFFSET = uStack_a4;
    puStack_9c = local_6c + 0x68;
    puStack_90 = local_6c + 0x68;
  }
  puVar1 = puStack_90;
  *in_FS_OFFSET = local_98;
  puStack_90 = &LAB_006f97c4;
  puStack_94 = (undefined1 *)0x6f9784;
  FUN_004059e8(&local_80,local_98,puVar1);
  puStack_94 = (undefined1 *)0x6f9791;
  FUN_00405300(&local_7c,2);
  puStack_94 = (undefined1 *)0x6f979e;
  FUN_00405a00(&local_74,2);
  puStack_94 = (undefined1 *)0x6f97ac;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x6f97b4;
  FUN_00407300(&local_14);
  puStack_94 = (undefined1 *)0x6f97bc;
  FUN_004052dc(&local_10);
  return;
}

