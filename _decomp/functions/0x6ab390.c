// rea decompile_all
// name: FUN_006ab390
// address: 0x6ab390
// body: available
// range: 0x6ab390-0x6ab3d9 inclusive
// range: 0x6ab6fc-0x6ab796 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ab3d2 (push 0x6ab797 followed by fs-segment stack chaining); handler 0x6ab797 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ab390(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 local_90 [12];
  undefined1 local_84 [12];
  undefined1 local_78 [8];
  undefined1 local_70 [4];
  undefined1 local_6c [8];
  undefined1 local_64 [4];
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined1 local_58 [4];
  undefined1 local_54 [44];
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined1 local_10 [2];
  undefined1 auStack_e [2];
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar1 = 0x11;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  LOCK();
  UNLOCK();
  uStack_c = 0;
  uStack_20 = (undefined1 *)0x6ab3b9;
  local_8 = param_2;
  FUN_0040578c(param_2);
  uStack_20 = (undefined1 *)0x6ab3c7;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  *in_FS_OFFSET = uStack_28;
  uStack_20 = &LAB_006ab7a1;
  uStack_24 = 0x6ab719;
  FUN_00405a00(local_90,3,auStack_e + 10);
  uStack_24 = 0x6ab726;
  FUN_00405300(local_84,3);
  uStack_24 = 0x6ab733;
  FUN_00405a00(local_78,2);
  uStack_24 = 0x6ab73b;
  FUN_004052dc(local_70);
  uStack_24 = 0x6ab748;
  FUN_00405a00(local_6c,2);
  uStack_24 = 0x6ab750;
  FUN_004052dc(local_64);
  uStack_24 = 0x6ab758;
  FUN_004059e8(local_60);
  uStack_24 = 0x6ab760;
  FUN_00407300(local_5c);
  uStack_24 = 0x6ab768;
  FUN_004059e8(local_58);
  uStack_24 = 0x6ab776;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  uStack_24 = 0x6ab77e;
  FUN_004052dc(local_10 + -8);
  uStack_24 = 0x6ab786;
  FUN_00407300(local_10 + -4);
  uStack_24 = 0x6ab78e;
  FUN_004052dc(local_10);
  uStack_24 = 0x6ab796;
  FUN_004052dc(&local_8);
  return;
}

