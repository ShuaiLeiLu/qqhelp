// rea decompile_all
// name: FUN_005319fc
// address: 0x5319fc
// body: available
// range: 0x5319fc-0x531b11 inclusive
// range: 0x531b19-0x531bcc inclusive
// range: 0x531bd4-0x531c4f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x531ac9 (push 0x531b12 followed by fs-segment stack chaining); handler 0x531b12 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x531b67 (push 0x531bcd followed by fs-segment stack chaining); handler 0x531bcd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005319fc(int param_1)

{
  char cVar1;
  HWND pHVar2;
  HDC pHVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_a0 [128];
  undefined4 uVar6;
  
  cVar1 = FUN_00530ba8(param_1);
  if ((((cVar1 == '\0') && (*(char *)(*(int *)(param_1 + 0x264) + 0x57) != '\0')) &&
      (*(char *)(param_1 + 0x68) != '\0')) &&
     ((*(byte *)(*(int *)(param_1 + 0x264) + 0x55) & 2) == 0)) {
    cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
    if (cVar1 != '\0') {
      if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') &&
         (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02')) {
        iVar4 = *(int *)PTR_DAT_007872e8;
        *(undefined1 *)(*(int *)(iVar4 + 0xc0) + 0x80) = 1;
        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar4 + 0x264));
        pHVar3 = GetWindowDC(pHVar2);
        iVar4 = SaveDC(pHVar3);
        uVar6 = *in_FS_OFFSET;
        *in_FS_OFFSET = auStackY_a0 + 0x80;
        FUN_00535af8(*(undefined4 *)PTR_DAT_007872e8,pHVar3);
        *in_FS_OFFSET = uVar6;
        RestoreDC(pHVar3,iVar4);
        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
        ReleaseDC(pHVar2,pHVar3);
        return;
      }
      if (*(int *)(param_1 + 0x280) == 0) {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        pHVar3 = GetWindowDC(pHVar2);
        iVar4 = SaveDC(pHVar3);
        uVar6 = *in_FS_OFFSET;
        *in_FS_OFFSET = auStackY_a0 + 0x80;
        if (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) == 0) {
          FUN_0056d940(*(int *)(param_1 + 0xc0));
          uVar5 = FUN_00568d64();
          FUN_0053cfe4(param_1,uVar5);
        }
        FUN_00535af8(param_1,pHVar3);
        *in_FS_OFFSET = uVar6;
        RestoreDC(pHVar3,iVar4);
        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        ReleaseDC(pHVar2,pHVar3);
        return;
      }
      if (*(int *)(param_1 + 0xd8) != 0) {
        FUN_00414340(param_1 + 0xd8);
      }
      if (*(int *)(param_1 + 0xdc) != 0) {
        FUN_00414340(param_1 + 0xdc);
      }
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
      if (*(int *)(*(int *)(param_1 + 0x264) + 0x248) != 0) {
        FUN_0053d7b0(param_1,0x85,0);
      }
      FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
    }
  }
  return;
}

