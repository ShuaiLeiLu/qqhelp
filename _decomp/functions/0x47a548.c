// rea decompile_all
// name: FUN_0047a548
// address: 0x47a548
// body: available
// range: 0x47a548-0x47a5ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0047a548(int param_1,int *param_2)

{
  HWND pHVar1;
  int iVar2;
  LRESULT LVar3;
  LONG LVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  if ((0xff < (uint)param_2[1]) && ((uint)param_2[1] < 0x109)) {
    pHVar1 = GetCapture();
    if (pHVar1 == (HWND)0x0) {
      pHVar1 = (HWND)*param_2;
      if ((*(int *)(param_1 + 0x44) == 0) || (pHVar1 != *(HWND *)(*(int *)(param_1 + 0x44) + 0x254))
         ) {
        while( true ) {
          iVar2 = FUN_00457020(pHVar1);
          if ((iVar2 != 0) || (pHVar1 == (HWND)0x0)) break;
          pHVar1 = GetParent(pHVar1);
        }
        if (pHVar1 == (HWND)0x0) {
          pHVar1 = (HWND)*param_2;
        }
      }
      else {
        pHVar1 = (HWND)FUN_00460b1c();
      }
      LVar3 = SendMessageA(pHVar1,param_2[1] + 0xbc00,param_2[2],param_2[3]);
      if (LVar3 != 0) {
        uVar5 = 1;
      }
    }
    else {
      LVar4 = GetWindowLongA(pHVar1,-6);
      if (LVar4 == DAT_00788668) {
        LVar3 = SendMessageA(pHVar1,param_2[1] + 0xbc00,param_2[2],param_2[3]);
        if (LVar3 != 0) {
          uVar5 = 1;
        }
      }
    }
  }
  return uVar5;
}

