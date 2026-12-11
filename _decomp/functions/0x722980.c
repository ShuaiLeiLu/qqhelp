// rea decompile_all
// name: FUN_00722980
// address: 0x722980
// body: available
// range: 0x722980-0x722a94 inclusive
// range: 0x722a9f-0x722ae7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7229b5 (push 0x722ae8 followed by fs-segment stack chaining); handler 0x722ae8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7229c7 (push 0x722a95 followed by fs-segment stack chaining); handler 0x722a95 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00722980(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_80 [2];
  undefined4 *local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_90 = (undefined1 *)0x7229aa;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_00722ae8;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  local_5 = 0;
  uVar3 = 1;
  puStack_a0 = &LAB_00722a95;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMussleHarvest_00722b4c,
               s_http___nc_qzone_qq_com_cgi_bin_c_00722b04);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puVar5 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,199),local_64,puVar5,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00722b60,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00722b70);
  if ((bool)uVar3) {
    local_5 = 1;
    puVar4 = &local_70;
    local_80[0] = (**(code **)(*local_10 + 0x34))(local_10,u_pearl_00722b78,*local_10,puVar4);
    local_78 = local_80;
    local_74 = 0x10;
    FUN_0040e878(&DAT_00722b8c,&local_78,0,puVar4);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
  }
  iVar1 = iStack_a4;
  *in_FS_OFFSET = (int)puVar5;
  iStack_a4 = 0x722aa7;
  FUN_00407300(&local_10,puVar5,iVar1);
  puVar2 = puStack_98;
  *in_FS_OFFSET = (int)puStack_a0;
  puStack_98 = &LAB_00722aef;
  puStack_9c = (undefined1 *)0x722abc;
  FUN_004052dc(&local_70,puStack_a0,puVar2);
  puStack_9c = (undefined1 *)0x722ac9;
  FUN_00405a00(&local_6c,2);
  puStack_9c = (undefined1 *)0x722ad7;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x722adf;
  FUN_00407300(&local_10);
  puStack_9c = (undefined1 *)0x722ae7;
  FUN_004052dc(&local_c);
  return;
}

