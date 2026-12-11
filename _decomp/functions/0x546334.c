// rea decompile_all
// name: FUN_00546334
// address: 0x546334
// body: available
// range: 0x546334-0x5466bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00546334(int param_1,int param_2)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  HWND pHVar4;
  BOOL BVar5;
  int iVar6;
  undefined4 uVar7;
  HWND pHVar8;
  int iVar9;
  int iVar10;
  UINT UVar11;
  
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if (((iVar3 == 0) || (cVar2 = FUN_0050c03c(), cVar2 == '\0')) ||
     (*(char *)(param_1 + 0x68) == '\0')) {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    return;
  }
  if ((*(int *)(param_1 + 0x280) != 0) &&
     (cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264)), cVar2 != '\0')) {
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar5 = IsZoomed(pHVar4);
    if (BVar5 != 0) {
      iVar3 = FUN_0053f2ac(param_1);
      iVar6 = FUN_00530868(*(undefined4 *)(param_1 + 0x264));
      *(bool *)(param_1 + 0x220) = iVar6 + 4 < iVar3;
      goto LAB_005463bd;
    }
  }
  *(undefined1 *)(param_1 + 0x220) = 0;
LAB_005463bd:
  if ((((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 0x80) == 0x80) &&
      (*(char *)(param_1 + 0x23a) == '\0')) && (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0)) {
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar5 = IsIconic(pHVar4);
    if (BVar5 == 0) {
      iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if ((*(char *)(iVar3 + 0x7886) == '\x02') &&
         (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == *(int *)(param_1 + 0x264))) {
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        if (*(char *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0x20) + 6) != '\0') {
          (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          *(undefined1 *)(param_1 + 0x23b) = 0;
          return;
        }
      }
      else {
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        if (*(char *)(iVar3 + 0x7886) == '\x02') {
          iVar3 = *(int *)(param_1 + 0x280);
          if ((iVar3 != 0) && (*(int *)(iVar3 + 0x18) != 0)) {
            FUN_00414340(iVar3 + 0x18);
          }
        }
        else {
          if ((((*(char *)(param_1 + 0x85) != '\0') &&
               (iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
               *(char *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0x10) + 6) != '\0')) &&
              (*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0)) &&
             (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01')) {
            cVar2 = FUN_00530a60();
            if (cVar2 != '\0') {
              uVar7 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              FUN_00534810(uVar7,1,1);
            }
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
            *(undefined1 *)(param_1 + 0x23a) = 1;
            FUN_00518ff4(param_1);
            if (*(char *)(*(int *)PTR_DAT_007870d0 + 0x9c) != '\0') {
              return;
            }
            cVar2 = FUN_00530a60();
            if (cVar2 != '\0') {
              uVar7 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              FUN_00534810(uVar7,0,1);
            }
            *(undefined1 *)(param_1 + 0x23a) = 0;
            return;
          }
          iVar3 = *(int *)(param_1 + 0x280);
          if ((iVar3 != 0) && (*(int *)(iVar3 + 0x18) != 0)) {
            FUN_00414340(iVar3 + 0x18);
          }
        }
      }
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  if (*(char *)(param_1 + 0x238) != '\0') {
    return;
  }
  if (*(int *)(param_1 + 0x280) == 0) {
    return;
  }
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x57) == '\0') {
    return;
  }
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar5 = IsIconic(pHVar4);
  if (BVar5 != 0) {
    return;
  }
  uVar1 = *(uint *)(*(int *)(param_2 + 8) + 0x18);
  if ((uVar1 & 8) == 8) {
    return;
  }
  if ((uVar1 & 0x20) == 0x20) {
    return;
  }
  if ((*(uint *)(param_1 + 0x244) & 0x80) == 0x80) {
    return;
  }
  if (((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 3) != 3) ||
     (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0)) {
    FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),0,0xff);
    return;
  }
  cVar2 = FUN_00530a60();
  if ((cVar2 != '\0') && (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == *(int *)(param_1 + 0x264))) {
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    pHVar8 = GetActiveWindow();
    if (pHVar4 == pHVar8) {
      UVar11 = 0x65b;
      iVar10 = 0;
      iVar9 = 0;
      iVar6 = 0;
      iVar3 = 0;
      pHVar8 = (HWND)0xffffffff;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
      SetWindowPos(pHVar4,pHVar8,iVar3,iVar6,iVar9,iVar10,UVar11);
      return;
    }
  }
  UVar11 = 0x65b;
  iVar10 = 0;
  iVar9 = 0;
  iVar6 = 0;
  iVar3 = 0;
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
  SetWindowPos(pHVar8,pHVar4,iVar3,iVar6,iVar9,iVar10,UVar11);
  return;
}

