// rea decompile_all
// name: FUN_0071f188
// address: 0x71f188
// body: available
// range: 0x71f188-0x71fa82 inclusive
// range: 0x71fa8d-0x71faa8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71f1a3 (push 0x71faa9 followed by fs-segment stack chaining); handler 0x71faa9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71f1dd (push 0x71fa83 followed by fs-segment stack chaining); handler 0x71fa83 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071f188(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  bool bVar13;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int local_2c;
  int local_28;
  int local_18;
  int local_14;
  undefined4 *local_10;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_40 = &LAB_0071faa9;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x71f1b7;
  FUN_00406b60(param_1 + 0x288,PTR_DAT_006eb980);
  puStack_48 = (undefined1 *)0x71f1c8;
  FUN_00406b60(param_1 + 0x28c,PTR_DAT_006c12a4);
  local_10 = (undefined4 *)0x0;
  puStack_4c = &LAB_0071fa83;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  bVar13 = *(int *)(param_1 + 0x44) < 0;
  if (*(int *)(param_1 + 0x44) == 0) {
    bVar13 = *(uint *)(param_1 + 0x40) < 1000;
  }
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 0x16b) == '\0') {
    puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
    iVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_Work_0071fabc);
    if (iVar4 == 0) {
      iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x664));
      iVar4 = iVar4 + -1;
      if (-1 < iVar4) {
        do {
          cVar3 = FUN_00716f94(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar4 * 0x38),1);
          if (((cVar3 != '\0') &&
              (cVar3 = FUN_00716a58(param_1,*(undefined4 *)
                                             (*(int *)(param_1 + 0x664) + iVar4 * 0x38)),
              cVar3 != '\0')) &&
             (local_28 = FUN_00406858(*(undefined4 *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38))
             , -1 < local_28 + -1)) {
            local_14 = 0;
            do {
              if ((*(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38) + 8 +
                           local_14 * 0xc) != 0x51) ||
                 (puVar11 = (undefined4 *)
                            FUN_0070c0e4(param_1,*(undefined4 *)
                                                  (*(int *)(*(int *)(param_1 + 0x664) + 4 +
                                                           iVar4 * 0x38) + local_14 * 0xc)),
                 *(int *)(param_1 + 0x19c) < (int)puVar11[7])) goto LAB_0071f56d;
              iVar10 = FUN_0071057c(param_1,*puVar11);
              if (iVar10 == 0) {
                iVar10 = (int)puVar11[1] >> 0x1f;
                if (*(int *)(param_1 + 0x44) == iVar10) {
                  if ((uint)puVar11[1] <= *(uint *)(param_1 + 0x40)) goto LAB_0071f32e;
                }
                else if (iVar10 <= *(int *)(param_1 + 0x44)) goto LAB_0071f32e;
              }
              else {
LAB_0071f32e:
                iVar10 = FUN_0072bbbc(param_1,*(undefined4 *)
                                               (*(int *)(*(int *)(param_1 + 0x664) + 4 +
                                                        iVar4 * 0x38) + local_14 * 0xc));
                if (((iVar10 < *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38) + 4 +
                                       local_14 * 0xc)) &&
                    (iVar10 = FUN_0070c0e4(param_1,*(undefined4 *)
                                                    (*(int *)(*(int *)(param_1 + 0x664) + 4 +
                                                             iVar4 * 0x38) + local_14 * 0xc)),
                    iVar10 != 0)) &&
                   (local_2c = FUN_00406858(*(undefined4 *)(iVar10 + 0x30)), -1 < local_2c + -1)) {
                  local_18 = 0;
                  do {
                    iVar12 = FUN_007087d8(param_1,*(undefined4 *)
                                                   (*(int *)(iVar10 + 0x30) + local_18 * 0xc));
                    if (((iVar12 == 0) ||
                        (*(int *)(iVar12 + 8) <
                         *(int *)(*(int *)(iVar10 + 0x30) + 4 + local_18 * 0xc))) &&
                       ((puVar11 = (undefined4 *)
                                   FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                                *(undefined4 *)
                                                 (*(int *)(iVar10 + 0x30) + local_18 * 0xc)),
                        !bVar13 || (*(char *)(puVar11 + 0x55) == '\0')))) {
                      iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0x288));
                      FUN_00406a34(param_1 + 0x288,PTR_DAT_006eb980,1,iVar5 + 1);
                      *(undefined4 *)(*(int *)(param_1 + 0x288) + iVar5 * 4) =
                           *(undefined4 *)(*(int *)(iVar10 + 0x30) + local_18 * 0xc);
                      cVar3 = FUN_006fe88c(param_1,*puVar11,0xffffffff);
                      if ((cVar3 != '\0') ||
                         (((*(char *)((int)puVar11 + 0x7d) != '\0' &&
                           ((int)puVar11[5] <= *(int *)(DAT_0078dc08 + 100))) &&
                          (((*(char *)((int)puVar11 + 0x7e) == '\0' || (*PTR_DAT_00787470 != '\0'))
                           && ((*(char *)((int)puVar11 + 0x7f) == '\0' ||
                               (cVar3 = FUN_00724158(param_1), cVar3 != '\0')))))))) {
                        iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0x28c));
                        FUN_00406a34(param_1 + 0x28c,PTR_DAT_006c12a4,1,iVar5 + 1);
                        *(undefined4 **)(*(int *)(param_1 + 0x28c) + iVar5 * 0xc) = puVar11;
                        *(undefined4 *)(*(int *)(param_1 + 0x28c) + 8 + iVar5 * 0xc) =
                             *(undefined4 *)(*(int *)(iVar10 + 0x30) + 4 + local_18 * 0xc);
                        if (iVar12 != 0) {
                          piVar1 = (int *)(*(int *)(param_1 + 0x28c) + 8 + iVar5 * 0xc);
                          *piVar1 = *piVar1 - *(int *)(iVar12 + 8);
                        }
                        iVar12 = FUN_00717230(param_1,*puVar11,0);
                        piVar1 = (int *)(*(int *)(param_1 + 0x28c) + 8 + iVar5 * 0xc);
                        *piVar1 = *piVar1 - (iVar12 * puVar11[0x16] * puVar11[0x17] * 3) / 5;
                      }
                    }
                    local_18 = local_18 + 1;
                    local_2c = local_2c + -1;
                  } while (local_2c != 0);
                }
              }
