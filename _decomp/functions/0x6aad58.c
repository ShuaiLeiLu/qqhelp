// rea decompile_all
// name: FUN_006aad58
// address: 0x6aad58
// body: available
// range: 0x6aad58-0x6aad95 inclusive
// range: 0x6aaf58-0x6aafcb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aad78 (push 0x6aafcc followed by fs-segment stack chaining); handler 0x6aafcc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aad86 (push 0x6aaf46 followed by fs-segment stack chaining); handler 0x6aaf46 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006aad58(undefined4 param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 local_3c [4];
  undefined1 local_38 [8];
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_c [2];
  undefined1 auStack_a [2];
  undefined4 local_8;
  
  local_28 = auStack_a + 6;
  iVar1 = 7;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_006aaf46;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = uStack_24;
  local_1c = &LAB_006aafd3;
  local_20 = 0x6aaf6d;
  local_8 = param_1;
  FUN_004052dc(local_3c,uStack_24,auStack_a + 6);
  local_20 = 0x6aaf80;
  FUN_00405f54(local_38,PTR_DAT_005e53f8,2);
  local_20 = 0x6aaf88;
  FUN_004059e8(&local_30);
  local_20 = 0x6aaf90;
  FUN_004052dc(&local_2c);
  local_20 = 0x6aafa3;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,2);
  local_20 = 0x6aafab;
  FUN_004059e8(&local_20);
  local_20 = 0x6aafb3;
  FUN_004052dc(&local_1c);
  local_20 = 0x6aafbb;
  FUN_004052dc(local_c + -8);
  local_20 = 0x6aafc3;
  FUN_00407300(local_c + -4);
  local_20 = 0x6aafcb;
  FUN_004052dc(local_c);
  return;
}

