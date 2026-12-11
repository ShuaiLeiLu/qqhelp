// rea decompile_all
// name: FUN_006f10e0
// address: 0x6f10e0
// body: available
// range: 0x6f10e0-0x6f1246 inclusive
// range: 0x6f1251-0x6f1294 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f111a (push 0x6f1295 followed by fs-segment stack chaining); handler 0x6f1295 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1128 (push 0x6f1247 followed by fs-segment stack chaining); handler 0x6f1247 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f10e0(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  undefined2 extraout_var;
  int iVar4;
  undefined2 extraout_var_00;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [60];
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_c = (int *)0x0;
  local_10 = 0;
  puStack_78 = (undefined1 *)0x6f1101;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_78 = (undefined1 *)0x6f110f;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_7c = &LAB_006f1295;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  uVar5 = 1;
  puStack_88 = &LAB_006f1247;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_84 = local_4c + 0x48;
  puStack_78 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_FishSteal_006f12e0,
               s_http___nc__s_qq_com_cgi_bin_cgi__006f12ac);
  local_5c = *(undefined4 *)(param_1 + 0x20);
  local_58 = *(undefined4 *)(param_1 + 0x24);
  local_54 = *(undefined4 *)(param_1 + 0x28);
  local_50 = *(undefined4 *)(param_1 + 0x2c);
  FUN_00405374(local_4c,local_8);
  FUN_00405374(local_64,*(undefined4 *)(param_1 + 0x18));
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xfa),local_64,&local_10);
  FUN_004056e8(local_10,&DAT_006f12f4);
  if (((bool)uVar5) && (iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0xc0)), -1 < iVar3 + -1)) {
    iVar4 = 0;
    do {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x22 + iVar4 * 0x40) = 1;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar3 = FUN_004058e0(&DAT_006f1300,local_10);
  if ((0 < iVar3) && (iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0xc0)), -1 < iVar3 + -1)) {
    iVar4 = 0;
    do {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x20 + iVar4 * 0x40) = 1;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_00405b74(&local_68,local_10);
  FUN_005e5b04(local_68,&local_c);
  piVar2 = local_c;
  FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0xfa),local_64);
  iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_code_006f1314);
  if (extraout_EDX != 0 || iVar3 != 0) {
    FUN_006f4cd4(param_1,local_c);
  }
  *in_FS_OFFSET = piVar2;
  FUN_00407300(&local_c,piVar2,1);
  puVar1 = puStack_84;
  *in_FS_OFFSET = uStack_8c;
  puStack_84 = &LAB_006f129c;
  puStack_88 = (undefined1 *)0x6f126e;
  FUN_004059e8(&local_68,uStack_8c,puVar1);
  puStack_88 = (undefined1 *)0x6f127c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x6f1284;
  FUN_004052dc(&local_10);
  puStack_88 = (undefined1 *)0x6f128c;
  FUN_00407300(&local_c);
  puStack_88 = (undefined1 *)0x6f1294;
  FUN_004052dc(&local_8);
  return;
}

