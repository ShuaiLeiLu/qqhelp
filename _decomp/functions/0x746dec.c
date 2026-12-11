// rea decompile_all
// name: FUN_00746dec
// address: 0x746dec
// body: available
// range: 0x746dec-0x746edb inclusive
// range: 0x746ee6-0x746f26 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x746e20 (push 0x746f27 followed by fs-segment stack chaining); handler 0x746f27 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x746e32 (push 0x746edc followed by fs-segment stack chaining); handler 0x746edc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00746dec(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x746e15;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_00746f27;
  puStack_84 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_84;
  local_5 = 0;
  uVar3 = 1;
  puStack_8c = &LAB_00746edc;
  iStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_90;
  puStack_88 = local_64 + 0x60;
  puStack_7c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeDig_00746f84,
               s_https___nc__s_qq_com_cgi_bin_cgi_00746f40);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = param_2 >> 0x1f;
  puVar4 = &local_c;
  local_44 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0x50),local_64,puVar4,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00746f94,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00746fa4);
  if ((bool)uVar3) {
    local_5 = 1;
    FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0x50),local_64,local_10);
  }
  iVar1 = iStack_90;
  *in_FS_OFFSET = (int)puVar4;
  iStack_90 = 0x746eee;
  FUN_00407300(&local_10,puVar4,iVar1);
  puVar2 = puStack_84;
  *in_FS_OFFSET = (int)puStack_8c;
  puStack_84 = &LAB_00746f2e;
  puStack_88 = (undefined1 *)0x746f08;
  FUN_00405a00(&local_6c,2,puVar2);
  puStack_88 = (undefined1 *)0x746f16;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x746f1e;
  FUN_00407300(&local_10);
  puStack_88 = (undefined1 *)0x746f26;
  FUN_004052dc(&local_c);
  return;
}

