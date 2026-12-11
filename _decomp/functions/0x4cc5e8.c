// rea decompile_all
// name: FUN_004cc5e8
// address: 0x4cc5e8
// body: available
// range: 0x4cc5e8-0x4cc748 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cc5e8(int *param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  int iVar2;
  char cVar3;
  HWND hWnd;
  undefined4 uVar4;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  UINT flags;
  
  if ((*(byte *)(param_1 + 7) & 8) == 0) {
    cVar3 = FUN_0056e41c(param_1[0x86],0);
    if (((cVar3 != '\0') && (cVar3 = (**(code **)(*param_1 + 0x50))(), cVar3 != '\0')) &&
       ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
      if (((char)param_2 == '\0') && (*PTR_PTR_007873b8 != '\0')) {
        FUN_0047afc4(*(undefined4 *)PTR_DAT_007870d0,*PTR_DAT_007876f8);
        *PTR_PTR_007873b8 = 0;
      }
      if ((char)param_1[0x87] == '\0') {
        return;
      }
      if ((*(byte *)(param_1 + 7) & 8) != 0) {
        return;
      }
      *(undefined1 *)(param_1 + 0x87) = 0;
      if (((char)param_2 == '\0') && (cVar3 = (**(code **)(*param_1 + 0x50))(), cVar3 != '\0')) {
        iVar1 = param_1[0x8e];
        if ((iVar1 != 0) && (*(int *)(iVar1 + 0x54) < *(int *)(iVar1 + 0x50))) {
          FUN_00451b1c(iVar1,0);
          *(undefined1 *)(param_1[0x86] + 0x80) = 1;
          *PTR_PTR_00786c8c = 1;
          flags = 0x101;
          hrgnUpdate = (HRGN)0x0;
          lprcUpdate = (RECT *)0x0;
          hWnd = (HWND)FUN_00460b1c(param_1);
          RedrawWindow(hWnd,lprcUpdate,hrgnUpdate,flags);
          *PTR_PTR_00786c8c = 0;
          Sleep(0x1e);
        }
        iVar1 = param_1[0x86];
        *(undefined1 *)(iVar1 + 0x28) = 0;
        if ((param_1 != (int *)0x0) && ((*(byte *)(param_1 + 7) & 8) == 0)) {
          *(undefined1 *)((int)param_1 + 0x21e) = 1;
          iVar2 = param_1[0x86];
          *(undefined1 *)(iVar2 + 0x80) = 0;
          if (iVar2 != 0) {
            uVar4 = FUN_004ff0fc(CONCAT31((int3)((uint)iVar1 >> 8),3),(char)param_1[0x8f],0);
            FUN_004ff204(param_1 + 0x8e,iVar2,1,1,uVar4);
          }
        }
      }
    }
    FUN_0045bb04(param_1,param_2,param_3,param_4,param_5);
  }
  return;
}

