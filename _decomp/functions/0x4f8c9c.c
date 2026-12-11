// rea decompile_all
// name: FUN_004f8c9c
// address: 0x4f8c9c
// body: available
// range: 0x4f8c9c-0x4f8d66 inclusive
// range: 0x4f8d69-0x4f8d72 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f8c9c(int param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  HWND pHVar3;
  RECT *pRVar4;
  HRGN pHVar5;
  WPARAM wParam;
  UINT UVar6;
  LPARAM lParam;
  
  uVar2 = FUN_0053d4e8(PTR_PTR_0052e690,1,param_2,1);
  *(undefined4 *)(param_1 + 0x34) = uVar2;
  FUN_0053af38(uVar2,0);
  *(undefined4 *)(*(int *)(param_1 + 0x34) + 0x264) = param_2;
  cVar1 = FUN_00530a60();
  if (cVar1 == '\0') {
    cVar1 = FUN_0055afa0();
    if (cVar1 == '\0') {
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x264));
      UpdateWindow(pHVar3);
      UVar6 = 0x485;
      pHVar5 = (HRGN)0x0;
      pRVar4 = (RECT *)0x0;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x264));
      RedrawWindow(pHVar3,pRVar4,pHVar5,UVar6);
    }
  }
  else {
    if ((*(int **)(param_1 + 0x34))[0x90] == 0) {
      (**(code **)(**(int **)(param_1 + 0x34) + 0xc))();
    }
    UVar6 = 0x185;
    pHVar5 = (HRGN)0x0;
    pRVar4 = (RECT *)0x0;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x264));
    RedrawWindow(pHVar3,pRVar4,pHVar5,UVar6);
    lParam = 0;
    wParam = 0;
    UVar6 = 0x85;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x264));
    SendMessageA(pHVar3,UVar6,wParam,lParam);
  }
  *(undefined1 *)(*(int *)(param_1 + 0x34) + 0x3c) = 0;
  return;
}

