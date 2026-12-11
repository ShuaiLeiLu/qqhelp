// rea decompile_all
// name: FUN_0046b764
// address: 0x46b764
// body: available
// range: 0x46b764-0x46bbd1 inclusive
// range: 0x46bbd9-0x46c08e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46b777 (push 0x46c08f followed by fs-segment stack chaining); handler 0x46c08f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46baf3 (push 0x46bbd2 followed by fs-segment stack chaining); handler 0x46bbd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046b764(void)

{
  short sVar1;
  int *piVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  HBITMAP pHVar9;
  LPRECT ptVar10;
  HDC pHVar11;
  uint uVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  undefined4 *puVar16;
  undefined4 *in_FS_OFFSET;
  bool bVar17;
  byte bVar18;
  int in_stack_00000004;
  undefined4 in_stack_ffffffbc;
  undefined4 uVar19;
  UINT UVar20;
  undefined1 *puVar21;
  UINT UVar22;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  bVar18 = 0;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  puVar21 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_0046c08f;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar3 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(in_stack_00000004 + -0x21) != '\0') {
    if (((*(byte *)(in_stack_00000004 + 0xc) & 1) == 0) &&
       ((*(byte *)(in_stack_00000004 + 0xc) & 0x40) == 0)) {
      puVar3 = (undefined1 *)((int)register0x00000010 + -4);
      if (*(char *)(in_stack_00000004 + 8) != '\0') {
        FUN_0043652c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),0xff00001e);
        puVar3 = puStack_18;
      }
    }
    else {
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0044238c();
      cVar4 = FUN_00442494();
      if (cVar4 == '\0') {
        FUN_0043652c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),0xff00000d);
      }
      else {
        FUN_0043652c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),0xff00001d);
      }
      FUN_00435d60(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0xc),0xff00000e);
      puVar3 = puStack_18;
    }
  }
  puStack_18 = puVar3;
  if ((*(char *)(in_stack_00000004 + -0x29) == '\0') ||
     ((*(char *)(in_stack_00000004 + -0x21) != '\0' &&
      (*(char *)(*(int *)(in_stack_00000004 + -0x38) + 0x38) == '\0')))) {
    FUN_00436904(*(undefined4 *)(in_stack_00000004 + -0x28),in_stack_00000004 + -0x20);
  }
  if (*(int *)(in_stack_00000004 + -0x30) == 0) {
    cVar4 = FUN_00404544(*(undefined4 *)(in_stack_00000004 + -0x30),PTR_PTR_004697ec);
    if (cVar4 == '\0') {
      *(undefined1 *)(in_stack_00000004 + -0x31) = 0;
    }
    else {
      *(undefined1 *)(in_stack_00000004 + -0x31) =
           *(undefined1 *)(*(int *)(in_stack_00000004 + -0x30) + 0x60);
    }
  }
  else {
    *(undefined1 *)(in_stack_00000004 + -0x31) = 0;
  }
  *(int *)(in_stack_00000004 + -8) = *(int *)(in_stack_00000004 + -0x18) + -1;
  iVar6 = *(int *)(in_stack_00000004 + -0x1c) + 1;
  bVar17 = iVar6 == 0;
  *(int *)(in_stack_00000004 + -0xc) = iVar6;
  FUN_004056e8(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x38) + 0x30),&DAT_0046c0a4);
  if (bVar17) {
    FUN_00436904(*(undefined4 *)(in_stack_00000004 + -0x28),in_stack_00000004 + -0x20);
    *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -8) + 2;
    *(undefined4 *)(in_stack_00000004 + -8) = 0;
    *(undefined1 *)(in_stack_00000004 + -0x39) = 0;
    goto LAB_0046bd5e;
  }
  if (*(int *)(in_stack_00000004 + -0x40) == 0) {
LAB_0046b91d:
    uVar5 = 0;
  }
  else {
    iVar6 = *(int *)(*(int *)(in_stack_00000004 + -0x38) + 0x40);
    if (iVar6 < 0) {
LAB_0046b8f6:
      if (*(char *)(*(int *)(in_stack_00000004 + -0x38) + 0x38) == '\0') goto LAB_0046b91d;
      piVar2 = *(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c);
      if (piVar2 != (int *)0x0) {
        cVar4 = (**(code **)(*piVar2 + 0x1c))();
        if (cVar4 == '\0') goto LAB_0046b91d;
      }
    }
    else {
      iVar7 = FUN_00467978(*(undefined4 *)(in_stack_00000004 + -0x40));
      if (iVar7 <= iVar6) goto LAB_0046b8f6;
    }
    uVar5 = 1;
  }
  *(undefined1 *)(in_stack_00000004 + -0x41) = uVar5;
  if (*(char *)(in_stack_00000004 + -0x41) == '\0') {
    piVar2 = *(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c);
    if (piVar2 != (int *)0x0) {
      cVar4 = (**(code **)(*piVar2 + 0x1c))();
      if (cVar4 == '\0') goto LAB_0046b955;
    }
    if ((*(int *)(in_stack_00000004 + -0x40) == 0) || (*(char *)(in_stack_00000004 + 8) != '\0')) {
      *(undefined4 *)(in_stack_00000004 + -0x10) = *(undefined4 *)(in_stack_00000004 + -8);
      *(undefined4 *)(in_stack_00000004 + -4) = *(undefined4 *)(in_stack_00000004 + -0xc);
    }
    else {
      *(int *)(in_stack_00000004 + -0x10) =
           *(int *)(in_stack_00000004 + -8) - *(int *)(*(int *)(in_stack_00000004 + -0x40) + 0x34);
      *(int *)(in_stack_00000004 + -4) =
           *(int *)(in_stack_00000004 + -0xc) + *(int *)(*(int *)(in_stack_00000004 + -0x40) + 0x30)
      ;
    }
    *(undefined1 *)(in_stack_00000004 + -0x39) = 0;
  }
  else {
LAB_0046b955:
    *(undefined1 *)(in_stack_00000004 + -0x39) = 1;
    if (*(char *)(in_stack_00000004 + -0x41) == '\0') {
      *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -8) + -0x10;
      *(int *)(in_stack_00000004 + -4) = *(int *)(in_stack_00000004 + -0xc) + 0x10;
    }
    else {
      *(int *)(in_stack_00000004 + -0x10) =
           *(int *)(in_stack_00000004 + -8) - *(int *)(*(int *)(in_stack_00000004 + -0x40) + 0x34);
      *(int *)(in_stack_00000004 + -4) =
           *(int *)(in_stack_00000004 + -0xc) + *(int *)(*(int *)(in_stack_00000004 + -0x40) + 0x30)
      ;
    }
    if (*(char *)(*(int *)(in_stack_00000004 + -0x38) + 0x38) != '\0') {
      *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -0x10) + -1;
      *(int *)(in_stack_00000004 + -4) = *(int *)(in_stack_00000004 + -4) + 1;
      uVar8 = FUN_00436524(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14));
      *(undefined4 *)(in_stack_00000004 + -0x48) = uVar8;
      if ((*(byte *)(in_stack_00000004 + 0xc) & 1) == 0) {
        uVar8 = FUN_00436524(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14));
        *(undefined4 *)(in_stack_00000004 + -0x48) = uVar8;
        uVar8 = FUN_0043d7a0(0xff00000f,0xff000014);
        FUN_00436500(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),uVar8);
        FUN_00436904(*(undefined4 *)(in_stack_00000004 + -0x28),in_stack_00000004 + -0x10);
      }
      else {
        FUN_0043652c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),0xff00000f);
        FUN_00436904(*(undefined4 *)(in_stack_00000004 + -0x28),in_stack_00000004 + -0x10);
      }
      FUN_0043652c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),
                   *(undefined4 *)(in_stack_00000004 + -0x48));
      *(int *)(in_stack_00000004 + -8) = *(int *)(in_stack_00000004 + -8) + -1;
      *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0xc) + 1;
    }
    if (*(char *)(in_stack_00000004 + -0x41) == '\0') {
      puVar16 = (undefined4 *)(in_stack_00000004 + -0x58 + (uint)bVar18 * -8);
      puVar14 = (undefined4 *)(in_stack_00000004 + -0xc + (uint)bVar18 * -8);
      *(undefined4 *)(in_stack_00000004 + -0x5c) = *(undefined4 *)(in_stack_00000004 + -0x10);
      puVar15 = puVar16 + (uint)bVar18 * -2 + 1;
      puVar13 = puVar14 + (uint)bVar18 * -2 + 1;
      *puVar16 = *puVar14;
      *puVar15 = *puVar13;
      puVar15[(uint)bVar18 * -2 + 1] = puVar13[(uint)bVar18 * -2 + 1];
      iVar6 = (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c) + 0x2c))();
      if (iVar6 < *(int *)(in_stack_00000004 + -8) - *(int *)(in_stack_00000004 + -0x10)) {
        iVar6 = (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c) + 0x2c))();
        uVar12 = (*(int *)(in_stack_00000004 + -8) - *(int *)(in_stack_00000004 + -0x10)) - iVar6;
        iVar6 = (int)uVar12 >> 1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + (uint)((uVar12 & 1) != 0);
        }
        *(int *)(in_stack_00000004 + -8) = (*(int *)(in_stack_00000004 + -8) - iVar6) + 1;
        iVar6 = (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c) + 0x2c))();
        *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -8) - iVar6;
      }
      iVar6 = (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c) + 0x20))();
      if (iVar6 < *(int *)(in_stack_00000004 + -4) - *(int *)(in_stack_00000004 + -0xc)) {
        iVar6 = (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c) + 0x20))();
        uVar12 = (*(int *)(in_stack_00000004 + -4) - *(int *)(in_stack_00000004 + -0xc)) - iVar6;
        iVar6 = (int)uVar12 >> 1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + (uint)((uVar12 & 1) != 0);
        }
        *(int *)(in_stack_00000004 + -0xc) = iVar6 + *(int *)(in_stack_00000004 + -0xc) + 1;
        iVar6 = (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -0x38) + 0x4c) + 0x20))();
        *(int *)(in_stack_00000004 + -4) = iVar6 + *(int *)(in_stack_00000004 + -0xc);
      }
      FUN_00436b34(*(undefined4 *)(in_stack_00000004 + -0x28),in_stack_00000004 + -0x10,
                   *(undefined4 *)(*(int *)(in_stack_00000004 + -0x38) + 0x4c));
      puVar16 = (undefined4 *)(in_stack_00000004 + -0xc + (uint)bVar18 * -8);
      puVar14 = (undefined4 *)(in_stack_00000004 + -0x58 + (uint)bVar18 * -8);
      *(undefined4 *)(in_stack_00000004 + -0x10) = *(undefined4 *)(in_stack_00000004 + -0x5c);
      puVar15 = puVar16 + (uint)bVar18 * -2 + 1;
      puVar13 = puVar14 + (uint)bVar18 * -2 + 1;
      *puVar16 = *puVar14;
      *puVar15 = *puVar13;
      puVar15[(uint)bVar18 * -2 + 1] = puVar13[(uint)bVar18 * -2 + 1];
    }
    else {
      iVar6 = *(int *)(*(int *)(in_stack_00000004 + -0x38) + 0x40);
      if (iVar6 < 0) {
LAB_0046bad6:
        uVar8 = FUN_0043b30c(PTR_LAB_00434d90,1);
        *(undefined4 *)(in_stack_00000004 + -0x4c) = uVar8;
        uVar8 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)register0x00000010 + -0x2c;
        (**(code **)(**(int **)(in_stack_00000004 + -0x4c) + 0x3c))
                  (*(int **)(in_stack_00000004 + -0x4c),1);
        pHVar9 = LoadBitmapA((HINSTANCE)0x0,&DAT_00007ff8);
        FUN_0043c548(*(undefined4 *)(in_stack_00000004 + -0x4c),pHVar9);
        *(undefined4 *)(in_stack_00000004 + -0x48) =
             *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -0x28) + 0xc) + 0x18);
        FUN_00435d60(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0xc),0xff000012);
        uVar19 = *(undefined4 *)(in_stack_00000004 + -0x4c);
        iVar6 = (**(code **)(**(int **)(in_stack_00000004 + -0x4c) + 0x20))();
        uVar12 = (*(int *)(in_stack_00000004 + -4) - *(int *)(in_stack_00000004 + -0xc)) - iVar6;
        iVar6 = (int)uVar12 >> 1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + (uint)((uVar12 & 1) != 0);
        }
        iVar7 = iVar6 + *(int *)(in_stack_00000004 + -0xc) + 1;
        iVar6 = (**(code **)(**(int **)(in_stack_00000004 + -0x4c) + 0x2c))();
        uVar12 = (*(int *)(in_stack_00000004 + -8) - *(int *)(in_stack_00000004 + -0x10)) - iVar6;
        iVar6 = (int)uVar12 >> 1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + (uint)((uVar12 & 1) != 0);
        }
        FUN_00436824(*(undefined4 *)(in_stack_00000004 + -0x28),
                     iVar6 + *(int *)(in_stack_00000004 + -0x10) + 1,iVar7,uVar19);
        FUN_00435d60(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0xc),
                     *(undefined4 *)(in_stack_00000004 + -0x48));
        *in_FS_OFFSET = uVar8;
        FUN_004043ac(*(undefined4 *)(in_stack_00000004 + -0x4c),uVar8,puVar21);
        return;
      }
      iVar7 = FUN_00467978(*(undefined4 *)(in_stack_00000004 + -0x40));
      if (iVar7 <= iVar6) goto LAB_0046bad6;
      FUN_00467e90(*(undefined4 *)(in_stack_00000004 + -0x40),
                   *(undefined4 *)(in_stack_00000004 + -0x28),
                   *(undefined4 *)(in_stack_00000004 + -0x10));
    }
    if (*(char *)(*(int *)(in_stack_00000004 + -0x38) + 0x38) != '\0') {
      *(int *)(in_stack_00000004 + -8) = *(int *)(in_stack_00000004 + -8) + -1;
      *(int *)(in_stack_00000004 + -4) = *(int *)(in_stack_00000004 + -4) + -1;
    }
  }
