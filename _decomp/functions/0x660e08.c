// rea decompile_all
// name: FUN_00660e08
// address: 0x660e08
// body: available
// range: 0x660e08-0x660eed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_00660e08(int *param_1,char param_2,int *param_3)

{
  undefined4 uVar1;
  int *extraout_ECX;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00404724();
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_0065dac8(param_1,0,param_3);
  uVar1 = FUN_0056d940(param_3[0x86]);
  FUN_0056e160(param_1[0x86],uVar1);
  FUN_0056e244(param_1[0x86],s_CHECKBOX_00660ef8);
  (**(code **)(*param_1 + 0x5c))(param_1,0);
  FUN_0065e6f4(param_1,1);
  FUN_00428b94(param_3[0x91],param_1);
  FUN_0045a0d0(param_1,0);
  uVar1 = (**(code **)(*param_3 + 0x50))();
  (**(code **)(*param_1 + 100))(param_1,uVar1);
  FUN_0045a324(param_1,0);
  param_1[0x49] = (int)param_3;
  param_1[0x48] = (int)&LAB_0066129c;
  FUN_00460d50(param_1,0);
  FUN_0056e0fc(param_1[0x86],*(undefined1 *)(param_3[0x86] + 0xc));
  *(char *)(param_1 + 0x8e) = (char)param_3[0x8d];
  (**(code **)(*param_1 + 0x68))(param_1,param_3);
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_1c;
  }
  return param_1;
}

