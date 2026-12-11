// rea decompile_all
// name: FUN_0061aa00
// address: 0x61aa00
// body: available
// range: 0x61aa00-0x61aaba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0061aa00(int param_1,char param_2)

{
  undefined4 uVar1;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar2 = extraout_DL;
  }
  FUN_00438478(param_1,0);
  uVar1 = FUN_00612e88(PTR_PTR_0060e900,1,param_1);
  *(undefined4 *)(param_1 + 0x2c) = uVar1;
  uVar1 = FUN_0061339c(PTR_PTR_0060e054,1,param_1);
  *(undefined4 *)(param_1 + 0x30) = uVar1;
  uVar1 = FUN_004290d4(PTR_DAT_00426144,1);
  *(undefined4 *)(param_1 + 0x38) = uVar1;
  *(undefined4 *)(param_1 + 0x34) = 0;
  *(undefined2 *)(param_1 + 0x3c) = DAT_00785548;
  *(undefined1 *)(param_1 + 0x3e) = PTR_LAB_00408d05_1_0078554c._0_1_;
  *(undefined4 *)(param_1 + 0x40) = DAT_00785550;
  *(undefined1 *)(param_1 + 0x44) = PTR_LAB_00408cff_1_00785554._0_1_;
  *(undefined1 *)(param_1 + 0x45) = PTR_LAB_00408cff_1_00785558._0_1_;
  *(undefined1 *)(param_1 + 0x58) = PTR_LAB_0078555c._0_1_;
  *(undefined4 *)(param_1 + 0x5c) = DAT_00785560;
  *(undefined4 *)(param_1 + 0x60) = 0x1fffffff;
  *(undefined1 *)(param_1 + 0x28) = 0;
  *(undefined1 *)(param_1 + 0x29) = 0;
  FUN_0061abc0(param_1);
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_18;
  }
  return param_1;
}