LAB_0046bd5e:
  *(int *)(in_stack_00000004 + -0x10) = *(int *)(in_stack_00000004 + -0x10) + -1;
  *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0xc) + -1;
  *(int *)(in_stack_00000004 + -8) = *(int *)(in_stack_00000004 + -8) + 2;
  *(int *)(in_stack_00000004 + -4) = *(int *)(in_stack_00000004 + -4) + 2;
  if ((*(char *)(*(int *)(in_stack_00000004 + -0x38) + 0x38) != '\0') ||
     (((*(char *)(in_stack_00000004 + -0x29) != '\0' &&
       (*(char *)(in_stack_00000004 + -0x39) != '\0')) &&
      (*(char *)(in_stack_00000004 + -0x21) == '\0')))) {
    UVar22 = 0xf;
    UVar20 = *(UINT *)(&DAT_00776f64 +
                      (uint)*(byte *)(*(int *)(in_stack_00000004 + -0x38) + 0x38) * 4);
    ptVar10 = (LPRECT)(in_stack_00000004 + -0x10);
    pHVar11 = (HDC)FUN_00436ed0(*(undefined4 *)(in_stack_00000004 + -0x28));
    DrawEdge(pHVar11,ptVar10,UVar20,UVar22);
  }
  if (*(char *)(in_stack_00000004 + -0x29) != '\0') {
    if (*(char *)(in_stack_00000004 + -0x39) != '\0') {
      *(int *)(in_stack_00000004 + -0x18) = *(int *)(in_stack_00000004 + -0x10) + -1;
    }
    if ((*(char *)(in_stack_00000004 + -0x5d) == '\0') || (*(char *)(in_stack_00000004 + 8) == '\0')
       ) {
      FUN_0043652c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0x14),0xff00000d);
    }
    FUN_00436904(*(undefined4 *)(in_stack_00000004 + -0x28),in_stack_00000004 + -0x20);
  }
  if (((*(char *)(in_stack_00000004 + 8) != '\0') && (*(char *)(in_stack_00000004 + -0x5d) != '\0'))
     && (*(char *)(in_stack_00000004 + -0x21) == '\0')) {
    if (*(char *)(in_stack_00000004 + -0x29) == '\0') {
      if ((*(byte *)(in_stack_00000004 + 0xc) & 0x40) != 0) {
        UVar22 = 0xf;
        UVar20 = 4;
        ptVar10 = (LPRECT)(in_stack_00000004 + -0x20);
        pHVar11 = (HDC)FUN_00436ed0(*(undefined4 *)(in_stack_00000004 + -0x28));
        DrawEdge(pHVar11,ptVar10,UVar20,UVar22);
      }
    }
    else {
      UVar22 = 0xf;
      UVar20 = 2;
      ptVar10 = (LPRECT)(in_stack_00000004 + -0x20);
      pHVar11 = (HDC)FUN_00436ed0(*(undefined4 *)(in_stack_00000004 + -0x28));
      DrawEdge(pHVar11,ptVar10,UVar20,UVar22);
    }
    if (*(char *)(in_stack_00000004 + -0x29) == '\0') {
      OffsetRect((LPRECT)(in_stack_00000004 + -0x20),0,-1);
    }
  }
  if ((*(char *)(in_stack_00000004 + -0x29) == '\0') ||
     (*(char *)(in_stack_00000004 + -0x39) == '\0')) {
    *(int *)(in_stack_00000004 + -0x18) = *(int *)(in_stack_00000004 + -0x10) + -1;
  }
  *(int *)(in_stack_00000004 + -0x20) = *(int *)(in_stack_00000004 + -0x20) + 2;
  *(int *)(in_stack_00000004 + -0x18) = *(int *)(in_stack_00000004 + -0x18) + -1;
  *(uint *)(in_stack_00000004 + -100) =
       (uint)(*(ushort *)(&DAT_00776f5c + (uint)*(byte *)(in_stack_00000004 + -0x31) * 2) | 0x60);
  if ((*(char *)(in_stack_00000004 + -0x65) != '\0') &&
     ((*(byte *)(in_stack_00000004 + 0xd) & 1) != 0)) {
    *(uint *)(in_stack_00000004 + -100) = *(uint *)(in_stack_00000004 + -100) | 0x100000;
  }
  puVar16 = (undefined4 *)(in_stack_00000004 + -0x58 + (uint)bVar18 * -8);
  puVar14 = (undefined4 *)(in_stack_00000004 + -0x1c + (uint)bVar18 * -8);
  *(undefined4 *)(in_stack_00000004 + -0x5c) = *(undefined4 *)(in_stack_00000004 + -0x20);
  puVar15 = puVar16 + (uint)bVar18 * -2 + 1;
  puVar13 = puVar14 + (uint)bVar18 * -2 + 1;
  *puVar16 = *puVar14;
  *puVar15 = *puVar13;
  puVar15[(uint)bVar18 * -2 + 1] = puVar13[(uint)bVar18 * -2 + 1];
  if ((*(byte *)(in_stack_00000004 + 0xc) & 0x20) != 0) {
    FUN_0043602c(*(undefined4 *)(*(int *)(in_stack_00000004 + -0x28) + 0xc),DAT_0046c0a8);
  }
  FUN_0046abec(*(undefined4 *)(in_stack_00000004 + -0x38),*(undefined4 *)(in_stack_00000004 + -0x28)
               ,*(undefined4 *)(*(int *)(in_stack_00000004 + -0x38) + 0x30));
  *(undefined4 *)(in_stack_00000004 + -0x20) = *(undefined4 *)(in_stack_00000004 + -0x5c);
  *(undefined4 *)(in_stack_00000004 + -0x18) = *(undefined4 *)(in_stack_00000004 + -0x54);
  uVar12 = (*(int *)(in_stack_00000004 + -0x50) - *(int *)(in_stack_00000004 + -0x58)) -
           (*(int *)(in_stack_00000004 + -0x14) - *(int *)(in_stack_00000004 + -0x1c));
  iVar6 = (int)uVar12 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar12 & 1) != 0);
  }
  OffsetRect((LPRECT)(in_stack_00000004 + -0x20),0,iVar6);
  if (((*(char *)(in_stack_00000004 + 8) != '\0') && (*(char *)(in_stack_00000004 + -0x29) != '\0'))
     && (*(char *)(in_stack_00000004 + -0x5d) != '\0')) {
    OffsetRect((LPRECT)(in_stack_00000004 + -0x20),1,0);
  }
  iVar6 = 0x46c00c;
  FUN_0046abec(*(undefined4 *)(in_stack_00000004 + -0x38),*(undefined4 *)(in_stack_00000004 + -0x28)
               ,*(undefined4 *)(*(int *)(in_stack_00000004 + -0x38) + 0x30),
               *(undefined4 *)(in_stack_00000004 + -100),*(undefined1 *)(in_stack_00000004 + -0x29),
               in_stack_00000004 + -0x20);
  sVar1 = *(short *)(*(int *)(in_stack_00000004 + -0x38) + 0x60);
  if ((sVar1 != 0) && (*(char *)(in_stack_00000004 + 8) == '\0')) {
    FUN_00469cb0(sVar1,&local_8);
    *(undefined4 *)(in_stack_00000004 + -0x20) = 10;
    iVar6 = FUN_00436d0c(*(undefined4 *)(in_stack_00000004 + -0x28),local_8);
    *(int *)(in_stack_00000004 + -0x18) = iVar6 + *(int *)(in_stack_00000004 + -0x20);
    iVar6 = in_stack_00000004 + -0x20;
    in_stack_ffffffbc = 2;
    FUN_0046abec(*(undefined4 *)(in_stack_00000004 + -0x38),
                 *(undefined4 *)(in_stack_00000004 + -0x28),local_8,2,
                 *(undefined1 *)(in_stack_00000004 + -0x29));
  }
  *in_FS_OFFSET = in_stack_ffffffbc;
  FUN_004052dc(&local_8,in_stack_ffffffbc,iVar6,&LAB_0046c096);
  return;
}

