// rea decompile_all
// name: FUN_004393d0
// address: 0x4393d0
// body: available
// range: 0x4393d0-0x4395c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x439403 (push 0x4395e5 followed by fs-segment stack chaining); handler 0x4395e5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x439437 (push 0x4395c8 followed by fs-segment stack chaining); handler 0x4395c8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004393d0(int param_1,char param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 HDC param_6)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HDC pHVar7;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  RECT *pRVar8;
  undefined4 uVar9;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_28;
  RECT local_24;
  LPCSTR local_14;
  HDC local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_28 = 0;
  local_9 = 0;
  if (param_2 != '\0') {
    puStack_48 = (undefined1 *)0x4393ea;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
    local_9 = extraout_DL;
  }
  puStack_4c = &LAB_004395e5;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_1;
  FUN_0043667c(param_1,0);
  *(undefined4 *)(local_8 + 0x58) = param_3;
  local_10 = param_6;
  if (param_6 == (HDC)0x0) {
    local_10 = GetDC((HWND)0x0);
  }
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)register0x00000010 + -0x5c;
  iVar2 = FUN_0043998c(*(undefined4 *)(local_8 + 0x58));
  if (iVar2 == 0) {
    iVar2 = (**(code **)(**(int **)(local_8 + 0x58) + 0x2c))();
    if (iVar2 == 0) {
      iVar2 = GetDeviceCaps(local_10,4);
      FUN_00439fec(*(undefined4 *)(local_8 + 0x58),iVar2 * 100);
    }
    else {
      iVar2 = GetDeviceCaps(local_10,8);
      iVar3 = GetDeviceCaps(local_10,4);
      iVar3 = iVar3 * 100;
      piVar1 = *(int **)(local_8 + 0x58);
      iVar4 = (**(code **)(*piVar1 + 0x2c))();
      iVar2 = MulDiv(iVar4,iVar3,iVar2);
      FUN_00439fec(piVar1,iVar2);
    }
  }
  iVar2 = FUN_00439974(*(undefined4 *)(local_8 + 0x58));
  if (iVar2 == 0) {
    iVar2 = (**(code **)(**(int **)(local_8 + 0x58) + 0x20))();
    if (iVar2 == 0) {
      iVar2 = GetDeviceCaps(local_10,6);
      FUN_00439fb0(*(undefined4 *)(local_8 + 0x58),iVar2 * 100);
    }
    else {
      iVar2 = GetDeviceCaps(local_10,10);
      iVar3 = GetDeviceCaps(local_10,6);
      iVar3 = iVar3 * 100;
      piVar1 = *(int **)(local_8 + 0x58);
      iVar4 = (**(code **)(*piVar1 + 0x20))();
      iVar2 = MulDiv(iVar4,iVar3,iVar2);
      FUN_00439fb0(piVar1,iVar2);
    }
  }
  uVar5 = FUN_00439974(*(undefined4 *)(local_8 + 0x58));
  pRVar8 = &local_24;
  uVar6 = FUN_0043998c(*(undefined4 *)(local_8 + 0x58));
  FUN_0042742c(0,0,uVar6,pRVar8,uVar5);
  iVar2 = FUN_0040559c(param_5);
  if (iVar2 < 1) {
    iVar2 = FUN_0040559c(param_4);
    if (iVar2 < 1) {
      local_14 = (LPCSTR)0x0;
      goto LAB_00439581;
    }
  }
  FUN_0040565c(&local_28,4);
  local_14 = (LPCSTR)FUN_0040579c(local_28);
LAB_00439581:
  pHVar7 = CreateEnhMetaFileA(local_10,(LPCSTR)0x0,&local_24,local_14);
  if (pHVar7 == (HDC)0x0) {
    FUN_00437220();
  }
  FUN_00436f50(local_8,pHVar7);
  *in_FS_OFFSET = uVar9;
  if (param_6 == (HDC)0x0) {
    ReleaseDC((HWND)0x0,local_10);
  }
  return;
}

