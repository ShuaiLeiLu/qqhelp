// rea decompile_all
// name: FUN_004c20a8
// address: 0x4c20a8
// body: available
// range: 0x4c20a8-0x4c2493 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c20a8(int param_1,int *param_2,int *param_3,HWND param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  HDC hdc;
  uint uVar6;
  HWND pHVar7;
  HWND pHVar8;
  int x;
  int y;
  int iVar9;
  int *piVar10;
  int iVar11;
  DWORD rop;
  UINT uFlags;
  int local_44;
  int local_40;
  uint local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined1 local_14 [8];
  int local_c;
  int local_8;
  
  if (*(int *)(param_1 + 0x14) != 0) {
    return;
  }
  uVar2 = FUN_00472e74(PTR_PTR_004701fc,1,0);
  *(undefined4 *)(param_1 + 0x14) = uVar2;
  *(undefined4 *)(*(int *)(param_1 + 0x14) + 0xc) = 0x100;
  *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x38);
  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x3c);
  iVar3 = *(int *)(param_1 + 0x14);
  *(int *)(iVar3 + 0x3c) = param_1;
  *(undefined1 **)(iVar3 + 0x38) = &LAB_004c2088;
  *(uint *)(*(int *)(param_1 + 0x14) + 0x50) =
       ~DAT_004c2494 & *(uint *)(*(int *)(param_1 + 0x14) + 0x50);
  FUN_00474648(*(undefined4 *)(param_1 + 0x14),0);
  FUN_00473cc8(*(undefined4 *)(param_1 + 0x14),0);
  iVar3 = FUN_0055aa54(param_2,0);
  iVar4 = FUN_005680d4(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  iVar3 = iVar3 + iVar4;
  iVar4 = FUN_00568140(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  local_c = iVar3 + iVar4 + *(int *)(param_1 + 0x10) * -2;
  iVar3 = FUN_0055aa68(param_2,0);
  iVar4 = FUN_00568190(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  iVar3 = iVar3 + iVar4;
  iVar4 = FUN_00568084(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  local_8 = iVar3 + iVar4 + *(int *)(param_1 + 0x10) * -2;
  DAT_0078cb22 = 0xff;
  FUN_004c1f74(param_1,local_c,local_8);
  local_18 = FUN_0055aa54(param_3,0);
  local_1c = FUN_0055aa68(param_3,0);
  iVar3 = FUN_0055aa54(param_2,0);
  if ((iVar3 == local_18) && (iVar3 = FUN_0055aa68(param_2,0), iVar3 == local_1c)) {
    local_20 = 0;
    local_28 = 0;
  }
  else {
    if (*param_3 == 0) {
      local_20 = 0;
    }
    else {
      iVar3 = FUN_005680d4(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
      local_20 = (iVar3 + *param_3) - *(int *)(param_1 + 0x10);
    }
    if (param_3[1] == 0) {
      local_28 = 0;
    }
    else {
      iVar3 = FUN_005680d4(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
      local_28 = (iVar3 + param_3[1]) - *(int *)(param_1 + 0x10);
    }
    iVar3 = FUN_0055aa54(param_2,0);
    if (iVar3 == param_3[2]) {
      local_24 = 0;
    }
    else if (local_20 == 0) {
      iVar3 = FUN_0055aa54(param_2,0);
      iVar3 = iVar3 - local_18;
      iVar4 = FUN_00568140(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
      local_24 = (iVar3 + iVar4) - *(int *)(param_1 + 0x10);
    }
    else {
      local_24 = (local_c - local_20) - local_18;
    }
    iVar3 = FUN_0055aa68(param_2,0);
    if (iVar3 == param_3[3]) {
      iVar3 = 0;
    }
    else if (local_28 == 0) {
      iVar3 = FUN_0055aa68(param_2,0);
      iVar3 = iVar3 - local_1c;
      iVar4 = FUN_00568084(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
      iVar3 = (iVar3 + iVar4) - *(int *)(param_1 + 0x10);
    }
    else {
      iVar3 = (local_8 - local_28) - local_1c;
    }
    local_c = (local_c - local_20) - local_24;
    local_8 = (local_8 - local_28) - iVar3;
    if ((local_20 != 0) || (local_28 != 0)) {
      local_2c = FUN_00515d88(local_c,local_8);
      rop = 0xcc0020;
      iVar9 = local_20;
      iVar11 = local_28;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x18));
      pHVar5 = (HDC)FUN_00436ed0();
      y = 0;
      x = 0;
      iVar3 = local_c;
      iVar4 = local_8;
      FUN_0043b8dc(local_2c);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,iVar3,iVar4,pHVar5,iVar9,iVar11,rop);
      (**(code **)(**(int **)(param_1 + 0x18) + 8))(*(int **)(param_1 + 0x18),local_2c);
      FUN_00414340(&local_2c);
    }
  }
  FUN_0045996c(*(undefined4 *)(param_1 + 0x14),local_c);
  FUN_00459990(*(undefined4 *)(param_1 + 0x14),local_8);
  uVar6 = GetWindowLongA(param_4,-0x14);
  if ((uVar6 & 8) == 8) {
    pHVar8 = (HWND)0xffffffff;
  }
  else {
    pHVar8 = GetWindow(param_4,3);
  }
  uVar2 = 0;
  piVar10 = &local_44;
  iVar3 = FUN_00568190(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  iVar4 = (param_2[1] - iVar3) + *(int *)(param_1 + 0x10) + local_28;
  iVar3 = FUN_005680d4(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc));
  FUN_00407b64((*param_2 - iVar3) + *(int *)(param_1 + 0x10) + local_20,iVar4,0,piVar10,uVar2);
  if (pHVar8 == (HWND)0x0) {
    pHVar8 = param_4;
  }
  FUN_00460af8(*(undefined4 *)(param_1 + 0x14));
  cVar1 = FUN_00460e20(*(undefined4 *)(param_1 + 0x14));
  if (cVar1 != '\0') {
    local_34 = 0x80800a0;
    local_30 = 0;
    iVar3 = -0x14;
    pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x14));
    uVar6 = GetWindowLongA(pHVar7,iVar3);
    uVar6 = uVar6 | local_34;
    iVar3 = -0x14;
    pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x14));
    SetWindowLongA(pHVar7,iVar3,uVar6);
    uFlags = 0x611;
    iVar11 = 0;
    iVar9 = 0;
    iVar3 = local_44;
    iVar4 = local_40;
    pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x14));
    SetWindowPos(pHVar7,pHVar8,iVar3,iVar4,iVar9,iVar11,uFlags);
    FUN_00459920(*(undefined4 *)(param_1 + 0x14),local_44);
    FUN_00459944(*(undefined4 *)(param_1 + 0x14),local_40);
    FUN_00407b80(0,0,local_14);
    pHVar5 = GetDC((HWND)0x0);
    FUN_0043b8dc(*(undefined4 *)(param_1 + 0x18));
    FUN_00436ed0();
    FUN_00460b1c(*(undefined4 *)(param_1 + 0x14));
    (**(code **)PTR_DAT_00786714)();
    iVar3 = 4;
    pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x14));
    ShowWindow(pHVar8,iVar3);
    ReleaseDC((HWND)0x0,pHVar5);
  }
  FUN_00414340(param_1 + 0x18);
  return;
}

