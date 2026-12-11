// rea decompile_all
// name: FUN_0050b450
// address: 0x50b450
// body: available
// range: 0x50b450-0x50b4cd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050b450(int *param_1,int *param_2)

{
  undefined4 uVar1;
  HDC hdcSrc;
  int cy;
  int cx;
  HDC hdc;
  int x;
  int y;
  int x1;
  int y1;
  DWORD rop;
  
  uVar1 = FUN_0043b9c8(param_2);
  FUN_0043c8ec(param_1,uVar1);
  (**(code **)(*param_1 + 0x6c))(param_1,0);
  uVar1 = (**(code **)(*param_2 + 0x2c))();
  (**(code **)(*param_1 + 0x40))(param_1,uVar1);
  uVar1 = (**(code **)(*param_2 + 0x20))();
  (**(code **)(*param_1 + 0x34))(param_1,uVar1);
  rop = 0xcc0020;
  y1 = 0;
  x1 = 0;
  FUN_0043b8dc(param_2);
  hdcSrc = (HDC)FUN_00436ed0();
  cy = (**(code **)(*param_2 + 0x20))();
  cx = (**(code **)(*param_2 + 0x2c))();
  y = 0;
  x = 0;
  FUN_0043b8dc(param_1);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,cx,cy,hdcSrc,x1,y1,rop);
  return;
}

