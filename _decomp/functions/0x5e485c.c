// rea decompile_all
// name: FUN_005e485c
// address: 0x5e485c
// body: available
// range: 0x5e485c-0x5e48cc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e4897 (push 0x5e48cd followed by fs-segment stack chaining); handler 0x5e48cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e485c(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  int *in_FS_OFFSET;
  int iStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined4 local_8;
  
  uVar1 = param_4 * 2 + 1;
  if (-1 < (int)uVar1) {
    uVar1 = uVar1 >> 2;
    do {
      uVar1 = uVar1 - 1;
    } while (-1 < (int)uVar1);
  }
  uStack_18 = 0x5e488c;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_1c = &LAB_005e48cd;
  iStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_20;
  uStack_18 = (int)register0x00000010 + -4;
  (**(code **)(*param_1 + 0xa4))
            (param_1,&LAB_005e48ec,local_8,param_4,(int)register0x00000010 + -0x14,param_3,0);
  *in_FS_OFFSET = param_4;
  FUN_004052dc(&local_8,param_4,param_3,&LAB_005e48d4);
  return;
}

