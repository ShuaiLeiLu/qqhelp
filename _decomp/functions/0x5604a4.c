// rea decompile_all
// name: FUN_005604a4
// address: 0x5604a4
// body: available
// range: 0x5604a4-0x56062e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005604a4(int param_1,char param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  HWND hWnd;
  BOOL BVar5;
  undefined4 extraout_EDX;
  int iVar6;
  undefined1 uVar7;
  UINT Msg;
  WPARAM wParam;
  UINT local_1c;
  WPARAM local_18;
  int local_14;
  undefined4 local_10;
  
  puVar1 = PTR_DAT_007876e4;
  local_1c = 0xa100;
  local_14 = param_1;
  if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
    local_18 = FUN_00408bc8(0,0x10);
    local_10 = 0;
    FUN_00522804(&local_1c);
  }
  local_18 = FUN_00408bc8(0,3);
  local_10 = 0;
  if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
    if ((*(byte *)(param_1 + 0x1c) & 1) == 0) {
      if (param_2 != '\0') {
        FUN_00522480(param_1);
      }
      FUN_00522804(&local_1c);
      FUN_005227b0(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)(param_1 + 200))
                           ^ 1);
    }
    else {
      FUN_00522804(&local_1c);
    }
  }
  else {
    iVar2 = FUN_00478314(*(undefined4 *)puVar1);
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        iVar3 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
        uVar7 = *(int *)(iVar3 + 8) == 0;
        if (!(bool)uVar7) {
          iVar3 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
          FUN_004056e8(*(undefined4 *)(iVar3 + 8),s_AppBuilder_00560638);
          if (!(bool)uVar7) {
            iVar3 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
            FUN_004056e8(*(undefined4 *)(iVar3 + 8),s_PropertyInspector_0056064c);
            if (!(bool)uVar7) {
              uVar4 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
              FUN_0051cb88(uVar4,&local_1c);
              FUN_00522934(&local_1c);
            }
          }
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  if (*(int *)PTR_DAT_00786f04 != 0) {
    Msg = local_1c;
    wParam = local_18;
    iVar2 = local_14;
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786f04);
    SendMessageA(hWnd,Msg,wParam,iVar2);
  }
  if ((*(int *)PTR_DAT_00787398 != 0) &&
     (iVar2 = *(int *)(*(int *)PTR_DAT_00787398 + 8), -1 < iVar2 + -1)) {
    iVar6 = 0;
    do {
      iVar3 = FUN_00428d5c(*(undefined4 *)PTR_DAT_00787398,iVar6);
      if (((iVar3 != 0) && (*(int *)(iVar3 + 0x38) != 0)) &&
         (BVar5 = IsWindowVisible(*(HWND *)(*(int *)(iVar3 + 0x38) + 0x54)), BVar5 != 0)) {
        RedrawWindow(*(HWND *)(*(int *)(iVar3 + 0x38) + 0x54),(RECT *)0x0,(HRGN)0x0,0x585);
      }
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

