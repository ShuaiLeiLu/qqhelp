// rea decompile_all
// name: FUN_00551a88
// address: 0x551a88
// body: available
// range: 0x551a88-0x551cc4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00551a88(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  HDC hdcSrc;
  int iVar4;
  int iVar5;
  HDC hdc;
  undefined4 uVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 uVar11;
  int y;
  undefined1 *puVar12;
  int x1;
  int *piVar13;
  int y1;
  undefined4 uVar14;
  DWORD rop;
  undefined4 uVar15;
  undefined4 uVar16;
  int *local_50;
  int local_4c [4];
  undefined1 auStack_3c [8];
  undefined1 auStack_34 [36];
  
  if (*(char *)(param_1 + 0x2b8) == '\0') {
    cVar2 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x29c));
    if (cVar2 == '\0') {
      uVar9 = 0;
    }
    else {
      uVar9 = 1;
    }
  }
  else {
    uVar9 = 2;
  }
  FUN_005512f8(param_1,local_4c);
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x29c));
  piVar1 = (int *)(iVar3 + 0x79f4);
  if (-1 < *piVar1) {
    local_50 = (int *)FUN_00515c24(*(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c));
    rop = 0xcc0020;
    y1 = 0;
    x1 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c));
    hdcSrc = (HDC)FUN_00436ed0();
    iVar4 = (**(code **)(*local_50 + 0x20))();
    iVar5 = (**(code **)(*local_50 + 0x2c))();
    y = 0;
    iVar10 = 0;
    FUN_0043b8dc(local_50);
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,iVar10,y,iVar5,iVar4,hdcSrc,x1,y1,rop);
    uVar15 = 1;
    piVar13 = local_4c;
    uVar14 = uVar9;
    FUN_00407b80(0,0,auStack_3c,piVar13,uVar9,1);
    puVar12 = auStack_3c;
    uVar7 = *(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c);
    uVar6 = FUN_0056d940(*(int *)(param_1 + 0x29c));
    uVar16 = *(undefined4 *)(iVar3 + 0x7a00);
    uVar11 = *(undefined4 *)(iVar3 + 0x7a04);
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c),0,0,auStack_34);
    FUN_0050e9fc(*piVar1,*(undefined4 *)(iVar3 + 0x7a08),auStack_34,uVar11,uVar16,uVar6,uVar7,
                 puVar12,piVar13,uVar14,uVar15);
    FUN_00414340(&local_50);
  }
  uVar7 = FUN_0056d940(*(undefined4 *)(param_1 + 0x29c));
  cVar2 = FUN_005606c0(uVar7,*(undefined4 *)(iVar3 + 0x79fc));
  if (cVar2 == '\0') {
    if (*piVar1 < 0) {
      uVar9 = FUN_004358a0(0xff000008);
    }
    else {
      iVar3 = FUN_0043da8c(uVar9,1);
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x29c));
      uVar9 = *(undefined4 *)(*(int *)(iVar4 + 0x7894) + *piVar1 * 300 + 0x10 + iVar3 * 0x38);
    }
    uVar16 = 3;
    uVar7 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c));
    FUN_0050b554(uVar7,uVar9,local_4c,uVar16);
  }
  else {
    uVar7 = 1;
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x29c));
    iVar4 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar3 + 0x79fc) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c),0,0,auStack_34);
    puVar12 = auStack_34;
    iVar5 = FUN_0055aa54(local_4c,0);
    iVar10 = FUN_0056d940(*(undefined4 *)(param_1 + 0x29c));
    iVar3 = *(int *)(iVar3 + 0x79fc);
    iVar3 = FUN_004b5f40(*(int *)(iVar10 + 0x788c) + iVar3 * 0x38,iVar3 * 7,iVar3,puVar12,iVar4,
                         uVar7);
    iVar10 = iVar5 - iVar3 >> 1;
    if (iVar10 < 0) {
      iVar10 = iVar10 + (uint)((iVar5 - iVar3 & 1U) != 0);
    }
    iVar10 = iVar10 + local_4c[0];
    iVar3 = FUN_0055129c(param_1);
    uVar8 = *(int *)(param_1 + 0x4c) - iVar3;
    iVar3 = (int)uVar8 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar8 & 1) != 0);
    }
    FUN_00407b80(iVar10,iVar3,auStack_3c);
    FUN_00525ecc(*(undefined4 *)(*(int *)(param_1 + 0x29c) + 0x4c),auStack_3c,uVar9,puVar12,iVar4,
                 uVar7);
  }
  return;
}

