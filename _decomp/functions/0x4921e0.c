// rea decompile_all
// name: FUN_004921e0
// address: 0x4921e0
// body: available
// range: 0x4921e0-0x4922f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004921e0(int param_1,char param_2,undefined1 param_3)

{
  char cVar1;
  HWND pHVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  UINT UVar6;
  WPARAM WVar7;
  undefined1 *lParam;
  int *piVar8;
  WPARAM local_218;
  int local_214 [129];
  
  cVar1 = FUN_00460e20(param_1);
  if (cVar1 != '\0') {
    local_218 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x208));
    if (param_2 != '\0') {
      if (0x80 < (int)local_218) {
        local_218 = 0x80;
      }
      if (local_218 == 0) {
        local_214[1] = 0xffffffff;
        piVar8 = local_214 + 1;
        WVar7 = 1;
        UVar6 = 0x404;
        pHVar2 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar2,UVar6,WVar7,(LPARAM)piVar8);
        lParam = &LAB_004922f4;
        WVar7 = 0;
        UVar6 = 0x401;
        pHVar2 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar2,UVar6,WVar7,(LPARAM)lParam);
      }
      else {
        local_214[0] = 0;
        if (-1 < (int)(local_218 - 2)) {
          iVar5 = local_218 - 1;
          iVar4 = 0;
          piVar8 = local_214;
          do {
            piVar8 = piVar8 + 1;
            iVar3 = FUN_004919f8(*(undefined4 *)(param_1 + 0x208),iVar4);
            local_214[0] = local_214[0] + *(int *)(iVar3 + 0x10);
            *piVar8 = local_214[0];
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        local_214[local_218] = -1;
        piVar8 = local_214 + 1;
        UVar6 = 0x404;
        WVar7 = local_218;
        pHVar2 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar2,UVar6,WVar7,(LPARAM)piVar8);
      }
    }
    if (-1 < (int)(local_218 - 1)) {
      iVar5 = 0;
      do {
        FUN_00492058(param_1,iVar5,param_3);
        iVar5 = iVar5 + 1;
        local_218 = local_218 - 1;
      } while (local_218 != 0);
    }
  }
  return;
}

