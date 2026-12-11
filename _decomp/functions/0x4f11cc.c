// rea decompile_all
// name: FUN_004f11cc
// address: 0x4f11cc
// body: available
// range: 0x4f11cc-0x4f1274 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f11cc(int param_1,HDC param_2)

{
  int iVar1;
  char cVar2;
  HDC hDC;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
               param_1 + 0x1c,param_1 + 0x2c);
  iVar1 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
  if (iVar1 != 0) {
    cVar2 = FUN_00404544(iVar1,PTR_LAB_00489f98);
    if (cVar2 != '\0') {
      if (param_2 == (HDC)0x0) {
        hDC = GetWindowDC(*(HWND *)(param_1 + 0x54));
      }
      else {
        hDC = param_2;
      }
      if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) != '\0') {
        FUN_004f1118(param_1);
      }
      uVar5 = *(undefined4 *)(param_1 + 0x1c);
      uVar4 = *(undefined4 *)(param_1 + 0x20);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      uVar3 = FUN_00436ed0();
      FUN_00510a34(hDC,0,0,*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x16c),0,0,
                   uVar3,uVar4,uVar5);
      if (param_2 == (HDC)0x0) {
        ReleaseDC(*(HWND *)(param_1 + 0x54),hDC);
      }
    }
  }
  return;
}

