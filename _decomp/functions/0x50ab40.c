// rea decompile_all
// name: FUN_0050ab40
// address: 0x50ab40
// body: available
// range: 0x50ab40-0x50acca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050ab40(int param_1,int param_2)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  HDC pHVar4;
  undefined4 uVar5;
  HWND pHVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined1 local_20 [16];
  
  if (((((*(byte *)(param_1 + 0x1c) & 8) == 0) && (*(int *)(param_1 + 0x16c) != 0)) &&
      (*(char *)(param_1 + 0x1a6) != '\0')) && (*PTR_PTR_007867a0 == '\0')) {
    cVar2 = FUN_0056e41c(*(undefined4 *)(*(int *)(param_1 + 0x20c) + 0x288),0);
    if (cVar2 == '\0') {
      cVar2 = FUN_0051d444();
      if (cVar2 == '\0') {
        pHVar6 = (HWND)FUN_00460b1c(param_1);
        pHVar4 = GetWindowDC(pHVar6);
        uVar9 = *(undefined4 *)(param_1 + 0x16c);
        uVar7 = *(undefined4 *)(param_1 + 0x70);
        uVar5 = uVar9;
        uVar8 = uVar9;
        uVar10 = uVar9;
        FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),local_20,*(undefined4 *)(param_1 + 0x4c));
        FUN_005108f8(pHVar4,local_20,uVar9,uVar7,uVar5,uVar8,uVar10);
        if (pHVar4 != *(HDC *)(param_2 + 4)) {
          pHVar6 = (HWND)FUN_00460b1c(param_1);
          ReleaseDC(pHVar6,pHVar4);
        }
      }
      else {
        FUN_00490940(param_1,param_2);
      }
    }
    else {
      uVar3 = FUN_0056d954(*(undefined4 *)(*(int *)(param_1 + 0x20c) + 0x288));
      *(undefined1 *)(*(int *)(*(int *)(param_1 + 0x20c) + 0x288) + 0x28) = uVar3;
      if (*(char *)(*(int *)(*(int *)(param_1 + 0x20c) + 0x288) + 0x28) == '\0') {
        iVar1 = *(int *)(*(int *)(param_1 + 0x20c) + 0x288);
        if (((*(ushort *)(iVar1 + 0x56) & 0x200) == 0x200) &&
           (*(int *)(param_2 + 4) == *(int *)(iVar1 + 0x5c))) {
          pHVar4 = *(HDC *)(param_2 + 4);
        }
        else {
          pHVar6 = (HWND)FUN_00460b1c(param_1);
          pHVar4 = GetWindowDC(pHVar6);
        }
        uVar9 = *(undefined4 *)(param_1 + 0x48);
        uVar7 = *(undefined4 *)(param_1 + 0x4c);
        FUN_0043b8dc(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20c) + 0x288) + 0x4c));
        uVar5 = FUN_00436ed0();
        FUN_00510a34(pHVar4,0,0,*(undefined4 *)(param_1 + 0x16c),*(undefined4 *)(param_1 + 0x44),
                     *(undefined4 *)(param_1 + 0x40),uVar5,uVar7,uVar9);
        if (pHVar4 != *(HDC *)(param_2 + 4)) {
          pHVar6 = (HWND)FUN_00460b1c(param_1);
          ReleaseDC(pHVar6,pHVar4);
        }
      }
    }
    *(undefined4 *)(param_2 + 0xc) = 1;
  }
  return;
}

