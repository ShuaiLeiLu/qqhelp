// rea decompile_all
// name: FUN_004fb36c
// address: 0x4fb36c
// body: available
// range: 0x4fb36c-0x4fb98e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fb36c(void)

{
  longlong lVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  HDC hdcSrc;
  HDC hdc;
  undefined4 uVar9;
  int *piVar10;
  undefined4 *puVar11;
  LONG *pLVar12;
  LONG *pLVar13;
  undefined4 *puVar14;
  byte bVar15;
  int in_stack_00000004;
  LONG aLStackY_1810 [1502];
  int x;
  int y;
  int *piVar16;
  undefined1 *puVar17;
  int x1;
  tagRECT *ptVar18;
  int y1;
  undefined4 uVar19;
  DWORD rop;
  undefined1 local_3c [8];
  undefined4 local_34;
  LONG aLStack_30 [3];
  tagRECT local_24;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  int local_8;
  
  bVar15 = 0;
  piVar10 = (int *)(in_stack_00000004 + -0x1c);
  iVar3 = FUN_004fadf0(*piVar10,1);
  if (iVar3 != 0) {
    if (*(char *)(in_stack_00000004 + -0x1d) == '\0') {
      uVar4 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
      cVar2 = FUN_005606e4(uVar4,*(undefined4 *)(*piVar10 + 0x1b8));
      if (cVar2 != '\0') {
        if (*(char *)(in_stack_00000004 + -0x1e) == '\0') {
          uVar19 = 1;
          uVar5 = FUN_004fb088(*piVar10);
          uVar5 = uVar5 & 0x7f;
          FUN_00407b64(*(undefined4 *)(in_stack_00000004 + -0x54),
                       *(undefined4 *)(in_stack_00000004 + -0x50),
                       *(undefined4 *)(in_stack_00000004 + -0x4c),&local_34,
                       *(undefined4 *)(in_stack_00000004 + -0x58));
          puVar11 = &local_34;
          FUN_00407b80(0,0,local_3c,puVar11,uVar5,uVar19);
          puVar17 = local_3c;
          uVar4 = *(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c);
          uVar6 = FUN_0056d940(*(int *)(*piVar10 + 0x6c));
          FUN_0050e9fc(*(undefined4 *)(*piVar10 + 0x1b8),*(undefined4 *)(*piVar10 + 0x1bc),
                       in_stack_00000004 + -0x44,0xffffffff,0xffffffff,uVar6,uVar4,puVar17,puVar11,
                       uVar5,uVar19);
        }
        else {
          uVar19 = 1;
          uVar5 = FUN_004fb088(*piVar10);
          uVar5 = uVar5 & 0x7f;
          FUN_00407b64(*(undefined4 *)(in_stack_00000004 + -0x54),
                       *(undefined4 *)(in_stack_00000004 + -0x50),
                       *(undefined4 *)(in_stack_00000004 + -0x4c),&local_34,
                       *(undefined4 *)(in_stack_00000004 + -0x48));
          puVar11 = &local_34;
          FUN_00407b80(0,0,local_3c,puVar11,uVar5,uVar19);
          puVar17 = local_3c;
          uVar4 = *(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c);
          uVar6 = FUN_0056d940(*(int *)(*piVar10 + 0x6c));
          FUN_0050e9fc(*(undefined4 *)(*piVar10 + 0x1b8),*(undefined4 *)(*piVar10 + 0x1bc),
                       in_stack_00000004 + -0x44,0xffffffff,0xffffffff,uVar6,uVar4,puVar17,puVar11,
                       uVar5,uVar19);
        }
      }
    }
    FUN_004f90f8(*piVar10);
  }
  iVar3 = FUN_004fadf0(*piVar10,1);
  if (iVar3 != 0) {
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
    uVar4 = *(undefined4 *)(iVar3 + 0xc);
    uVar6 = FUN_0055a448();
    FUN_00435f1c(uVar4,uVar6);
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
    uVar4 = *(undefined4 *)(iVar3 + 0xc);
    uVar6 = FUN_0055a418();
    FUN_00435f48(uVar4,uVar6);
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
    uVar4 = *(undefined4 *)(iVar3 + 0xc);
    uVar6 = FUN_0043d3e0();
    FUN_00436090(uVar4,uVar6);
    uVar5 = GetWindowLongA(*(HWND *)(*piVar10 + 0x54),-0x14);
    uVar4 = *(undefined4 *)(in_stack_00000004 + -0x58);
    puVar11 = &local_34;
    iVar3 = FUN_00530800(*(undefined4 *)(*piVar10 + 0x54),*(undefined4 *)(*piVar10 + 0xbc),1,puVar11
                         ,uVar4);
    FUN_004fe7a8(*piVar10,&local_34);
    iVar7 = FUN_0055aa54(&local_34,0);
    lVar1 = (longlong)iVar7 * (longlong)(int)(uint)(*(int *)(*piVar10 + 0x174) != 0);
    iVar7 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c),(int)((ulonglong)lVar1 >> 0x20));
    iVar7 = iVar3 + (int)lVar1 + 4 + *(int *)(*(int *)(iVar7 + 0x7888) + 0x68) +
            *(int *)(in_stack_00000004 + -0x68);
    iVar3 = FUN_004fcd68(*piVar10);
    FUN_00407b64(iVar7,*(int *)(in_stack_00000004 + -100) + 2,
                 ((*(int *)(in_stack_00000004 + -0x4c) - iVar3) + -6) -
                 *(int *)(in_stack_00000004 + -0x60),puVar11,uVar4);
    pLVar12 = (LONG *)(in_stack_00000004 + -0xc + (uint)bVar15 * -8);
    *(undefined4 *)(in_stack_00000004 + -0x10) = local_34;
    pLVar13 = pLVar12 + (uint)bVar15 * -2 + 1;
    *pLVar12 = aLStack_30[(uint)bVar15 * -2];
    *pLVar13 = aLStack_30[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 1];
    pLVar13[(uint)bVar15 * -2 + 1] =
         (aLStack_30 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 1)[(uint)bVar15 * -2 + 1];
    if (*(char *)(in_stack_00000004 + -0x1d) != '\0') {
      iVar3 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
      FUN_00407c24(in_stack_00000004 + -0x10,0,*(undefined4 *)(*(int *)(iVar3 + 0x7888) + 0x40));
    }
    cVar2 = FUN_00407c0c(in_stack_00000004 + -0x10);
    if (cVar2 == '\0') {
      FUN_00405374(in_stack_00000004 + -0x6c,*(undefined4 *)(*piVar10 + 8));
      FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
      uVar4 = FUN_00436ed0();
      FUN_00510e4c(uVar4,*(undefined4 *)(in_stack_00000004 + -0x6c),in_stack_00000004 + -0x18);
      iVar3 = FUN_0055aa68(in_stack_00000004 + -0x10,0);
      uVar8 = iVar3 - *(int *)(in_stack_00000004 + -0x14);
      iVar3 = (int)uVar8 >> 1;
      if (iVar3 < 0) {
        iVar3 = iVar3 + (uint)((uVar8 & 1) != 0);
      }
      *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0xc) + iVar3;
      *(int *)(in_stack_00000004 + -4) =
           *(int *)(in_stack_00000004 + -0xc) + *(int *)(in_stack_00000004 + -0x14);
      uVar8 = 0x8824;
      if (((uVar5 & 0x2000) == 0x2000) || ((uVar5 & 0x400000) == 0x400000)) {
        uVar8 = 0x28826;
      }
      if (*(int *)(*piVar10 + 0xac) < 0) {
        iVar3 = *(int *)(*piVar10 + 0x1b8);
      }
      else {
        pLVar12 = (LONG *)(in_stack_00000004 + -0xc + (uint)bVar15 * -8);
        local_24.left = *(LONG *)(in_stack_00000004 + -0x10);
        pLVar13 = pLVar12 + (uint)bVar15 * -2 + 1;
        aLStack_30[(uint)bVar15 * -2 + 4] = *pLVar12;
        aLStack_30[(uint)bVar15 * -2 + (uint)bVar15 * -2 + 5] = *pLVar13;
        (aLStack_30 + (uint)bVar15 * -2 + (uint)bVar15 * -2 + 5)[(uint)bVar15 * -2 + 1] =
             pLVar13[(uint)bVar15 * -2 + 1];
        uVar5 = uVar8 | 0x400;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
        uVar4 = FUN_00436ed0();
        FUN_00510dcc(uVar4,*(undefined4 *)(in_stack_00000004 + -0x6c),&local_24,uVar5);
        InflateRect(&local_24,4,2);
        local_14 = FUN_00515d88(*(undefined4 *)(in_stack_00000004 + -0x70),
                                *(undefined4 *)(in_stack_00000004 + -0x58));
        rop = 0xcc0020;
        y1 = 0;
        x1 = 0;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
        hdcSrc = (HDC)FUN_00436ed0();
        iVar3 = *(int *)(in_stack_00000004 + -0x58);
        iVar7 = *(int *)(in_stack_00000004 + -0x70);
        y = 0;
        x = 0;
        FUN_0043b8dc(local_14);
        hdc = (HDC)FUN_00436ed0();
        BitBlt(hdc,x,y,iVar7,iVar3,hdcSrc,x1,y1,rop);
        FUN_0055af0c(local_14,local_24.left,local_24.top,&stack0xffffffa0);
        puVar11 = (undefined4 *)&stack0xffffffa0;
        puVar14 = (undefined4 *)(in_stack_00000004 + -0x44);
        for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar14 = *puVar11;
          puVar11 = puVar11 + (uint)bVar15 * -2 + 1;
          puVar14 = puVar14 + (uint)bVar15 * -2 + 1;
        }
        uVar19 = 1;
        uVar5 = FUN_004fb088(*piVar10);
        uVar5 = uVar5 & 0x7f;
        ptVar18 = &local_24;
        FUN_00407b80(0,0,local_3c,ptVar18,uVar5,uVar19);
        puVar17 = local_3c;
        uVar4 = *(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c);
        uVar6 = FUN_0056d940(*(int *)(*piVar10 + 0x6c));
        FUN_0050e9fc(*(undefined4 *)(*piVar10 + 0xac),s_CAPTION_004fb998,in_stack_00000004 + -0x44,
                     0xffffffff,0xffffffff,uVar6,uVar4,puVar17,ptVar18,uVar5,uVar19);
        FUN_00414340(&local_14);
        iVar3 = *(int *)(*piVar10 + 0xac);
      }
      uVar4 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
      cVar2 = FUN_005606e4(uVar4,iVar3);
      if (cVar2 != '\0') {
        if (*PTR_PTR_00787400 == '\0') {
          iVar7 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
          uVar4 = *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0x10c + iVar3 * 300);
          iVar7 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
          uVar6 = *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0x108 + iVar3 * 300);
          uVar19 = FUN_004fb088(*piVar10);
          local_8 = FUN_0055a910(uVar19,uVar6,uVar4);
          if (local_8 != 0) {
            iVar7 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
            uVar4 = *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0x104 + iVar3 * 300);
            iVar7 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
            uVar6 = *(undefined4 *)(*(int *)(iVar7 + 0x7894) + 0x100 + iVar3 * 300);
            uVar19 = FUN_004fb088(*piVar10);
            local_c = FUN_0055a910(uVar19,uVar6,uVar4);
            local_10 = 0;
            cVar2 = FUN_004fb088(*piVar10);
            if (cVar2 == '\0') {
              uVar19 = 0xf;
              piVar16 = &local_10;
              uVar4 = local_c;
              iVar7 = local_8;
              uVar5 = uVar8;
              uVar6 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0x6c));
              FUN_00510e70(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c),uVar6,
                           in_stack_00000004 + -0x10,piVar16,uVar4,iVar7,uVar19,uVar5);
            }
            else {
              uVar19 = 0xf;
              piVar16 = &local_10;
              uVar4 = local_c;
              iVar7 = local_8;
              uVar5 = uVar8;
              uVar6 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0x6c));
              FUN_00510e70(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c),uVar6,
                           in_stack_00000004 + -0x10,piVar16,uVar4,iVar7,uVar19,uVar5);
            }
            if (local_10 != 0) {
              FUN_00414340(&local_10);
            }
          }
        }
        if (*(int *)(*piVar10 + 0xbc) == 0) {
          iVar7 = in_stack_00000004 + -0x10;
          uVar4 = FUN_004fb088(*piVar10);
          uVar6 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
          uVar19 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c));
          uVar9 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0x6c));
          FUN_00511c24(uVar19,uVar9,1,uVar6,uVar4,iVar3,uVar8,iVar7);
        }
        else {
          iVar7 = in_stack_00000004 + -0x10;
          uVar4 = FUN_004fb088(*piVar10);
          uVar6 = FUN_0056d940(*(undefined4 *)(*piVar10 + 0x6c));
          uVar9 = 0;
          uVar19 = FUN_0040579c(*(undefined4 *)(in_stack_00000004 + -0x6c));
          FUN_005234e0(*(undefined4 *)(*(int *)(*piVar10 + 0x6c) + 0x4c),uVar19,1,uVar9,uVar6,uVar4,
                       iVar3,uVar8,iVar7);
        }
      }
    }
  }
  return;
}

