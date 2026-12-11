// rea decompile_all
// name: FUN_00530680
// address: 0x530680
// body: available
// range: 0x530680-0x5307a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00530680(int param_1,int param_2,undefined4 param_3,int param_4,int param_5,char param_6)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 0x20) == 0) {
    if (param_5 == 0) {
      if (param_4 == 0) {
        return;
      }
      iVar1 = FUN_0054c34c(PTR_PTR_0052eb48,1,*(undefined4 *)PTR_DAT_007870d0);
      *(int *)(param_1 + 0x20) = iVar1;
      *(undefined4 *)(iVar1 + 0x48) = *(undefined4 *)(param_4 + 0xbc);
      *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(param_4 + 0x54);
      *(undefined4 *)(iVar1 + 0x4c) = *(undefined4 *)(param_4 + 0x6c);
    }
    else {
      iVar1 = FUN_0054c34c(PTR_PTR_0052eb48,1,param_5);
      *(int *)(param_1 + 0x20) = iVar1;
      *(undefined4 *)(iVar1 + 0x48) = *(undefined4 *)(param_5 + 0x280);
      uVar2 = FUN_00460b1c(*(undefined4 *)(param_5 + 0x264));
      iVar1 = *(int *)(param_1 + 0x20);
      *(undefined4 *)(iVar1 + 0x50) = uVar2;
      *(undefined4 *)(iVar1 + 0x4c) = *(undefined4 *)(param_5 + 0xc0);
    }
    if (*(int *)(param_1 + 0x20) != 0) {
      FUN_00451b1c(*(int *)(param_1 + 0x20),0);
      iVar1 = *(int *)(param_1 + 0x20);
      *(int *)(iVar1 + 0x54) = param_1;
      *(undefined4 *)(iVar1 + 100) = param_3;
      FUN_00451b2c(iVar1,0xc);
      FUN_0054ccf0(*(undefined4 *)(param_1 + 0x20),param_2,1);
    }
  }
  else {
    if (param_6 != '\0') {
      *(int *)(*(int *)(param_1 + 0x20) + 0x5c) = param_2;
    }
    iVar1 = *(int *)(param_1 + 0x20);
    *(undefined4 *)(iVar1 + 100) = param_3;
    *(char *)(iVar1 + 0x60) = param_6;
    FUN_00451b1c(iVar1,1);
    if (param_2 == 2) {
      iVar1 = *(int *)(param_1 + 0x20);
      *(undefined4 *)(iVar1 + 0x58) = param_3;
      FUN_00414340(iVar1 + 0x6c);
      FUN_00414340(*(int *)(param_1 + 0x20) + 0x68);
      FUN_0054c58c(*(undefined4 *)(param_1 + 0x20));
      FUN_0054c630(*(undefined4 *)(param_1 + 0x20));
    }
  }
  return;
}

