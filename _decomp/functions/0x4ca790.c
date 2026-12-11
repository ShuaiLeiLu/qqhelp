// rea decompile_all
// name: FUN_004ca790
// address: 0x4ca790
// body: available
// range: 0x4ca790-0x4cac9d inclusive
// range: 0x4caca5-0x4cacab inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4cab6d (push 0x4cac9e followed by fs-segment stack chaining); handler 0x4cac9e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ca790(int param_1,HDC param_2)

{
  int *piVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  HDC pHVar9;
  int y1;
  int x1;
  HDC hdc;
  HWND pHVar10;
  undefined4 uVar11;
  undefined4 *in_FS_OFFSET;
  int x;
  int y;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined1 *puVar14;
  DWORD DVar15;
  undefined1 local_80 [2];
  undefined1 auStack_7e [14];
  undefined1 local_70 [8];
  undefined1 local_68 [16];
  int local_58 [2];
  int local_50;
  int local_4c;
  char local_28;
  undefined1 local_27;
  undefined4 local_24;
  tagRECT local_20;
  HDC local_10;
  int local_c;
  HDC local_8;
  
  if (param_2 == (HDC)0x0) {
    return;
  }
  if ((*PTR_PTR_007867a0 != '\0') && (*(HDC *)(*(int *)(param_1 + 0x30) + 0x5c) != param_2)) {
    return;
  }
  local_10 = param_2;
  local_c = param_1;
  local_8 = param_2;
  cVar2 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0x30));
  if (cVar2 == '\0') {
    *(undefined1 *)(*(int *)(local_c + 0x30) + 0x28) = 0;
    iVar6 = FUN_0056cc88();
    FUN_00407b64(0,0,*(undefined4 *)(*(int *)(local_c + 0x34) + 0x48));
    if (*(HDC *)(*(int *)(local_c + 0x30) + 0x5c) != local_10) {
      pHVar10 = (HWND)FUN_00460b1c(*(undefined4 *)(local_c + 0x34));
      local_8 = GetDC(pHVar10);
    }
    *in_FS_OFFSET = local_80 + -0x18;
    iVar7 = SaveDC(local_8);
    FUN_00510afc(local_8,*(undefined4 *)(local_c + 0x34),0,0,0);
    if (iVar6 == 0) {
      FUN_004ca754(&local_20);
    }
    else {
      if (*(int *)(*(int *)(local_c + 0x30) + 0x4c) == 0) {
        uVar12 = FUN_00515d88(*(undefined4 *)(*(int *)(local_c + 0x34) + 0x48),
                              *(undefined4 *)(*(int *)(local_c + 0x34) + 0x4c));
        *(undefined4 *)(*(int *)(local_c + 0x30) + 0x4c) = uVar12;
      }
      FUN_004c2530(local_8,&local_20,iVar6,local_68,0,*(undefined4 *)(local_c + 0x30));
      InflateRect(&local_20,iVar6,iVar6);
      FUN_004ca754(&local_20);
    }
    RestoreDC(local_8,iVar7);
    if (0 < iVar6) {
      uVar12 = *(undefined4 *)(*(int *)(local_c + 0x34) + 0x48);
      uVar13 = *(undefined4 *)(*(int *)(local_c + 0x34) + 0x4c);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_c + 0x30) + 0x4c));
      uVar11 = FUN_00436ed0();
      FUN_00510a34(local_8,0,0,iVar6,0,0,uVar11,uVar13,uVar12);
    }
    FUN_00407b80(0,0,local_70);
    puVar14 = local_70;
    uVar12 = 1;
    FUN_0051c1a0(local_8,*(undefined4 *)(local_c + 0x34),1,1,0);
    if (*(int *)(*(int *)(local_c + 0x30) + 0x4c) != 0) {
      FUN_00414340(*(int *)(local_c + 0x30) + 0x4c);
    }
    *in_FS_OFFSET = uVar12;
    if (*(HDC *)(*(int *)(local_c + 0x30) + 0x5c) != local_10) {
      pHVar9 = local_8;
      pHVar10 = (HWND)FUN_00460b1c(*(undefined4 *)(local_c + 0x34),uVar12,puVar14,local_8,0x4caca5);
      ReleaseDC(pHVar10,pHVar9);
    }
    return;
  }
  iVar6 = SaveDC(local_8);
  cVar2 = FUN_0056b834(*(undefined4 *)(local_c + 0x30),0);
  if (cVar2 != '\0') goto LAB_004cab06;
  cVar2 = '\x01';
  if (((*(int *)(*(int *)(local_c + 0x30) + 0x30) < 0) &&
      (iVar7 = FUN_0056d940(*(int *)(local_c + 0x30)),
      *(int *)(*(int *)(iVar7 + 0x7894) + 0x40 + *(int *)(*(int *)(local_c + 0x30) + 0x34) * 300) ==
      100)) && (cVar3 = FUN_0056b7f4(*(undefined4 *)(local_c + 0x30)), cVar3 == '\0')) {
    local_24 = 0;
    local_27 = 0;
    FUN_0050c97c(local_58,*(undefined4 *)(*(int *)(local_c + 0x34) + 0x30),0);
    if ((local_28 == '\x02') && (local_58[0] != 0)) {
      DVar15 = 0xcc0020;
      iVar7 = *(int *)(*(int *)(local_c + 0x34) + 0x44) + local_4c;
      iVar8 = *(int *)(*(int *)(local_c + 0x34) + 0x40) + local_50;
      FUN_0043b8dc(local_58[0]);
      pHVar9 = (HDC)FUN_00436ed0();
      BitBlt(local_8,0,0,*(int *)(*(int *)(local_c + 0x34) + 0x48),
             *(int *)(*(int *)(local_c + 0x34) + 0x4c),pHVar9,iVar8,iVar7,DVar15);
      FUN_0056cbe8(*(undefined4 *)(local_c + 0x30));
      DVar15 = 0xcc0020;
      y1 = *(int *)(*(int *)(local_c + 0x34) + 0x44) + local_4c;
      x1 = *(int *)(*(int *)(local_c + 0x34) + 0x40) + local_50;
      FUN_0043b8dc(local_58[0]);
      pHVar9 = (HDC)FUN_00436ed0();
      iVar7 = *(int *)(*(int *)(local_c + 0x34) + 0x4c);
      iVar8 = *(int *)(*(int *)(local_c + 0x34) + 0x48);
      y = 0;
      x = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_c + 0x30) + 0x4c));
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,iVar8,iVar7,pHVar9,x1,y1,DVar15);
    }
    else {
      iVar6 = SaveDC(local_8);
      FUN_00510afc(local_8,*(undefined4 *)(local_c + 0x34),0);
      FUN_00407b64(0,0,*(undefined4 *)(*(int *)(local_c + 0x34) + 0x48));
      FUN_004ca754(local_68);
      RestoreDC(local_8,iVar6);
    }
  }
  else {
    iVar7 = *(int *)(local_c + 0x30);
    if ((*(char *)(iVar7 + 0x80) == '\0') && (*(char *)(iVar7 + 0x40) == '\0')) {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
    *(undefined1 *)(iVar7 + 0x80) = uVar5;
    cVar2 = FUN_0056e030(*(undefined4 *)(local_c + 0x30));
    if ((cVar2 == '\0') || (*(int *)(*(int *)(local_c + 0x34) + 0x30) == 0)) {
      *(undefined1 *)(*(int *)(local_c + 0x30) + 0x40) = 0;
    }
    else {
      FUN_00407b80(*(int *)(*(int *)(local_c + 0x34) + 0x40) + 1,
                   *(int *)(*(int *)(local_c + 0x34) + 0x44) + 1,local_70);
      puVar14 = local_70;
      piVar1 = *(int **)(*(int *)(local_c + 0x34) + 0x30);
      (**(code **)(*piVar1 + 0x44))(piVar1,local_68);
      bVar4 = FUN_00407b88(local_68,puVar14);
      *(byte *)(*(int *)(local_c + 0x30) + 0x40) = bVar4 ^ 1;
      if (*(char *)(*(int *)(local_c + 0x30) + 0x40) == '\0') {
        iVar7 = *(int *)(local_c + 0x34);
        FUN_00407b80(*(int *)(iVar7 + 0x40) + *(int *)(iVar7 + 0x48) + -1,
                     *(int *)(iVar7 + 0x44) + *(int *)(iVar7 + 0x4c) + -1,local_70);
        puVar14 = local_70;
        piVar1 = *(int **)(*(int *)(local_c + 0x34) + 0x30);
        (**(code **)(*piVar1 + 0x44))(piVar1,local_68);
        cVar2 = FUN_00407b88(local_68,puVar14);
        if (cVar2 == '\0') goto LAB_004caa48;
        uVar5 = 0;
      }
      else {
LAB_004caa48:
        uVar5 = 1;
      }
      *(undefined1 *)(*(int *)(local_c + 0x30) + 0x40) = uVar5;
    }
    cVar2 = *(char *)(*(int *)(local_c + 0x30) + 0x80);
    if ((cVar2 != '\0') && (cVar3 = FUN_004cacac(local_c), cVar3 == '\0')) {
      RestoreDC(local_8,iVar6);
      return;
    }
    FUN_00407b64(0,0,*(undefined4 *)(*(int *)(local_c + 0x34) + 0x48));
    uVar13 = 0;
    uVar12 = 0;
    FUN_00407b64(0,0,0,local_80,0);
    FUN_0056fc60(*(undefined4 *)(local_c + 0x34),*(undefined4 *)(local_c + 0x30),local_80,uVar12,
                 uVar13);
  }
  FUN_00407b80(0,0,local_70);
  FUN_0051c1a0(local_8,*(undefined4 *)(local_c + 0x34),cVar2,1,0,local_70);
  FUN_0051bf58(*(undefined4 *)(local_c + 0x34));
LAB_004cab06:
  RestoreDC(local_8,iVar6);
  return;
}

