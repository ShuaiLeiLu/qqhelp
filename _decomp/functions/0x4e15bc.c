// rea decompile_all
// name: FUN_004e15bc
// address: 0x4e15bc
// body: available
// range: 0x4e15bc-0x4e181f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e15de (push 0x4e1820 followed by fs-segment stack chaining); handler 0x4e1820 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e15bc(int *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  WPARAM wParam;
  LRESULT LVar4;
  HWND pHVar5;
  int iVar6;
  HDC hDC;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  RECT *pRVar8;
  undefined4 uVar9;
  undefined4 uStack_1050;
  undefined1 *puStack_104c;
  undefined1 *puStack_1048;
  undefined4 local_1038 [2];
  undefined4 local_1030;
  RECT local_1028;
  tagRECT local_1018;
  undefined1 local_1008 [4];
  int *piStack_1004;
  undefined4 local_8;
  
  puStack_1048 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_104c = &LAB_004e1820;
  uStack_1050 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1050;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  piStack_1004 = param_1;
  if (*(int *)(param_1[0x1b] + 0x44) != 0) {
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    (**(code **)(**(int **)(iVar2 + 0xc) + 8))
              (*(int **)(iVar2 + 0xc),*(undefined4 *)(*(int *)(param_1[0x1b] + 0x44) + 0x68));
    puVar1 = puStack_1048;
  }
  puStack_1048 = puVar1;
  GetWindowRect((HWND)param_1[0x15],&local_1018);
  uVar3 = GetWindowLongA((HWND)param_1[0x15],-0x14);
  if ((uVar3 & 0x2000) == 0x2000) {
    uVar9 = 3;
    pRVar8 = &local_1028;
    (**(code **)(*param_1 + 0x1c))(param_1,local_1038,*param_1,pRVar8,3);
    FUN_00407b64(local_1030,3,param_1[7] + -3,pRVar8,uVar9);
  }
  else {
    iVar2 = FUN_0055aa68(&local_1018,0);
    iVar2 = iVar2 + -3;
    pRVar8 = &local_1028;
    (**(code **)(*param_1 + 0x1c))(param_1,local_1038,*param_1,pRVar8,iVar2);
    FUN_00407b64(3,3,local_1038[0],pRVar8,iVar2);
  }
  wParam = SendMessageA((HWND)param_1[0x15],0x147,0,0);
  if ((int)wParam < 0) {
    LVar4 = SendMessageA((HWND)param_1[0x15],0xe,0,0);
    FUN_004053cc(&local_8,0,LVar4);
    if (LVar4 != 0) {
      SendMessageA((HWND)param_1[0x15],0xd,LVar4 + 1,local_8);
    }
  }
  else {
    LVar4 = SendMessageA((HWND)param_1[0x15],0x148,wParam,(LPARAM)local_1008);
    if (LVar4 == -1) {
      LVar4 = 0;
    }
    FUN_004053cc(&local_8,local_1008,LVar4);
  }
  uVar3 = GetWindowLongA((HWND)param_1[0x15],-0x10);
  bVar7 = (uVar3 & 3) == 3;
  pHVar5 = GetFocus();
  if (pHVar5 == (HWND)param_1[0x15] && bVar7) {
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar2 + 0x14),0);
    FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    uVar9 = FUN_00436ed0();
    FUN_00510860(uVar9,&local_1028,0xff00000d);
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),0xff00000e);
  }
  else {
    iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
  }
  iVar2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
  FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
  if (local_8 != 0) {
    iVar6 = (uint)bVar7 + local_1028.top;
    iVar2 = local_8;
    uVar9 = FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    FUN_00436c28(uVar9,&local_1028,(uint)bVar7 + local_1028.left,iVar2,iVar6);
  }
  pHVar5 = GetFocus();
  if (pHVar5 == (HWND)param_1[0x15] && bVar7) {
    pRVar8 = &local_1028;
    FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    hDC = (HDC)FUN_00436ed0();
    DrawFocusRect(hDC,pRVar8);
  }
  puVar1 = puStack_1048;
  *in_FS_OFFSET = uStack_1050;
  puStack_1048 = &LAB_004e1827;
  puStack_104c = (undefined1 *)0x4e181f;
  FUN_004052dc(&local_8,uStack_1050,puVar1);
  return;
}

