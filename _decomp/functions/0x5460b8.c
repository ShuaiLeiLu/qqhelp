// rea decompile_all
// name: FUN_005460b8
// address: 0x5460b8
// body: available
// range: 0x5460b8-0x546259 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005460b8(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  HWND pHVar3;
  BOOL BVar4;
  UINT UVar5;
  WPARAM WVar6;
  LPARAM LVar7;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14 [8];
  
  if ((*(char *)(param_1 + 0x49) == '\x01') && ((char)PTR_LAB_00408cff_1_0077aebc != '\0')) {
    FUN_00407b80((int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),local_14);
    FUN_00459cc8(*(undefined4 *)(param_1 + 0x264),local_14,&local_1c);
    FUN_0053ac30(param_1,local_1c,local_18);
    ReleaseCapture();
    PTR_LAB_00408cff_1_0077aebc._0_1_ = '\0';
  }
  if (*(int *)(param_2 + 4) != 2) {
    if (*(int *)(param_2 + 4) != 3) {
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
      return;
    }
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (*(char *)(iVar2 + 0x58) == '\0') {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 1;
    }
    FUN_0047703c(*(undefined4 *)(param_1 + 0x264));
    return;
  }
  cVar1 = FUN_0053a434(param_1);
  if ((cVar1 == '\0') ||
     ((cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x50))(), cVar1 == '\0' &&
      (cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x58))(), cVar1 == '\0')))) {
    cVar1 = FUN_005314f0(param_1);
    if (cVar1 == '\0') {
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      BVar4 = IsIconic(pHVar3);
      if (BVar4 != 0) goto LAB_00546194;
    }
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar4 = IsIconic(pHVar3);
    if (BVar4 != 0) {
      LVar7 = 0;
      WVar6 = 0xf120;
      UVar5 = 0x112;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SendMessageA(pHVar3,UVar5,WVar6,LVar7);
      FUN_00547738(*(undefined4 *)(param_1 + 0x26c),0);
    }
    goto LAB_0054623e;
  }
LAB_00546194:
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02') {
LAB_005461b4:
    LVar7 = 0;
    WVar6 = 0xf120;
    UVar5 = 0x112;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  }
  else {
    pHVar3 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0x264));
    BVar4 = IsIconic(pHVar3);
    if (BVar4 != 0) goto LAB_005461b4;
    LVar7 = 0;
    WVar6 = 0xf030;
    UVar5 = 0x112;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  }
  FUN_00547738(*(undefined4 *)(param_1 + 0x26c),0);
LAB_0054623e:
  *(undefined4 *)(param_2 + 4) = 0;
  return;
}

