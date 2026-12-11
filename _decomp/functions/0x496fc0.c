// rea decompile_all
// name: FUN_00496fc0
// address: 0x496fc0
// body: available
// range: 0x496fc0-0x49719e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00496fc0(int *param_1,char param_2)

{
  int iVar1;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00404724();
    cVar2 = extraout_DL;
  }
  FUN_0045c804(param_1,0);
  param_1[0x14] = ~DAT_004971a0 & param_1[0x14] | _DAT_004971a4;
  FUN_0045996c(param_1,0xfa);
  FUN_00459990(param_1,0x96);
  FUN_00497ea8(param_1,1);
  (**(code **)(*param_1 + 0x128))(param_1,0);
  FUN_0045a374(param_1,0);
  FUN_00460d50(param_1,1);
  FUN_00498288(param_1,1);
  FUN_00497f2c(param_1,1);
  FUN_00497ebc(param_1,1);
  iVar1 = FUN_0043667c(PTR_PTR_00454c6c,1);
  param_1[0x84] = iVar1;
  FUN_00458d8c(iVar1,param_1);
  param_1[0x9b] = -1;
  iVar1 = FUN_004957e0(PTR_PTR_0048c60c,1,param_1);
  param_1[0x8f] = iVar1;
  iVar1 = (**(code **)(*param_1 + 0xfc))();
  param_1[0x8b] = iVar1;
  iVar1 = (**(code **)(*param_1 + 0xf8))();
  param_1[0xa3] = iVar1;
  iVar1 = FUN_00496ea4(PTR_PTR_0048c974,1,param_1);
  param_1[0x8d] = iVar1;
  iVar1 = FUN_00429f1c(PTR_PTR_0048c890,1,param_1,PTR_PTR_0048c7e4);
  param_1[0xa4] = iVar1;
  *(undefined1 *)(param_1 + 0xa5) = 0;
  *(undefined1 *)((int)param_1 + 0x295) = 0;
  param_1[0xa8] = 0;
  iVar1 = FUN_0046723c(PTR_PTR_004566f4,1,0x20,0x20);
  param_1[0x89] = iVar1;
  iVar1 = FUN_00471884();
  param_1[0x94] = iVar1;
  iVar1 = FUN_00471884();
  param_1[0x97] = iVar1;
  iVar1 = FUN_0040437c(PTR_DAT_00466fd4,1);
  param_1[0x9f] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  *(code **)(iVar1 + 8) = FUN_00497714;
  iVar1 = FUN_0040437c(PTR_DAT_00466fd4,1);
  param_1[0xa0] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  *(code **)(iVar1 + 8) = FUN_00497714;
  iVar1 = FUN_0040437c(PTR_DAT_00466fd4,1);
  param_1[0xa1] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  *(code **)(iVar1 + 8) = FUN_00497714;
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

