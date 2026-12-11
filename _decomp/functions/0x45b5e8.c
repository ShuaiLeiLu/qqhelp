// rea decompile_all
// name: FUN_0045b5e8
// address: 0x45b5e8
// body: available
// range: 0x45b5e8-0x45b673 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045b5e8(int param_1,int *param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  
  iVar1 = *param_2;
  if (iVar1 == 0xc) {
    uVar2 = FUN_0040e000(param_2[2],param_2,param_3,param_3);
    FUN_0040e034(*(undefined4 *)(param_1 + 100));
    *(undefined4 *)(param_1 + 100) = uVar2;
    FUN_00459d50(param_1,*param_2,param_2[1],param_2[2]);
  }
  else if (iVar1 == 0xd) {
    puVar3 = *(undefined **)(param_1 + 100);
    if (puVar3 == (undefined *)0x0) {
      puVar3 = &DAT_0045b674;
    }
    FUN_0040de20(param_2[2],puVar3,param_2[1] + -1);
    iVar1 = FUN_0040ddbc();
    param_2[3] = iVar1;
  }
  else if (iVar1 == 0xe) {
    if (*(int *)(param_1 + 100) == 0) {
      param_2[3] = 0;
    }
    else {
      iVar1 = FUN_0040ddbc(*(int *)(param_1 + 100));
      param_2[3] = iVar1;
    }
  }
  return;
}

