// rea decompile_all
// name: FUN_0069be68
// address: 0x69be68
// body: available
// range: 0x69be68-0x69c21f inclusive
// range: 0x69c22a-0x69c253 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69be84 (push 0x69c254 followed by fs-segment stack chaining); handler 0x69c254 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69be92 (push 0x69c220 followed by fs-segment stack chaining); handler 0x69c220 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0069be68(int param_1)

{
  bool bVar1;
  undefined1 *puVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  char cVar9;
  uint uVar10;
  int extraout_EDX;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar14;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 fVar15;
  float10 in_ST7;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_28 = &LAB_0069c254;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  puStack_34 = &LAB_0069c220;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  *(undefined4 *)(param_1 + 0x84) = 0;
  bVar1 = false;
  local_c = param_1;
  local_8 = FUN_00406858(*(undefined4 *)(param_1 + 0x68));
  if (local_8 == 0) {
    *in_FS_OFFSET = uStack_38;
    goto LAB_0069c238;
  }
  FUN_00406a34(&local_10,PTR_DAT_0069bd94,1,local_8);
  if (-1 < local_8 + -1) {
    iVar11 = 0;
    iVar13 = local_8;
    do {
      *(int *)(local_10 + iVar11 * 4) = iVar11;
      iVar11 = iVar11 + 1;
      iVar13 = iVar13 + -1;
    } while (iVar13 != 0);
  }
  FUN_0069bdb8();
  iVar13 = 0;
  FUN_006dd1dc(PTR_DAT_006cc7a8);
  if (in_ST0 <= (float10)*(double *)
                          (*(int *)(local_c + 0x68) + 0x20 +
                          *(int *)(local_10 + -4 + local_8 * 4) * 0x48)) {
    fVar15 = in_ST7;
    if (-1 < local_8 + -1) {
      iVar12 = 0;
      iVar11 = local_8;
      fVar14 = in_ST1;
      fVar3 = in_ST2;
      fVar4 = in_ST3;
      fVar5 = in_ST4;
      fVar6 = in_ST5;
      fVar7 = in_ST6;
      fVar8 = in_ST7;
      do {
        in_ST7 = fVar15;
        in_ST6 = fVar8;
        in_ST5 = fVar7;
        in_ST4 = fVar6;
        in_ST3 = fVar5;
        in_ST2 = fVar4;
        in_ST1 = fVar3;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        fVar15 = in_ST7;
        if (((float10)*(double *)
                       (*(int *)(local_c + 0x68) + 0x20 + *(int *)(local_10 + iVar12 * 4) * 0x48) <
             fVar14) &&
           ((((*(char *)(*(int *)(local_c + 0x68) + 0x10 + *(int *)(local_10 + iVar12 * 4) * 0x48)
               == '\0' ||
              (cVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                 (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoFeed_0069c268),
              cVar9 != '\0')) &&
             (*(char *)(*(int *)(local_c + 0x68) + 9 + *(int *)(local_10 + iVar12 * 4) * 0x48) !=
              '\x05')) &&
            (((byte)(*(char *)(*(int *)(local_c + 0x68) + 9 + *(int *)(local_10 + iVar12 * 4) * 0x48
                              ) - 3U) < 2 ||
             (*(char *)(*(int *)(local_c + 0x68) + 8 + *(int *)(local_10 + iVar12 * 4) * 0x48) ==
              '\x04')))))) {
          bVar1 = true;
          iVar13 = iVar12;
          break;
        }
        iVar12 = iVar12 + 1;
        iVar11 = iVar11 + -1;
        fVar14 = in_ST1;
        fVar3 = in_ST2;
        fVar4 = in_ST3;
        fVar5 = in_ST4;
        fVar6 = in_ST5;
        fVar7 = in_ST6;
        fVar8 = in_ST7;
      } while (iVar11 != 0);
    }
    if (!bVar1) {
      if (-1 < local_8 + -1) {
        iVar12 = 0;
        iVar11 = local_8;
        fVar14 = in_ST1;
        fVar3 = in_ST2;
        fVar4 = in_ST3;
        fVar5 = in_ST4;
        fVar6 = in_ST5;
        fVar7 = in_ST6;
        fVar8 = in_ST7;
        do {
          in_ST7 = fVar15;
          in_ST6 = fVar8;
          in_ST5 = fVar7;
          in_ST4 = fVar6;
          in_ST3 = fVar5;
          in_ST2 = fVar4;
          in_ST1 = fVar3;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          fVar15 = in_ST7;
          if ((((fVar14 < (float10)*(double *)
                                    (*(int *)(local_c + 0x68) + 0x20 +
                                    *(int *)(local_10 + iVar12 * 4) * 0x48)) &&
               ((*(char *)(*(int *)(local_c + 0x68) + 0x10 + *(int *)(local_10 + iVar12 * 4) * 0x48)
                 == '\0' ||
                (cVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                   (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoFeed_0069c268),
                cVar9 != '\0')))) &&
              (*(char *)(*(int *)(local_c + 0x68) + 9 + *(int *)(local_10 + iVar12 * 4) * 0x48) !=
               '\x05')) &&
             (((byte)(*(char *)(*(int *)(local_c + 0x68) + 9 +
                               *(int *)(local_10 + iVar12 * 4) * 0x48) - 1U) < 4 ||
              (*(char *)(*(int *)(local_c + 0x68) + 8 + *(int *)(local_10 + iVar12 * 4) * 0x48) ==
               '\x04')))) {
            iVar13 = iVar12;
            break;
          }
          iVar12 = iVar12 + 1;
          iVar11 = iVar11 + -1;
          fVar14 = in_ST1;
          fVar3 = in_ST2;
          fVar4 = in_ST3;
          fVar5 = in_ST4;
          fVar6 = in_ST5;
          fVar7 = in_ST6;
          fVar8 = in_ST7;
        } while (iVar11 != 0);
      }
      iVar11 = 1;
      while ((iVar11 + iVar13 < local_8 &&
             (FUN_006dd1dc(PTR_DAT_006cc7a8),
             in_ST1 < (float10)*(double *)
                                (*(int *)(local_c + 0x68) + 0x20 +
                                *(int *)(local_10 + (iVar11 + iVar13) * 4) * 0x48)))) {
        fVar14 = fVar15;
        uVar10 = FUN_004ad568();
        if (extraout_EDX == 0) {
          if (0xe < uVar10) break;
        }
        else if (-1 < extraout_EDX) break;
        iVar11 = iVar11 + 1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        in_ST7 = fVar15;
        fVar15 = fVar14;
      }
      iVar13 = iVar11 + iVar13 + -1;
    }
  }
  else if (-1 < local_8 + -1) {
    iVar12 = 0;
    iVar11 = local_8;
    do {
      if (((*(char *)(*(int *)(local_c + 0x68) + 0x10 + *(int *)(local_10 + iVar12 * 4) * 0x48) ==
            '\0') ||
          (cVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                             (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoFeed_0069c268),
          cVar9 != '\0')) &&
         (((*(char *)(*(int *)(local_c + 0x68) + 9 + *(int *)(local_10 + iVar12 * 4) * 0x48) !=
            '\x05' &&
           ((byte)(*(char *)(*(int *)(local_c + 0x68) + 9 + *(int *)(local_10 + iVar12 * 4) * 0x48)
                  - 3U) < 2)) ||
          (*(char *)(*(int *)(local_c + 0x68) + 8 + *(int *)(local_10 + iVar12 * 4) * 0x48) ==
           '\x04')))) {
        iVar13 = iVar12;
        break;
      }
      iVar12 = iVar12 + 1;
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
  }
  iVar13 = *(int *)(local_c + 0x68) + *(int *)(local_10 + iVar13 * 4) * 0x48;
  *(int *)(local_c + 0x84) = iVar13;
  if ((double)_DAT_0069c27c < *(double *)(iVar13 + 0x18)) {
    if ((*(char *)(*(int *)(local_c + 0x84) + 0x10) != '\0') ||
       (*(char *)(*(int *)(local_c + 0x84) + 8) == '\x05')) {
      FUN_006dd1dc(PTR_DAT_006cc7a8);
      iVar13 = FUN_004ad4e8();
      if (0x1e < iVar13) {
        *(undefined1 *)(local_c + 0xce) = 1;
        goto LAB_0069c216;
      }
    }
    *(undefined1 *)(local_c + 0xce) = 0;
  }
LAB_0069c216:
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x69c238;
  FUN_00406b60(&local_10,PTR_DAT_0069bd94,puVar2);
LAB_0069c238:
  puVar2 = puStack_24;
  *in_FS_OFFSET = local_2c;
  puStack_24 = &LAB_0069c25b;
  puStack_28 = (undefined1 *)0x69c253;
  FUN_00406b60(&local_10,PTR_DAT_0069bd94,puVar2);
  return;
}

