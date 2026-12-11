// rea decompile_all
// name: FUN_004f5edc
// address: 0x4f5edc
// body: available
// range: 0x4f5edc-0x4f5fd9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f5edc(int param_1,int param_2)

{
  int *piVar1;
  BOOL BVar2;
  HDC hdc;
  int iVar3;
  int iVar4;
  HDC hdcSrc;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  DWORD rop;
  undefined1 auStack_20 [16];
  
  BVar2 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
  if (BVar2 != 0) {
    *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
    FUN_004f6014(param_1);
    hdc = *(HDC *)(param_2 + 4);
    if (hdc == (HDC)0x0) {
      hdc = GetDC(*(HWND *)(param_1 + 0x54));
    }
    uVar8 = 0x1fffffff;
    iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    iVar3 = iVar3 + *(int *)(param_1 + 0x88) * -2;
    puVar7 = auStack_20;
    piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x4c);
    iVar4 = (**(code **)(*piVar1 + 0x2c))();
    FUN_00407b64(0,0,iVar4 + *(int *)(param_1 + 0x88) * -2,puVar7,iVar3);
    FUN_00523bc4(piVar1,auStack_20,0xff,uVar8);
    rop = 0xcc0020;
    iVar3 = *(int *)(param_1 + 0x88);
    iVar4 = iVar3;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    hdcSrc = (HDC)FUN_00436ed0();
    iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    iVar5 = iVar5 + *(int *)(param_1 + 0x88) * -2;
    iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    BitBlt(hdc,0,0,iVar6 + *(int *)(param_1 + 0x88) * -2,iVar5,hdcSrc,iVar3,iVar4,rop);
    if (*(int *)(param_2 + 4) == 0) {
      ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
    }
  }
  return;
}

