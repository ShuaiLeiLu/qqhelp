// rea decompile_all
// name: FUN_004fb1e4
// address: 0x4fb1e4
// body: available
// range: 0x4fb1e4-0x4fb2a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fb1e4(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  HDC hdcSrc;
  HDC hdc;
  int x;
  int y;
  int x1;
  int y1;
  DWORD rop;
  
  if (*(int *)(param_1 + 0x1a4) != 0) {
    FUN_00414340(param_1 + 0x1a4);
  }
  piVar1 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  *(int **)(param_1 + 0x1a4) = piVar1;
  uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
  (**(code **)(*piVar1 + 0x40))(piVar1,uVar2);
  iVar3 = FUN_00530854(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
  iVar4 = FUN_004fadf0(param_1,1);
  (**(code **)(**(int **)(param_1 + 0x1a4) + 0x34))(*(int **)(param_1 + 0x1a4),iVar3 + iVar4);
  FUN_0043c8ec(*(undefined4 *)(param_1 + 0x1a4),7);
  rop = 0xcc0020;
  y1 = 0;
  x1 = 0;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  hdcSrc = (HDC)FUN_00436ed0();
  iVar3 = (**(code **)(**(int **)(param_1 + 0x1a4) + 0x20))();
  iVar4 = (**(code **)(**(int **)(param_1 + 0x1a4) + 0x2c))();
  y = 0;
  x = 0;
  FUN_0043b8dc(*(undefined4 *)(param_1 + 0x1a4));
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,iVar4,iVar3,hdcSrc,x1,y1,rop);
  return;
}

