// rea decompile_all
// name: FUN_006aca88
// address: 0x6aca88
// body: available
// range: 0x6aca88-0x6ad5a9 inclusive
// range: 0x6ad5b4-0x6ad60c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6acab9 (push 0x6ad60d followed by fs-segment stack chaining); handler 0x6ad60d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6acacb (push 0x6ad5aa followed by fs-segment stack chaining); handler 0x6ad5aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006aca88(int param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  bool bVar9;
  bool bVar10;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  int local_48;
  int local_40;
  int local_3c;
  int *local_38;
  int *local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined1 local_11;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puVar2 = PTR_DAT_007871f4;
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_64 = (undefined1 *)((int)register0x00000010 + -4);
  local_34 = (int *)0x0;
  local_38 = (int *)0x0;
  local_3c = 0;
  local_40 = 0;
  puStack_5c = &LAB_006ad60d;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  local_11 = 0;
  puStack_68 = &LAB_006ad5aa;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  local_28 = 0x7fffffff;
  local_2c = 0x7fffffff;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00406a34(&local_34,PTR_DAT_006aca64,1,param_2);
  FUN_00406a34(&local_38,PTR_DAT_006aca64,1,local_10);
  FUN_00406a34(&local_3c,PTR_DAT_006aca64,1,local_c);
  FUN_00406a34(&local_40,PTR_DAT_006aca64,1,local_10);
  local_30 = 0;
  bVar10 = false;
  do {
    local_30 = local_30 + 1;
    local_48 = *(int *)(DAT_0078da04 + 8);
    if (-1 < local_48 + -1) {
      local_18 = 0;
      do {
        iVar5 = FUN_00428d5c(DAT_0078da04,local_18);
        iVar5 = *(int *)(iVar5 + 8);
        iVar6 = FUN_00428d5c(DAT_0078da04,local_18);
        if (0 < iVar5 - *(int *)(iVar6 + 0xc)) {
          local_1c = local_18;
          local_20 = local_c;
          local_24 = local_10;
          iVar5 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 4));
          if (-1 < iVar5 + -1) {
            uVar8 = 0;
            do {
              if (local_20 == 0) break;
              piVar7 = (int *)FUN_00428d5c(DAT_0078da04,local_1c);
              if (((*piVar7 == *(int *)(*(int *)(*(int *)puVar2 + 4) + 0x6c + uVar8 * 0x90)) ||
                  (10 < local_30)) &&
                 (cVar4 = FUN_006bbfc8(local_8,*(undefined4 *)
                                                (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90)),
                 cVar4 == '\0')) {
                bVar9 = (uVar8 & 0x7fffffff) == 0;
                FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x80 + uVar8 * 0x90),
                             &DAT_006ad628);
                if (bVar9) {
                  bVar9 = (uVar8 & 0x7fffffff) == 0;
                  FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x2c + uVar8 * 0x90),
                               &DAT_006ad63c);
                  if ((bVar9) &&
                     (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x88 + uVar8 * 0x90) == '\0')) {
                    cVar4 = FUN_006a6394(local_8,*(undefined4 *)
                                                  (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90),
                                         0xffffffff);
                    if (cVar4 != '\0') goto LAB_006acd2a;
                    if (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x49 + uVar8 * 0x90) != '\0') {
                      uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x10 + uVar8 * 0x90);
                      iVar6 = (int)uVar1 >> 0x1f;
                      if (*(int *)(DAT_0078d9f8 + 0x5c) == iVar6) {
                        if (uVar1 <= *(uint *)(DAT_0078d9f8 + 0x58)) {
LAB_006accd9:
                          if (((*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x4a + uVar8 * 0x90) ==
                                '\0') || (*PTR_DAT_00787470 != '\0')) &&
                             (*(int *)(*(int *)(*(int *)puVar2 + 4) + 0x50 + uVar8 * 0x90) < 1)) {
                            uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x18 + uVar8 * 0x90);
                            iVar6 = (int)uVar1 >> 0x1f;
                            if (*(int *)(local_8 + 0x3c) == iVar6) {
                              if (uVar1 <= *(uint *)(local_8 + 0x38)) {
LAB_006acd2a:
                                iVar6 = FUN_00406858(local_3c);
                                *(undefined4 *)(local_3c + (iVar6 - local_20) * 4) =
                                     *(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90);
                                local_20 = local_20 + -1;
                              }
                            }
                            else if (iVar6 <= *(int *)(local_8 + 0x3c)) goto LAB_006acd2a;
                          }
                        }
                      }
                      else if (iVar6 <= *(int *)(DAT_0078d9f8 + 0x5c)) goto LAB_006accd9;
                    }
                  }
                }
              }
              uVar8 = uVar8 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          if (local_20 < local_c) {
            iVar5 = FUN_00428d5c(DAT_0078da04,local_18);
            iVar5 = *(int *)(iVar5 + 8);
            iVar6 = FUN_00428d5c(DAT_0078da04,local_18);
            if (iVar5 - *(int *)(iVar6 + 0xc) < local_28) {
              iVar5 = FUN_00428d5c(DAT_0078da04,local_18);
              iVar5 = *(int *)(iVar5 + 8);
              iVar6 = FUN_00428d5c(DAT_0078da04,local_18);
              local_28 = iVar5 - *(int *)(iVar6 + 0xc);
              iVar5 = FUN_00406858(local_34);
              if (-1 < iVar5 + -1) {
                iVar6 = 0;
                do {
                  local_34[iVar6] = *(int *)(local_3c + iVar6 * 4);
                  bVar10 = true;
                  iVar6 = iVar6 + 1;
                  iVar5 = iVar5 + -1;
                } while (iVar5 != 0);
              }
            }
          }
          iVar5 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 4));
          if (-1 < iVar5 + -1) {
            uVar8 = 0;
            do {
              if (local_24 == 0) break;
              piVar7 = (int *)FUN_00428d5c(DAT_0078da04,local_1c);
              if (((*piVar7 == *(int *)(*(int *)(*(int *)puVar2 + 4) + 0x6c + uVar8 * 0x90)) ||
                  (10 < local_30)) &&
                 (cVar4 = FUN_006bbfc8(local_8,*(undefined4 *)
                                                (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90)),
                 cVar4 == '\0')) {
                bVar9 = (uVar8 & 0x7fffffff) == 0;
                FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x80 + uVar8 * 0x90),
                             &DAT_006ad628);
                if (bVar9) {
                  bVar9 = (uVar8 & 0x7fffffff) == 0;
                  FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x2c + uVar8 * 0x90),
                               &DAT_006ad648);
                  if ((bVar9) &&
                     (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x88 + uVar8 * 0x90) == '\0')) {
                    cVar4 = FUN_006a6394(local_8,*(undefined4 *)
                                                  (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90),
                                         0xffffffff);
                    if (cVar4 != '\0') goto LAB_006acf53;
                    if (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x49 + uVar8 * 0x90) != '\0') {
                      uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x10 + uVar8 * 0x90);
                      iVar6 = (int)uVar1 >> 0x1f;
                      if (*(int *)(DAT_0078d9f8 + 0x5c) == iVar6) {
                        if (uVar1 <= *(uint *)(DAT_0078d9f8 + 0x58)) {
LAB_006acf02:
                          if (((*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x4a + uVar8 * 0x90) ==
                                '\0') || (*PTR_DAT_00787470 != '\0')) &&
                             (*(int *)(*(int *)(*(int *)puVar2 + 4) + 0x50 + uVar8 * 0x90) < 1)) {
                            uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x18 + uVar8 * 0x90);
                            iVar6 = (int)uVar1 >> 0x1f;
                            if (*(int *)(local_8 + 0x3c) == iVar6) {
                              if (uVar1 <= *(uint *)(local_8 + 0x38)) {
LAB_006acf53:
                                iVar6 = FUN_00406858(local_40);
                                *(undefined4 *)(local_40 + (iVar6 - local_24) * 4) =
                                     *(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90);
                                local_24 = local_24 + -1;
                              }
                            }
                            else if (iVar6 <= *(int *)(local_8 + 0x3c)) goto LAB_006acf53;
                          }
                        }
                      }
                      else if (iVar6 <= *(int *)(DAT_0078d9f8 + 0x5c)) goto LAB_006acf02;
                    }
                  }
                }
              }
              uVar8 = uVar8 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          if (local_24 < local_10) {
            iVar5 = FUN_00428d5c(DAT_0078da04,local_18);
            iVar5 = *(int *)(iVar5 + 8);
            iVar6 = FUN_00428d5c(DAT_0078da04,local_18);
            if (iVar5 - *(int *)(iVar6 + 0xc) < local_2c) {
              iVar5 = FUN_00428d5c(DAT_0078da04,local_18);
              iVar5 = *(int *)(iVar5 + 8);
              iVar6 = FUN_00428d5c(DAT_0078da04,local_18);
              local_2c = iVar5 - *(int *)(iVar6 + 0xc);
              iVar5 = FUN_00406858(local_38);
              if (-1 < iVar5 + -1) {
                iVar6 = 0;
                do {
                  local_38[iVar6] = *(int *)(local_40 + iVar6 * 4);
                  bVar10 = true;
                  iVar6 = iVar6 + 1;
                  iVar5 = iVar5 + -1;
                } while (iVar5 != 0);
              }
            }
          }
        }
        local_18 = local_18 + 1;
        local_48 = local_48 + -1;
      } while (local_48 != 0);
    }
  } while ((local_30 < 0xb) && (!bVar10));
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LightAllAnimals_006ad650);
  if (cVar4 != '\0') {
    if ((0 < local_c) && (*local_34 == 0)) {
      FUN_00406b60(&local_34,PTR_DAT_006aca64);
      local_48 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 4));
      if (-1 < local_48 + -1) {
        uVar8 = 0;
        do {
          bVar10 = (uVar8 & 0x7fffffff) == 0;
          FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x80 + uVar8 * 0x90),
                       &DAT_006ad678);
          if ((((!bVar10) &&
               (FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x2c + uVar8 * 0x90),
                             &DAT_006ad63c), bVar10)) &&
              (cVar4 = FUN_006bbfc8(local_8,*(undefined4 *)
                                             (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90)),
              cVar4 == '\0')) &&
             (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x88 + uVar8 * 0x90) == '\0')) {
            cVar4 = FUN_006a6394(local_8,*(undefined4 *)
                                          (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90),0xffffffff);
            if (cVar4 != '\0') goto LAB_006ad176;
            if (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x49 + uVar8 * 0x90) != '\0') {
              uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x10 + uVar8 * 0x90);
              iVar5 = (int)uVar1 >> 0x1f;
              if (iVar5 == *(int *)(DAT_0078d9f8 + 0x5c)) {
                if (uVar1 <= *(uint *)(DAT_0078d9f8 + 0x58)) {
LAB_006ad124:
                  if (((*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x4a + uVar8 * 0x90) == '\0') ||
                      (*PTR_DAT_00787470 != '\0')) &&
                     (*(int *)(*(int *)(*(int *)puVar2 + 4) + 0x50 + uVar8 * 0x90) < 1)) {
                    uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x18 + uVar8 * 0x90);
                    iVar5 = (int)uVar1 >> 0x1f;
                    if (iVar5 == *(int *)(local_8 + 0x3c)) {
                      if (uVar1 <= *(uint *)(local_8 + 0x38)) {
LAB_006ad176:
                        iVar5 = FUN_00406858(local_34);
                        FUN_00406a34(&local_34,PTR_DAT_006aca64,1,iVar5 + 1);
                        local_34[iVar5] = *(int *)(*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90);
                      }
                    }
                    else if (iVar5 <= *(int *)(local_8 + 0x3c)) goto LAB_006ad176;
                  }
                }
              }
              else if (iVar5 <= *(int *)(DAT_0078d9f8 + 0x5c)) goto LAB_006ad124;
            }
          }
          uVar8 = uVar8 + 1;
          local_48 = local_48 + -1;
        } while (local_48 != 0);
      }
    }
    if ((0 < local_10) && (*local_38 == 0)) {
      FUN_00406b60(&local_38,PTR_DAT_006aca64);
      local_48 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 4));
      if (-1 < local_48 + -1) {
        uVar8 = 0;
        do {
          cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LightAllAnimals_006ad650);
          if (cVar4 != '\0') {
            bVar10 = (uVar8 & 0x7fffffff) == 0;
            FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x80 + uVar8 * 0x90),
                         &DAT_006ad678);
            if ((((!bVar10) &&
                 (FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + 0x2c + uVar8 * 0x90),
                               &DAT_006ad648), bVar10)) &&
                (cVar4 = FUN_006bbfc8(local_8,*(undefined4 *)
                                               (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90)),
                cVar4 == '\0')) &&
               (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x88 + uVar8 * 0x90) == '\0')) {
              cVar4 = FUN_006a6394(local_8,*(undefined4 *)
                                            (*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90),0xffffffff
                                  );
              if (cVar4 != '\0') goto LAB_006ad31b;
              if (*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x49 + uVar8 * 0x90) != '\0') {
                uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x10 + uVar8 * 0x90);
                iVar5 = (int)uVar1 >> 0x1f;
                if (iVar5 == *(int *)(DAT_0078d9f8 + 0x5c)) {
                  if (uVar1 <= *(uint *)(DAT_0078d9f8 + 0x58)) {
LAB_006ad2c9:
                    if (((*(char *)(*(int *)(*(int *)puVar2 + 4) + 0x4a + uVar8 * 0x90) == '\0') ||
                        (*PTR_DAT_00787470 != '\0')) &&
                       (*(int *)(*(int *)(*(int *)puVar2 + 4) + 0x50 + uVar8 * 0x90) < 1)) {
                      uVar1 = *(uint *)(*(int *)(*(int *)puVar2 + 4) + 0x18 + uVar8 * 0x90);
                      iVar5 = (int)uVar1 >> 0x1f;
                      if (iVar5 == *(int *)(local_8 + 0x3c)) {
                        if (uVar1 <= *(uint *)(local_8 + 0x38)) {
LAB_006ad31b:
                          iVar5 = FUN_00406858(local_38);
                          FUN_00406a34(&local_38,PTR_DAT_006aca64,1,iVar5 + 1);
                          local_38[iVar5] = *(int *)(*(int *)(*(int *)puVar2 + 4) + uVar8 * 0x90);
                        }
                      }
                      else if (iVar5 <= *(int *)(local_8 + 0x3c)) goto LAB_006ad31b;
                    }
                  }
                }
                else if (iVar5 <= *(int *)(DAT_0078d9f8 + 0x5c)) goto LAB_006ad2c9;
              }
            }
          }
          uVar8 = uVar8 + 1;
          local_48 = local_48 + -1;
        } while (local_48 != 0);
      }
    }
  }
  local_20 = local_c;
  local_24 = local_10;
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimal_006ad688);
  if (cVar4 != '\0') {
    local_48 = FUN_00406858(local_34);
    if (-1 < local_48 + -1) {
      local_18 = 0;
      do {
        if (0 < local_34[local_18]) {
          if (local_20 < 1) break;
          cVar4 = FUN_006a6394(local_8,local_34[local_18],0xffffffff);
          if (cVar4 != '\0') {
            FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006ad6a4,0xff);
            FUN_006a6d04(local_8,local_34[local_18],1);
            iVar5 = FUN_006a5da8(local_8,local_34[local_18]);
            *(int *)(iVar5 + 4) = *(int *)(iVar5 + 4) + -1;
            local_11 = 1;
            local_20 = local_20 + -1;
          }
        }
        local_18 = local_18 + 1;
        local_48 = local_48 + -1;
      } while (local_48 != 0);
    }
    local_48 = FUN_00406858(local_34);
    if (-1 < local_48 + -1) {
      local_18 = 0;
      do {
        if (0 < local_34[local_18]) {
          if (local_20 < 1) break;
          iVar5 = FUN_00698d4c(*(undefined4 *)puVar2,local_34[local_18]);
          if (*(char *)(iVar5 + 0x49) != '\0') {
            FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006ad6a4,0xff);
            FUN_006a0e04(local_8,local_34[local_18],1);
            local_11 = 1;
            local_20 = local_20 + -1;
          }
        }
        local_18 = local_18 + 1;
        local_48 = local_48 + -1;
      } while (local_48 != 0);
    }
  }
  cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_PeAnimal_006ad6e8);
  if (cVar4 != '\0') {
    local_48 = FUN_00406858(local_38);
    if (-1 < local_48 + -1) {
      local_18 = 0;
      do {
        if (0 < local_38[local_18]) {
          if (local_24 < 1) break;
          cVar4 = FUN_006a6394(local_8,local_38[local_18],0xffffffff);
          if (cVar4 != '\0') {
            FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006ad6a4,0xff);
            FUN_006a6d04(local_8,local_38[local_18],1);
            iVar5 = FUN_006a5da8(local_8,local_38[local_18]);
            *(int *)(iVar5 + 4) = *(int *)(iVar5 + 4) + -1;
            local_11 = 1;
            local_24 = local_24 + -1;
          }
        }
        local_18 = local_18 + 1;
        local_48 = local_48 + -1;
      } while (local_48 != 0);
    }
    local_48 = FUN_00406858(local_38);
    if (-1 < local_48 + -1) {
      local_18 = 0;
      do {
        if (0 < local_38[local_18]) {
          if (local_24 < 1) break;
          iVar5 = FUN_00698d4c(*(undefined4 *)puVar2,local_38[local_18]);
          if (*(char *)(iVar5 + 0x49) != '\0') {
            FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006ad6a4,0xff);
            FUN_006a0e04(local_8,local_38[local_18],1);
            local_11 = 1;
            local_24 = local_24 + -1;
          }
        }
        local_18 = local_18 + 1;
        local_48 = local_48 + -1;
      } while (local_48 != 0);
    }
  }
  puVar3 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = (undefined1 *)0x6ad5c2;
  FUN_00406b60(&local_34,PTR_DAT_006aca64,puVar3);
  puStack_64 = (undefined1 *)0x6ad5d0;
  FUN_00406b60(&local_38,PTR_DAT_006aca64);
  puStack_64 = (undefined1 *)0x6ad5de;
  FUN_00406b60(&local_3c,PTR_DAT_006aca64);
  puStack_64 = (undefined1 *)0x6ad5ec;
  FUN_00406b60(&local_40,PTR_DAT_006aca64);
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_006ad614;
  puStack_5c = (undefined1 *)0x6ad60c;
  FUN_00405f54(&local_40,PTR_DAT_006aca64,4);
  return;
}

