// rea decompile_all
// name: FUN_006b25e4
// address: 0x6b25e4
// body: available
// range: 0x6b25e4-0x6b266b inclusive
// range: 0x6b2676-0x6b2699 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b260d (push 0x6b269a followed by fs-segment stack chaining); handler 0x6b269a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b261b (push 0x6b266c followed by fs-segment stack chaining); handler 0x6b266c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b25e4(undefined4 param_1)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  int iStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_40;
  undefined1 local_3c [8];
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 auStack_24 [32];
  
  local_40 = 0;
  puStack_50 = (undefined1 *)0x6b2602;
  FUN_00405e38(local_3c,PTR_DAT_006cc510);
  puStack_54 = &LAB_006b269a;
  puStack_58 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_58;
  puStack_60 = &LAB_006b266c;
  iStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_64;
  puStack_5c = auStack_24 + 0x20;
  puStack_50 = auStack_24 + 0x20;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetTreeGift_006b26f0,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b26b0);
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  puVar2 = &local_40;
  FUN_0069a0c4(param_1,0x23,local_3c,puVar2,1);
  puVar1 = puStack_58;
  *in_FS_OFFSET = (int)puVar2;
  *in_FS_OFFSET = (int)puStack_60;
  puStack_58 = &LAB_006b26a1;
  puStack_5c = (undefined1 *)0x6b268b;
  FUN_004052dc(&local_40,puStack_60,puVar1);
  puStack_5c = (undefined1 *)0x6b2699;
  FUN_00405f08(local_3c,PTR_DAT_006cc510);
  return;
}

