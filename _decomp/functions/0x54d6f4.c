// rea decompile_all
// name: FUN_0054d6f4
// address: 0x54d6f4
// body: available
// range: 0x54d6f4-0x54d9c0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0054d6f4(int param_1)

{
  int *piVar1;
  char cVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  HDC hdc;
  HWND hWnd;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  byte bVar9;
  uint auStackY_1808 [1523];
  HRGN hRgn;
  int iVar10;
  BOOL bRedraw;
  uint local_30;
  undefined4 local_2c [4];
  float10 local_1c;
  int local_10;
  
  bVar9 = 0;
  FUN_004b7838(param_1,0xc);
  iVar10 = *(int *)(param_1 + 0x48);
  cVar2 = FUN_00404544(iVar10,PTR_PTR_0052e690);
  if (cVar2 == '\0') {
    *(undefined4 *)(param_1 + 0xe0) = 0;
  }
  else {
    *(int *)(param_1 + 0xe0) = iVar10;
    *(undefined4 *)(param_1 + 0xe4) = *(undefined4 *)(iVar10 + 0x280);
  }
  if (5 < *(int *)PTR_DAT_00786844) {
    cVar2 = FUN_00530a60();
    if (cVar2 == '\0') {
      uVar6 = 0;
      goto LAB_0054d76c;
    }
  }
  iVar10 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0xe0) + 0xc0));
  uVar6 = (uint)*(ushort *)(*(int *)(*(int *)(iVar10 + 0x6c) + 0x20) + 4);
LAB_0054d76c:
  uVar4 = FUN_0043db50(1,(int)uVar6 / *(int *)(param_1 + 0x34));
  *(undefined4 *)(param_1 + 0xf8) = uVar4;
  uVar3 = FUN_0054d430(param_1);
  *(undefined1 *)(param_1 + 0xc0) = uVar3;
  if (*(int *)(param_1 + 0xe8) == 0) {
    uVar4 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0xe0) + 0x264));
    *(undefined4 *)(param_1 + 0xe8) = uVar4;
  }
  local_30 = FUN_0054d430(param_1);
  local_30 = local_30 & 0xff;
  *(double *)(param_1 + 200) = (double)local_30;
  if (((double)_DAT_0054d9c4 < *(double *)(param_1 + 200)) || (*(char *)(param_1 + 0xf4) == '\0')) {
    local_30 = FUN_0054d430(param_1);
    local_30 = local_30 & 0xff;
    if ((double)local_30 <= *(double *)(param_1 + 200)) {
      if (*(int *)(param_1 + 0xe4) == 0) {
        GetWindowRect(*(HWND *)(param_1 + 0xe8),(LPRECT)(param_1 + 0x50));
      }
      else {
        FUN_00459b50(*(undefined4 *)(*(int *)(param_1 + 0xe4) + 0x18),local_2c);
        puVar7 = (uint *)(param_1 + 0x54 + (uint)bVar9 * -8);
        *(undefined4 *)(param_1 + 0x50) = local_2c[0];
        puVar8 = puVar7 + (uint)bVar9 * -2 + 1;
        *puVar7 = auStackY_1808[(uint)bVar9 * -2 + 0x5f8];
        *puVar8 = auStackY_1808[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        puVar8[(uint)bVar9 * -2 + 1] =
             (auStackY_1808 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
      }
      uVar6 = FUN_0055aa54(param_1 + 0x50,0);
      iVar10 = (int)uVar6 >> 1;
      if (iVar10 < 0) {
        iVar10 = iVar10 + (uint)((uVar6 & 1) != 0);
      }
      *(int *)(param_1 + 0xa0) = iVar10 + *(int *)(param_1 + 0x50);
      uVar6 = FUN_0055aa68(param_1 + 0x50,0);
      iVar10 = (int)uVar6 >> 1;
      if (iVar10 < 0) {
        iVar10 = iVar10 + (uint)((uVar6 & 1) != 0);
      }
      *(int *)(param_1 + 0xa8) = iVar10 + *(int *)(param_1 + 0x54);
      FUN_0054e3c8(param_1);
      *(double *)(param_1 + 0x70) = (double)*(int *)(param_1 + 0x50);
      *(double *)(param_1 + 0x78) = (double)*(int *)(param_1 + 0x54);
      *(double *)(param_1 + 0x80) = (double)*(int *)(param_1 + 0x58);
      *(double *)(param_1 + 0x88) = (double)*(int *)(param_1 + 0x5c);
    }
  }
  else {
    *(double *)(param_1 + 0x70) = (double)*(int *)(param_1 + 0x60);
    *(double *)(param_1 + 0x78) = (double)*(int *)(param_1 + 100);
    *(double *)(param_1 + 0x80) = (double)*(int *)(param_1 + 0x68);
    *(double *)(param_1 + 0x88) = (double)*(int *)(param_1 + 0x6c);
  }
  uVar6 = FUN_0054d430(param_1);
  local_30 = (uVar6 & 0xff) - (uint)*(byte *)(param_1 + 0xc1);
  local_1c = (float10)(int)local_30;
  local_10 = FUN_0043db50(1,*(int *)(param_1 + 0xf8) + -1);
  *(double *)(param_1 + 0xd0) = (double)(local_1c / (float10)local_10);
  piVar1 = *(int **)(param_1 + 0xf0);
  if (piVar1 == (int *)0x0) {
    uVar4 = FUN_0055aa68(param_1 + 0x50,0);
    uVar5 = FUN_0055aa54(param_1 + 0x50,0);
    uVar4 = FUN_00515d88(uVar5,uVar4);
    *(undefined4 *)(param_1 + 0xf0) = uVar4;
  }
  else {
    uVar4 = FUN_0055aa54(param_1 + 0x50,0);
    (**(code **)(*piVar1 + 0x40))(piVar1,uVar4);
    uVar4 = FUN_0055aa68(param_1 + 0x50,0);
    (**(code **)(**(int **)(param_1 + 0xf0) + 0x34))(*(int **)(param_1 + 0xf0),uVar4);
  }
  iVar10 = 0;
  FUN_0043b8dc(*(undefined4 *)(param_1 + 0xf0));
  hdc = (HDC)FUN_00436ed0();
  SetStretchBltMode(hdc,iVar10);
  if (*(int *)(param_1 + 0xe4) == 0) {
    if (*(int *)(param_1 + 0xd8) != 0) {
      FUN_004043ac();
    }
    uVar4 = FUN_0052f7e0(*(undefined4 *)(param_1 + 0xe8));
    *(undefined4 *)(param_1 + 0xd8) = uVar4;
    bRedraw = 0;
    hRgn = (HRGN)0x0;
    hWnd = (HWND)FUN_00460b1c(uVar4);
    SetWindowRgn(hWnd,hRgn,bRedraw);
  }
  else {
    *(undefined4 *)(param_1 + 0xd8) = *(undefined4 *)(*(int *)(param_1 + 0xe4) + 0x18);
  }
  return;
}

