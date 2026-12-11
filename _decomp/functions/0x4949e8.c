// rea decompile_all
// name: FUN_004949e8
// address: 0x4949e8
// body: available
// range: 0x4949e8-0x494bae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x494b2e (push 0x494baf followed by fs-segment stack chaining); handler 0x494baf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004949e8(int param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  HDC pHVar3;
  int iVar4;
  HWND pHVar5;
  LRESULT LVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  int aiStackY_1828 [1517];
  HDC *lParam;
  UINT UVar8;
  undefined4 uVar9;
  WPARAM WVar10;
  int iVar11;
  int iVar12;
  LPARAM LVar13;
  int *piVar14;
  int local_4c;
  HDC local_3c;
  HDC local_38;
  int local_34;
  int local_30 [7];
  LRESULT local_14;
  undefined4 local_10;
  int local_c;
  int local_8;
  
  bVar7 = 0;
  piVar14 = local_30 + 0xb;
  local_8 = param_1;
  FUN_00403aac(&local_3c,0x30,0);
  iVar2 = FUN_00441034();
  FUN_00405330(iVar2 + 0x18,param_2);
  FUN_0044079c(iVar2);
  local_3c = (HDC)FUN_00440b38(iVar2);
  iVar11 = 0x58;
  local_38 = local_3c;
  pHVar3 = (HDC)FUN_00440b38(iVar2);
  iVar11 = GetDeviceCaps(pHVar3,iVar11);
  iVar12 = 0x5a;
  pHVar3 = (HDC)FUN_00440b38(iVar2);
  iVar12 = GetDeviceCaps(pHVar3,iVar12);
  cVar1 = FUN_00407c0c(local_8 + 0x278);
  if (cVar1 == '\0') {
    local_34 = (*(int *)(local_8 + 0x278) * 0x5a0) / iVar11;
    local_30[0] = (*(int *)(local_8 + 0x27c) * 0x5a0) / iVar12;
    local_30[1] = (*(int *)(local_8 + 0x280) * 0x5a0) / iVar11;
    iVar11 = *(int *)(local_8 + 0x284) * 0x5a0;
    local_30[2] = iVar11 / iVar12;
  }
  else {
    iVar4 = FUN_00440b68(iVar2);
    local_30[1] = (iVar4 * 0x5a0) / iVar11;
    iVar11 = FUN_00440b4c(iVar2,(iVar4 * 0x5a0) % iVar11);
    iVar11 = iVar11 * 0x5a0;
    local_30[2] = iVar11 / iVar12;
  }
  local_30[3] = local_34;
  local_30[(uint)bVar7 * -2 + 4] = local_30[(uint)bVar7 * -2];
  local_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 5] =
       local_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
  (local_30 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 5)[(uint)bVar7 * -2 + 1] =
       (local_30 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
  local_4c = local_34;
  local_30[(uint)bVar7 * -2 + -6] = local_30[(uint)bVar7 * -2];
  local_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -5] =
       local_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
  (local_30 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -5)[(uint)bVar7 * -2 + 1] =
       (local_30 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
  LVar6 = 0;
  iVar11 = FUN_0045a124(local_8,iVar11 % iVar12);
  local_10 = 0xffffffff;
  local_c = SetMapMode(local_3c,1);
  LVar13 = 0;
  WVar10 = 0;
  UVar8 = 0x439;
  pHVar5 = (HWND)FUN_00460b1c(local_8);
  SendMessageA(pHVar5,UVar8,WVar10,LVar13);
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = aiStackY_1828 + 0x5f1;
  do {
    local_34 = local_4c;
    local_30[(uint)bVar7 * -2] = local_30[(uint)bVar7 * -2 + -6];
    local_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         local_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -5];
    (local_30 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
         (local_30 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -5)[(uint)bVar7 * -2 + 1];
    lParam = &local_3c;
    WVar10 = 1;
    UVar8 = 0x439;
    local_14 = LVar6;
    pHVar5 = (HWND)FUN_00460b1c(local_8);
    LVar6 = SendMessageA(pHVar5,UVar8,WVar10,(LPARAM)lParam);
    if ((LVar6 < iVar11) && (LVar6 != -1)) {
      FUN_00440858(iVar2);
    }
  } while ((LVar6 < iVar11) && (LVar6 != -1));
  FUN_00440824(iVar2);
  *in_FS_OFFSET = uVar9;
  LVar13 = 0;
  WVar10 = 0;
  UVar8 = 0x439;
  pHVar5 = (HWND)FUN_00460b1c(local_8,uVar9,piVar14);
  SendMessageA(pHVar5,UVar8,WVar10,LVar13);
  SetMapMode(local_3c,local_c);
  return;
}

