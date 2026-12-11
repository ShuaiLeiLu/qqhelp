// rea decompile_all
// name: FUN_004fb0b8
// address: 0x4fb0b8
// body: available
// range: 0x4fb0b8-0x4fb1e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fb0b8(int param_1)

{
  HWND hWnd;
  LONG LVar1;
  undefined4 uVar2;
  BOOL BVar3;
  HFONT pHVar4;
  uint uVar5;
  undefined4 local_15c [6];
  LOGFONTA local_144 [5];
  
  LVar1 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x10);
  *(LONG *)(param_1 + 0x180) = LVar1;
  LVar1 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x14);
  *(LONG *)(param_1 + 0x184) = LVar1;
  *(undefined1 *)(param_1 + 0x1a1) = 3;
  if (((*(uint *)(param_1 + 0x180) & 0x80000000) == 0x80000000) &&
     ((*(uint *)(param_1 + 0x180) & 0xc00000) != 0xc00000)) {
    *(undefined1 *)(param_1 + 0x1a1) = 2;
  }
  else {
    uVar5 = *(uint *)(param_1 + 0x180);
    if (((uVar5 & 0x40000) == 0x40000) || ((uVar5 & 0x40000) == 0x40000)) {
      *(undefined1 *)(param_1 + 0x1a1) = 3;
    }
    else if ((uVar5 & 0x80) == 0x80) {
      *(undefined1 *)(param_1 + 0x1a1) = 0;
    }
  }
  FUN_004fcbbc(param_1);
  FUN_004fd0cc(param_1);
  if (*(int *)(param_1 + 0x178) != 0) {
    FUN_00414340(param_1 + 0x178);
  }
  uVar2 = FUN_00435b8c(PTR_PTR_004342e4,1);
  *(undefined4 *)(param_1 + 0x178) = uVar2;
  local_15c[0] = 0x154;
  BVar3 = SystemParametersInfoA(0x29,0,local_15c,0);
  if (BVar3 != 0) {
    pHVar4 = CreateFontIndirectA(local_144);
    if (pHVar4 != (HFONT)0x0) {
      FUN_00435f1c(*(undefined4 *)(param_1 + 0x178),pHVar4);
    }
  }
  hWnd = *(HWND *)(param_1 + 0x54);
  uVar5 = GetWindowLongA(hWnd,-0x10);
  SetWindowLongA(hWnd,-0x10,uVar5 & 0xfff7ffff);
  return;
}

