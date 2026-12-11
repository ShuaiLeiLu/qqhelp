// rea decompile_all
// name: FUN_0053706c
// address: 0x53706c
// body: available
// range: 0x53706c-0x537b2d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53708e (push 0x537b2e followed by fs-segment stack chaining); handler 0x537b2e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0053706c(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  HWND hWnd;
  BOOL BVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  HDC hdcSrc;
  HDC hdc;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  int *piVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  undefined4 *in_FS_OFFSET;
  byte bVar16;
  int in_stack_00000004;
  undefined4 auStackY_17fd [1498];
  int iVar17;
  int y;
  int x1;
  tagRECT *ptVar18;
  int y1;
  undefined4 uVar19;
  DWORD rop;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c [9];
  undefined4 local_28;
  tagRECT local_21;
  char local_11;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  bVar16 = 0;
  puStack_68 = (undefined1 *)(local_4c + 0x12);
  local_58 = 0;
  local_28 = 0;
  piVar12 = (int *)(in_stack_00000004 + -0x14);
  puStack_6c = &LAB_00537b2e;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  iVar3 = FUN_00532494(*piVar12,1);
  if ((iVar3 == 0) || (*(char *)(*piVar12 + 0x68) == '\0')) goto LAB_00537b10;
  iVar3 = *(int *)(*piVar12 + 0xc4);
  if (iVar3 == 0) {
    uVar5 = FUN_00460b1c(*(undefined4 *)(*piVar12 + 0x264));
    iVar3 = FUN_00530800(uVar5,*(undefined4 *)(*piVar12 + 0x280),1);
    iVar8 = FUN_0055aa54(*piVar12 + 0x86,0);
    uVar11 = FUN_0053a6d4(*piVar12);
    *(uint *)(in_stack_00000004 + -0x10) =
         iVar3 + iVar8 * (uVar11 & 0x7f) + 4 +
         *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7888) + 0x68) +
         *(int *)(in_stack_00000004 + -0x38) + (uint)(*(uint *)(*piVar12 + 0x22c) < 0x80000000) * 2;
    iVar3 = (**(code **)(**(int **)(*(int *)(*piVar12 + 0xc0) + 0x4c) + 0x2c))();
    iVar8 = FUN_0053b784(*piVar12);
    *(int *)(in_stack_00000004 + -8) =
         ((iVar3 - iVar8) + -0xc) - *(int *)(in_stack_00000004 + -0x30);
  }
  else {
    *(int *)(in_stack_00000004 + -0x10) = *(int *)(iVar3 + 0x70) + *(int *)(iVar3 + 0x54) + 8;
    *(int *)(in_stack_00000004 + -8) = (*(int *)(iVar3 + 0x78) - *(int *)(iVar3 + 0x58)) + -8;
  }
  *(undefined4 *)(in_stack_00000004 + -4) = *(undefined4 *)(in_stack_00000004 + -0x84);
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(*piVar12 + 0x264));
  BVar4 = IsZoomed(hWnd);
  if (BVar4 == 0) {
    *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0x34) + 2;
  }
  else if (*(int *)(*piVar12 + 0x280) == 0) {
    *(undefined4 *)(in_stack_00000004 + -0xc) = 3;
  }
  else {
    *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0x34) + 1;
  }
  if (*(int *)(*piVar12 + 0x280) != 0) {
    FUN_00407c24(in_stack_00000004 + -0x10,0,
                 *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7888) + 0x40));
    if (((*(char *)(*(int *)(*piVar12 + 0x264) + 0x22b) == '\x02') &&
        (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7888) + 0x38) != 0)) &&
       (iVar3 = *(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7888),
       *(int *)(iVar3 + 0x34) != *(int *)(iVar3 + 0x38))) {
      iVar3 = *(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7888);
      uVar11 = *(int *)(iVar3 + 0x34) - *(int *)(iVar3 + 0x38);
      iVar3 = (int)uVar11 >> 1;
      if (iVar3 < 0) {
        iVar3 = iVar3 + (uint)((uVar11 & 1) != 0);
      }
      FUN_00407c24(in_stack_00000004 + -0x10,0,iVar3);
    }
  }
  if (*(int *)(*piVar12 + 0xc4) == 0) {
    *(undefined1 *)(in_stack_00000004 + -0xa5) = *(undefined1 *)(*(int *)(*piVar12 + 0x80) + 4);
  }
  else {
    *(undefined1 *)(in_stack_00000004 + -0xa5) = *(undefined1 *)(*(int *)(*piVar12 + 0xc4) + 0x68);
  }
  cVar2 = FUN_00407c0c(in_stack_00000004 + -0x10);
  if (cVar2 != '\0') goto LAB_00537b10;
  if (*(int *)(*(int *)(*piVar12 + 0x80) + 8) == 0) {
    *(undefined4 *)(in_stack_00000004 + -0x9c) = 0;
  }
  else {
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
    (**(code **)(**(int **)(iVar3 + 0xc) + 8))
              (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)(*piVar12 + 0x80) + 0xc));
    FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
    uVar5 = FUN_00436ed0();
    FUN_00510e4c(uVar5,*(undefined4 *)(*(int *)(*piVar12 + 0x80) + 8),in_stack_00000004 + -0x9c);
  }
  if (*(char *)(in_stack_00000004 + -0xa5) == '\0') {
    *(undefined4 *)(in_stack_00000004 + -0xa4) = *(undefined4 *)(in_stack_00000004 + -0x9c);
    *(undefined4 *)(in_stack_00000004 + -0xa0) = *(undefined4 *)(in_stack_00000004 + -0x98);
    *(undefined4 *)(in_stack_00000004 + -0x9c) = 0;
    *(undefined4 *)(in_stack_00000004 + -0x98) = 0;
  }
  else {
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
    uVar5 = *(undefined4 *)(iVar3 + 0xc);
    uVar6 = FUN_0055a448();
    FUN_00435f1c(uVar5,uVar6);
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
    uVar5 = *(undefined4 *)(iVar3 + 0xc);
    uVar6 = FUN_0055a418();
    FUN_00435f48(uVar5,uVar6);
    if (*PTR_PTR_00786834 == '\0') {
      uVar5 = FUN_00436088(*(undefined4 *)(*(int *)(*piVar12 + 0x264) + 0x68));
      iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
      FUN_00436090(*(undefined4 *)(iVar3 + 0xc),uVar5);
    }
    else {
      iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
      uVar5 = *(undefined4 *)(iVar3 + 0xc);
      uVar6 = FUN_0043d3e0();
      FUN_00436090(uVar5,uVar6);
    }
    FUN_0045a1b0(*(undefined4 *)(*piVar12 + 0x264),&local_28);
    FUN_00405374(in_stack_00000004 + -0xac,local_28);
    FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
    uVar5 = FUN_00436ed0();
    FUN_00510e4c(uVar5,*(undefined4 *)(in_stack_00000004 + -0xac),in_stack_00000004 + -0xa4);
  }
  if (*(int *)(*piVar12 + 0xc4) == 0) {
    iVar3 = (int)*(uint *)(in_stack_00000004 + -0xa0) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((*(uint *)(in_stack_00000004 + -0xa0) & 1) != 0);
    }
    *(int *)(in_stack_00000004 + -0xc) = *(int *)(*piVar12 + 0x228) - iVar3;
  }
  else {
    iVar3 = (int)*(uint *)(in_stack_00000004 + -0xa0) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((*(uint *)(in_stack_00000004 + -0xa0) & 1) != 0);
    }
    *(int *)(in_stack_00000004 + -0xc) = *(int *)(*(int *)(*piVar12 + 0xc4) + 0x6c) - iVar3;
  }
  *(int *)(in_stack_00000004 + -4) =
       *(int *)(in_stack_00000004 + -0xc) + *(int *)(in_stack_00000004 + -0xa0);
  local_11 = *(char *)(*piVar12 + 0x3f);
  cVar2 = FUN_004045b4(*(undefined4 *)(*piVar12 + 0x264));
  if (cVar2 != '\0') {
    if (local_11 == '\0') {
      local_11 = '\x01';
    }
    else if (local_11 == '\x01') {
      local_11 = '\0';
    }
  }
  if (local_11 == '\x01') {
    local_8 = *(int *)(in_stack_00000004 + -0xa4) + *(int *)(in_stack_00000004 + -0x9c) + 4;
    iVar3 = FUN_0055aa54(in_stack_00000004 + -0x10,0);
    if (local_8 < iVar3) {
      *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -8) - local_8;
    }
  }
  else if (local_11 == '\x02') {
    iVar3 = FUN_0055aa54(in_stack_00000004 + -0x10,0);
    uVar11 = ((iVar3 - *(int *)(in_stack_00000004 + -0xa4)) - *(int *)(in_stack_00000004 + -0x9c)) -
             4;
    iVar3 = (int)uVar11 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar11 & 1) != 0);
    }
    iVar3 = FUN_0043db50(*(undefined4 *)(in_stack_00000004 + -0x10),
                         iVar3 + *(int *)(in_stack_00000004 + -0x10));
    *(int *)(in_stack_00000004 + -0x10) = iVar3;
    uVar5 = FUN_0043da8c(iVar3 + *(int *)(in_stack_00000004 + -0xa4),
                         *(undefined4 *)(in_stack_00000004 + -8));
    *(undefined4 *)(in_stack_00000004 + -8) = uVar5;
  }
  cVar2 = FUN_0045a80c(*(undefined4 *)(*piVar12 + 0x264));
  if (cVar2 == '\0') {
    uVar11 = 0x8824;
  }
  else {
    uVar11 = 0x28824;
  }
  if (*(char *)(in_stack_00000004 + -0xa5) == '\0') {
    *(undefined4 *)(in_stack_00000004 + -0x9c) = *(undefined4 *)(in_stack_00000004 + -0xa4);
    *(undefined4 *)(in_stack_00000004 + -0x98) = *(undefined4 *)(in_stack_00000004 + -0xa0);
  }
  else {
    puVar13 = (undefined4 *)(in_stack_00000004 + -0xc + (uint)bVar16 * -8);
    local_21.left = *(LONG *)(in_stack_00000004 + -0x10);
    puVar14 = (undefined4 *)((int)&local_21 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8);
    puVar15 = puVar13 + (uint)bVar16 * -2 + 1;
    *(undefined4 *)((int)&local_21 + (uint)bVar16 * -8 + 4) = *puVar13;
    *puVar14 = *puVar15;
    puVar14[(uint)bVar16 * -2 + 1] = puVar15[(uint)bVar16 * -2 + 1];
    uVar7 = uVar11 | 0x400;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
    uVar5 = FUN_00436ed0();
    FUN_00510dcc(uVar5,*(undefined4 *)(in_stack_00000004 + -0xac),&local_21,uVar7);
    if (*(int *)(*piVar12 + 0x22c) < 0) {
      iVar3 = FUN_0053d384(*piVar12);
    }
    else {
      InflateRect(&local_21,4,2);
      local_10 = FUN_00515d88(*(undefined4 *)(in_stack_00000004 + -0xb0),
                              *(undefined4 *)(in_stack_00000004 + -0x84));
      rop = 0xcc0020;
      y1 = 0;
      x1 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
      hdcSrc = (HDC)FUN_00436ed0();
      iVar3 = *(int *)(in_stack_00000004 + -0x84);
      iVar8 = *(int *)(in_stack_00000004 + -0xb0);
      y = 0;
      iVar17 = 0;
      FUN_0043b8dc(local_10);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,iVar17,y,iVar8,iVar3,hdcSrc,x1,y1,rop);
      FUN_0055af0c(local_10,local_21.left,local_21.top,local_4c);
      puVar13 = local_4c;
      puVar15 = (undefined4 *)(in_stack_00000004 + -0x70);
      for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar15 = *puVar13;
        puVar13 = puVar13 + (uint)bVar16 * -2 + 1;
        puVar15 = puVar15 + (uint)bVar16 * -2 + 1;
      }
      uVar6 = 1;
      iVar3 = FUN_0056d940(*(undefined4 *)(*piVar12 + 0xc0));
      uVar5 = FUN_0043da8c(*(undefined1 *)(*piVar12 + 0x25c),
                           *(int *)(*(int *)(iVar3 + 0x7894) + 8 + *(int *)(*piVar12 + 0x22c) * 300)
                           + -1);
      ptVar18 = &local_21;
      FUN_00407b80(0,0,local_54,ptVar18,uVar5,uVar6);
      FUN_0050e9fc(*(undefined4 *)(*piVar12 + 0x22c),s_CAPTION_00537b44,in_stack_00000004 + -0x70,
                   0xffffffff,0xffffffff,*(undefined4 *)(in_stack_00000004 + -0x48),
                   *(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c),local_54,ptVar18,uVar5,uVar6);
      FUN_00414340(&local_10);
      iVar3 = *(int *)(*piVar12 + 0x22c);
    }
    if (-1 < iVar3) {
      if (*PTR_PTR_00787400 == '\0') {
LAB_00537749:
        local_8 = FUN_0055a910(CONCAT31((int3)((uint)*piVar12 >> 8),
                                        *(undefined1 *)(*piVar12 + 0x25c)),
                               *(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7894) + 0x108 +
                                iVar3 * 300),
                               *(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7894) + 0x10c +
                                iVar3 * 300));
        if (local_8 != 0) {
          uVar5 = FUN_0055a910(CONCAT31((int3)((uint)*piVar12 >> 8),
                                        *(undefined1 *)(*piVar12 + 0x25c)),
                               *(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7894) + 0x100 +
                                iVar3 * 300),
                               *(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7894) + 0x104 +
                                iVar3 * 300));
          local_c = uVar5;
          if (*(char *)(*piVar12 + 0x25c) == '\0') {
            uVar19 = 0xf;
            iVar17 = *piVar12 + 0xdc;
            iVar8 = local_8;
            uVar7 = uVar11;
            uVar6 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0xac));
            FUN_00510e70(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c),uVar6,
                         in_stack_00000004 + -0x10,iVar17,uVar5,iVar8,uVar19,uVar7);
          }
          else {
            uVar19 = 0xf;
            iVar17 = *piVar12 + 0xd8;
            iVar8 = local_8;
            uVar7 = uVar11;
            uVar6 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0xac));
            FUN_00510e70(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c),uVar6,
                         in_stack_00000004 + -0x10,iVar17,uVar5,iVar8,uVar19,uVar7);
          }
        }
      }
      else {
        iVar8 = FUN_0056d940(*(undefined4 *)(*piVar12 + 0xc0));
        if ((double)_DAT_00537b4c < *(double *)(*(int *)(iVar8 + 0x7888) + 0x10)) goto LAB_00537749;
      }
      iVar8 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
      FUN_00436648(*(undefined4 *)(iVar8 + 0x14),1);
      if (*(int *)(*piVar12 + 0x280) == 0) {
        iVar8 = in_stack_00000004 + -0x10;
        uVar6 = CONCAT31((int3)((uint)*piVar12 >> 8),*(undefined1 *)(*piVar12 + 0x25c));
        uVar5 = *(undefined4 *)(in_stack_00000004 + -0x48);
        uVar7 = uVar11;
        uVar19 = (**(code **)(**(int **)(*piVar12 + 0x264) + 0x50))();
        uVar9 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
        uVar10 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0xac));
        FUN_00511c24(uVar9,uVar10,uVar19,uVar5,uVar6,iVar3,uVar7,iVar8);
      }
      else {
        uVar5 = (**(code **)(**(int **)(*piVar12 + 0x264) + 0x50))();
        uVar6 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0xac));
        FUN_005234e0(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c),uVar6,uVar5);
      }
    }
    *(LONG *)(in_stack_00000004 + -0x10) = local_21.right;
  }
  if (*(int *)(*(int *)(*piVar12 + 0x80) + 8) != 0) {
    *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -0x10) + 4;
    *(int *)(in_stack_00000004 + -8) =
         *(int *)(in_stack_00000004 + -0x10) + *(int *)(in_stack_00000004 + -0x9c) + 4;
    if (*(int *)(in_stack_00000004 + -0x10) + 8 < *(int *)(in_stack_00000004 + -8)) {
      iVar3 = FUN_0053d384(*piVar12);
      if (-1 < iVar3) {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
        (**(code **)(**(int **)(iVar3 + 0xc) + 8))
                  (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)(*piVar12 + 0x80) + 0xc));
        iVar3 = *(int *)(*(int *)(*(int *)(*piVar12 + 0x80) + 0xc) + 0x18);
        if ((iVar3 == 0x1fffffff) || (iVar3 == -0xfffff8)) {
          iVar3 = FUN_0053d384(*piVar12);
          uVar5 = *(undefined4 *)
                   (*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7894) + iVar3 * 300 + 0x10 +
                   (uint)*(byte *)(*piVar12 + 0x25c) * 0x38);
          iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
          FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),uVar5);
        }
        else if (*(char *)(*piVar12 + 0x25c) == '\0') {
          iVar3 = FUN_0053d384(*piVar12);
          uVar5 = FUN_00515eb8(*(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -0x48) + 0x7894) + 0x10 +
                                iVar3 * 300),
                               *(undefined4 *)(*(int *)(*(int *)(*piVar12 + 0x80) + 0xc) + 0x18));
          iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
          FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),uVar5);
        }
        if (*(int *)(*piVar12 + 0x280) == 0) {
          iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
          FUN_00436648(*(undefined4 *)(iVar3 + 0x14),1);
          FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c));
          uVar5 = FUN_00436ed0();
          uVar6 = FUN_0040579c(*(undefined4 *)(*(int *)(*piVar12 + 0x80) + 8));
          FUN_004054d4(&local_58,uVar6);
          FUN_00510dcc(uVar5,local_58,in_stack_00000004 + -0x10,uVar11);
        }
        else {
          iVar3 = in_stack_00000004 + -0x10;
          uVar10 = 0xffffffff;
          uVar6 = CONCAT31((int3)((uint)*piVar12 >> 8),*(undefined1 *)(*piVar12 + 0x25c));
          uVar5 = *(undefined4 *)(in_stack_00000004 + -0x48);
          uVar9 = 0;
          uVar19 = FUN_0040579c(*(undefined4 *)(*(int *)(*piVar12 + 0x80) + 8));
          FUN_005234e0(*(undefined4 *)(*(int *)(*piVar12 + 0xc0) + 0x4c),uVar19,1,uVar9,uVar5,uVar6,
                       uVar10,uVar11,iVar3);
        }
      }
    }
  }
LAB_00537b10:
  puVar1 = puStack_68;
  *in_FS_OFFSET = uStack_70;
  puStack_68 = &LAB_00537b35;
  puStack_6c = (undefined1 *)0x537b25;
  FUN_004052dc(&local_58,uStack_70,puVar1);
  puStack_6c = (undefined1 *)0x537b2d;
  FUN_004052dc(&local_28);
  return;
}

