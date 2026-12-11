// rea decompile_all
// name: FUN_00544fdc
// address: 0x544fdc
// body: available
// range: 0x544fdc-0x545057 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00544fdc(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  
  cVar1 = FUN_005314f0(param_1);
  if (cVar1 == '\0') {
    iVar3 = (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  else {
    if ((*(int *)(param_1 + 0x280) == 0) || (*(int *)(param_2 + 4) != -1)) {
      uVar2 = FUN_00533e54(param_1,param_2);
      *(undefined4 *)(param_2 + 4) = uVar2;
    }
    else {
      uVar2 = FUN_0054a2c8(*(int *)(param_1 + 0x280),param_2);
      *(undefined4 *)(param_2 + 4) = uVar2;
    }
    iVar3 = *(int *)(param_2 + 4) + -4;
    if (*(int *)(param_2 + 4) - 2U < 2) {
      FUN_0053621c(param_1,0,1);
      PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
      iVar3 = FUN_0053990c(param_1,(int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10));
    }
  }
  return iVar3;
}

