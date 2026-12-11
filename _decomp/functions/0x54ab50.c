// rea decompile_all
// name: FUN_0054ab50
// address: 0x54ab50
// body: available
// range: 0x54ab50-0x54abc7 inclusive
// range: 0x54abf2-0x54ac4a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0054ab50(undefined4 param_1,int param_2)

{
  char cVar1;
  undefined2 uVar2;
  HCURSOR hCursor;
  undefined4 uVar3;
  undefined2 local_1c [2];
  undefined2 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined2 local_c;
  undefined2 local_a;
  undefined4 local_8;
  
  local_14 = 0x84;
  FUN_00517da0(local_1c);
  local_c = local_1c[0];
  FUN_00517da0(local_1c);
  local_a = local_18;
  local_10 = 0;
  local_8 = 0;
  uVar2 = FUN_0054a2c8(param_1,&local_14);
  *(undefined2 *)(param_2 + 8) = uVar2;
  uVar3 = 0;
  cVar1 = FUN_0054ac4c(param_1,&local_14);
  if (cVar1 == '\0') {
    hCursor = (HCURSOR)0x0;
    switch(*(undefined2 *)(param_2 + 8)) {
    case 2:
    case 5:
      hCursor = LoadCursorA((HINSTANCE)0x0,&DAT_00007f00);
      break;
    case 10:
    case 0xb:
      hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f84);
      break;
    case 0xc:
    case 0xf:
      hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f85);
      break;
    case 0xd:
    case 0x11:
      hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f82);
      break;
    case 0xe:
    case 0x10:
      hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f83);
    }
    if (hCursor != (HCURSOR)0x0) {
      SetCursor(hCursor);
      uVar3 = 1;
    }
  }
  return uVar3;
}

