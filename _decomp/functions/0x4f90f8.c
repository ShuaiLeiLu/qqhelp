// rea decompile_all
// name: FUN_004f90f8
// address: 0x4f90f8
// body: available
// range: 0x4f90f8-0x4f9230 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f90f8(int param_1)

{
  int cx;
  int cy;
  int iVar1;
  int iVar2;
  int iVar3;
  HICON pHVar4;
  HDC pHVar5;
  uint uVar6;
  HICON hIcon;
  UINT UVar7;
  HBRUSH pHVar8;
  UINT UVar9;
  int local_24;
  int local_20;
  int local_1c;
  
  if (*(int *)(param_1 + 0x174) != 0) {
    cx = GetSystemMetrics(0x31);
    cy = GetSystemMetrics(0x32);
    iVar1 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    iVar1 = iVar1 + *(int *)(*(int *)(iVar2 + 0x7888) + 0x68);
    iVar2 = FUN_00530854(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),1);
    iVar3 = FUN_004fadf0(param_1,1);
    uVar6 = (iVar2 + iVar3) - cy;
    local_24 = (int)uVar6 >> 1;
    if (local_24 < 0) {
      local_24 = local_24 + (uint)((uVar6 & 1) != 0);
    }
    if (*(int *)(param_1 + 0xbc) != 0) {
      FUN_0054bb70(*(int *)(param_1 + 0xbc),&local_20);
      iVar1 = iVar1 + local_20;
      FUN_0054bb70(*(undefined4 *)(param_1 + 0xbc),&local_20);
      local_24 = local_24 + local_1c;
    }
    pHVar4 = CopyImage(*(HANDLE *)(param_1 + 0x174),1,cx,cy,0x4000);
    if (pHVar4 == (HICON)0x0) {
      UVar9 = 3;
      pHVar8 = (HBRUSH)0x0;
      UVar7 = 0;
      pHVar4 = LoadIconA((HINSTANCE)0x0,&DAT_00007f00);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      pHVar5 = (HDC)FUN_00436ed0();
      DrawIconEx(pHVar5,iVar1,local_24,pHVar4,cx,cy,UVar7,pHVar8,UVar9);
    }
    else {
      UVar9 = 3;
      pHVar8 = (HBRUSH)0x0;
      UVar7 = 0;
      hIcon = pHVar4;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      pHVar5 = (HDC)FUN_00436ed0();
      DrawIconEx(pHVar5,iVar1,local_24,hIcon,cx,cy,UVar7,pHVar8,UVar9);
      DestroyIcon(pHVar4);
    }
  }
  return;
}

