// rea decompile_all
// name: FUN_004fea60
// address: 0x4fea60
// body: available
// range: 0x4fea60-0x4febea inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004fea60(int param_1,char param_2)

{
  undefined4 uVar1;
  char extraout_DL;
  char cVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 auStack_20 [12];
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar2 = extraout_DL;
  }
  FUN_0046ef10(param_1,0);
  uVar1 = FUN_004fea14(*(undefined4 *)PTR_DAT_007866fc,s_miRestore_004febf4);
  *(undefined4 *)(param_1 + 0x7c) = uVar1;
  FUN_0046c984(*(undefined4 *)(param_1 + 0x34),uVar1,auStack_20 + 0x1c);
  uVar1 = FUN_004fea14(*(undefined4 *)PTR_DAT_007864dc,s_miMove_004fec08);
  *(undefined4 *)(param_1 + 0x80) = uVar1;
  FUN_0046c984(*(undefined4 *)(param_1 + 0x34),uVar1,auStack_20 + 0x1c);
  uVar1 = FUN_004fea14(*(undefined4 *)PTR_DAT_00787094,s_miSize_004fec18);
  *(undefined4 *)(param_1 + 0x84) = uVar1;
  FUN_0046c984(*(undefined4 *)(param_1 + 0x34),uVar1,auStack_20 + 0x1c);
  uVar1 = FUN_004fea14(*(undefined4 *)PTR_DAT_00786c50,s_miMinimize_004fec28);
  *(undefined4 *)(param_1 + 0x88) = uVar1;
  FUN_0046c984(*(undefined4 *)(param_1 + 0x34),uVar1,auStack_20 + 0x1c);
  uVar1 = FUN_004fea14(*(undefined4 *)PTR_DAT_00786b90,s_miMaximize_004fec3c);
  *(undefined4 *)(param_1 + 0x8c) = uVar1;
  FUN_0046c984(*(undefined4 *)(param_1 + 0x34),uVar1,auStack_20 + 0x1c);
  uVar1 = FUN_004fea14(*(undefined4 *)PTR_DAT_00786da4,s_miClose_004fec50);
  *(undefined4 *)(param_1 + 0x90) = uVar1;
  FUN_0046c984(*(undefined4 *)(param_1 + 0x34),uVar1,auStack_20 + 0x1c);
  FUN_0046d7fc(*(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x8c));
  FUN_0046c63c(*(undefined4 *)(param_1 + 0x90),CONCAT22(extraout_var,0x8073));
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_24;
  }
  return param_1;
}

