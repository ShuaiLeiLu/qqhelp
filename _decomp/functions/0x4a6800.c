// rea decompile_all
// name: FUN_004a6800
// address: 0x4a6800
// body: available
// range: 0x4a6800-0x4a6b40 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a6800(char *param_1,char *param_2,char *param_3)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char cVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  
  iVar2 = **(int **)(param_1 + 4);
  iVar11 = **(int **)(param_2 + 4);
  if (iVar2 < iVar11) {
    FUN_004a6800(param_2,param_1,param_3);
    return;
  }
  if (*param_1 != *param_2) {
    cVar5 = FUN_004a6730(param_2,param_1);
    if (cVar5 == '\0') {
      FUN_004a6800(param_2,param_1,param_3);
      return;
    }
    FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,iVar2 + 1);
    uVar16 = 0;
    if (0 < iVar11) {
      iVar10 = 1;
      iVar14 = iVar11;
      do {
        uVar8 = *(uint *)(*(int *)(param_1 + 4) + iVar10 * 8);
        uVar7 = uVar8 + 0x80000000;
        uVar6 = *(uint *)(*(int *)(param_2 + 4) + iVar10 * 8);
        uVar15 = uVar7 - uVar6;
        uVar9 = uVar16 + uVar15;
        iVar12 = ((int)uVar16 >> 0x1f) +
                 (((*(int *)(*(int *)(param_1 + 4) + 4 + iVar10 * 8) + (uint)(0x7fffffff < uVar8)) -
                  *(int *)(*(int *)(param_2 + 4) + 4 + iVar10 * 8)) - (uint)(uVar7 < uVar6)) +
                 (uint)CARRY4(uVar16,uVar15);
        iVar13 = *(int *)(param_3 + 4);
        *(uint *)(iVar13 + iVar10 * 8) = uVar9 & 0x7fffffff;
        *(undefined4 *)(iVar13 + 4 + iVar10 * 8) = 0;
        if (iVar12 == 0) {
          if (0x7fffffff < uVar9) goto LAB_004a6a6c;
LAB_004a6a70:
          uVar16 = 0xffffffff;
        }
        else {
          if (iVar12 < 1) goto LAB_004a6a70;
LAB_004a6a6c:
          uVar16 = 0;
        }
        iVar10 = iVar10 + 1;
        iVar14 = iVar14 + -1;
      } while (iVar14 != 0);
    }
    iVar11 = iVar11 + 1;
    if (iVar11 <= iVar2) {
      iVar14 = (iVar2 - iVar11) + 1;
      do {
        uVar15 = *(uint *)(*(int *)(param_1 + 4) + iVar11 * 8);
        uVar8 = uVar15 + 0x80000000;
        uVar6 = uVar16 + uVar8;
        iVar13 = ((int)uVar16 >> 0x1f) +
                 *(int *)(*(int *)(param_1 + 4) + 4 + iVar11 * 8) + (uint)(0x7fffffff < uVar15) +
                 (uint)CARRY4(uVar16,uVar8);
        iVar10 = *(int *)(param_3 + 4);
        *(uint *)(iVar10 + iVar11 * 8) = uVar6 & 0x7fffffff;
        *(undefined4 *)(iVar10 + 4 + iVar11 * 8) = 0;
        if (iVar13 == 0) {
          if (0x7fffffff < uVar6) goto LAB_004a6ae0;
LAB_004a6ae4:
          uVar16 = 0xffffffff;
        }
        else {
          if (iVar13 < 1) goto LAB_004a6ae4;
LAB_004a6ae0:
          uVar16 = 0;
        }
        iVar11 = iVar11 + 1;
        iVar14 = iVar14 + -1;
      } while (iVar14 != 0);
    }
    for (iVar11 = iVar2;
        ((*(int *)(*(int *)(param_3 + 4) + 4 + iVar11 * 8) == 0 &&
         (*(int *)(*(int *)(param_3 + 4) + iVar11 * 8) == 0)) && (1 < iVar11)); iVar11 = iVar11 + -1
        ) {
    }
    if (iVar11 < iVar2) {
      FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,iVar11 + 1);
    }
    piVar4 = *(int **)(param_3 + 4);
    *piVar4 = iVar11;
    piVar4[1] = iVar11 >> 0x1f;
    *param_3 = *param_1;
    return;
  }
  *param_3 = *param_1;
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,iVar2 + 2);
  uVar16 = 0;
  if (0 < iVar11) {
    iVar10 = 1;
    iVar14 = iVar11;
    do {
      iVar13 = *(int *)(*(int *)(param_1 + 4) + 4 + iVar10 * 8);
      uVar15 = *(uint *)(*(int *)(param_1 + 4) + iVar10 * 8);
      iVar12 = *(int *)(*(int *)(param_2 + 4) + 4 + iVar10 * 8);
      uVar8 = *(uint *)(*(int *)(param_2 + 4) + iVar10 * 8);
      uVar6 = uVar8 + uVar15;
      uVar7 = uVar16 + uVar6;
      iVar3 = *(int *)(param_3 + 4);
      *(uint *)(iVar3 + iVar10 * 8) = uVar7 & 0x7fffffff;
      *(undefined4 *)(iVar3 + 4 + iVar10 * 8) = 0;
      uVar16 = uVar7 >> 0x1f |
               (((int)uVar16 >> 0x1f) + iVar12 + iVar13 + (uint)CARRY4(uVar8,uVar15) +
               (uint)CARRY4(uVar16,uVar6)) * 2;
      iVar10 = iVar10 + 1;
      iVar14 = iVar14 + -1;
    } while (iVar14 != 0);
  }
  iVar11 = iVar11 + 1;
  if (iVar11 <= iVar2) {
    iVar14 = (iVar2 - iVar11) + 1;
    do {
      puVar1 = (uint *)(*(int *)(param_1 + 4) + iVar11 * 8);
      uVar15 = *puVar1;
      uVar8 = uVar16 + *puVar1;
      iVar10 = *(int *)(*(int *)(param_1 + 4) + 4 + iVar11 * 8);
      iVar13 = *(int *)(param_3 + 4);
      *(uint *)(iVar13 + iVar11 * 8) = uVar8 & 0x7fffffff;
      *(undefined4 *)(iVar13 + 4 + iVar11 * 8) = 0;
      uVar16 = uVar8 >> 0x1f | (((int)uVar16 >> 0x1f) + iVar10 + (uint)CARRY4(uVar16,uVar15)) * 2;
      iVar11 = iVar11 + 1;
      iVar14 = iVar14 + -1;
    } while (iVar14 != 0);
  }
  uVar15 = iVar2 + 1;
  puVar1 = *(uint **)(param_3 + 4);
  *puVar1 = uVar15;
  puVar1[1] = (int)uVar15 >> 0x1f;
  iVar2 = *(int *)(param_3 + 4);
  *(uint *)(iVar2 + uVar15 * 8) = uVar16;
  *(int *)(iVar2 + 4 + uVar15 * 8) = (int)uVar16 >> 0x1f;
  for (; ((*(int *)(*(int *)(param_3 + 4) + 4 + uVar15 * 8) == 0 &&
          (*(int *)(*(int *)(param_3 + 4) + uVar15 * 8) == 0)) && (1 < (int)uVar15));
      uVar15 = uVar15 - 1) {
  }
  uVar8 = (int)uVar15 >> 0x1f;
  uVar16 = (*(uint **)(param_3 + 4))[1];
  if (uVar8 == uVar16) {
    if (**(uint **)(param_3 + 4) <= uVar15) goto LAB_004a699e;
  }
  else if ((int)uVar16 <= (int)uVar8) goto LAB_004a699e;
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,uVar15 + 1);
LAB_004a699e:
  puVar1 = *(uint **)(param_3 + 4);
  *puVar1 = uVar15;
  puVar1[1] = uVar8;
  return;
}

