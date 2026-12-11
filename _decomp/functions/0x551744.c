// rea decompile_all
// name: FUN_00551744
// address: 0x551744
// body: available
// range: 0x551744-0x551a74 inclusive
// range: 0x551a7c-0x551a81 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5517a7 (push 0x551a75 followed by fs-segment stack chaining); handler 0x551a75 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00551744(int param_1,HDC param_2)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  HWND pHVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int cx;
  HDC pHVar8;
  undefined4 *in_FS_OFFSET;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  undefined4 uVar12;
  DWORD DVar13;
  undefined4 uVar14;
  undefined1 *puVar15;
  undefined1 local_40 [2];
  undefined1 auStack_3e [14];
  undefined1 local_30 [16];
  int local_20;
  int local_1c;
  HDC local_10;
  HDC local_c;
  undefined4 local_8;
  
  puVar15 = local_30 + 0x2c;
  if ((*(char *)(param_1 + 0x1a6) == '\0') ||
     (local_c = param_2, local_8 = param_1, cVar1 = FUN_00460e20(param_1), cVar1 == '\0')) {
    return;
  }
  if (local_c == (HDC)0x0) {
    pHVar4 = (HWND)FUN_00460b1c(local_8);
    local_10 = GetDC(pHVar4);
  }
  else {
    local_10 = local_c;
  }
  FUN_005512f8(local_8,&local_20);
  uVar14 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_40 + -0x14;
  uVar2 = FUN_0056d954(*(undefined4 *)(local_8 + 0x29c));
  *(undefined1 *)(*(int *)(local_8 + 0x29c) + 0x28) = uVar2;
  if ((((*PTR_PTR_007867a0 == '\0') || (*(HDC *)(*(int *)(local_8 + 0x29c) + 0x5c) == local_10)) ||
      (*(int *)(*(int *)(local_8 + 0x29c) + 0x5c) == 0)) &&
     (*(char *)(*(int *)(local_8 + 0x29c) + 0x28) == '\0')) {
    if (((*(char *)(*(int *)(local_8 + 0x29c) + 0x80) == '\0') &&
        (*(char *)(*(int *)(local_8 + 0x29c) + 0x40) == '\0')) &&
       ((cVar1 = FUN_0051ca70(*(undefined4 *)(local_8 + 0x30),0xb), cVar1 == '\0' &&
        (cVar1 = FUN_0055127c(local_8), cVar1 == '\0')))) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
    *(undefined1 *)(*(int *)(local_8 + 0x29c) + 0x80) = uVar2;
    (**(code **)(**(int **)(local_8 + 0x30) + 0x44))(*(int **)(local_8 + 0x30),local_30);
    puVar11 = local_30;
    FUN_00459b50(local_8,local_40);
    bVar3 = FUN_0055a9fc(puVar11,local_40);
    iVar9 = *(int *)(local_8 + 0x29c);
    *(byte *)(iVar9 + 0x40) = bVar3 ^ 1;
    if (*(char *)(iVar9 + 0x80) != '\0') {
      FUN_00551cc8(local_8);
    }
    FUN_00527f4c(*(undefined4 *)(local_8 + 0x29c),0,DAT_00551a84);
    cVar1 = *(char *)(local_8 + 0x276);
    if (cVar1 == '\0') {
      cVar1 = FUN_004045b4(local_8);
      if (cVar1 == '\0') {
        DVar13 = 0xcc0020;
        iVar7 = 0;
        iVar10 = 0;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x29c) + 0x4c));
        pHVar8 = (HDC)FUN_00436ed0();
        iVar9 = (**(code **)(**(int **)(*(int *)(local_8 + 0x29c) + 0x4c) + 0x20))();
        BitBlt(local_10,0,0,*(int *)(local_8 + 0x48),iVar9,pHVar8,iVar10,iVar7,DVar13);
      }
      else {
        uVar12 = *(undefined4 *)(local_8 + 0x48);
        uVar5 = (**(code **)(**(int **)(*(int *)(local_8 + 0x29c) + 0x4c) + 0x20))();
        FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x29c) + 0x4c));
        uVar6 = FUN_00436ed0();
        FUN_00510a34(local_10,0,0,3,0,0,uVar6,uVar5,uVar12);
        FUN_005512f8(local_8,&local_20);
        DVar13 = 0xcc0020;
        iVar9 = local_20;
        iVar10 = local_1c;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x29c) + 0x4c));
        pHVar8 = (HDC)FUN_00436ed0();
        iVar7 = FUN_0055aa68(&local_20,0);
        cx = FUN_0055aa54(&local_20,0);
        BitBlt(local_10,local_20,local_1c,cx,iVar7,pHVar8,iVar9,iVar10,DVar13);
      }
    }
    else if (cVar1 == '\x01') {
      uVar12 = *(undefined4 *)(local_8 + 0x48);
      uVar5 = (**(code **)(**(int **)(*(int *)(local_8 + 0x29c) + 0x4c) + 0x20))();
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x29c) + 0x4c));
      uVar6 = FUN_00436ed0();
      FUN_00510a34(local_10,0,0,3,0,0,uVar6,uVar5,uVar12);
    }
    else if ((byte)(cVar1 - 2U) < 3) {
      DVar13 = 0xcc0020;
      iVar10 = 0;
      iVar9 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x29c) + 0x4c));
      pHVar8 = (HDC)FUN_00436ed0();
      BitBlt(local_10,0,0,*(int *)(local_8 + 0x48),*(int *)(local_8 + 0x4c),pHVar8,iVar9,iVar10,
             DVar13);
      FUN_00436f50(*(undefined4 *)(local_8 + 0x208),0);
    }
  }
  *in_FS_OFFSET = uVar14;
  if (local_c == (HDC)0x0) {
    pHVar8 = local_10;
    pHVar4 = (HWND)FUN_00460b1c(local_8,uVar14,puVar15);
    ReleaseDC(pHVar4,pHVar8);
  }
  return;
}

