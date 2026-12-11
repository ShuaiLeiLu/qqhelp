// rea decompile_all
// name: FUN_0053a448
// address: 0x53a448
// body: available
// range: 0x53a448-0x53a59f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0053a448(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  HWND pHVar7;
  BOOL BVar8;
  int nIndex;
  
  if (*(int *)(param_1 + 0x280) == 0) {
    iVar3 = FUN_00532494(param_1,1);
    if (iVar3 == 0) {
      FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      iVar3 = FUN_00532224();
      FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      iVar4 = FUN_0053223c();
      iVar5 = FUN_005322d8(param_1,1);
      nIndex = -0x10;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      uVar6 = GetWindowLongA(pHVar7,nIndex);
      iVar3 = (iVar3 - iVar4) - iVar5 * (uint)((uVar6 & 0x800000) == 0x800000);
    }
    else {
      FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      iVar4 = FUN_00532224();
      FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      iVar5 = FUN_0053223c();
      iVar3 = FUN_005322d8(param_1,1);
      iVar3 = (iVar4 - iVar5) - iVar3;
    }
  }
  else {
    uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar3 = FUN_00530854(uVar2,*(undefined4 *)(param_1 + 0x280),0);
    iVar4 = FUN_00532494(param_1,1);
    iVar3 = iVar3 + iVar4;
  }
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar8 = IsIconic(pHVar7);
  if (BVar8 != 0) {
    uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar4 = FUN_00530854(uVar2,*(undefined4 *)(param_1 + 0x280),0);
    iVar3 = iVar3 + iVar4;
  }
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
  if ((((cVar1 != '\0') && (*(int *)(param_1 + 0x23c) != 0)) &&
      (*(int *)(*(int *)(param_1 + 0x23c) + 0x7c) != 0)) &&
     (*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x7c) + 0x24) != '\0')) {
    iVar4 = FUN_004d7ad8(*(undefined4 *)(*(int *)(param_1 + 0x23c) + 0x7c),1,0);
    iVar3 = iVar3 - iVar4;
  }
  return iVar3;
}

