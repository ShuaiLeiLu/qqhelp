// rea decompile_all
// name: FUN_005b02f4
// address: 0x5b02f4
// body: available
// range: 0x5b02f4-0x5b040b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_005b02f4(int param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  int local_14;
  undefined1 local_10;
  
  if (-1 < param_2) {
    iVar2 = FUN_00406858(param_1);
    if (param_2 <= iVar2 + -1) goto LAB_005b0340;
  }
  local_20 = 0;
  local_24 = param_2;
  local_1c = FUN_00406858(param_1);
  local_18 = 0;
  FUN_004125d8(PTR_PTR_005b0014,1,PTR_PTR_00786fd8,1,&local_24);
  FUN_00404c50();
LAB_005b0340:
  uVar1 = *(ushort *)(param_1 + param_2 * 2);
  if ((uVar1 < 0xd800) || (0xdfff < uVar1)) {
    uVar3 = (uint)uVar1;
  }
  else {
    if (0xdbff < uVar1) {
      local_10 = 0;
      local_14 = param_2;
      FUN_004125d8(PTR_PTR_005b007c,1,PTR_PTR_00787430,0,&local_14);
      FUN_00404c50();
    }
    iVar2 = FUN_00406858(param_1);
    if (param_2 == iVar2 + -1) {
      FUN_0041259c(PTR_PTR_005b0158,1,PTR_LAB_00787744);
      FUN_00404c50();
    }
    uVar3 = (uint)*(ushort *)(param_1 + 2 + param_2 * 2);
    if ((uVar3 < 0xdc00) || (0xdfff < uVar3)) {
      local_14 = param_2 + 1;
      local_10 = 0;
      FUN_004125d8(PTR_PTR_005b00ec,1,PTR_PTR_00787134,0,&local_14);
      uVar3 = FUN_00404c50();
    }
    uVar3 = ((uVar1 - 0xd800) * 0x400 | uVar3 - 0xdc00) + 0x10000;
  }
  return uVar3;
}

