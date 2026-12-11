// rea decompile_all
// name: FUN_0051bf58
// address: 0x51bf58
// body: available
// range: 0x51bf58-0x51c03b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051bf58(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  WPARAM wParam;
  HWND hWnd;
  undefined4 uVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int iVar6;
  UINT Msg;
  LPARAM lParam;
  undefined4 uVar7;
  
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && ((char)PTR_LAB_00408cff_1_0077ae5c == '\0')) {
    iVar2 = FUN_0045d814(param_1);
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        iVar3 = FUN_0045d7d8(param_1,iVar6);
        if ((*(byte *)(iVar3 + 0x1c) & 8) == 0) {
          uVar4 = FUN_0045d7d8(param_1,iVar6);
          cVar1 = FUN_00404544(uVar4,PTR_LAB_00455f20);
          if (cVar1 == '\0') {
            iVar3 = FUN_0045d7d8(param_1,iVar6);
            if (iVar3 != 0) {
              uVar7 = 0;
              uVar4 = FUN_00408bc8(0,CONCAT22(extraout_var_00,6));
              uVar5 = FUN_0045d7d8(param_1,iVar6);
              FUN_0045b388(uVar5,0xa100,uVar4,uVar7);
            }
          }
          else {
            FUN_0045d7d8(param_1,iVar6);
            cVar1 = FUN_00460e20();
            if (cVar1 != '\0') {
              iVar3 = FUN_0045d7d8(param_1,iVar6);
              if (*(char *)(iVar3 + 0x1a6) != '\0') {
                lParam = 0;
                wParam = FUN_00408bc8(0,CONCAT22(extraout_var,6));
                Msg = 0xa100;
                FUN_0045d7d8(param_1,iVar6);
                hWnd = (HWND)FUN_00460b1c();
                SendMessageA(hWnd,Msg,wParam,lParam);
              }
            }
          }
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

