// rea decompile_all
// name: FUN_0046dc5c
// address: 0x46dc5c
// body: available
// range: 0x46dc5c-0x46dd20 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0046dc5c(int param_1,undefined4 param_2)

{
  int iVar1;
  byte bVar2;
  char cVar3;
  int *piVar4;
  LRESULT LVar5;
  HWND hWnd;
  undefined4 uVar6;
  int iVar7;
  
  uVar6 = 0;
  piVar4 = (int *)FUN_0046dba0(param_1,param_2,1);
  if (piVar4 == (int *)0x0) {
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      cVar3 = FUN_00404544(param_1,PTR_PTR_004697ec);
      if (cVar3 != '\0') {
        FUN_0046cb30(*(undefined4 *)(param_1 + 0x34));
      }
    }
  }
  else {
    if ((*(byte *)(piVar4 + 7) & 0x10) == 0) {
      FUN_0046cb30(piVar4);
    }
    (**(code **)(*piVar4 + 0x44))();
    uVar6 = FUN_0046d1f4(piVar4,0);
    bVar2 = FUN_0046d808(piVar4,0);
    bVar2 = (byte)uVar6 | bVar2;
    if (bVar2 != 0) {
      FUN_0046aa2c(piVar4);
    }
    iVar1 = *(int *)(*(int *)PTR_DAT_007870d0 + 0x44);
    iVar7 = CONCAT31((int3)((uint)uVar6 >> 8),bVar2);
    if (((iVar1 != 0) && (iVar7 = iVar1, *(char *)(iVar1 + 0x22f) == '\x02')) &&
       (piVar4 == *(int **)(iVar1 + 600))) {
      LVar5 = SendMessageA(*(HWND *)(iVar1 + 0x254),0x234,0,0);
      if (LVar5 != 0) {
        hWnd = (HWND)FUN_00460b1c(iVar1);
        DrawMenuBar(hWnd);
      }
    }
    uVar6 = CONCAT31((int3)((uint)iVar7 >> 8),1);
  }
  return uVar6;
}

