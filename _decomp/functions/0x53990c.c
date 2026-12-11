// rea decompile_all
// name: FUN_0053990c
// address: 0x53990c
// body: available
// range: 0x53990c-0x539c43 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053990c(int param_1,int param_2,int param_3)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  HWND pHVar5;
  uint uVar6;
  WPARAM wParam;
  undefined1 uVar7;
  UINT Msg;
  BOOL BVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  RECT *prcRect;
  LPARAM lParam;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puVar9 = (undefined1 *)((int)register0x00000010 + -4);
  puVar10 = (undefined1 *)((int)register0x00000010 + -4);
  puVar11 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_3;
  if (*(int *)(param_1 + 0x26c) == 0) {
    FUN_0053b478(param_1);
  }
  if (*(int *)(param_1 + 0x26c) == 0) {
    return;
  }
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if (*(char *)(iVar3 + 0x58) != '\0') {
    FUN_00547738(*(int *)(param_1 + 0x26c),0 < *(int *)(*(int *)(param_1 + 0x26c) + 0x78));
    if ((*(char *)(param_1 + 0x3c) != '\0') &&
       (iVar3 = FUN_0046c608(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34)), 0 < iVar3)) {
      uVar7 = 1;
      iVar3 = FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34));
      FUN_004056e8(*(undefined4 *)(iVar3 + 8),s_SkinSelectItem_00539c4c);
      if ((bool)uVar7) {
        while( true ) {
          FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34),0);
          iVar3 = FUN_0046c608();
          if (iVar3 < 1) break;
          uVar4 = FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34),0);
          local_10 = FUN_0046c618(uVar4,0);
          uVar4 = FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34),0);
          FUN_0046c848(uVar4,0);
          FUN_00414340(&local_10);
        }
        local_10 = FUN_0046c618(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34),0);
        FUN_0046c848(*(undefined4 *)(*(int *)(param_1 + 0x26c) + 0x34),0);
        FUN_00414340(&local_10);
      }
      FUN_005473a4(*(undefined4 *)(param_1 + 0x26c));
    }
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    FUN_00520fcc(*(undefined4 *)(iVar3 + 0x44),*(undefined4 *)(param_1 + 0x26c),1);
    uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    FUN_0046e25c(*(undefined4 *)(param_1 + 0x26c),uVar4);
    (**(code **)(**(int **)(param_1 + 0x26c) + 0x40))(*(int **)(param_1 + 0x26c),param_2,local_c);
    FUN_0046e25c(*(undefined4 *)(param_1 + 0x26c),0);
    return;
  }
  iVar3 = -0x10;
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  uVar6 = GetWindowLongA(pHVar5,iVar3);
  uVar6 = uVar6 & 0xefffffff;
  iVar3 = -0x10;
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  SetWindowLongA(pHVar5,iVar3,uVar6);
  BVar8 = 0;
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  local_8 = GetSystemMenu(pHVar5,BVar8);
  piVar1 = *(int **)(param_1 + 0x26c);
  cVar2 = FUN_00547a48(piVar1);
  if ((cVar2 == '\0') || (cVar2 = (**(code **)(*piVar1 + 0x58))(), cVar2 == '\0')) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  FUN_005398e0(0xf120,uVar4);
  cVar2 = FUN_00546ad8(piVar1);
  if (cVar2 != '\0') {
    pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar8 = IsIconic(pHVar5);
    if (BVar8 == 0) {
      uVar4 = 1;
      goto LAB_00539b15;
    }
  }
  uVar4 = 0;
LAB_00539b15:
  FUN_005398e0(0xf010,uVar4);
  cVar2 = FUN_00547aa8(piVar1);
  if (((cVar2 == '\0') || (cVar2 = FUN_00546b24(piVar1), cVar2 == '\0')) ||
     (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) != '\0')) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  FUN_005398e0(0xf000,uVar4);
  cVar2 = (**(code **)(*piVar1 + 0x4c))(piVar1,*piVar1,puVar9);
  if ((cVar2 == '\0') || (cVar2 = (**(code **)(*piVar1 + 0x54))(), cVar2 == '\0')) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  FUN_005398e0(0xf020,uVar4);
  cVar2 = (**(code **)(*piVar1 + 0x48))(piVar1,*piVar1,puVar10);
  if ((cVar2 == '\0') || (cVar2 = (**(code **)(*piVar1 + 0x50))(), cVar2 == '\0')) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  FUN_005398e0(0xf030,uVar4);
  cVar2 = (**(code **)(*piVar1 + 0x44))(piVar1,*piVar1,puVar11);
  if ((cVar2 == '\0') || (cVar2 = FUN_00546a30(piVar1), cVar2 == '\0')) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  FUN_005398e0(0xf060,uVar4);
  iVar3 = -0x10;
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  uVar6 = GetWindowLongA(pHVar5,iVar3);
  uVar6 = uVar6 | 0x10000000;
  iVar3 = -0x10;
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  SetWindowLongA(pHVar5,iVar3,uVar6);
  prcRect = (RECT *)0x0;
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  wParam = TrackPopupMenu(local_8,0x102,param_2,local_c,0,pHVar5,prcRect);
  if (wParam != 0) {
    lParam = 0;
    Msg = 0x112;
    pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    PostMessageA(pHVar5,Msg,wParam,lParam);
  }
  return;
}

