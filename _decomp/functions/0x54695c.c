// rea decompile_all
// name: FUN_0054695c
// address: 0x54695c
// body: available
// range: 0x54695c-0x5469f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x546982 (push 0x5469f4 followed by fs-segment stack chaining); handler 0x5469f4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054695c(int *param_1,char param_2,int param_3)

{
  undefined1 *puVar1;
  int extraout_ECX;
  undefined1 extraout_DL;
  undefined1 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  uStack_8 = 0;
  local_c = 0;
  local_10 = 0;
  uVar2 = 0;
  if (param_2 != '\0') {
    puStack_28 = (undefined1 *)0x546972;
    param_1 = (int *)FUN_00404724();
    param_3 = extraout_ECX;
    uVar2 = extraout_DL;
  }
  uStack_8 = CONCAT13(uVar2,(undefined3)uStack_8);
  puStack_2c = &LAB_005469f4;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  param_1[0x1f] = param_3;
  param_1[0x20] = *(int *)(param_3 + 0x264);
  param_1[0x27] = 0;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0046ef10(param_1,0);
  GetTickCount();
  FUN_0040d194(&local_10);
  FUN_004055e8(&local_c,s_acSysMenu_00546a24,local_10);
  (**(code **)(*param_1 + 0x18))(param_1,local_c);
  FUN_00546f3c(param_1);
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005469fb;
  puStack_2c = (undefined1 *)0x5469f3;
  FUN_00405300(&local_10,2,puVar1);
  return;
}

