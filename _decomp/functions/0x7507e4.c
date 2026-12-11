// rea decompile_all
// name: FUN_007507e4
// address: 0x7507e4
// body: available
// range: 0x7507e4-0x750987 inclusive
// range: 0x750992-0x750a02 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75081b (push 0x750a03 followed by fs-segment stack chaining); handler 0x750a03 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75082d (push 0x750988 followed by fs-segment stack chaining); handler 0x750988 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00750875) */
/* WARNING: Removing unreachable block (ram,0x00750876) */
/* WARNING: Removing unreachable block (ram,0x00750960) */
/* WARNING: Removing unreachable block (ram,0x00750972) */
/* WARNING: Removing unreachable block (ram,0x007508c3) */
/* WARNING: Removing unreachable block (ram,0x00750977) */

void FUN_007507e4(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 local_8c [8];
  undefined1 local_84 [4];
  undefined1 local_80 [8];
  undefined1 local_78 [12];
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  uint uStack_c;
  undefined4 local_8;
  
  local_14 = 0x10;
  do {
    uStack_c = 0;
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  puStack_24 = (undefined1 *)0x750810;
  local_8 = param_2;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_00750a03;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_c = uStack_c & 0xffffff;
  puStack_34 = &LAB_00750988;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uStack_3c = 0x750846;
  puStack_30 = local_6c + 0x68;
  puStack_24 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeExCrop_00750a64,
               s_https___nc_qzone_qq_com_cgi_bin__00750a1c);
  puVar1 = puStack_30;
  local_48 = local_8 >> 0x1f;
  local_4c = local_8;
  local_58 = 0;
  local_5c = 0;
  local_60 = 0;
  local_64 = 0;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x75099a;
  FUN_00407300(local_6c + 0x54,uStack_38,puVar1);
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00750a0a;
  puStack_28 = (undefined1 *)0x7509b7;
  FUN_00405300(local_8c,2,puVar1);
  puStack_28 = (undefined1 *)0x7509bf;
  FUN_004059e8(local_84);
  puStack_28 = (undefined1 *)0x7509d2;
  FUN_00405f54(local_80,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x7509df;
  FUN_00405a00(local_78,3);
  puStack_28 = (undefined1 *)0x7509ed;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x7509f5;
  FUN_00407300(local_6c + 0x54);
  puStack_28 = (undefined1 *)0x750a02;
  FUN_00405300(&local_14,2);
  return;
}

