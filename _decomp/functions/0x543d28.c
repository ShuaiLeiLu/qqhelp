// rea decompile_all
// name: FUN_00543d28
// address: 0x543d28
// body: available
// range: 0x543d28-0x543e82 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00543d28(int param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  HWND hWnd;
  HWND hWndInsertAfter;
  int cx;
  UINT uFlags;
  undefined1 auStack_20 [8];
  int iStack_18;
  
  if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
     (*(char *)(param_1 + 0x237) == '\0')) {
    iVar2 = FUN_00474718(*(int *)(param_1 + 0x264));
    if (iVar2 != 0) {
      iVar2 = FUN_00474718(*(undefined4 *)(param_1 + 0x264));
      if (*(char *)(iVar2 + 0x22b) == '\x02') {
        *(undefined1 *)(param_1 + 0x237) = 1;
        if (DAT_0077aedc == (int *)0x0) {
          DAT_0077aedc = (int *)FUN_00472e74(PTR_PTR_004701fc,1,*(undefined4 *)PTR_DAT_007870d0);
        }
        DAT_0077aedc[3] = 0x100;
        FUN_00473cc8(DAT_0077aedc,0);
        (**(code **)(*DAT_0077aedc + 0x18))(DAT_0077aedc,s_acMDIIcons_00543e8c);
        piVar1 = DAT_0077aedc;
        DAT_0077aedc[0xaf] = param_1;
        piVar1[0xae] = (int)FUN_0053ba1c;
        FUN_00474648(DAT_0077aedc,0);
        uFlags = 0x58;
        iVar3 = GetSystemMetrics(0xf);
        iVar3 = iVar3 + 3;
        cx = 0x3c;
        uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        iVar5 = FUN_00530800(uVar4,*(undefined4 *)(param_1 + 0x280),0);
        iVar2 = *(int *)(param_1 + 0x264);
        iVar6 = FUN_00530868(iVar2);
        iVar5 = iVar5 + iVar6 + *(int *)(iVar2 + 0x44);
        uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        iVar2 = FUN_00530800(uVar4,*(undefined4 *)(param_1 + 0x280),0);
        FUN_00459b50(*(undefined4 *)(param_1 + 0x264),auStack_20);
        iVar2 = (iStack_18 + -0x3c) - iVar2;
        hWndInsertAfter = (HWND)0x0;
        hWnd = (HWND)FUN_00460b1c(DAT_0077aedc);
        SetWindowPos(hWnd,hWndInsertAfter,iVar2,iVar5,cx,iVar3,uFlags);
      }
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  return;
}

