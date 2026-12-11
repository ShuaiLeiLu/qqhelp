// rea decompile_all
// name: FUN_004e2eec
// address: 0x4e2eec
// body: available
// range: 0x4e2eec-0x4e3036 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e2eec(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  BOOL BVar3;
  
  if (((*(char *)(param_1 + 0x68) != '\0') || (*(int *)(param_1 + 0x6c) == 0)) ||
     (cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x6c),0), cVar1 == '\0')) {
    FUN_004db7ac(param_1,param_2);
    return;
  }
  iVar2 = *param_2;
  if (iVar2 < 0x233) {
    if ((iVar2 == 0x232) || (iVar2 == 5)) {
      if (*(int *)(param_1 + 0x6c) != 0) {
        *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
      }
    }
    else if (iVar2 == 0x20) {
      iVar2 = FUN_004dab48(param_1,*(undefined4 *)(param_1 + 0x54),param_2 + 1,param_2 + 2);
      param_2[3] = iVar2;
      return;
    }
  }
  else {
    if (iVar2 == 0x2100) {
      return;
    }
    if (iVar2 == 0xa100) {
      if (*(short *)((int)param_2 + 6) == 3) {
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        if (iVar2 == param_2[2]) {
          FUN_004db7ac(param_1,param_2);
          BVar3 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
          if (BVar3 == 0) {
            return;
          }
          SendMessageA(*(HWND *)(param_1 + 0x54),0x85,0,0);
          return;
        }
      }
      else if ((*(short *)((int)param_2 + 6) == 0x17) && (*(int *)(param_1 + 0x6c) != 0)) {
        FUN_004d6fd8(*(int *)(param_1 + 0x6c),*(undefined4 *)(param_1 + 0x54),0);
      }
    }
  }
  FUN_004db7ac(param_1,param_2);
  iVar2 = *param_2;
  if (iVar2 == 5) {
LAB_004e3025:
    if (*(char *)(param_1 + 0x5c) == '\0') {
      FUN_004d6f10(param_1,1);
    }
  }
  else {
    if (iVar2 != 10) {
      if (iVar2 - 0x114U < 2) goto LAB_004e3025;
      if (iVar2 != 0xb00c) {
        return;
      }
    }
    BVar3 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
    if (BVar3 != 0) {
      SendMessageA(*(HWND *)(param_1 + 0x54),0x85,0,0);
    }
  }
  return;
}

