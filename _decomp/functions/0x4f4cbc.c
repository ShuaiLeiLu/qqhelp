// rea decompile_all
// name: FUN_004f4cbc
// address: 0x4f4cbc
// body: available
// range: 0x4f4cbc-0x4f523d inclusive
// range: 0x4f5245-0x4f524b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f4d3b (push 0x4f523e followed by fs-segment stack chaining); handler 0x4f523e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f4cbc(int param_1,int param_2)

{
  undefined4 *puVar1;
  char cVar2;
  undefined1 uVar3;
  HWND pHVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  HDC pHVar9;
  int iVar10;
  HDC hdc;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar11;
  int iVar12;
  undefined1 *puVar13;
  int iVar14;
  undefined4 uVar15;
  undefined1 *puVar16;
  int x1;
  undefined4 uVar17;
  int y1;
  DWORD DVar18;
  undefined4 uVar19;
  tagPAINTSTRUCT *ptVar20;
  undefined1 local_cc [2];
  undefined1 auStack_ca [6];
  undefined1 local_c4 [16];
  undefined1 local_b4 [49];
  undefined1 local_83;
  tagPAINTSTRUCT local_7c;
  undefined1 local_3c [36];
  int *local_18;
  int local_14;
  HDC local_10;
  int local_c;
  int local_8;
  
  if (*(int *)(param_1 + 0xac) == 0) {
    return;
  }
  local_18 = (int *)0x0;
  ptVar20 = &local_7c;
  local_c = param_2;
  local_8 = param_1;
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
  BeginPaint(pHVar4,ptVar20);
  local_10 = *(HDC *)(local_c + 4);
  if (local_10 == (HDC)0x0) {
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0xac));
    local_10 = GetDC(pHVar4);
  }
  local_14 = SaveDC(local_10);
  uVar19 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_cc + -0x18;
  cVar2 = FUN_0051cab4(*(undefined4 *)(local_8 + 0xac));
  if ((((cVar2 != '\0') && ((*(byte *)(*(int *)(local_8 + 0xac) + 0x1c) & 8) == 0)) &&
      ((*(byte *)(*(int *)(local_8 + 0xac) + 0x1c) & 1) == 0)) &&
     (cVar2 = FUN_0056d954(*(undefined4 *)(local_8 + 0x6c)), cVar2 == '\0')) {
    FUN_0056cbe8(*(undefined4 *)(local_8 + 0x6c));
    cVar2 = (**(code **)(**(int **)(local_8 + 0xac) + 0x50))();
    if (cVar2 == '\0') {
      local_18 = (int *)FUN_00515c24(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c));
    }
    else {
      local_18 = *(int **)(*(int *)(local_8 + 0x6c) + 0x4c);
    }
    local_83 = 0;
    FUN_0050c97c(local_b4,*(undefined4 *)(*(int *)(local_8 + 0xac) + 0x30),0);
    FUN_0050c930(local_b4,local_3c);
    FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    FUN_004f3b10(local_8,local_c4);
    cVar2 = FUN_00407c0c(local_8 + 0xd0);
    if (cVar2 == '\0') {
      cVar2 = (**(code **)(**(int **)(local_8 + 0xac) + 0x50))();
      if (cVar2 == '\0') {
        uVar5 = 0;
      }
      else {
        uVar3 = FUN_004f3c0c(local_8);
        uVar5 = FUN_0043db50(*(undefined4 *)(local_8 + 0x78),uVar3);
      }
      puVar1 = (undefined4 *)
               (*(int *)(local_8 + 0x58) + 0x7964 +
               (uint)(*(char *)(*(int *)(local_8 + 0xac) + 0x208) != '\0') * 0x18);
      uVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
      cVar2 = FUN_005606e4(uVar6,*puVar1);
      if (cVar2 != '\0') {
        uVar6 = puVar1[4];
        uVar17 = puVar1[5];
        puVar16 = local_3c;
        uVar15 = 1;
        iVar7 = local_8 + 0xd0;
        FUN_00407b80(*(undefined4 *)(*(int *)(local_8 + 0xac) + 0x40),
                     *(undefined4 *)(*(int *)(local_8 + 0xac) + 0x44),local_cc,iVar7,uVar5,1,puVar16
                     ,uVar17,uVar6);
        puVar13 = local_cc;
        uVar11 = *(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c);
        uVar8 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
        FUN_0050ed10(*puVar1,puVar1[1],puVar1[3],uVar8,uVar11,puVar13,iVar7,uVar5,uVar15,puVar16,
                     uVar17,uVar6);
      }
    }
    FUN_004f3b7c(local_8,local_c4);
    cVar2 = FUN_00407c0c(local_8 + 0xe0);
    if (cVar2 == '\0') {
      cVar2 = (**(code **)(**(int **)(local_8 + 0xac) + 0x50))();
      if (cVar2 == '\0') {
        uVar5 = 0;
      }
      else {
        uVar3 = FUN_004f3c0c(local_8);
        uVar5 = FUN_0043db50(*(undefined4 *)(local_8 + 0x7c),uVar3);
      }
      if (*(char *)(*(int *)(local_8 + 0xac) + 0x208) == '\0') {
        iVar7 = 2;
      }
      else {
        iVar7 = 3;
      }
      puVar1 = (undefined4 *)(*(int *)(local_8 + 0x58) + 0x7964 + iVar7 * 0x18);
      uVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
      cVar2 = FUN_005606e4(uVar6,*puVar1);
      if (cVar2 != '\0') {
        uVar6 = puVar1[4];
        uVar17 = puVar1[5];
        puVar16 = local_3c;
        uVar15 = 1;
        iVar7 = local_8 + 0xe0;
        FUN_00407b80(*(int *)(*(int *)(local_8 + 0xac) + 0x40) + *(int *)(local_8 + 0xe0),
                     *(int *)(*(int *)(local_8 + 0xac) + 0x44) + *(int *)(local_8 + 0xe4),local_cc,
                     iVar7,uVar5,1,puVar16,uVar17,uVar6);
        puVar13 = local_cc;
        uVar11 = *(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c);
        uVar8 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
        FUN_0050ed10(*puVar1,puVar1[1],puVar1[3],uVar8,uVar11,puVar13,iVar7,uVar5,uVar15,puVar16,
                     uVar17,uVar6);
      }
    }
    DVar18 = 0xcc0020;
    y1 = 0;
    x1 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c));
    pHVar9 = (HDC)FUN_00436ed0();
    iVar7 = (**(code **)(*local_18 + 0x20))();
    iVar10 = (**(code **)(*local_18 + 0x2c))();
    iVar14 = 0;
    iVar12 = 0;
    FUN_0043b8dc(local_18);
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,iVar12,iVar14,iVar10,iVar7,pHVar9,x1,y1,DVar18);
    *(int **)(local_8 + 0x100) = local_18;
    *(bool *)(local_8 + 0x120) = local_18 != (int *)0x0;
    if (*(char *)(*(int *)(local_8 + 0xac) + 0x208) == '\0') {
      uVar5 = *(undefined4 *)(local_8 + 0x6c);
      uVar6 = 0;
      FUN_004f3d24(local_8,local_c4);
      FUN_004d8100(local_c4,*(undefined4 *)(local_8 + 0x80),local_18,uVar6,uVar5);
      uVar5 = *(undefined4 *)(local_8 + 0x6c);
      uVar6 = 2;
      FUN_004f3dd8(local_8,local_c4);
      FUN_004d8100(local_c4,*(undefined4 *)(local_8 + 0x84),local_18,uVar6,uVar5);
    }
    else {
      uVar5 = *(undefined4 *)(local_8 + 0x6c);
      uVar6 = 1;
      FUN_004f3d24(local_8,local_c4);
      FUN_004d8100(local_c4,*(undefined4 *)(local_8 + 0x80),local_18,uVar6,uVar5);
      uVar5 = *(undefined4 *)(local_8 + 0x6c);
      uVar6 = 3;
      FUN_004f3dd8(local_8,local_c4);
      FUN_004d8100(local_c4,*(undefined4 *)(local_8 + 0x84),local_18,uVar6,uVar5);
    }
    cVar2 = (**(code **)(**(int **)(local_8 + 0xac) + 0x50))();
    if (cVar2 != '\0') {
      FUN_004f40a8(local_8,local_18);
    }
    local_83 = 0;
    cVar2 = (**(code **)(**(int **)(local_8 + 0xac) + 0x50))();
    if (cVar2 == '\0') {
      FUN_0056cd04(*(undefined4 *)(local_8 + 0x6c),local_3c);
      puVar16 = local_3c;
      iVar7 = *(int *)(local_8 + 0xac);
      FUN_00407b80(*(undefined4 *)(iVar7 + 0x40),*(undefined4 *)(iVar7 + 0x44),local_cc,puVar16);
      FUN_00523ca8(local_18,DAT_004f524c,*(undefined4 *)(iVar7 + 0x30),local_cc,puVar16);
    }
    DVar18 = 0xcc0020;
    iVar14 = 0;
    iVar12 = 0;
    FUN_0043b8dc(local_18);
    pHVar9 = (HDC)FUN_00436ed0();
    iVar7 = (**(code **)(*local_18 + 0x20))();
    iVar10 = (**(code **)(*local_18 + 0x2c))();
    BitBlt(local_10,0,0,iVar10,iVar7,pHVar9,iVar12,iVar14,DVar18);
  }
  cVar2 = (**(code **)(**(int **)(local_8 + 0xac) + 0x50))();
  if ((cVar2 == '\0') && (local_18 != (int *)0x0)) {
    FUN_00414340(&local_18);
  }
  *in_FS_OFFSET = uVar19;
  RestoreDC(local_10,local_14);
  if (*(int *)(local_c + 4) == 0) {
    pHVar9 = local_10;
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0xac));
    ReleaseDC(pHVar4,pHVar9);
  }
  ptVar20 = &local_7c;
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0xac));
  EndPaint(pHVar4,ptVar20);
  return;
}

