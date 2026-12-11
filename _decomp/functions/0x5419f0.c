// rea decompile_all
// name: FUN_005419f0
// address: 0x5419f0
// body: available
// range: 0x5419f0-0x541caa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005419f0(int param_1,int param_2)

{
  short sVar1;
  undefined1 uVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  HWND hWnd;
  BOOL BVar6;
  int iVar7;
  
  sVar1 = *(short *)(param_2 + 6);
  if (sVar1 != 1) {
    if (sVar1 == 4) {
      *(int *)(param_2 + 0xc) = param_1;
      return 1;
    }
    if (sVar1 == 0x17) {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 0;
      return 1;
    }
    return 0;
  }
  if (((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) != 0) || (*(int *)(param_1 + 0xc0) == 0)) {
    return 0;
  }
  iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if (iVar4 != *(int *)(param_2 + 8)) {
    return 1;
  }
  FUN_0053d238(param_1);
  FUN_0051da14(1);
  FUN_0056ee18(*(undefined4 *)(param_1 + 0xc0),1);
  *(undefined4 *)(param_1 + 0x224) = 0xffffffff;
  uVar5 = FUN_0053d384(param_1);
  *(undefined4 *)(param_1 + 0x224) = uVar5;
  uVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  uVar5 = FUN_00566eac(uVar5,s_CAPTION_00541cb4);
  *(undefined4 *)(param_1 + 0x22c) = uVar5;
  iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if (iVar4 == 0) goto LAB_00541c82;
  if (*(int *)(param_1 + 0x280) == 0) {
LAB_00541b00:
    *(undefined1 *)(param_1 + 0x220) = 0;
  }
  else {
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar6 = IsZoomed(hWnd);
    if (BVar6 == 0) goto LAB_00541b00;
    iVar4 = FUN_0053f2ac(param_1);
    iVar7 = FUN_00530868(*(undefined4 *)(param_1 + 0x264));
    *(bool *)(param_1 + 0x220) = iVar7 + 4 < iVar4;
  }
  FUN_0053c9b0(param_1,1);
  FUN_0053b050(param_1);
  if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
     (iVar4 = FUN_00474718(*(int *)(param_1 + 0x264)),
     iVar4 == *(int *)(*(int *)PTR_DAT_007876e4 + 0x6c))) {
    *(undefined1 *)(param_1 + 0x25c) = 1;
  }
  iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if ((*(byte *)(iVar4 + 0x1c) & 1) == 0) {
    if ((*(int *)(*(int *)(param_1 + 0x264) + 0x248) != 0) && (*(char *)(param_1 + 0xd2) != '\0')) {
      *(undefined1 *)(param_1 + 0xd1) = 1;
    }
    FUN_0053aaac(param_1,1);
    if (*(char *)(param_1 + 0xd1) == '\0') {
      uVar2 = FUN_0053a628(param_1);
      *(undefined1 *)(param_1 + 0xd1) = uVar2;
    }
    if ((*(int *)(param_1 + 0x240) != 0) &&
       (iVar4 = FUN_0045d814(*(undefined4 *)(param_1 + 0x264)), -1 < iVar4 + -1)) {
      iVar7 = 0;
      do {
        uVar5 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar7);
        cVar3 = FUN_00404544(uVar5,PTR_PTR_00443954);
        if (cVar3 != '\0') {
          uVar5 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar7);
          cVar3 = FUN_00548740(*(undefined4 *)(param_1 + 0x240),uVar5);
          if (cVar3 != '\0') {
            uVar5 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar7);
            FUN_0053f2e4(param_1,uVar5,1);
          }
        }
        iVar7 = iVar7 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
  *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') {
    FUN_0053b700(param_1,1);
  }
  FUN_0053f14c(param_1);
  if ((*(char *)(param_1 + 0x50) != '\0') && (*(char *)(*(int *)(param_1 + 0xc0) + 0xd) == '\0')) {
    FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    uVar5 = FUN_0055ecc4();
    FUN_0045a350(*(undefined4 *)(param_1 + 0x264),uVar5);
  }
  uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  FUN_00530af4(uVar5,*(undefined1 *)(param_1 + 0x68),0);
LAB_00541c82:
  if (*(int *)(param_1 + 0x240) == 0) {
    FUN_0053b954(param_1);
  }
  else {
    FUN_0054839c(*(int *)(param_1 + 0x240),0);
  }
  return 1;
}