LAB_0071f56d:
              local_14 = local_14 + 1;
              local_28 = local_28 + -1;
            } while (local_28 != 0);
          }
          iVar4 = iVar4 + -1;
        } while (iVar4 != -1);
      }
      FUN_00406a34(&local_8,PTR_DAT_0071f0b4,1,*(undefined4 *)(*(int *)PTR_DAT_007876d8 + 8));
      iVar4 = *(int *)(*(int *)PTR_DAT_007876d8 + 8) + -1;
      if (-1 < iVar4) {
        do {
          uVar9 = FUN_00428d5c(*(undefined4 *)PTR_DAT_007876d8,iVar4);
          *(undefined4 *)(local_8 + iVar4 * 4) = uVar9;
          iVar4 = iVar4 + -1;
        } while (iVar4 != -1);
      }
      FUN_0071f0dc();
      local_28 = FUN_00406858(local_8);
      if (-1 < local_28 + -1) {
        local_14 = 0;
        do {
          puVar11 = *(undefined4 **)(local_8 + local_14 * 4);
          if (*(int *)(param_1 + 0x19c) < (int)puVar11[7]) goto LAB_0071f861;
          iVar4 = FUN_0071057c(param_1,*puVar11);
          if (iVar4 == 0) {
            iVar4 = (int)puVar11[1] >> 0x1f;
            if (iVar4 == *(int *)(param_1 + 0x44)) {
              if ((uint)puVar11[1] <= *(uint *)(param_1 + 0x40)) goto LAB_0071f63b;
            }
            else if (iVar4 <= *(int *)(param_1 + 0x44)) goto LAB_0071f63b;
          }
          else {
LAB_0071f63b:
            uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_WorkEdt_0071fae0
                              );
            iVar4 = extraout_EDX;
            uVar7 = FUN_0072bbbc(param_1,*puVar11);
            if ((int)uVar7 >> 0x1f == iVar4) {
              if (uVar7 < uVar6) {
LAB_0071f679:
                cVar3 = FUN_00716f94(param_1,puVar11[6],1);
                if ((cVar3 != '\0') &&
                   (local_2c = FUN_00406858(puVar11[0xc]), local_10 = puVar11, -1 < local_2c + -1))
                {
                  iVar4 = 0;
                  do {
                    iVar10 = FUN_007087d8(param_1,*(undefined4 *)(puVar11[0xc] + iVar4 * 0xc));
                    if (((iVar10 == 0) ||
                        (*(int *)(iVar10 + 8) < *(int *)(puVar11[0xc] + 4 + iVar4 * 0xc))) &&
                       ((puVar8 = (undefined4 *)
                                  FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                               *(undefined4 *)(puVar11[0xc] + iVar4 * 0xc)), !bVar13
                        || (*(char *)(puVar8 + 0x55) == '\0')))) {
                      iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 0x288));
                      FUN_00406a34(param_1 + 0x288,PTR_DAT_006eb980,1,iVar12 + 1);
                      *(undefined4 *)(*(int *)(param_1 + 0x288) + iVar12 * 4) =
                           *(undefined4 *)(puVar11[0xc] + iVar4 * 0xc);
                      cVar3 = FUN_006fe88c(param_1,*puVar8,0xffffffff);
                      if ((cVar3 != '\0') ||
                         ((((*(char *)((int)puVar8 + 0x7d) != '\0' &&
                            ((int)puVar8[5] <= *(int *)(DAT_0078dc08 + 100))) &&
                           ((*(char *)((int)puVar8 + 0x7e) == '\0' || (*PTR_DAT_00787470 != '\0'))))
                          && ((*(char *)((int)puVar8 + 0x7f) == '\0' ||
                              (cVar3 = FUN_00724158(param_1), cVar3 != '\0')))))) {
                        iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 0x28c));
                        FUN_00406a34(param_1 + 0x28c,PTR_DAT_006c12a4,1,iVar12 + 1);
                        *(undefined4 **)(*(int *)(param_1 + 0x28c) + iVar12 * 0xc) = puVar8;
                        *(undefined4 *)(*(int *)(param_1 + 0x28c) + 8 + iVar12 * 0xc) =
                             *(undefined4 *)(puVar11[0xc] + 4 + iVar4 * 0xc);
                        if (iVar10 != 0) {
                          piVar1 = (int *)(*(int *)(param_1 + 0x28c) + 8 + iVar12 * 0xc);
                          *piVar1 = *piVar1 - *(int *)(iVar10 + 8);
                        }
                        iVar10 = FUN_00717230(param_1,*puVar8,0);
                        piVar1 = (int *)(*(int *)(param_1 + 0x28c) + 8 + iVar12 * 0xc);
                        *piVar1 = *piVar1 - (iVar10 * puVar8[0x16] * puVar8[0x17] * 3) / 5;
                      }
                    }
                    iVar4 = iVar4 + 1;
                    local_2c = local_2c + -1;
                  } while (local_2c != 0);
                }
              }
            }
            else if ((int)uVar7 >> 0x1f < iVar4) goto LAB_0071f679;
          }
