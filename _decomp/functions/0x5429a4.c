// rea decompile_all
// name: FUN_005429a4
// address: 0x5429a4
// body: available
// range: 0x5429a4-0x542bb0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005429a4(int param_1,int param_2)

{
  ushort *puVar1;
  char cVar2;
  HWND pHVar3;
  uint uVar4;
  BOOL BVar5;
  undefined4 uVar6;
  int iVar7;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  int iVar8;
  UINT flags;
  
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01') {
    if (*(int *)(param_2 + 4) == 1) {
      if (*(int *)(param_1 + 0x280) != 0) {
        *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
      }
      if ((*(uint *)(param_1 + 0x244) & 0x400) == 0x400) {
        *(undefined4 *)(param_1 + 0x244) = 0x400;
      }
      else {
        *(undefined4 *)(param_1 + 0x244) = 0;
      }
      cVar2 = FUN_00530a60();
      if ((cVar2 != '\0') && (*PTR_PTR_007867a0 == '\0')) {
        iVar8 = -0x14;
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar4 = GetWindowLongA(pHVar3,iVar8);
        if ((uVar4 & 0x80000) != 0x80000) {
          flags = 0x481;
          hrgnUpdate = (HRGN)0x0;
          lprcUpdate = (RECT *)0x0;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          RedrawWindow(pHVar3,lprcUpdate,hrgnUpdate,flags);
        }
      }
    }
    if (*(int *)(param_2 + 8) == 1) {
      if (*(char *)(param_1 + 0x239) != '\0') {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        BVar5 = IsIconic(pHVar3);
        if (BVar5 == 0) {
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          BVar5 = IsZoomed(pHVar3);
          if (BVar5 == 0) {
            *(undefined1 *)(param_1 + 0x239) = 1;
          }
          else {
            *(undefined1 *)(param_1 + 0x239) = 3;
          }
        }
        else {
          *(undefined1 *)(param_1 + 0x239) = 2;
        }
      }
    }
    else if (((*(int *)(param_2 + 8) == 3) &&
             (iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
             *(char *)(*(int *)(*(int *)(iVar8 + 0x6c) + 0x20) + 6) != '\0')) &&
            (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == *(int *)(param_1 + 0x264))) {
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
      return;
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  if (*(int *)(param_2 + 4) == 1) {
    if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') &&
       (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02')) {
      FUN_0053af90(*(undefined4 *)PTR_DAT_007872e8);
    }
    if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
       (iVar8 = FUN_0047474c(*(int *)(param_1 + 0x264)), -1 < iVar8 + -1)) {
      iVar7 = 0;
      do {
        FUN_00474798(*(undefined4 *)(param_1 + 0x264),iVar7);
        uVar6 = FUN_00460b1c();
        cVar2 = FUN_0051ca84(uVar6,7);
        if (cVar2 == '\0') {
          FUN_00474798(*(undefined4 *)(param_1 + 0x264),iVar7);
          uVar6 = FUN_00460b1c();
          FUN_004f7a3c(uVar6,0);
        }
        iVar7 = iVar7 + 1;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
    if ((*(int *)(*(int *)(param_1 + 0x264) + 0x30) != 0) &&
       (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01')) {
      puVar1 = (ushort *)(*(int *)(param_1 + 0xc0) + 0x56);
      *puVar1 = *puVar1 & 0xfffe;
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    }
  }
  return;
}

