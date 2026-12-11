// rea decompile_all
// name: FUN_00539e28
// address: 0x539e28
// body: available
// range: 0x539e28-0x539f1b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00539e28(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  HWND hWnd;
  uint uVar5;
  int iVar6;
  undefined1 auStack_20 [4];
  int local_1c;
  
  if (*(int *)(param_1 + 0x280) == 0) {
    iVar6 = *(int *)(param_1 + 0x23c);
    if (((iVar6 == 0) || (*(int *)(iVar6 + 0x7c) == 0)) ||
       (*(char *)(*(int *)(iVar6 + 0x7c) + 0x24) == '\0')) {
      iVar6 = 0;
    }
    else {
      iVar6 = FUN_004d7ad8(*(undefined4 *)(iVar6 + 0x7c),1,0);
    }
    FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar1 = FUN_00532224();
    FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar2 = FUN_0053223c();
    iVar3 = FUN_00532308(param_1,1);
    iVar4 = -0x10;
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    uVar5 = GetWindowLongA(hWnd,iVar4);
    iVar6 = ((iVar1 - iVar2) - iVar3 * (uint)((uVar5 & 0x800000) == 0x800000)) - iVar6;
  }
  else {
    iVar1 = FUN_00532494(param_1,1);
    iVar2 = FUN_00539f1c(param_1);
    iVar3 = FUN_0053a60c(param_1);
    iVar6 = *(int *)(*(int *)(param_1 + 0x264) + 0x16c);
    FUN_0053d1fc(param_1,auStack_20);
    iVar4 = FUN_0053a60c(param_1);
    iVar6 = iVar1 + iVar2 * iVar3 + iVar6 + local_1c + (uint)(iVar4 != 0);
  }
  return iVar6;
}

