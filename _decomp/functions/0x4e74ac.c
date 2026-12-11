// rea decompile_all
// name: FUN_004e74ac
// address: 0x4e74ac
// body: available
// range: 0x4e74ac-0x4e75a2 inclusive
// range: 0x4e75aa-0x4e75ad inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e7516 (push 0x4e75a3 followed by fs-segment stack chaining); handler 0x4e75a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e74ac(int param_1)

{
  char cVar1;
  uint uVar2;
  HDC hdc;
  int nSavedDC;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 auStack_e [10];
  
  uVar2 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x14);
  if ((uVar2 & 0x200) == 0x200) {
    cVar1 = FUN_0056b834(*(undefined4 *)(param_1 + 0x6c),0);
    if (cVar1 == '\0') {
      FUN_004e75b0(param_1);
      hdc = GetWindowDC(*(HWND *)(param_1 + 0x54));
      nSavedDC = SaveDC(hdc);
      uVar9 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStack_e + -0xe;
      uVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
      uVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      uVar5 = FUN_00436ed0();
      uVar8 = 0;
      uVar7 = 0;
      iVar6 = FUN_0055aa54(param_1 + 0x78,0);
      uVar2 = *(int *)(param_1 + 0x1c) - iVar6;
      iVar6 = (int)uVar2 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((uVar2 & 1) != 0);
      }
      FUN_00510a34(hdc,0,0,iVar6,uVar7,uVar8,uVar5,uVar4,uVar3);
      *in_FS_OFFSET = uVar9;
      RestoreDC(hdc,nSavedDC);
      ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
      return;
    }
  }
  return;
}

