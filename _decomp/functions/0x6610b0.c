// rea decompile_all
// name: FUN_006610b0
// address: 0x6610b0
// body: available
// range: 0x6610b0-0x66128b inclusive
// range: 0x661293-0x661299 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x661176 (push 0x66128c followed by fs-segment stack chaining); handler 0x66128c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006610b0(int param_1)

{
  char cVar1;
  HDC hdc;
  HGDIOBJ pvVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  HWND hWnd;
  uint uVar6;
  int y;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  int cx;
  int cy;
  UINT uFlags;
  undefined4 uStack_70;
  tagTEXTMETRICA local_58;
  int *local_20;
  int local_1c;
  HDWP local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  if (((*(int *)(*(int *)(param_1 + 0x244) + 8) == 0) || (*(char *)(param_1 + 0x240) != '\0')) ||
     ((*(byte *)(param_1 + 0x1c) & 1) != 0)) {
    return;
  }
  hdc = GetDC((HWND)0x0);
  pvVar2 = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(param_1 + 0x68));
  uStack_70 = 0x6610fa;
  pvVar2 = SelectObject(hdc,pvVar2);
  uStack_70 = 0x661106;
  GetTextMetricsA(hdc,&local_58);
  uStack_70 = 0x66110d;
  SelectObject(hdc,pvVar2);
  uStack_70 = 0x661115;
  ReleaseDC((HWND)0x0,hdc);
  iVar3 = *(int *)(*(int *)(param_1 + 0x244) + 8);
  local_c = *(int *)(param_1 + 0x23c);
  local_8 = (iVar3 + local_c + -1) / local_c;
  local_c = (*(int *)(param_1 + 0x48) + -10) / local_c;
  iVar7 = (*(int *)(param_1 + 0x4c) - local_58.tmHeight) + -5;
  local_10 = iVar7 / local_8;
  uVar6 = iVar7 % local_8;
  local_14 = (int)uVar6 >> 1;
  if (local_14 < 0) {
    local_14 = local_14 + (uint)((uVar6 & 1) != 0);
  }
  local_14 = local_14 + local_58.tmHeight + 1;
  local_18 = BeginDeferWindowPos(iVar3);
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  iVar3 = *(int *)(*(int *)(param_1 + 0x244) + 8);
  if (-1 < iVar3 + -1) {
    iVar7 = 0;
    local_1c = iVar3;
    do {
      local_20 = (int *)FUN_00428d5c(*(undefined4 *)(param_1 + 0x244),iVar7);
      iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x244),iVar7);
      uVar5 = *(undefined4 *)(iVar3 + 0x218);
      uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
      FUN_0056e160(uVar5,uVar4);
      (**(code **)(*local_20 + 0x70))(local_20,*(undefined1 *)(param_1 + 0x5f));
      uVar5 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x244),iVar7);
      FUN_0065e6f4(uVar5,*(undefined1 *)(param_1 + 0x242));
      cVar1 = FUN_004045b4(local_20);
      if (cVar1 == '\0') {
        iVar3 = (iVar7 / local_8) * local_c + 8;
      }
      else {
        iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x244),iVar7);
        iVar3 = ((iVar7 / local_8) * local_c + 8 + local_c) - *(int *)(iVar3 + 0x48);
      }
      uFlags = 0x14;
      y = (iVar7 % local_8) * local_10 + local_14;
      hWndInsertAfter = (HWND)0x0;
      cx = local_c;
      cy = local_10;
      hWnd = (HWND)FUN_00460b1c(local_20);
      local_18 = DeferWindowPos(local_18,hWnd,hWndInsertAfter,iVar3,y,cx,cy,uFlags);
      FUN_0045a0d0(local_20,1);
      iVar7 = iVar7 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  *in_FS_OFFSET = uStack_70;
  uStack_70 = 0x66128b;
  EndDeferWindowPos(local_18);
  return;
}

