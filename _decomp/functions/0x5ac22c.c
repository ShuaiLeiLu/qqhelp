// rea decompile_all
// name: FUN_005ac22c
// address: 0x5ac22c
// body: available
// range: 0x5ac22c-0x5ac33b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac248 (push 0x5ac33c followed by fs-segment stack chaining); handler 0x5ac33c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ac22c(undefined4 param_1,int *param_2,undefined4 param_3,ushort param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_28 = &LAB_005ac33c;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uVar2 = (uint)param_4;
  FUN_005ac020(param_1,param_2,param_3,1);
  (**(code **)(*param_2 + 0xb0))(param_2,&local_8,8);
  cVar1 = *(char *)(local_8 + 1);
  if (cVar1 != 'Z') {
    if (cVar1 == '[') {
      FUN_004077e0(PTR_PTR_00786e40,&local_c);
      FUN_00594e4c(PTR_PTR_005a706c,1,local_c);
      FUN_00404c50();
    }
    else if (cVar1 == '\\') {
      FUN_004077e0(PTR_PTR_007867b8,&local_10);
      FUN_00594e4c(PTR_PTR_005a70d4,1,local_10);
      FUN_00404c50();
    }
    else if (cVar1 == ']') {
      FUN_004077e0(PTR_PTR_00787108,&local_14);
      FUN_00594e4c(PTR_PTR_005a7140,1,local_14);
      FUN_00404c50();
    }
    else {
      FUN_004077e0(PTR_PTR_00787104,&local_18);
      FUN_00594e4c(PTR_PTR_005a71ac,1,local_18);
      FUN_00404c50();
    }
  }
  *in_FS_OFFSET = 0;
  FUN_00405300(&local_18,4,uVar2,&LAB_005ac343);
  FUN_00406b60(&local_8,PTR_DAT_005952f4);
  return;
}

