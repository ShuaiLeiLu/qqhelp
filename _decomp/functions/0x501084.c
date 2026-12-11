// rea decompile_all
// name: FUN_00501084
// address: 0x501084
// body: available
// range: 0x501084-0x5011f0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00501084(int *param_1)

{
  char cVar1;
  HWND hWnd;
  BOOL BVar2;
  undefined4 uVar3;
  HDC pHVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  DWORD DVar12;
  
  if ((((((*(byte *)(param_1 + 0x15) & 0x40) == 0) && ((*(byte *)(param_1 + 7) & 8) == 0)) &&
       ((*(byte *)(param_1 + 7) & 1) == 0)) && ((param_1[0xc] != 0 && (*PTR_PTR_007867a0 == '\0'))))
     && ((cVar1 = FUN_00460e20(param_1[0xc]), cVar1 != '\0' &&
         (*(char *)((int)param_1 + 0x57) != '\0')))) {
    hWnd = (HWND)FUN_00460b1c(param_1[0xc]);
    BVar2 = IsWindowVisible(hWnd);
    if (BVar2 != 0) {
      cVar1 = FUN_0056e41c(param_1[0x66],0);
      if ((cVar1 == '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
        (**(code **)(*param_1 + 0x80))();
      }
      else {
        cVar1 = FUN_0056d954(param_1[0x66]);
        if (cVar1 == '\0') {
          if (*(char *)(param_1[0x66] + 0x80) != '\0') {
            cVar1 = (**(code **)(*param_1 + 0xa0))();
            if (cVar1 == '\0') {
              return;
            }
            if ((*(byte *)(param_1 + 0x15) & 0x80) == 0) {
              uVar3 = FUN_0043b8dc(*(undefined4 *)(param_1[0x66] + 0x4c));
              FUN_004fffa0(param_1,uVar3);
            }
          }
          if ((param_1[0x6c] == 0) || (*(char *)(param_1[0x6c] + 0x40) == '\0')) {
            DVar12 = 0xcc0020;
            iVar11 = 0;
            iVar10 = 0;
            FUN_0043b8dc(*(undefined4 *)(param_1[0x66] + 0x4c));
            pHVar4 = (HDC)FUN_00436ed0();
            iVar9 = param_1[0x13];
            iVar8 = param_1[0x12];
            iVar7 = 0;
            iVar6 = 0;
            pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
            BitBlt(pHVar5,iVar6,iVar7,iVar8,iVar9,pHVar4,iVar10,iVar11,DVar12);
          }
          else {
            DVar12 = 0xcc0020;
            iVar11 = 0;
            iVar10 = 0;
            FUN_0043b8dc(*(undefined4 *)(param_1[0x6c] + 0x50));
            pHVar4 = (HDC)FUN_00436ed0();
            iVar9 = param_1[0x13];
            iVar8 = param_1[0x12];
            iVar7 = 0;
            iVar6 = 0;
            pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
            BitBlt(pHVar5,iVar6,iVar7,iVar8,iVar9,pHVar4,iVar10,iVar11,DVar12);
          }
        }
      }
    }
  }
  return;
}