LAB_0071f861:
          local_14 = local_14 + 1;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
    }
    else if (iVar4 == 1) {
      uVar9 = FUN_00711a5c(param_1);
      local_10 = (undefined4 *)FUN_0070c0e4(param_1,uVar9);
    }
    else if (iVar4 == 2) {
      uVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0071fb0c);
      local_10 = (undefined4 *)FUN_0070c0e4(param_1,uVar9);
    }
  }
  if ((local_10 != (undefined4 *)0x0) &&
     (local_28 = FUN_00406858(local_10[0xc]), -1 < local_28 + -1)) {
    iVar4 = 0;
    do {
      iVar10 = FUN_007087d8(param_1,*(undefined4 *)(local_10[0xc] + iVar4 * 0xc));
      if (((iVar10 == 0) || (*(int *)(iVar10 + 8) < *(int *)(local_10[0xc] + 4 + iVar4 * 0xc))) &&
         ((puVar11 = (undefined4 *)
                     FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                  *(undefined4 *)(local_10[0xc] + iVar4 * 0xc)), !bVar13 ||
          (*(char *)(puVar11 + 0x55) == '\0')))) {
        iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 0x288));
        FUN_00406a34(param_1 + 0x288,PTR_DAT_006eb980,1,iVar12 + 1);
        *(undefined4 *)(*(int *)(param_1 + 0x288) + iVar12 * 4) =
             *(undefined4 *)(local_10[0xc] + iVar4 * 0xc);
        cVar3 = FUN_006fe88c(param_1,*puVar11,0xffffffff);
        if ((cVar3 != '\0') ||
           ((((*(char *)((int)puVar11 + 0x7d) != '\0' &&
              ((int)puVar11[5] <= *(int *)(DAT_0078dc08 + 100))) &&
             ((*(char *)((int)puVar11 + 0x7e) == '\0' || (*PTR_DAT_00787470 != '\0')))) &&
            ((*(char *)((int)puVar11 + 0x7f) == '\0' ||
             (cVar3 = FUN_00724158(param_1), cVar3 != '\0')))))) {
          iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 0x28c));
          FUN_00406a34(param_1 + 0x28c,PTR_DAT_006c12a4,1,iVar12 + 1);
          *(undefined4 **)(*(int *)(param_1 + 0x28c) + iVar12 * 0xc) = puVar11;
          *(undefined4 *)(*(int *)(param_1 + 0x28c) + 8 + iVar12 * 0xc) =
               *(undefined4 *)(local_10[0xc] + 4 + iVar4 * 0xc);
          if (iVar10 != 0) {
            piVar1 = (int *)(*(int *)(param_1 + 0x28c) + 8 + iVar12 * 0xc);
            *piVar1 = *piVar1 - *(int *)(iVar10 + 8);
          }
          iVar10 = FUN_00717230(param_1,*puVar11,0);
          piVar1 = (int *)(*(int *)(param_1 + 0x28c) + 8 + iVar12 * 0xc);
          *piVar1 = *piVar1 - (iVar10 * puVar11[0x16] * puVar11[0x17] * 3) / 5;
        }
      }
      iVar4 = iVar4 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  puVar2 = puStack_3c;
  *in_FS_OFFSET = uStack_50;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0071fab0;
  puStack_40 = (undefined1 *)0x71faa8;
  FUN_00406b60(&local_8,PTR_DAT_0071f0b4,puVar2);
  return;
}

