// rea decompile_all
// name: FUN_0043b60c
// address: 0x43b60c
// body: available
// range: 0x43b60c-0x43b7dc inclusive
// range: 0x43b7e4-0x43b847 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43b704 (push 0x43b848 followed by fs-segment stack chaining); handler 0x43b848 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43b74f (push 0x43b7dd followed by fs-segment stack chaining); handler 0x43b7dd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043b60c(int *param_1,int param_2,int *param_3)

{
  HPALETTE hPal;
  bool bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  HDC pHVar6;
  HGDIOBJ h;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar8;
  int ySrc;
  int iVar9;
  DWORD rop;
  undefined1 auStack_1e [9];
  tagPOINT local_15;
  char local_d;
  HPALETTE local_c;
  int local_8;
  
  iVar9 = param_1[10];
  local_8 = param_2;
  FUN_00436fa4(param_2,DAT_0043b858);
  FUN_0043bc88(param_1);
  local_c = (HPALETTE)0x0;
  local_d = 0;
  hPal = *(HPALETTE *)(iVar9 + 0x10);
  if (hPal != (HPALETTE)0x0) {
    local_c = SelectPalette(*(HDC *)(local_8 + 4),hPal,-1);
    RealizePalette(*(HDC *)(local_8 + 4));
  }
  local_d = hPal != (HPALETTE)0x0;
  iVar3 = GetDeviceCaps(*(HDC *)(local_8 + 4),0xc);
  iVar4 = GetDeviceCaps(*(HDC *)(local_8 + 4),0xe);
  iVar7 = (int)((ulonglong)((longlong)iVar3 * (longlong)iVar4) >> 0x20);
  iVar3 = (int)((longlong)iVar3 * (longlong)iVar4);
  if ((iVar3 < 9) &&
     (iVar7 = (uint)*(ushort *)(iVar9 + 0x2a) * (uint)*(ushort *)(iVar9 + 0x28), iVar3 < iVar7)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    GetBrushOrgEx(*(HDC *)(local_8 + 4),&local_15);
    SetStretchBltMode(*(HDC *)(local_8 + 4),4);
    SetBrushOrgEx(*(HDC *)(local_8 + 4),local_15.x,local_15.y,&local_15);
  }
  else {
    cVar2 = FUN_0043b998(param_1,iVar7);
    if (cVar2 == '\0') {
      iVar3 = 3;
      pHVar6 = (HDC)FUN_00436ed0(local_8);
      SetStretchBltMode(pHVar6,iVar3);
    }
  }
  uVar8 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_1e + -0x1a;
  cVar2 = (**(code **)(*param_1 + 0x28))();
  if (cVar2 != '\0') {
    FUN_0043bc28(param_1);
  }
  uVar5 = FUN_0043b8dc(param_1);
  FUN_00436fa4(uVar5,DAT_0043b858);
  cVar2 = (**(code **)(*param_1 + 0x28))();
  if (cVar2 == '\0') {
    rop = *(DWORD *)(local_8 + 0x20);
    iVar3 = *(int *)(iVar9 + 0x20);
    iVar9 = *(int *)(iVar9 + 0x1c);
    ySrc = 0;
    iVar7 = 0;
    iVar4 = FUN_0043b8dc(param_1);
    StretchBlt(*(HDC *)(local_8 + 4),*param_3,param_3[1],param_3[2] - *param_3,
               param_3[3] - param_3[1],*(HDC *)(iVar4 + 4),iVar7,ySrc,iVar9,iVar3,rop);
    *in_FS_OFFSET = uVar8;
    if (local_d != '\0') {
      SelectPalette(*(HDC *)(local_8 + 4),local_c,-1);
    }
    return;
  }
  *in_FS_OFFSET = auStack_1e + -0x26;
  CreateCompatibleDC((HDC)0x0);
  pHVar6 = (HDC)FUN_004372c8();
  h = SelectObject(pHVar6,*(HGDIOBJ *)(iVar9 + 0xc));
  iVar3 = param_3[2] - *param_3;
  iVar4 = param_3[3] - param_3[1];
  iVar7 = FUN_0043b8dc(param_1);
  uVar8 = 0;
  FUN_0043746c(*(undefined4 *)(local_8 + 4),*param_3,param_3[1],0,0,pHVar6,
               *(undefined4 *)(iVar9 + 0x20),*(undefined4 *)(iVar9 + 0x1c),0,0,
               *(undefined4 *)(iVar7 + 4),iVar4,iVar3);
  *in_FS_OFFSET = uVar8;
  if (h != (HGDIOBJ)0x0) {
    SelectObject(pHVar6,h);
  }
  if (pHVar6 != (HDC)0x0) {
    DeleteDC(pHVar6);
  }
  return;
}

