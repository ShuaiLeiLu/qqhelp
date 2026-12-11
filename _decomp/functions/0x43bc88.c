// rea decompile_all
// name: FUN_0043bc88
// address: 0x43bc88
// body: available
// range: 0x43bc88-0x43bd3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043bc88(int param_1)

{
  int iVar1;
  int iVar2;
  HDC hdc;
  int iVar3;
  HPALETTE pHVar4;
  char cVar5;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if (*(char *)(param_1 + 0x30) != '\0') {
    return;
  }
  if (*(int *)(iVar1 + 0x10) != 0) {
    return;
  }
  if (*(int *)(iVar1 + 0x14) == 0) {
    return;
  }
  if (*(int *)(iVar1 + 0x14) == *(int *)(iVar1 + 8)) {
    FUN_0043a5f4();
  }
  iVar2 = FUN_004379c4(*(undefined4 *)(iVar1 + 0x14),0,
                       1 << ((byte)*(undefined2 *)(iVar1 + 0x3e) & 0x1f));
  *(int *)(iVar1 + 0x10) = iVar2;
  if (iVar2 != 0) {
    return;
  }
  GetDC((HWND)0x0);
  hdc = (HDC)FUN_004372c8();
  if (*(char *)(iVar1 + 0x71) == '\0') {
    iVar2 = GetDeviceCaps(hdc,0xc);
    iVar3 = GetDeviceCaps(hdc,0xe);
    if ((int)((uint)*(ushort *)(iVar1 + 0x2a) * (uint)*(ushort *)(iVar1 + 0x28)) <= iVar2 * iVar3) {
      cVar5 = '\0';
      goto LAB_0043bd19;
    }
  }
  cVar5 = '\x01';
LAB_0043bd19:
  *(char *)(iVar1 + 0x71) = cVar5;
  if (cVar5 != '\0') {
    pHVar4 = CreateHalftonePalette(hdc);
    *(HPALETTE *)(iVar1 + 0x10) = pHVar4;
  }
  ReleaseDC((HWND)0x0,hdc);
  if (*(int *)(iVar1 + 0x10) == 0) {
    *(undefined1 *)(param_1 + 0x30) = 1;
  }
  return;
}

