// rea decompile_all
// name: FUN_006b7c94
// address: 0x6b7c94
// body: available
// range: 0x6b7c94-0x6b7d8d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b7c94(int param_1,char param_2,undefined4 param_3)

{
  HWND pHVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  UINT UVar2;
  WPARAM WVar3;
  LPARAM LVar4;
  
  if (*(char *)(param_1 + 0xe0) == '\0') {
    *(undefined1 *)(param_1 + 0xe0) = 1;
    FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0,param_3,0,0,&DAT_006ad6fc,param_1);
    FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0,extraout_ECX,0,0,&DAT_006adae8,param_1);
    if (*(int *)PTR_DAT_0078692c != 0) {
      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0,extraout_ECX_00,0,0,FUN_0070049c,
                   *(undefined4 *)PTR_DAT_0078692c);
      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0,extraout_ECX_01,0,0,FUN_00708870,
                   *(undefined4 *)PTR_DAT_0078692c);
      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0,extraout_ECX_02,0,0,&LAB_0070f9c0,
                   *(undefined4 *)PTR_DAT_0078692c);
      return;
    }
  }
  else {
    *(char *)(param_1 + 0x108) = param_2;
    if (param_2 == '\0') {
      LVar4 = 1;
      WVar3 = 0;
      UVar2 = 0x80a;
      pHVar1 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
      PostMessageA(pHVar1,UVar2,WVar3,LVar4);
    }
    else {
      LVar4 = 1;
      WVar3 = 1;
      UVar2 = 0x80a;
      pHVar1 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
      PostMessageA(pHVar1,UVar2,WVar3,LVar4);
    }
  }
  return;
}

