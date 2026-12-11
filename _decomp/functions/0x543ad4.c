// rea decompile_all
// name: FUN_00543ad4
// address: 0x543ad4
// body: available
// range: 0x543ad4-0x543c4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00543ad4(int param_1,undefined4 param_2)

{
  int iVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264));
  if (cVar2 != '\0') {
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar4 = IsWindowVisible(pHVar3);
    if (((BVar4 != 0) && ((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x40) == 0)) &&
       (*(char *)(param_1 + 0x68) != '\0')) {
      if (*(int *)(param_1 + 0xd8) != 0) {
        FUN_00414340(param_1 + 0xd8);
      }
      if (*(int *)(param_1 + 0xdc) != 0) {
        FUN_00414340(param_1 + 0xdc);
      }
      if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') &&
         (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02')) {
        iVar1 = *(int *)PTR_DAT_007872e8;
        *(undefined1 *)(*(int *)(iVar1 + 0xc0) + 0x80) = 1;
        FUN_00530f84(iVar1,0);
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        FUN_005312e8(*(undefined4 *)PTR_DAT_007872e8);
      }
      else {
        cVar2 = FUN_00530a60();
        if (cVar2 == '\0') {
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
          FUN_00530f84(param_1,0);
          (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          FUN_005312e8(param_1);
          lParam = 0;
          wParam = 0;
          Msg = 0x85;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar3,Msg,wParam,lParam);
        }
        else {
          if (*(int *)(param_1 + 0x280) == 0) {
            FUN_00530f84(param_1,0);
          }
          (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          FUN_005319fc(param_1);
          if (*(int *)(param_1 + 0x280) == 0) {
            FUN_005312e8(param_1);
          }
        }
      }
      if (*(int *)(param_1 + 0x280) == 0) {
        return;
      }
      FUN_0054afdc(*(int *)(param_1 + 0x280),1,0xff);
      return;
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  return;
}

