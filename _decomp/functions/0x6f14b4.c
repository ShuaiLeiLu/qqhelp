// rea decompile_all
// name: FUN_006f14b4
// address: 0x6f14b4
// body: available
// range: 0x6f14b4-0x6f1581 inclusive
// range: 0x6f158c-0x6f15cf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f14e6 (push 0x6f15d0 followed by fs-segment stack chaining); handler 0x6f15d0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f14f4 (push 0x6f1582 followed by fs-segment stack chaining); handler 0x6f1582 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f14b4(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined4 *puVar3;
  int iStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_74 = (undefined1 *)0x6f14db;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = &LAB_006f15d0;
  puStack_7c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_7c;
  puStack_84 = &LAB_006f1582;
  iStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_88;
  puStack_80 = local_5c + 0x58;
  puStack_74 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCCheckSG_006f1628,
               s_http___nc__s_qq_com_cgi_bin_cgi__006f15e8);
  local_54 = *(undefined4 *)(param_1 + 0x20);
  local_50 = *(undefined4 *)(param_1 + 0x24);
  local_4c = *(undefined4 *)(param_1 + 0x28);
  local_48 = *(undefined4 *)(param_1 + 0x2c);
  puVar3 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xf),local_5c,puVar3,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  FUN_0040d194(&local_64);
  iVar2 = FUN_004058e0(local_64,local_8);
  if (iVar2 == 0) {
    FUN_006f1848(param_1);
  }
  iVar2 = iStack_88;
  *in_FS_OFFSET = (int)puVar3;
  iStack_88 = 0x6f1594;
  FUN_00407300(&local_c,puVar3,iVar2);
  puVar1 = puStack_7c;
  *in_FS_OFFSET = (int)puStack_84;
  puStack_7c = &LAB_006f15d7;
  puStack_80 = (undefined1 *)0x6f15a9;
  FUN_004052dc(&local_64,puStack_84,puVar1);
  puStack_80 = (undefined1 *)0x6f15b1;
  FUN_004059e8(&local_60);
  puStack_80 = (undefined1 *)0x6f15bf;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x6f15c7;
  FUN_00407300(&local_c);
  puStack_80 = (undefined1 *)0x6f15cf;
  FUN_004052dc(&local_8);
  return;
}

