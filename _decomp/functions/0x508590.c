// rea decompile_all
// name: FUN_00508590
// address: 0x508590
// body: available
// range: 0x508590-0x5086b8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00508590(HDC param_1,int *param_2,int param_3)

{
  char cVar1;
  HPEN h;
  undefined4 uVar2;
  tagRECT local_28;
  undefined1 local_18 [12];
  
  local_28.left = *param_2;
  local_28.top = param_2[1];
  local_28.right = param_2[2];
  local_28.bottom = param_2[3];
  cVar1 = FUN_0051d444();
  if (cVar1 == '\0') {
    FUN_00510860(param_1,&local_28,0xffffff);
    InflateRect(&local_28,-1,-1);
    if (param_3 == 0) {
      FUN_00510860(param_1,&local_28,s_macintosh_005858a8 + 3);
    }
    else if (param_3 == 1) {
      FUN_00510860(param_1,&local_28,0xff);
    }
    else if (param_3 == 2) {
      FUN_00510860(param_1,&local_28,0x80);
    }
    h = CreatePen(0,2,0xffffff);
    SelectObject(param_1,h);
    MoveToEx(param_1,local_28.left + 3,local_28.top + 3,(LPPOINT)0x0);
    LineTo(param_1,local_28.right + -4,local_28.bottom + -4);
    MoveToEx(param_1,local_28.left + 3,local_28.bottom + -4,(LPPOINT)0x0);
    LineTo(param_1,local_28.right + -4,local_28.top + 3);
  }
  else {
    if (param_3 == 0) {
      uVar2 = 0xffffff38;
    }
    else if (param_3 + -1 == 0) {
      uVar2 = 0x39;
    }
    else {
      uVar2 = CONCAT31((int3)((uint)(param_3 + -1) >> 8),0x3a);
    }
    FUN_004429bc(*(undefined4 *)PTR_DAT_007874bc,uVar2,local_18);
    FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,param_1,local_18,0,&local_28);
  }
  return;
}

