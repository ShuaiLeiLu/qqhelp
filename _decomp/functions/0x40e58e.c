// rea decompile_all
// name: FUN_0040e58e
// address: 0x40e58e
// body: available
// range: 0x40e58e-0x40e5b4 inclusive
// range: 0x40e5f9-0x40e7be inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x40e73d to 0x40d05c FUN_0040d05c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong * FUN_0040e58e(undefined1 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  float10 fVar2;
  int iVar3;
  undefined3 uVar4;
  ulonglong uVar5;
  byte bVar6;
  ulonglong *puVar7;
  undefined4 uVar8;
  ulonglong *puVar9;
  char cVar10;
  short sVar11;
  uint uVar12;
  uint extraout_ECX;
  int iVar13;
  uint uVar14;
  int unaff_EBP;
  byte *pbVar15;
  byte *pbVar16;
  code *pcVar17;
  float10 fVar18;
  float10 fVar19;
  float10 fVar20;
  uint uStack_8;
  
  uVar12 = CONCAT31((int3)((uint)param_3 >> 8),param_1) & 0xffffffdf;
  uVar8 = 1;
  iVar13 = *(int *)(unaff_EBP + -0xc);
  if (*(int *)(unaff_EBP + 0xc) < iVar13) goto LAB_0040e5fb;
  *(int *)(unaff_EBP + -0xc) = *(int *)(unaff_EBP + -0xc) + 1;
  puVar1 = (undefined4 *)(*(int *)(unaff_EBP + 0x10) + iVar13 * 8);
  puVar9 = (ulonglong *)*puVar1;
  cVar10 = (char)uVar12;
                    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
                    /* WARNING: Could not find normalized switch variable to match jumptable */
  switch(*(undefined1 *)(puVar1 + 1)) {
  case 0:
    pbVar16 = (byte *)(unaff_EBP + -0x59);
    uVar14 = *(uint *)(unaff_EBP + -0x24);
    if (0x10 < uVar14) {
      uVar14 = 0;
    }
    uVar12 = CONCAT31((int3)(uVar12 >> 8),cVar10 + -0x44);
    if ((((char)(cVar10 + -0x44) == '\0') || (uVar12 = 0x10, cVar10 == 'X')) ||
       (uVar12 = 10, cVar10 == 'U')) {
      pbVar15 = pbVar16;
      if ((char)uVar12 == '\0') {
        if ((int)puVar9 < 0) {
          FUN_0040d072(-(int)puVar9);
          *(undefined1 *)(unaff_EBP + -0x5a) = 0x2d;
          return (ulonglong *)0x2d;
        }
        uVar12 = 10;
      }
      do {
        puVar7 = (ulonglong *)((uint)puVar9 / uVar12);
        pbVar15 = pbVar15 + -1;
        cVar10 = (char)((uint)puVar9 % uVar12);
        bVar6 = cVar10 + 0x30;
        if (0x39 < bVar6) {
          bVar6 = cVar10 + 0x37;
        }
        *pbVar15 = bVar6;
        puVar9 = puVar7;
      } while (puVar7 != (ulonglong *)0x0);
      iVar13 = uVar14 - ((int)pbVar16 - (int)pbVar15);
      puVar9 = (ulonglong *)0x0;
      if ((uint)((int)pbVar16 - (int)pbVar15) <= uVar14 && iVar13 != 0) {
        puVar9 = (ulonglong *)0x30;
        iVar3 = -iVar13;
        while (iVar13 = iVar13 + -1, iVar13 != 0) {
          (pbVar15 + iVar3)[iVar13] = 0x30;
        }
        pbVar15[iVar3] = 0x30;
      }
      return puVar9;
    }
    break;
  case 2:
    if (cVar10 == 'S') {
      return puVar9;
    }
    break;
  case 3:
    uVar4 = 0;
    goto LAB_0040e748;
  case 4:
    if (cVar10 != 'S') break;
    uVar5 = *puVar9;
    puVar9 = (ulonglong *)(uint)(byte)uVar5;
    uVar12 = (uint)(byte)uVar5;
    goto LAB_0040e6fd;
  case 5:
    if (cVar10 == 'P') {
      puVar9 = (ulonglong *)FUN_0040d05c(puVar9,8,0x10);
      return puVar9;
    }
    break;
  case 6:
    if (cVar10 == 'S') {
      iVar13 = *(int *)(unaff_EBP + -0x24);
      if (iVar13 != 0) {
        do {
          if (iVar13 == 0) {
            return (ulonglong *)0x0;
          }
          iVar13 = iVar13 + -1;
          uVar5 = *puVar9;
          puVar9 = (ulonglong *)((int)puVar9 + 1);
        } while ((byte)uVar5 != 0);
      }
      return (ulonglong *)0x0;
    }
    break;
  case 10:
    pcVar17 = FUN_00405504;
    goto LAB_0040e6cc;
  case 0xb:
    if (cVar10 != 'S') break;
    puVar7 = puVar9;
    goto LAB_0040e6f6;
  case 0xc:
    uVar4 = 1;
LAB_0040e748:
    if ((cVar10 == 'G') || (cVar10 == 'E')) {
      uStack_8 = *(uint *)(unaff_EBP + -0x24);
      uVar12 = 3;
      if (0x12 < uStack_8) {
        uStack_8 = 0xf;
      }
    }
    else {
      if (((cVar10 != 'F') && (cVar10 != 'N')) && (cVar10 != 'M')) break;
      uStack_8 = 0x12;
      uVar12 = *(uint *)(unaff_EBP + -0x24);
      if ((0x12 < uVar12) && (uVar12 = 2, cVar10 == 'M')) {
        uVar12 = (uint)*(byte *)(*(int *)(unaff_EBP + 8) + 4);
      }
    }
    puVar9 = (ulonglong *)
             FUN_0040e0cc(unaff_EBP + -0x69,puVar9,uVar4,*(undefined4 *)(unaff_EBP + 8),uVar12);
    return puVar9;
  case 0xd:
    if (cVar10 != 'S') break;
    if ((ushort)*puVar9 < 2) {
      return puVar9;
    }
    puVar9 = (ulonglong *)FUN_0040e09c(unaff_EBP + -0x10,puVar9);
    puVar7 = *(ulonglong **)(unaff_EBP + -0x10);
    goto LAB_0040e6f6;
  case 0xf:
    pcVar17 = FUN_00405564;
LAB_0040e6cc:
    if (cVar10 != 'S') break;
    uStack_8 = 0x40e6e3;
    (*(pcVar17 + *(int *)(unaff_EBP + -4)))(unaff_EBP + -0x14,puVar9);
    puVar9 = *(ulonglong **)(unaff_EBP + -0x14);
    puVar7 = puVar9;
LAB_0040e6f6:
    if (puVar7 == (ulonglong *)0x0) {
      return puVar9;
    }
    uVar12 = *(uint *)((int)puVar7 + -4);
LAB_0040e6fd:
    if (*(uint *)(unaff_EBP + -0x24) < uVar12) {
      return puVar9;
    }
    return puVar9;
  case 0x10:
    goto switchD_0040e5ae_caseD_10;
  }
  do {
    uVar8 = 0;
LAB_0040e5fb:
    uVar8 = FUN_0040e7bf(uVar8);
    puVar9 = (ulonglong *)
             FUN_0040e044(uVar8,*(int *)(unaff_EBP + -0x18),
                          *(int *)(unaff_EBP + -0x28) - *(int *)(unaff_EBP + -0x18));
    uVar12 = extraout_ECX;
switchD_0040e5ae_caseD_10:
    uVar14 = *(uint *)(unaff_EBP + -0x24);
    if (0x20 < uVar14) {
      uVar14 = 0;
    }
    cVar10 = (char)uVar12;
    sVar11 = (short)CONCAT31((int3)(uVar12 >> 8),cVar10 + -0x44);
  } while ((((char)(cVar10 + -0x44) != '\0') && (sVar11 = 0x10, cVar10 != 'X')) &&
          (sVar11 = 10, cVar10 != 'U'));
  if (((char)sVar11 == '\0') && (sVar11 = 10, (*puVar9 & 0x8000000000000000) != 0)) {
    uStack_8 = -(int)*puVar9;
    puVar9 = (ulonglong *)FUN_0040d0fc(&uStack_8);
    *(undefined1 *)(unaff_EBP + -0x4a) = 0x2d;
    return puVar9;
  }
  fVar2 = (float10)1;
  if ((*puVar9 & 0x8000000000000000) == 0) {
    fVar20 = (float10)(longlong)*puVar9;
  }
  else {
    fVar20 = (float10)0x7fffffffffffffff + fVar2 + (float10)(*puVar9 & 0x7fffffffffffffff);
  }
  fVar18 = (float10)sVar11;
  pbVar16 = (byte *)(unaff_EBP + -0x49);
  do {
    pbVar16 = pbVar16 + -1;
    fVar19 = fVar20 - (float10)(unkint10)(fVar20 / fVar18) * fVar18;
    fVar20 = fVar20 / fVar18;
    uStack_8._0_1_ = (char)(short)ROUND(fVar19);
    bVar6 = (char)uStack_8 + 0x30;
    if (0x39 < bVar6) {
      bVar6 = (char)uStack_8 + 0x37;
    }
    *pbVar16 = bVar6;
    puVar9 = (ulonglong *)0x0;
  } while (fVar2 <= fVar20);
  ffree(fVar2);
  ffree(fVar20);
  ffree(fVar18);
  ffree(fVar20);
  uVar12 = (unaff_EBP + -0x49) - (int)pbVar16;
  iVar13 = uVar14 - uVar12;
  if (uVar12 <= uVar14 && iVar13 != 0) {
    iVar3 = -iVar13;
    puVar9 = (ulonglong *)0x30;
    while (iVar13 = iVar13 + -1, iVar13 != 0) {
      (pbVar16 + iVar3)[iVar13] = 0x30;
    }
    pbVar16[iVar3] = 0x30;
  }
  return puVar9;
}

