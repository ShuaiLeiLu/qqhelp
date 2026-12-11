// rea decompile_all
// name: FUN_00504878
// address: 0x504878
// body: available
// range: 0x504878-0x50495b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00504878(int param_1,char param_2)

{
  int iVar1;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar2 = extraout_DL;
  }
  FUN_00490aa0(param_1,0);
  iVar1 = FUN_0056d734(PTR_PTR_0056b1c0,1,param_1,1);
  *(int *)(param_1 + 0x288) = iVar1;
  *(undefined4 *)(iVar1 + 0x50) = 0x8d;
  *(undefined1 *)(param_1 + 0x28c) = DAT_0050495c;
  *(undefined1 *)(param_1 + 0x28d) = 0;
  *(undefined1 *)(param_1 + 0x2a0) = 1;
  *(undefined1 *)(param_1 + 0x2a1) = 1;
  *(undefined4 *)(param_1 + 0x2a4) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x2a8) = 0xffffffff;
  *(undefined1 *)(param_1 + 0x2ac) = 0;
  *(undefined1 *)(param_1 + 0x2ad) = 0;
  *(undefined1 *)(param_1 + 0x2d0) = 1;
  *(undefined1 *)(param_1 + 0x2d1) = 2;
  *(undefined4 *)(param_1 + 0x2d4) = 6;
  *(undefined4 *)(param_1 + 0x2dc) = 3;
  *(undefined1 *)(param_1 + 0x2d8) = 0;
  *(undefined4 *)(param_1 + 0x2e8) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x2e0) = 0;
  *(undefined4 *)(param_1 + 0x2e4) = 0xffffffff;
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

