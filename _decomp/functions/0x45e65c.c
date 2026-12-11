// rea decompile_all
// name: FUN_0045e65c
// address: 0x45e65c
// body: available
// range: 0x45e65c-0x45e761 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e65c(UINT param_1,UINT *param_2)

{
  UINT UVar1;
  COLORREF CVar2;
  
  if (*(int *)(param_1 + 0x180) == 0) {
    FUN_0045b5e8(param_1,param_2);
  }
  else {
    if ((*param_2 == 0x7b) && (*(int *)(param_1 + 0x30) != 0)) {
      UVar1 = FUN_0045b388(*(undefined4 *)(param_1 + 0x30),0x7b,param_2[1],param_2[2]);
      param_2[3] = UVar1;
      if (UVar1 != 0) {
        return;
      }
    }
    UVar1 = *param_2;
    if (UVar1 - 0x132 < 7) {
      UVar1 = SendMessageA((HWND)param_2[2],UVar1 + 0xbc00,param_2[1],(LPARAM)param_2[2]);
      param_2[3] = UVar1;
    }
    else if (UVar1 - 0xbd32 < 7) {
      CVar2 = FUN_004358a0(*(undefined4 *)(*(int *)(param_1 + 0x68) + 0x18));
      SetTextColor((HDC)param_2[1],CVar2);
      FUN_00436524(*(undefined4 *)(param_1 + 0x170));
      CVar2 = FUN_004358a0();
      SetBkColor((HDC)param_2[1],CVar2);
      UVar1 = FUN_00436560(*(undefined4 *)(param_1 + 0x170));
      param_2[3] = UVar1;
    }
    else if (UVar1 == DAT_0078aea4) {
      param_2[3] = param_1;
    }
    else {
      UVar1 = CallWindowProcA(*(WNDPROC *)(param_1 + 0x174),*(HWND *)(param_1 + 0x180),UVar1,
                              param_2[1],param_2[2]);
      param_2[3] = UVar1;
    }
    if (*param_2 == 0xc) {
      FUN_00459d50(param_1,0xc,param_2[1],param_2[2]);
    }
  }
  return;
}

