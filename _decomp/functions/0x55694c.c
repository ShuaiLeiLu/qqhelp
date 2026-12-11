// rea decompile_all
// name: FUN_0055694c
// address: 0x55694c
// body: available
// range: 0x55694c-0x556a23 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055694c(int param_1,char param_2)

{
  char cVar1;
  HWND pHVar2;
  LPSCROLLINFO lpsi;
  int iVar3;
  RECT *pRVar4;
  int iVar5;
  BOOL BVar6;
  
  cVar1 = FUN_00556948(param_1);
  if (cVar1 != '\0') {
    if (param_2 == '\0') {
      if (*(char *)(param_1 + 0x215) == '\x02') {
        iVar5 = *(int *)(*(int *)(param_1 + 1000) + 0x7c);
        if ((*(int *)(iVar5 + 0x39) < *(int *)(iVar5 + 0x31) + -1) &&
           (*(int *)(iVar5 + 0x2d) < *(int *)(iVar5 + 0x39))) {
          BVar6 = 0;
          pRVar4 = (RECT *)0x0;
          pHVar2 = (HWND)FUN_00460b1c(param_1);
          InvalidateRect(pHVar2,pRVar4,BVar6);
        }
      }
      else if (*(char *)(param_1 + 0x215) == '\x03') {
        lpsi = (LPSCROLLINFO)(*(int *)(*(int *)(param_1 + 1000) + 0x80) + 0x25);
        iVar5 = 1;
        pHVar2 = (HWND)FUN_00460b1c(param_1);
        GetScrollInfo(pHVar2,iVar5,lpsi);
        iVar3 = FUN_00435fe4(*(undefined4 *)(param_1 + 0x68));
        iVar5 = *(int *)(*(int *)(param_1 + 1000) + 0x80);
        if ((*(int *)(iVar5 + 0x39) < (*(int *)(iVar5 + 0x31) - iVar3) + -3) &&
           (iVar5 = *(int *)(*(int *)(param_1 + 1000) + 0x80),
           *(int *)(iVar5 + 0x2d) < *(int *)(iVar5 + 0x39))) {
          BVar6 = 0;
          pRVar4 = (RECT *)0x0;
          pHVar2 = (HWND)FUN_00460b1c(param_1);
          InvalidateRect(pHVar2,pRVar4,BVar6);
        }
      }
    }
    else {
      BVar6 = 0;
      pRVar4 = (RECT *)0x0;
      pHVar2 = (HWND)FUN_00460b1c(param_1);
      InvalidateRect(pHVar2,pRVar4,BVar6);
    }
  }
  return;
}

