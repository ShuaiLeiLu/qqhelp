// rea decompile_all
// name: FUN_00662b1c
// address: 0x662b1c
// body: available
// range: 0x662b1c-0x662c16 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_00662b1c(int *param_1,char param_2)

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
  FUN_00570b0c(param_1,0);
  param_1[0x14] = ~DAT_00662c18 & param_1[0x14] | DAT_00662c1c;
  iVar1 = FUN_0066241c(PTR_PTR_00661874,1,param_1);
  param_1[0x8c] = iVar1;
  FUN_0045a0d0(iVar1,0);
  (**(code **)(*(int *)param_1[0x8c] + 0x68))((int *)param_1[0x8c],param_1);
  iVar1 = param_1[0x8c];
  *(int **)(iVar1 + 0x218) = param_1;
  *(int **)(iVar1 + 0x224) = param_1;
  *(undefined4 *)(iVar1 + 0x220) = *(undefined4 *)(*param_1 + 0xf8);
  *(int **)(iVar1 + 0x22c) = param_1;
  *(undefined4 *)(iVar1 + 0x228) = *(undefined4 *)(*param_1 + 0xfc);
  FUN_00662914(iVar1,0);
  FUN_0066292c(param_1[0x8c],0);
  FUN_0045a0d0(param_1[0x8c],1);
  param_1[0x14] = ~DAT_00662c1c & param_1[0x14];
  *(undefined1 *)(param_1 + 0x92) = 0;
  *(undefined1 *)(param_1 + 0x8d) = 1;
  *(undefined1 *)((int)param_1 + 0x249) = 1;
  *(undefined1 *)((int)param_1 + 0x24a) = 1;
  if (cVar2 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

