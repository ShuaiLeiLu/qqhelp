// rea decompile_all
// name: FUN_005080e8
// address: 0x5080e8
// body: available
// range: 0x5080e8-0x5081c1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005080e8(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  LPARAM LVar3;
  HWND pHVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar5;
  short sVar6;
  short sVar7;
  UINT UVar8;
  WPARAM WVar9;
  
  cVar1 = FUN_00460e20(param_1);
  if (cVar1 != '\0') {
    cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
    if (cVar1 == '\0') {
      sVar7 = 0;
      uVar5 = extraout_var;
    }
    else {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      sVar7 = (short)*(undefined4 *)(*(int *)(iVar2 + 0x7888) + 0x9c);
      uVar5 = extraout_var_00;
    }
    if (param_2 == '\0') {
      if (*(int *)(param_1 + 0x214) == 0) {
        sVar6 = 6;
      }
      else {
        sVar6 = 4;
      }
      LVar3 = FUN_00408bd0(sVar6 + *(short *)(param_1 + 0x2b8) + sVar7,CONCAT22(uVar5,3));
      WVar9 = 0;
      UVar8 = 0x132b;
      pHVar4 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar4,UVar8,WVar9,LVar3);
    }
    else {
      if (*(int *)(param_1 + 0x214) == 0) {
        sVar6 = 7;
      }
      else {
        sVar6 = 4;
      }
      iVar2 = (int)*(uint *)(param_1 + 0x2f0) >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((*(uint *)(param_1 + 0x2f0) & 1) != 0);
      }
      LVar3 = FUN_00408bd0(CONCAT22((short)((uint)iVar2 >> 0x10),
                                    (short)iVar2 + sVar6 + *(short *)(param_1 + 0x2b8) + sVar7),
                           CONCAT22(uVar5,3));
      WVar9 = 0;
      UVar8 = 0x132b;
      pHVar4 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar4,UVar8,WVar9,LVar3);
    }
  }
  return;
}

