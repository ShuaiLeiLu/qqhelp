// rea decompile_all
// name: FUN_004cba20
// address: 0x4cba20
// body: available
// range: 0x4cba20-0x4cbb80 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004cba20(int param_1,char param_2)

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
  FUN_0044cef0(param_1,0);
  *(uint *)(param_1 + 0x50) = ~DAT_004cbb84 & *(uint *)(param_1 + 0x50);
  iVar1 = FUN_0056d734(PTR_PTR_0056b324,1,param_1,1);
  *(int *)(param_1 + 0x218) = iVar1;
  *(undefined4 *)(iVar1 + 0x50) = 0x5d;
  *(undefined1 *)(param_1 + 0x224) = DAT_004cbb88;
  *(undefined4 *)(param_1 + 0x220) = 1;
  *(undefined4 *)(param_1 + 0x238) = 0;
  *(undefined1 *)(param_1 + 0x21d) = 0;
  *(undefined4 *)(param_1 + 0x284) = 1;
  *(undefined1 *)(param_1 + 0x23c) = DAT_004cbb8c;
  *(undefined1 *)(param_1 + 0x24d) = 1;
  *(undefined1 *)(param_1 + 0x24e) = 0;
  *(undefined4 *)(param_1 + 0x250) = 6;
  *(undefined1 *)(param_1 + 0x288) = 0;
  FUN_0044cedc(param_1,1);
  *(undefined1 *)(param_1 + 0x21e) = 1;
  *(undefined4 *)(param_1 + 0x254) = 0;
  *(undefined1 *)(param_1 + 0x24f) = 0;
  iVar1 = FUN_0040437c(PTR_DAT_00466fd4,1);
  *(int *)(param_1 + 0x25c) = iVar1;
  *(int *)(iVar1 + 0xc) = param_1;
  *(undefined1 **)(iVar1 + 8) = &LAB_004ce3b4;
  iVar1 = FUN_0040437c(PTR_PTR_004cae94,1);
  *(int *)(param_1 + 0x27c) = iVar1;
  *(int *)(iVar1 + 0x1c) = param_1;
  *(undefined1 **)(iVar1 + 0x18) = &LAB_004ce39c;
  FUN_004052dc(param_1 + 600);
  *(undefined4 *)(param_1 + 0x26c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x270) = 0xffffffff;
  *(undefined1 *)(param_1 + 0x264) = 0;
  *(undefined4 *)(param_1 + 0x274) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x278) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

