// rea decompile_all
// name: FUN_005442cc
// address: 0x5442cc
// body: available
// range: 0x5442cc-0x54436f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005442cc(int param_1,int param_2)

{
  int iVar1;
  WPARAM wParam;
  undefined2 extraout_var;
  LPARAM lParam;
  
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  if (*(int *)(param_2 + 0xc) == 0) {
    iVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    if ((iVar1 == *(int *)PTR_DAT_0078718c) && (*PTR_PTR_00786874 == '\0')) {
      *PTR_PTR_00786874 = 1;
      iVar1 = *(int *)(param_2 + 8);
      if ((iVar1 != 0) && ((*(int *)(param_2 + 4) == 7 && (**(int **)(iVar1 + 8) == 0xa400)))) {
        FUN_00408b14(*(int *)PTR_DAT_00786e3c + 0xd0,*(undefined4 *)(iVar1 + 8),0x77b6);
        lParam = 0;
        wParam = FUN_00408bc8(0,CONCAT22(extraout_var,0x47));
        PostMessageA(*(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30),0xa100,wParam,lParam);
      }
      *PTR_PTR_00786874 = 0;
    }
  }
  return;
}

