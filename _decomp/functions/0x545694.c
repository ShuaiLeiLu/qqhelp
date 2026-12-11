// rea decompile_all
// name: FUN_00545694
// address: 0x545694
// body: available
// range: 0x545694-0x545877 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00545694(int param_1,int param_2)

{
  ushort uVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  int iVar5;
  undefined4 uVar6;
  tagRECT *lpRect;
  tagRECT tStack_20;
  
  if (*(int *)(param_1 + 0x26c) == 0) {
    FUN_0053b478(param_1);
  }
  if (*(char *)(param_1 + 0x68) != '\0') {
    uVar1 = *(ushort *)(*(int *)(param_1 + 0xc0) + 0x56);
    if ((uVar1 & 0x800) == 0x800) {
      return;
    }
    if ((uVar1 & 0x400) == 0x400) {
      return;
    }
    cVar2 = FUN_005307a4(param_1);
    if ((cVar2 != '\0') && (*(int *)(*(int *)(*(int *)(param_1 + 0x264) + 0x248) + 0x38) == 0)) {
      return;
    }
    if ((*(uint *)(param_1 + 0x244) & 0x200) == 0x200) {
      return;
    }
  }
  if (*(char *)(param_1 + 0x234) != '\0') {
    *(undefined1 *)(param_1 + 0x234) = 0;
    FUN_0053d57c(param_1);
  }
  if (*(int *)(*(int *)(param_1 + 0x264) + 0x30) != 0) {
    cVar2 = FUN_0056d954(*(undefined4 *)(param_1 + 0xc0));
    *(char *)(*(int *)(param_1 + 0xc0) + 0x28) = cVar2;
    if (cVar2 != '\0') {
      return;
    }
  }
  if ((*(char *)(param_1 + 0x68) == '\0') ||
     ((*PTR_PTR_007867a0 != '\0' && (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01')))) {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  else if ((((*(char *)(param_1 + 0x23b) == '\0') &&
            (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0')) &&
           ((*(byte *)(param_1 + 0x1c) & 1) == 0)) &&
          (((*(byte *)(*(int *)(param_1 + 0x264) + 0x55) & 2) == 0 &&
           (*(int *)(param_1 + 0x26c) != 0)))) {
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar4 = IsIconic(pHVar3);
    lpRect = &tStack_20;
    if (BVar4 == 0) {
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      GetWindowRect(pHVar3,lpRect);
      iVar5 = FUN_0055aa54(&tStack_20,0);
      if (iVar5 != *(int *)(*(int *)(param_1 + 0x264) + 0x48)) {
        return;
      }
      iVar5 = FUN_0055aa68(&tStack_20,0);
      if (iVar5 != *(int *)(*(int *)(param_1 + 0x264) + 0x4c)) {
        return;
      }
    }
    else {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    }
    if (*(int *)(param_1 + 0x240) == 0) {
      FUN_0053b954(param_1);
    }
    if (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) == 0) {
      FUN_0056d940(*(int *)(param_1 + 0xc0));
      uVar6 = FUN_00568d64();
      FUN_0053cfe4(param_1,uVar6);
    }
    FUN_0053c02c(param_1);
    *(undefined4 *)(param_2 + 0xc) = 0;
  }
  return;
}

