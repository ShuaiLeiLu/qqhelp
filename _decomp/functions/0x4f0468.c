// rea decompile_all
// name: FUN_004f0468
// address: 0x4f0468
// body: available
// range: 0x4f0468-0x4f05b8 inclusive
// range: 0x4f05c0-0x4f05c5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f04cc (push 0x4f05b9 followed by fs-segment stack chaining); handler 0x4f05b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f0468(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  HWND pHVar3;
  undefined2 extraout_var;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_d8 [128];
  undefined1 *puVar6;
  undefined1 *puVar7;
  tagRECT *ptVar8;
  undefined4 uVar9;
  UINT cPoints;
  undefined4 uVar10;
  HDC hDC;
  undefined1 *puVar11;
  tagRECT local_34;
  tagRECT local_24;
  int local_14;
  HDC local_10;
  undefined1 local_a;
  undefined1 local_9;
  undefined4 local_8;
  
  puVar11 = auStackY_d8 + 0xd4;
  if (-1 < param_2) {
    local_8 = param_1;
    iVar2 = FUN_0049afc4(*(undefined4 *)(param_1 + 0x78),param_2);
    if (*(char *)(iVar2 + 0x57) != '\0') {
      local_9 = DAT_004f05c8;
      local_a = 0;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
      local_10 = GetWindowDC(pHVar3);
      local_14 = SaveDC(local_10);
      uVar10 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStackY_d8 + 0x90;
      ptVar8 = &local_24;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
      GetClientRect(pHVar3,ptVar8);
      ptVar8 = &local_34;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
      GetWindowRect(pHVar3,ptVar8);
      cPoints = 2;
      ptVar8 = &local_34;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
      MapWindowPoints((HWND)0x0,pHVar3,(LPPOINT)ptVar8,cPoints);
      FUN_00407c24(&local_24,-local_34.left,-local_34.top);
      FUN_00458aec(local_10,-local_34.left,-local_34.top);
      FUN_00436f50(*(undefined4 *)(*(int *)(local_8 + 0x78) + 0x220),local_10);
      uVar4 = CONCAT22(extraout_var,DAT_004f05cc);
      uVar9 = 0;
      puVar7 = &local_9;
      puVar6 = &local_a;
      uVar1 = *(undefined4 *)(local_8 + 0x78);
      uVar5 = FUN_0049afc4(uVar1,param_2);
      FUN_004effbc(local_8,uVar1,uVar5,puVar6,puVar7,uVar9,uVar4);
      *in_FS_OFFSET = uVar10;
      FUN_00436f50(*(undefined4 *)(*(int *)(local_8 + 0x78) + 0x220),0,puVar11);
      RestoreDC(local_10,local_14);
      hDC = local_10;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
      ReleaseDC(pHVar3,hDC);
      return;
    }
  }
  return;
}

