// rea decompile_all
// name: FUN_0044bfa0
// address: 0x44bfa0
// body: available
// range: 0x44bfa0-0x44c0de inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044bfa0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  HWND pHVar3;
  LONG LVar4;
  UINT UVar5;
  WPARAM wParam;
  LPARAM lParam;
  
  FUN_0044bbbc(param_1);
  uVar1 = FUN_00460b1c(param_1);
  *(undefined4 *)(param_1 + 0x248) = uVar1;
  if (*(int *)(param_1 + 0x278) != 0) {
    (**(code **)(**(int **)(param_1 + 0x23c) + 8))
              (*(int **)(param_1 + 0x23c),*(int *)(param_1 + 0x278));
    FUN_004043ac(*(undefined4 *)(param_1 + 0x278));
    *(undefined4 *)(param_1 + 0x278) = 0;
    if (*(int *)(param_1 + 0x260) != -1) {
      iVar2 = (**(code **)(**(int **)(param_1 + 0x23c) + 0x14))();
      if (iVar2 < *(int *)(param_1 + 0x260)) {
        uVar1 = (**(code **)(**(int **)(param_1 + 0x23c) + 0x14))();
        *(undefined4 *)(param_1 + 0x260) = uVar1;
      }
      lParam = 0;
      wParam = *(WPARAM *)(param_1 + 0x260);
      UVar5 = 0x14e;
      pHVar3 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar3,UVar5,wParam,lParam);
    }
  }
  if (*(byte *)(param_1 + 0x276) < 2) {
    UVar5 = 5;
    pHVar3 = (HWND)FUN_00460b1c(param_1);
    pHVar3 = GetWindow(pHVar3,UVar5);
    if (pHVar3 != (HWND)0x0) {
      if (*(char *)(param_1 + 0x276) == '\x01') {
        *(HWND *)(param_1 + 0x244) = pHVar3;
        LVar4 = GetWindowLongA(pHVar3,-4);
        *(LONG *)(param_1 + 600) = LVar4;
        SetWindowLongA(*(HWND *)(param_1 + 0x244),-4,*(LONG *)(param_1 + 0x254));
        pHVar3 = GetWindow(pHVar3,2);
      }
      *(HWND *)(param_1 + 0x240) = pHVar3;
      LVar4 = GetWindowLongA(pHVar3,-4);
      *(LONG *)(param_1 + 0x250) = LVar4;
      SetWindowLongA(*(HWND *)(param_1 + 0x240),-4,*(LONG *)(param_1 + 0x24c));
    }
  }
  if ((*PTR_DAT_00786cf4 != '\0') && (*(int *)(param_1 + 0x240) != 0)) {
    SendMessageA(*(HWND *)(param_1 + 0x240),0xd3,3,0);
  }
  return;
}

