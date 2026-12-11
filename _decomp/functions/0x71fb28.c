// rea decompile_all
// name: FUN_0071fb28
// address: 0x71fb28
// body: available
// range: 0x71fb28-0x720025 inclusive
// range: 0x720030-0x720036 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71fb41 (push 0x720026 followed by fs-segment stack chaining); handler 0x720026 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071fb28(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_30 = local_8 + 4;
  puStack_34 = &LAB_00720026;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  *(undefined4 *)(param_1 + 0x290) = 0;
  *(undefined4 *)(param_1 + 0x294) = 0;
  local_c = 0x7fffffff;
  local_10 = 0x7fffffff;
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x664));
  iVar2 = iVar2 + -1;
  if (-1 < iVar2) {
    do {
      cVar1 = FUN_00716f94(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar2 * 0x38),0);
      if (cVar1 != '\0') {
        local_20 = FUN_00406858(*(undefined4 *)
                                 (*(int *)PTR_DAT_00787630 + 0xc +
                                 *(int *)(*(int *)(param_1 + 0x664) + iVar2 * 0x38) * 4));
        if (-1 < local_20 + -1) {
          iVar6 = 0;
          do {
            piVar3 = (int *)FUN_007087d8(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 0xc +
                                                            *(int *)(*(int *)(param_1 + 0x664) +
                                                                    iVar2 * 0x38) * 4) + iVar6 * 4))
            ;
            if (piVar3 == (int *)0x0) {
              if (*(int *)(param_1 + 0x290) == 0) {
                *(undefined4 *)(param_1 + 0x290) =
                     **(undefined4 **)
                       (*(int *)(*(int *)PTR_DAT_00787630 + 0xc +
                                *(int *)(*(int *)(param_1 + 0x664) + iVar2 * 0x38) * 4) + iVar6 * 4)
                ;
              }
              iVar4 = FUN_00717230(param_1,**(undefined4 **)
                                             (*(int *)(*(int *)PTR_DAT_00787630 + 0xc +
                                                      *(int *)(*(int *)(param_1 + 0x664) +
                                                              iVar2 * 0x38) * 4) + iVar6 * 4),1);
              if (iVar4 < 1) {
                puVar5 = (undefined4 *)
                         FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                      **(undefined4 **)
                                        (*(int *)(*(int *)PTR_DAT_00787630 + 0xc +
                                                 *(int *)(*(int *)(param_1 + 0x664) + iVar2 * 0x38)
                                                 * 4) + iVar6 * 4));
                cVar1 = FUN_006fe88c(param_1,*puVar5,0xffffffff);
                if (cVar1 == '\0') {
                  if (((*(char *)((int)puVar5 + 0x7d) == '\0') ||
                      (*(int *)(DAT_0078dc08 + 100) < (int)puVar5[5])) ||
                     ((*(char *)((int)puVar5 + 0x7e) != '\0' && (*PTR_DAT_00787470 == '\0'))))
                  goto LAB_0071fdd2;
                  if (*(char *)((int)puVar5 + 0x7f) != '\0') {
                    cVar1 = FUN_00724158(param_1);
                    if (cVar1 == '\0') goto LAB_0071fdd2;
                  }
                }
                if ((int)puVar5[6] <= param_2) {
                  *(undefined4 *)(param_1 + 0x294) = *puVar5;
                  break;
                }
              }
            }
            else {
              iVar4 = piVar3[2];
              if (iVar4 < local_c) {
                *(undefined4 *)(param_1 + 0x290) =
                     **(undefined4 **)
                       (*(int *)(*(int *)PTR_DAT_00787630 + 0xc +
                                *(int *)(*(int *)(param_1 + 0x664) + iVar2 * 0x38) * 4) + iVar6 * 4)
                ;
                local_c = iVar4;
              }
              iVar4 = FUN_00717230(param_1,*(undefined4 *)*piVar3,1);
              if (iVar4 < 1) {
                cVar1 = FUN_006fe88c(param_1,*(undefined4 *)*piVar3,0xffffffff);
                if (cVar1 == '\0') {
                  if (((*(char *)(*piVar3 + 0x7d) == '\0') ||
                      (*(int *)(DAT_0078dc08 + 100) < *(int *)(*piVar3 + 0x14))) ||
                     ((*(char *)(*piVar3 + 0x7e) != '\0' && (*PTR_DAT_00787470 == '\0'))))
                  goto LAB_0071fdd2;
                  if (*(char *)(*piVar3 + 0x7f) != '\0') {
                    cVar1 = FUN_00724158(param_1);
                    if (cVar1 == '\0') goto LAB_0071fdd2;
                  }
                }
                if (((int)((undefined4 *)*piVar3)[6] <= param_2) &&
                   (iVar4 = piVar3[2], iVar4 < local_10)) {
                  *(undefined4 *)(param_1 + 0x294) = *(undefined4 *)*piVar3;
                  local_10 = iVar4;
                }
              }
            }
LAB_0071fdd2:
            iVar6 = iVar6 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  bVar7 = *(int *)(param_1 + 0x290) == 0;
  if (*(int *)(param_1 + 0x294) == 0) {
    local_20 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
    if (-1 < local_20 + -1) {
      iVar2 = 0;
      do {
        puVar5 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
        if ((*(char *)((int)puVar5 + 0x1d) != '\0') || (*(char *)(puVar5 + 7) != '\0')) {
          iVar6 = FUN_007087d8(param_1,*puVar5);
          if (iVar6 == 0) {
            if (bVar7) {
              *(undefined4 *)(param_1 + 0x290) =
                   **(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
            }
            cVar1 = FUN_006fe88c(param_1,**(undefined4 **)
                                           (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4),
                                 0xffffffff);
            if (cVar1 == '\0') {
              iVar6 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
              if (((*(char *)(iVar6 + 0x7d) == '\0') ||
                  (*(int *)(DAT_0078dc08 + 100) < *(int *)(iVar6 + 0x14))) ||
                 ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4) + 0x7e) !=
                   '\0' && (*PTR_DAT_00787470 == '\0')))) goto LAB_00720012;
              if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4) + 0x7f) !=
                  '\0') {
                cVar1 = FUN_00724158(param_1);
                if (cVar1 == '\0') goto LAB_00720012;
              }
            }
            puVar5 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
            if ((int)puVar5[6] <= param_2) {
              *(undefined4 *)(param_1 + 0x294) = *puVar5;
              break;
            }
          }
          else {
            if ((bVar7) && (iVar4 = *(int *)(iVar6 + 8), iVar4 < local_c)) {
              *(undefined4 *)(param_1 + 0x290) =
                   **(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
              local_c = iVar4;
            }
            if (*(int *)(iVar6 + 8) < local_10) {
              cVar1 = FUN_006fe88c(param_1,**(undefined4 **)
                                             (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4),
                                   0xffffffff);
              if (cVar1 == '\0') {
                iVar4 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
                if (((*(char *)(iVar4 + 0x7d) == '\0') ||
                    (*(int *)(DAT_0078dc08 + 100) < *(int *)(iVar4 + 0x14))) ||
                   ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4) + 0x7e)
                     != '\0' && (*PTR_DAT_00787470 == '\0')))) goto LAB_00720012;
                if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4) + 0x7f)
                    != '\0') {
                  cVar1 = FUN_00724158(param_1);
                  if (cVar1 == '\0') goto LAB_00720012;
                }
              }
              puVar5 = *(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar2 * 4);
              if ((int)puVar5[6] <= param_2) {
                local_10 = *(int *)(iVar6 + 8);
                *(undefined4 *)(param_1 + 0x294) = *puVar5;
              }
            }
          }
        }
LAB_00720012:
        iVar2 = iVar2 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != 0);
    }
  }
  *in_FS_OFFSET = uStack_38;
  return;
}

