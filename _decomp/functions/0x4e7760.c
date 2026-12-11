// rea decompile_all
// name: FUN_004e7760
// address: 0x4e7760
// body: available
// range: 0x4e7760-0x4e77fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e7760(int param_1,int *param_2)

{
  HDC hdcSrc;
  int iVar1;
  int iVar2;
  HDC hdc;
  undefined4 uVar3;
  int x;
  int y;
  int x1;
  int y1;
  DWORD rop;
  undefined1 auStack_20 [16];
  
  rop = 0xcc0020;
  y1 = 0;
  x1 = 0;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  hdcSrc = (HDC)FUN_00436ed0();
  iVar1 = (**(code **)(*param_2 + 0x20))();
  iVar2 = (**(code **)(*param_2 + 0x2c))();
  y = 0;
  x = 0;
  FUN_0043b8dc(param_2);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,iVar2,iVar1,hdcSrc,x1,y1,rop);
  iVar1 = FUN_004e7498(param_1);
  if (-1 < iVar1 + -1) {
    iVar2 = 0;
    do {
      FUN_004e7800(param_1,iVar2,auStack_20);
      FUN_00407c24(auStack_20,*(undefined4 *)(param_1 + 0x88),*(undefined4 *)(param_1 + 0x88));
      FUN_0043b8dc(param_2);
      uVar3 = FUN_00436ed0();
      FUN_004e7814(param_1,iVar2,auStack_20,uVar3);
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

