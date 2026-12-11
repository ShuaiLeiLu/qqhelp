// rea decompile_all
// name: FUN_004d7ef8
// address: 0x4d7ef8
// body: available
// range: 0x4d7ef8-0x4d8011 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004d7ef8(int param_1,int *param_2,int *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  int nDenominator;
  int iVar3;
  int iVar4;
  int local_1c;
  
  iVar4 = 0;
  iVar3 = 0;
  iVar1 = FUN_004d7ad8(param_1,0,0);
  if (*(short *)(param_1 + 0x1a) == 0) {
    iVar2 = param_2[2] - *param_2;
    local_1c = *param_2;
  }
  else {
    iVar2 = param_2[3] - param_2[1];
    local_1c = param_2[1];
  }
  nDenominator = (*(int *)(param_1 + 0x31) - *(int *)(param_1 + 0x2d)) + 1;
  iVar2 = iVar2 + iVar1 * -2;
  if (*(int *)(param_1 + 0x35) == 0) {
    iVar3 = FUN_0043db50(iVar1,*(undefined4 *)(param_1 + 0x1c));
  }
  else if (0 < nDenominator) {
    iVar3 = MulDiv(*(int *)(param_1 + 0x35),iVar2,nDenominator);
  }
  if ((iVar1 == 0) && (iVar3 < 0x13)) {
    iVar3 = 0x13;
  }
  else if (iVar3 < *(int *)(param_1 + 0x1c)) {
    iVar3 = *(int *)(param_1 + 0x1c);
  }
  if (0 < nDenominator) {
    if (*(int *)(param_1 + 0x39) != 0) {
      *(int *)(param_1 + 0x39) = *(int *)(param_1 + 0x39);
    }
    iVar4 = FUN_0043db50(1,*(undefined4 *)(param_1 + 0x35));
    iVar4 = MulDiv(*(int *)(param_1 + 0x39) - *(int *)(param_1 + 0x2d),iVar2 - iVar3,
                   nDenominator - iVar4);
    if (iVar4 < 0) {
      iVar4 = 0;
    }
    if (iVar2 - iVar3 <= iVar4) {
      iVar4 = iVar2 - iVar3;
    }
  }
  *param_4 = iVar4 + local_1c + iVar1;
  *param_3 = iVar3;
  return 1;
}

