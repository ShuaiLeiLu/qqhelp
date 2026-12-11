// rea decompile_all
// name: FUN_0044de90
// address: 0x44de90
// body: available
// range: 0x44de90-0x44df70 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0044de90(int param_1,char param_2)

{
  int iVar1;
  undefined4 uVar2;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar3 = extraout_DL;
  }
  FUN_0045c804(param_1,0);
  if (*PTR_DAT_00786cf4 == '\0') {
    *(undefined4 *)(param_1 + 0x50) = DAT_0044df78;
  }
  else {
    *(undefined4 *)(param_1 + 0x50) = DAT_0044df74;
  }
  FUN_0045996c(param_1,0x79);
  FUN_00459990(param_1,0x61);
  FUN_00460d50(param_1,1);
  FUN_0045a374(param_1,0);
  *(undefined1 *)(param_1 + 0x210) = 1;
  iVar1 = FUN_0040437c(PTR_PTR_00448f88,1);
  *(int *)(param_1 + 0x218) = iVar1;
  *(int *)(iVar1 + 0x10) = param_1;
  uVar2 = FUN_0043667c(PTR_PTR_00454c6c,1);
  *(undefined4 *)(param_1 + 0x228) = uVar2;
  FUN_00458d8c(uVar2,param_1);
  *(undefined4 *)(param_1 + 0x230) = 0x10;
  *(undefined1 *)(param_1 + 0x224) = 1;
  *(undefined1 *)(param_1 + 0x23b) = 1;
  *(undefined4 *)(param_1 + 0x234) = 0xffffffff;
  if (cVar3 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

