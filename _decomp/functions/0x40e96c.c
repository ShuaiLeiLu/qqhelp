// rea decompile_all
// name: FUN_0040e96c
// address: 0x40e96c
// body: available
// range: 0x40e96c-0x40ea38 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040e96c(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 local_100c [8];
  undefined4 *puStack_1004;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar3 = 0x1000;
  puStack_1004 = param_1;
  local_c = param_3;
  local_8 = param_2;
  iVar1 = FUN_0040559c(param_2);
  if (iVar1 < 0xc00) {
    uVar2 = FUN_0040559c(local_8);
    iVar1 = FUN_0040e464(local_100c,0xfff,local_8,param_4,param_5,local_c,uVar2);
  }
  else {
    iVar3 = FUN_0040559c(local_8);
    iVar1 = iVar3;
  }
  if (iVar1 < iVar3 + -1) {
    FUN_004053cc(param_1,local_100c,iVar1);
  }
  else {
    while (iVar3 + -1 <= iVar1) {
      iVar3 = iVar3 * 2;
      FUN_004052dc(param_1);
      FUN_00405928(param_1,iVar3);
      uVar2 = FUN_0040559c(local_8);
      iVar1 = FUN_0040e464(*param_1,iVar3 + -1,local_8,param_4,param_5,local_c,uVar2);
    }
    FUN_00405928(param_1,iVar1);
  }
  return;
}

