// rea decompile_all
// name: FUN_00570f9c
// address: 0x570f9c
// body: available
// range: 0x570f9c-0x5710f4 inclusive
// range: 0x5710fc-0x571100 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x570fe6 (push 0x5710f5 followed by fs-segment stack chaining); handler 0x5710f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00570f9c(int *param_1)

{
  char cVar1;
  HWND pHVar2;
  HDC hdc;
  int nSavedDC;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 auStack_e [10];
  
  cVar1 = FUN_0056b834(param_1[0x88],0);
  if (cVar1 != '\0') {
    return;
  }
  pHVar2 = (HWND)FUN_00460b1c(param_1);
  hdc = GetWindowDC(pHVar2);
  nSavedDC = SaveDC(hdc);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_e + -0x12;
  if ((*(char *)(param_1[0x88] + 0x80) != '\0') &&
     (cVar1 = (**(code **)(*param_1 + 0xe8))(), cVar1 == '\0')) {
    RestoreDC(hdc,nSavedDC);
    pHVar2 = (HWND)FUN_00460b1c(param_1);
    ReleaseDC(pHVar2,hdc);
    *(undefined1 *)(param_1[0x88] + 0x28) = 1;
    FUN_00404cfc();
    return;
  }
  iVar4 = (uint)((char)param_1[0x83] != '\0') * (*(byte *)((int)param_1 + 0x1a5) + 1);
  if (iVar4 == 0) {
    if (*(char *)((int)param_1 + 0x163) != '\0') {
      iVar4 = 1;
    }
    if ((char)param_1[0x59] != '\0') {
      iVar4 = iVar4 + 1;
    }
  }
  FUN_00527f4c(param_1[0x88],0,DAT_00571104);
  iVar6 = param_1[0x12];
  iVar5 = param_1[0x13];
  FUN_0043b8dc(*(undefined4 *)(param_1[0x88] + 0x4c));
  uVar3 = FUN_00436ed0();
  FUN_00510a34(hdc,0,0,iVar4,0,0,uVar3,iVar5,iVar6);
  *in_FS_OFFSET = uVar7;
  RestoreDC(hdc,nSavedDC);
  pHVar2 = (HWND)FUN_00460b1c(param_1);
  ReleaseDC(pHVar2,hdc);
  return;
}

