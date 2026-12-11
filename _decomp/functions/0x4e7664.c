// rea decompile_all
// name: FUN_004e7664
// address: 0x4e7664
// body: available
// range: 0x4e7664-0x4e775d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e7664(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  HDC hdc;
  HDC hdcSrc;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  int x1;
  int y1;
  undefined4 uVar6;
  DWORD rop;
  int *piStack_24;
  undefined1 auStack_20 [16];
  
  FUN_004e75b0(param_1);
  uVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
  uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
  piStack_24 = (int *)FUN_00515d88(uVar2,uVar1);
  FUN_004e7760(param_1,piStack_24);
  hdc = *(HDC *)(param_2 + 4);
  if (hdc == (HDC)0x0) {
    hdc = GetDC(*(HWND *)(param_1 + 0x54));
  }
  uVar6 = 0x1fffffff;
  uVar1 = (**(code **)(*piStack_24 + 0x20))();
  puVar5 = auStack_20;
  uVar2 = (**(code **)(*piStack_24 + 0x2c))();
  FUN_00407b64(0,0,uVar2,puVar5,uVar1);
  FUN_00523bc4(piStack_24,auStack_20,0xff,uVar6);
  rop = 0xcc0020;
  x1 = *(int *)(param_1 + 0x88);
  y1 = x1;
  FUN_0043b8dc(piStack_24);
  hdcSrc = (HDC)FUN_00436ed0();
  iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
  iVar3 = iVar3 + *(int *)(param_1 + 0x88) * -2;
  iVar4 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
  BitBlt(hdc,0,0,iVar4 + *(int *)(param_1 + 0x88) * -2,iVar3,hdcSrc,x1,y1,rop);
  FUN_00414340(&piStack_24);
  if (*(int *)(param_2 + 4) == 0) {
    ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
  }
  return;
}

