// rea decompile_all
// name: FUN_00461974
// address: 0x461974
// body: available
// range: 0x461974-0x461bd9 inclusive
// range: 0x461be1-0x461c18 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4619bb (push 0x461bda followed by fs-segment stack chaining); handler 0x461bda lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00461974(int *param_1,undefined4 param_2)

{
  char cVar1;
  HWND pHVar2;
  uint uVar3;
  HBRUSH hbr;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  int aiStackY_181c [1516];
  tagRECT *ptVar10;
  UINT cPoints;
  int iVar11;
  HDC hDC;
  int *piVar12;
  int local_40;
  tagRECT local_30;
  tagRECT local_20;
  HDC local_10;
  undefined4 local_c;
  int *local_8;
  
  bVar9 = 0;
  piVar12 = aiStackY_181c + 0x606;
  local_c = param_2;
  local_8 = param_1;
  if ((*(char *)((int)param_1 + 0x165) == '\0') && (param_1[0x5b] == 0)) {
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
    FUN_0044238c();
    cVar1 = FUN_00442494();
    if ((cVar1 != '\0') && ((*(byte *)((int)local_8 + 0x52) & 2) != 0)) {
      uVar4 = FUN_0044238c();
      FUN_00442d48(uVar4,local_8,0);
    }
    return;
  }
  pHVar2 = (HWND)FUN_00460b1c(param_1);
  local_10 = GetWindowDC(pHVar2);
  uVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = aiStackY_181c + 0x5f1;
  ptVar10 = &local_20;
  pHVar2 = (HWND)FUN_00460b1c(local_8);
  GetClientRect(pHVar2,ptVar10);
  ptVar10 = &local_30;
  pHVar2 = (HWND)FUN_00460b1c(local_8);
  GetWindowRect(pHVar2,ptVar10);
  cPoints = 2;
  ptVar10 = &local_30;
  pHVar2 = (HWND)FUN_00460b1c(local_8);
  MapWindowPoints((HWND)0x0,pHVar2,(LPPOINT)ptVar10,cPoints);
  OffsetRect(&local_20,-local_30.left,-local_30.top);
  ExcludeClipRect(local_10,local_20.left,local_20.top,local_20.right,local_20.bottom);
  local_40 = local_30.left;
  piVar6 = (int *)((int)&local_30 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
  aiStackY_181c[(uint)bVar9 * -2 + 0x5f8] = *(int *)((int)&local_30 + (uint)bVar9 * -8 + 4);
  aiStackY_181c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9] = *piVar6;
  (aiStackY_181c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1] =
       piVar6[(uint)bVar9 * -2 + 1];
  InflateRect(&local_20,local_8[0x5b],local_8[0x5b]);
  local_30.left = local_20.left;
  puVar8 = (undefined4 *)((int)&local_30 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
  puVar7 = (undefined4 *)((int)&local_20 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
  *(undefined4 *)((int)&local_30 + (uint)bVar9 * -8 + 4) =
       *(undefined4 *)((int)&local_20 + (uint)bVar9 * -8 + 4);
  *puVar8 = *puVar7;
  puVar8[(uint)bVar9 * -2 + 1] = puVar7[(uint)bVar9 * -2 + 1];
  if (*(char *)((int)local_8 + 0x165) != '\0') {
    iVar5 = 0;
    if (*(char *)((int)local_8 + 0x163) != '\0') {
      iVar5 = local_8[0x5a];
    }
    if ((char)local_8[0x59] != '\0') {
      iVar5 = iVar5 + local_8[0x5a];
    }
    iVar11 = -0x10;
    pHVar2 = (HWND)FUN_00460b1c(local_8);
    uVar3 = GetWindowLongA(pHVar2,iVar11);
    if ((*(byte *)((int)local_8 + 0x162) & 1) != 0) {
      local_30.left = local_30.left - iVar5;
    }
    if ((*(byte *)((int)local_8 + 0x162) & 2) != 0) {
      local_30.top = local_30.top - iVar5;
    }
    if ((*(byte *)((int)local_8 + 0x162) & 4) != 0) {
      local_30.right = local_30.right + iVar5;
    }
    if ((uVar3 & 0x200000) != 0) {
      iVar11 = (**(code **)PTR_DAT_00786acc)();
      local_30.right = local_30.right + iVar11;
    }
    if ((*(byte *)((int)local_8 + 0x162) & 8) != 0) {
      local_30.bottom = local_30.bottom + iVar5;
    }
    if ((uVar3 & 0x100000) != 0) {
      iVar5 = (**(code **)PTR_DAT_00786acc)();
      local_30.bottom = local_30.bottom + iVar5;
    }
    DrawEdge(local_10,&local_30,
             *(uint *)(&DAT_00776e0c + (uint)*(byte *)((int)local_8 + 0x163) * 4) |
             *(uint *)(&DAT_00776e1c + (uint)*(byte *)(local_8 + 0x59) * 4),
             (uint)*(byte *)((int)local_8 + 0x162) |
             *(uint *)(&DAT_00776e2c + (uint)*(byte *)((int)local_8 + 0x165) * 4) |
             *(uint *)(&DAT_00776e3c + (uint)*(byte *)((int)local_8 + 0x1a5) * 4) | 0x2000);
  }
  IntersectClipRect(local_10,local_30.left,local_30.top,local_30.right,local_30.bottom);
  local_30.left = local_40;
  piVar6 = (int *)((int)&local_30 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
  *(int *)((int)&local_30 + (uint)bVar9 * -8 + 4) = aiStackY_181c[(uint)bVar9 * -2 + 0x5f8];
  *piVar6 = aiStackY_181c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
  piVar6[(uint)bVar9 * -2 + 1] =
       (aiStackY_181c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
  OffsetRect(&local_30,-local_30.left,-local_30.top);
  hbr = (HBRUSH)FUN_00436560(local_8[0x5c]);
  FillRect(local_10,&local_30,hbr);
  *in_FS_OFFSET = uVar4;
  hDC = local_10;
  pHVar2 = (HWND)FUN_00460b1c(local_8,uVar4,piVar12);
  ReleaseDC(pHVar2,hDC);
  return;
}

