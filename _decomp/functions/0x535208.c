// rea decompile_all
// name: FUN_00535208
// address: 0x535208
// body: available
// range: 0x535208-0x535af7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_00535208(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  byte bVar13;
  int aiStackY_1828 [1511];
  undefined1 *puVar14;
  undefined4 *puVar15;
  undefined4 uVar16;
  undefined1 *puVar17;
  undefined1 local_68 [8];
  undefined4 local_60;
  undefined1 local_5c [8];
  int local_54;
  undefined4 local_4c;
  int local_48 [3];
  undefined1 local_3c [36];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  bVar13 = 0;
  puVar17 = local_3c + 0x38;
  local_8 = param_1;
  cVar1 = FUN_005314f0(param_1);
  if (cVar1 == '\0') {
    return;
  }
  local_c = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
  FUN_0053bd2c(local_8);
  if ((*(int *)(local_8 + 0x26c) != 0) && (cVar1 = FUN_0053a434(local_8), cVar1 != '\0')) {
    cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x44))();
    if ((cVar1 == '\0') || (cVar1 = FUN_00546a30(*(undefined4 *)(local_8 + 0x26c)), cVar1 == '\0'))
    {
      uVar8 = 0;
    }
    else {
      uVar8 = 1;
    }
    FUN_00535134(local_8 + 0x148,uVar8);
    iVar2 = **(int **)(local_8 + 0x26c);
    cVar1 = (**(code **)(iVar2 + 0x48))(*(int **)(local_8 + 0x26c),iVar2,puVar17);
    if (cVar1 != '\0') {
      uVar8 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x50))();
      FUN_00535134(local_8 + 0x120,uVar8);
    }
    cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x4c))();
    if (cVar1 != '\0') {
      uVar8 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x54))();
      FUN_00535134(local_8 + 0xf8,uVar8);
    }
    if ((*(byte *)(*(int *)(local_8 + 0x264) + 0x228) & 8) != 0) {
      FUN_00535134(local_8 + 0x170,1);
    }
  }
  iVar2 = FUN_00429bc8(*(undefined4 *)(local_8 + 0x44));
  if ((0 < iVar2) && (iVar2 = FUN_00429bc8(*(undefined4 *)(local_8 + 0x44)), -1 < iVar2 + -1)) {
    iVar9 = 0;
    local_18 = iVar2;
    do {
      iVar2 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar9);
      if (*(char *)(iVar2 + 0x30) != '\0') {
        iVar2 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar9);
        puVar17 = local_3c + 0x38;
        FUN_00535134(iVar2 + 0x38,*(undefined1 *)(iVar2 + 0x28));
        *(int *)(iVar2 + 0x5c) = iVar9 + 1000;
        if ((*(int *)(iVar2 + 0x14) != 0) &&
           (iVar3 = **(int **)(iVar2 + 0x14),
           cVar1 = (**(code **)(iVar3 + 0x1c))(*(int **)(iVar2 + 0x14),iVar3,puVar17), cVar1 == '\0'
           )) {
          cVar1 = FUN_0043b9c8(*(undefined4 *)(iVar2 + 0x14));
          if (cVar1 == '\a') {
            iVar3 = FUN_0053b8b0(local_8,iVar2);
            iVar4 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x2c))();
            local_10 = iVar3 - iVar4 >> 1;
            if (local_10 < 0) {
              local_10 = local_10 + (uint)((iVar3 - iVar4 & 1U) != 0);
            }
            local_10 = local_10 + *(int *)(iVar2 + 0x40);
            iVar3 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x20))();
            iVar4 = FUN_00532338(local_8);
            local_14 = iVar4 - iVar3 >> 1;
            if (local_14 < 0) {
              local_14 = local_14 + (uint)((iVar4 - iVar3 & 1U) != 0);
            }
            local_14 = local_14 + *(int *)(iVar2 + 0x44);
            uVar8 = *(undefined4 *)(iVar2 + 0x14);
            FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),0,0,local_3c);
            puVar17 = local_3c;
            uVar16 = 1;
            uVar5 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x20))();
            puVar15 = &local_4c;
            uVar6 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x2c))();
            FUN_00407b64(0,0,uVar6,puVar15,uVar5);
            puVar15 = &local_4c;
            iVar3 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x20))();
            iVar3 = iVar3 + local_14;
            puVar14 = local_5c;
            iVar2 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x2c))();
            FUN_00407b64(local_10,local_14,iVar2 + local_10,puVar14,iVar3);
            FUN_00513174(local_5c,puVar15,*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),uVar16,
                         puVar17,uVar8);
          }
          else {
            iVar3 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x20))();
            iVar4 = FUN_00532338(local_8);
            iVar10 = iVar4 - iVar3 >> 1;
            if (iVar10 < 0) {
              iVar10 = iVar10 + (uint)((iVar4 - iVar3 & 1U) != 0);
            }
            iVar10 = iVar10 + *(int *)(iVar2 + 0x44);
            iVar3 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x20))();
            iVar3 = iVar3 + -1;
            uVar8 = FUN_0043b8dc(*(undefined4 *)(iVar2 + 0x14));
            uVar8 = FUN_00436e38(uVar8,0,iVar3,iVar10);
            local_60 = uVar8;
            iVar3 = FUN_0053b8b0(local_8,iVar2);
            iVar4 = (**(code **)(**(int **)(iVar2 + 0x14) + 0x2c))();
            iVar7 = iVar3 - iVar4 >> 1;
            if (iVar7 < 0) {
              iVar7 = iVar7 + (uint)((iVar3 - iVar4 & 1U) != 0);
            }
            FUN_00515364(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),
                         *(undefined4 *)(iVar2 + 0x14),iVar7 + *(int *)(iVar2 + 0x40),uVar8,iVar10);
          }
        }
      }
      iVar9 = iVar9 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  if ((*(int *)(local_8 + 0xc4) != 0) &&
     (iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38)), 0 < iVar2)) {
    iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38));
    iVar2 = iVar2 + -1;
    if (-1 < iVar2) {
      do {
        iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
        if ((((*(char *)(iVar9 + 0x30) != '\x02') ||
             (iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2),
             *(char *)(iVar9 + 0xb0) == '\0')) &&
            (iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2),
            *(char *)(iVar9 + 0x1c) != '\0')) &&
           (iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2),
           0 < *(int *)(iVar9 + 0xc0))) {
          iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
          iVar9 = *(int *)(iVar9 + 200);
          iVar3 = FUN_0053afd0(local_8);
          if (iVar9 < iVar3) {
            uVar8 = *(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c);
            uVar6 = 1;
            iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
            iVar9 = iVar9 + 0xc0;
            uVar5 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
            FUN_0053e674(local_8,uVar5,iVar9,uVar6,uVar8);
          }
        }
        iVar2 = iVar2 + -1;
      } while (iVar2 != -1);
    }
    iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38));
    iVar2 = iVar2 + -1;
    if (-1 < iVar2) {
      do {
        iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
        if (((*(char *)(iVar9 + 0x30) == '\x02') &&
            (iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2),
            *(char *)(iVar9 + 0xb0) != '\0')) &&
           ((iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2),
            *(char *)(iVar9 + 0x1c) != '\0' &&
            (iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2),
            0 < *(int *)(iVar9 + 0xc0))))) {
          iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
          iVar9 = *(int *)(iVar9 + 200);
          iVar3 = FUN_0053afd0(local_8);
          if (iVar9 < iVar3) {
            uVar8 = *(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c);
            uVar6 = 1;
            iVar9 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
            iVar9 = iVar9 + 0xc0;
            uVar5 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar2);
            FUN_0053e674(local_8,uVar5,iVar9,uVar6,uVar8);
          }
        }
        iVar2 = iVar2 + -1;
      } while (iVar2 != -1);
    }
  }
  cVar1 = FUN_0053a5a0(local_8);
  if (cVar1 == '\0') {
    return;
  }
  uVar8 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
  iVar2 = FUN_00530854(uVar8,*(undefined4 *)(local_8 + 0x280),1);
  iVar9 = FUN_00532494(local_8,1);
  FUN_0053d1fc(local_8,&local_4c);
  iVar3 = FUN_0053a60c(local_8);
  iVar4 = FUN_0053a398(local_8);
  iVar10 = iVar3 - iVar4 >> 1;
  if (iVar10 < 0) {
    iVar10 = iVar10 + (uint)((iVar3 - iVar4 & 1U) != 0);
  }
  iVar3 = FUN_00539f1c(local_8);
  iVar4 = FUN_0053a60c(local_8);
  iVar2 = iVar2 + iVar9 + local_48[0] + iVar10 + (iVar3 + -1) * iVar4;
  cVar1 = FUN_005606c0(local_c,*(undefined4 *)(local_8 + 0x19c));
  if (cVar1 != '\0') {
    uVar8 = FUN_0053a398(local_8);
    puVar15 = &local_4c;
    uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    iVar9 = FUN_00530800(uVar5,*(undefined4 *)(local_8 + 0x280),1,puVar15,uVar8);
    iVar3 = FUN_0053afd0(local_8);
    iVar4 = FUN_0053a2f8(local_8);
    FUN_0053d1fc(local_8,local_5c);
    iVar9 = ((iVar3 - iVar9) + (iVar4 + 1) * -3) - local_54;
    uVar5 = FUN_0053a2f8(local_8);
    FUN_00407c3c(iVar9,iVar2,uVar5,puVar15,uVar8);
    piVar11 = (int *)(local_8 + 0x1a4 + (uint)bVar13 * -8);
    *(undefined4 *)(local_8 + 0x1a0) = local_4c;
    piVar12 = piVar11 + (uint)bVar13 * -2 + 1;
    *piVar11 = local_48[(uint)bVar13 * -2];
    *piVar12 = local_48[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
    piVar12[(uint)bVar13 * -2 + 1] =
         (local_48 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1];
    if ((*(char *)(local_8 + 0x25c) == '\0') ||
       (cVar1 = (**(code **)(**(int **)(DAT_0077aed8 + 0x26c) + 0x54))(), cVar1 == '\0')) {
      iVar9 = 1;
    }
    else {
      iVar9 = 0;
    }
    iVar9 = iVar9 + 1;
    iVar3 = *(int *)(local_c + 0x788c) + *(int *)(local_8 + 0x19c) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),0,0,local_3c);
    puVar17 = local_3c;
    FUN_00407b80(*(undefined4 *)(local_8 + 0x1a0),*(undefined4 *)(local_8 + 0x1a4),local_68,puVar17,
                 iVar3,iVar9);
    FUN_00525ecc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),local_68,
                 *(undefined4 *)(local_8 + 0x198),puVar17,iVar3,iVar9);
  }
  iVar9 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
  if ((iVar9 == 0) ||
     (iVar9 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)),
     *(char *)(iVar9 + 0x22b) == '\x02')) {
    iVar9 = *(int *)(local_c + 0x7a2c);
    if (iVar9 < 0) {
      iVar9 = *(int *)(local_c + 0x7a18);
    }
  }
  else {
    iVar9 = *(int *)(local_8 + 0x1c4);
  }
  uVar8 = FUN_0053a398(local_8);
  puVar15 = &local_4c;
  uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
  iVar3 = FUN_00530800(uVar5,*(undefined4 *)(local_8 + 0x280),1,puVar15,uVar8);
  iVar4 = FUN_0053afd0(local_8);
  iVar4 = iVar4 - iVar3;
  iVar3 = FUN_0053a2f8(local_8);
  iVar4 = iVar4 + (iVar3 + 1) * -2;
  FUN_0053d1fc(local_8,local_5c);
  iVar4 = iVar4 - local_54;
  uVar5 = FUN_0053a2f8(local_8);
  FUN_00407c3c(iVar4,iVar2,uVar5,puVar15,uVar8);
  piVar11 = (int *)(local_8 + 0x1cc + (uint)bVar13 * -8);
  *(undefined4 *)(local_8 + 0x1c8) = local_4c;
  piVar12 = piVar11 + (uint)bVar13 * -2 + 1;
  *piVar11 = local_48[(uint)bVar13 * -2];
  *piVar12 = local_48[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
  piVar12[(uint)bVar13 * -2 + 1] =
       (local_48 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1];
  cVar1 = FUN_005606c0(local_c,iVar9);
  if (cVar1 != '\0') {
    if ((*(char *)(local_8 + 0x25c) == '\0') ||
       (cVar1 = (**(code **)(**(int **)(DAT_0077aed8 + 0x26c) + 0x58))(), cVar1 == '\0')) {
      iVar3 = 1;
    }
    else {
      iVar3 = 0;
    }
    iVar3 = iVar3 + 1;
    iVar9 = *(int *)(local_c + 0x788c) + iVar9 * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),0,0,local_3c);
    puVar17 = local_3c;
    FUN_00407b80(*(undefined4 *)(local_8 + 0x1c8),*(undefined4 *)(local_8 + 0x1cc),local_68,puVar17,
                 iVar9,iVar3);
    FUN_00525ecc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),local_68,
                 *(undefined4 *)(local_8 + 0x1c0),puVar17,iVar9,iVar3);
  }
  cVar1 = FUN_005606c0(local_c,*(undefined4 *)(local_8 + 0x1ec));
  if (cVar1 != '\0') {
    uVar8 = FUN_0053a398(local_8);
    puVar15 = &local_4c;
    uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    iVar9 = FUN_00530800(uVar5,*(undefined4 *)(local_8 + 0x280),1,puVar15,uVar8);
    iVar3 = FUN_0053afd0(local_8);
    iVar4 = FUN_0053a2f8(local_8);
    FUN_0053d1fc(local_8,local_5c);
    iVar9 = (((iVar3 - iVar9) - iVar4) + -1) - local_54;
    uVar5 = FUN_0053a2f8(local_8);
    FUN_00407c3c(iVar9,iVar2,uVar5,puVar15,uVar8);
    piVar11 = (int *)(local_8 + 500 + (uint)bVar13 * -8);
    *(undefined4 *)(local_8 + 0x1f0) = local_4c;
    piVar12 = piVar11 + (uint)bVar13 * -2 + 1;
    *piVar11 = local_48[(uint)bVar13 * -2];
    *piVar12 = local_48[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
    piVar12[(uint)bVar13 * -2 + 1] =
         (local_48 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1];
    iVar9 = ((*(byte *)(local_8 + 0x25c) ^ 1) & 0x7f) + 1;
    iVar2 = *(int *)(local_c + 0x788c) + *(int *)(local_8 + 0x1ec) * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),0,0,local_3c);
    puVar17 = local_3c;
    FUN_00407b80(*(undefined4 *)(local_8 + 0x1f0),*(undefined4 *)(local_8 + 500),local_68,puVar17,
                 iVar2,iVar9);
    FUN_00525ecc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),local_68,
                 *(undefined4 *)(local_8 + 0x1e8),puVar17,iVar2,iVar9);
  }
  return;
}

