// rea decompile_all
// name: FUN_0070b24c
// address: 0x70b24c
// body: available
// range: 0x70b24c-0x70b4bd inclusive
// range: 0x70b4c8-0x70b538 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70b283 (push 0x70b539 followed by fs-segment stack chaining); handler 0x70b539 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70b291 (push 0x70b4be followed by fs-segment stack chaining); handler 0x70b4be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0070b2bb) */
/* WARNING: Removing unreachable block (ram,0x0070b2c8) */
/* WARNING: Removing unreachable block (ram,0x0070b2d6) */
/* WARNING: Removing unreachable block (ram,0x0070b369) */
/* WARNING: Removing unreachable block (ram,0x0070b404) */
/* WARNING: Removing unreachable block (ram,0x0070b457) */
/* WARNING: Removing unreachable block (ram,0x0070b468) */
/* WARNING: Removing unreachable block (ram,0x0070b415) */
/* WARNING: Removing unreachable block (ram,0x0070b372) */
/* WARNING: Removing unreachable block (ram,0x0070b4b4) */

void FUN_0070b24c(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 local_8c [16];
  undefined1 local_7c [4];
  undefined1 local_78 [8];
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined1 local_68 [4];
  undefined1 local_64 [44];
  undefined4 local_38;
  undefined1 *local_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 local_10 [4];
  undefined4 local_c;
  undefined4 local_8;
  
  iVar1 = 0x10;
  do {
    local_c = 0;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  LOCK();
  UNLOCK();
  puStack_24 = (undefined1 *)0x70b278;
  local_8 = param_2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_34 = &LAB_0070b4be;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  if (*(char *)(param_1 + 0x154) == '\0') {
    *in_FS_OFFSET = local_38;
  }
  else {
    *in_FS_OFFSET = local_38;
  }
  *in_FS_OFFSET = local_2c;
  puStack_24 = &LAB_0070b540;
  local_28 = 0x70b4ed;
  puStack_30 = local_10 + 0xc;
  FUN_00405300(local_8c,4,local_10 + 0xc);
  local_28 = 0x70b4f5;
  FUN_004059e8(local_7c);
  local_28 = 0x70b502;
  FUN_00405300(local_78,2);
  local_28 = 0x70b50a;
  FUN_004059e8(local_70);
  local_28 = 0x70b512;
  FUN_004052dc(local_6c);
  local_28 = 0x70b51a;
  FUN_004059e8(local_68);
  local_28 = 0x70b528;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  local_28 = 0x70b530;
  FUN_00407300(local_10);
  local_28 = 0x70b538;
  FUN_004052dc(&local_c);
  return;
}

