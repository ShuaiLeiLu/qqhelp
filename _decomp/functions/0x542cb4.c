// rea decompile_all
// name: FUN_00542cb4
// address: 0x542cb4
// body: available
// range: 0x542cb4-0x542e9b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00542cb4(int param_1,int param_2)

{
  int iVar1;
  HWND pHVar2;
  BOOL BVar3;
  HRGN hRgn;
  undefined4 uVar4;
  undefined1 uVar5;
  HWND hWndInsertAfter;
  int Y;
  int cx;
  int cy;
  UINT uFlags;
  undefined4 uVar6;
  
  if (((*(char *)(param_1 + 0x68) != '\0') && (*(char *)(*(int *)PTR_DAT_007870d0 + 0x9c) == '\0'))
     && (*(int *)(param_2 + 4) == 0)) {
    iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (iVar1 != 0) {
      iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (*(char *)(*(int *)(iVar1 + 0x7888) + 4) != '\0') {
        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        BVar3 = IsIconic(pHVar2);
        if (BVar3 == 0) {
          iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          if ((*(char *)(iVar1 + 0x7886) != '\x02') && (*(char *)(param_1 + 0x85) != '\0')) {
            iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
            if ((*(char *)(*(int *)(*(int *)(iVar1 + 0x6c) + 0x10) + 6) != '\0') &&
               (((*(uint *)(param_1 + 0x244) & 0x200) != 0x200 &&
                (*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0)))) {
              *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x200;
              iVar1 = *(int *)(param_1 + 0x280);
              if (iVar1 == 0) {
                if (*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0) {
                  FUN_00460b1c(*(int *)(param_1 + 0x264));
                  uVar4 = FUN_0052f7e0();
                  *(undefined4 *)(param_1 + 0xe0) = uVar4;
                }
              }
              else {
                *(undefined1 *)(iVar1 + 0x28) = 1;
                if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
                  uVar5 = 0xff;
                }
                else {
                  uVar5 = *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1);
                }
                BVar3 = 0;
                hRgn = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
                pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar1 + 0x18));
                SetWindowRgn(pHVar2,hRgn,BVar3);
                uVar6 = 0;
                uVar4 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
                FUN_0052f6bc(uVar4,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),uVar5,uVar6);
                uFlags = 0x65b;
                cy = 0;
                cx = 0;
                iVar1 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
                Y = *(int *)(iVar1 + 0x44);
                iVar1 = *(int *)(iVar1 + 0x40);
                hWndInsertAfter = (HWND)0x0;
                pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
                SetWindowPos(pHVar2,hWndInsertAfter,iVar1,Y,cx,cy,uFlags);
              }
            }
          }
        }
        else if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22b) != '\x01') &&
                (*(int *)(*(int *)(param_2 + 8) + 8) == -32000)) {
          (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          FUN_00474dc0(*(undefined4 *)(param_1 + 0x264),1);
          FUN_0052f9ec(param_1);
        }
      }
    }
  }
  return;
}

