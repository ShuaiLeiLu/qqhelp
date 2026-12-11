// rea decompile_all
// name: FUN_0045e8f0
// address: 0x45e8f0
// body: available
// range: 0x45e8f0-0x45eb1f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e8f0(int param_1,HDC param_2,int param_3)

{
  int iVar1;
  BOOL BVar2;
  int nSavedDC;
  int iVar3;
  COLORREF CVar4;
  HBRUSH pHVar5;
  int iVar6;
  HBRUSH pHVar7;
  int iStack_24;
  RECT RStack_20;
  
  if (((*(char *)(param_1 + 0x1a8) != '\0') && (*(char *)(param_1 + 0x1a7) != '\0')) &&
     (*(int *)(param_1 + 0x17c) != 0)) {
    (**(code **)(**(int **)(param_1 + 0x17c) + 0x20))(*(int **)(param_1 + 0x17c),param_2);
  }
  if (*(int *)(param_1 + 0x198) != 0) {
    iVar6 = 0;
    if ((param_3 != 0) && (iVar6 = FUN_00428dc0(*(int *)(param_1 + 0x198),param_3), iVar6 < 0)) {
      iVar6 = 0;
    }
    iVar3 = *(int *)(*(int *)(param_1 + 0x198) + 8);
    for (; iVar6 < iVar3; iVar6 = iVar6 + 1) {
      iVar1 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x198),iVar6);
      if ((*(char *)(iVar1 + 0x57) != '\0') ||
         (((*(byte *)(iVar1 + 0x1c) & 0x10) != 0 && ((*(byte *)(iVar1 + 0x51) & 4) == 0)))) {
        FUN_0042742c(*(undefined4 *)(iVar1 + 0x40),*(undefined4 *)(iVar1 + 0x44),
                     *(int *)(iVar1 + 0x40) + *(int *)(iVar1 + 0x48),&RStack_20,
                     *(int *)(iVar1 + 0x44) + *(int *)(iVar1 + 0x4c));
        BVar2 = RectVisible(param_2,&RStack_20);
        if (BVar2 != 0) {
          if ((*(byte *)(param_1 + 0x54) & 0x80) != 0) {
            *(ushort *)(iVar1 + 0x54) = *(ushort *)(iVar1 + 0x54) | 0x80;
          }
          nSavedDC = SaveDC(param_2);
          FUN_00458aec(param_2,*(undefined4 *)(iVar1 + 0x40),*(undefined4 *)(iVar1 + 0x44));
          IntersectClipRect(param_2,0,0,*(int *)(iVar1 + 0x48),*(int *)(iVar1 + 0x4c));
          FUN_0045b388(iVar1,0xf,param_2,0);
          RestoreDC(param_2,nSavedDC);
          *(ushort *)(iVar1 + 0x54) = *(ushort *)(iVar1 + 0x54) & 0xff7f;
        }
      }
    }
  }
  if ((*(int *)(param_1 + 0x19c) != 0) &&
     (iStack_24 = *(int *)(*(int *)(param_1 + 0x19c) + 8), -1 < iStack_24 + -1)) {
    iVar6 = 0;
    do {
      iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x19c),iVar6);
      if (((*(char *)(iVar3 + 0x1a5) != '\0') && ((*(byte *)(iVar3 + 0x50) & 0x10) != 0)) &&
         ((*(char *)(iVar3 + 0x57) != '\0' ||
          (((*(byte *)(iVar3 + 0x1c) & 0x10) != 0 && ((*(byte *)(iVar3 + 0x51) & 4) == 0)))))) {
        CVar4 = FUN_004358a0(0xff000010);
        pHVar5 = CreateSolidBrush(CVar4);
        pHVar7 = pHVar5;
        FUN_0042742c(*(int *)(iVar3 + 0x40) + -1,*(int *)(iVar3 + 0x44) + -1,
                     *(int *)(iVar3 + 0x40) + *(int *)(iVar3 + 0x48),&RStack_20,
                     *(int *)(iVar3 + 0x44) + *(int *)(iVar3 + 0x4c));
        FrameRect(param_2,&RStack_20,pHVar7);
        DeleteObject(pHVar5);
        CVar4 = FUN_004358a0(0xff000014);
        pHVar5 = CreateSolidBrush(CVar4);
        pHVar7 = pHVar5;
        FUN_0042742c(*(undefined4 *)(iVar3 + 0x40),*(undefined4 *)(iVar3 + 0x44),
                     *(int *)(iVar3 + 0x40) + *(int *)(iVar3 + 0x48) + 1,&RStack_20,
                     *(int *)(iVar3 + 0x44) + *(int *)(iVar3 + 0x4c) + 1);
        FrameRect(param_2,&RStack_20,pHVar7);
        DeleteObject(pHVar5);
      }
      iVar6 = iVar6 + 1;
      iStack_24 = iStack_24 + -1;
    } while (iStack_24 != 0);
  }
  return;
}

