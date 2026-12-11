// rea decompile_all
// name: FUN_004e3c2c
// address: 0x4e3c2c
// body: available
// range: 0x4e3c2c-0x4e3d1e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e3c2c(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  WPARAM wParam;
  HWND hWnd;
  undefined2 extraout_var;
  int iVar4;
  byte bVar5;
  undefined4 auStackY_1820 [1519];
  UINT Msg;
  undefined1 *lParam;
  undefined1 auStack_54 [16];
  undefined4 local_44;
  undefined4 auStack_40 [7];
  undefined1 local_24;
  undefined1 local_23;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 auStack_18 [3];
  
  bVar5 = 0;
  iVar2 = FUN_0047474c(*(undefined4 *)(param_1 + 0xa0));
  if (0 < iVar2) {
    iVar2 = FUN_00474718(*(undefined4 *)(param_1 + 0xa0));
    if (iVar2 != 0) {
      iVar2 = FUN_00474718(*(undefined4 *)(param_1 + 0xa0));
      if (*(char *)(iVar2 + 0x22b) == '\x02') {
        iVar2 = FUN_0045d814(*(undefined4 *)(param_1 + 0xa0));
        if (-1 < iVar2 + -1) {
          iVar4 = 0;
          do {
            uVar3 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0xa0),iVar4);
            cVar1 = FUN_00404544(uVar3,DAT_007750d8);
            if (cVar1 != '\0') {
              local_24 = 0;
              local_23 = 1;
              uVar3 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0xa0),iVar4);
              FUN_00459b50(uVar3,&local_1c);
              local_44 = local_1c;
              auStack_40[(uint)bVar5 * -2] = auStack_18[(uint)bVar5 * -2];
              auStack_40[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
                   auStack_18[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
              (auStack_40 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
                   (auStack_18 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
              FUN_00474900(*(undefined4 *)(param_1 + 0xa0));
              local_20 = FUN_00436ed0();
              lParam = auStack_54;
              wParam = FUN_00408bc8(0,CONCAT22(extraout_var,0x22));
              Msg = 0xa100;
              hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xa0));
              SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
            }
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
      }
    }
  }
  return;
}

