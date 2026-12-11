// rea decompile_all
// name: FUN_0071ea80
// address: 0x71ea80
// body: available
// range: 0x71ea80-0x71f0a1 inclusive
// range: 0x71f0ac-0x71f0b2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71ea96 (push 0x71f0a2 followed by fs-segment stack chaining); handler 0x71f0a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071ea80(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  bool bVar9;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int local_28;
  int local_24;
  int local_10;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_3c = &LAB_0071f0a2;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  FUN_00406b60(param_1 + 0x280,PTR_DAT_006eb95c);
  FUN_00406b60(param_1 + 0x284,PTR_DAT_006c12a4);
  bVar9 = *(int *)(param_1 + 0x44) < 0;
  if (*(int *)(param_1 + 0x44) == 0) {
    bVar9 = *(uint *)(param_1 + 0x40) < 1000;
  }
  iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0x664));
  iVar3 = iVar3 + -1;
  if (-1 < iVar3) {
    do {
      cVar2 = FUN_00716f94(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar3 * 0x38),0);
      if ((((cVar2 != '\0') &&
           (cVar2 = FUN_00716a58(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar3 * 0x38)),
           cVar2 != '\0')) && (*(char *)(*(int *)(param_1 + 0x664) + 0x28 + iVar3 * 0x38) == '\0'))
         && (local_24 = FUN_00406858(*(undefined4 *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38)),
            -1 < local_24 + -1)) {
        iVar8 = 0;
        do {
          iVar4 = *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + 8 + iVar8 * 0xc)
          ;
          if (iVar4 == 5) {
            local_10 = 0;
            if (-1 < iVar8 + -1) {
              local_8 = 0;
              local_28 = iVar8;
              do {
                if (*(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + local_8 * 0xc)
                    == *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + iVar8 * 0xc
                               )) {
                  local_10 = local_10 +
                             *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + 4 +
                                     local_8 * 0xc);
                }
                local_8 = local_8 + 1;
                local_28 = local_28 + -1;
              } while (local_28 != 0);
            }
            iVar4 = FUN_007087d8(param_1,*(undefined4 *)
                                          (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) +
                                          iVar8 * 0xc));
            if (((iVar4 == 0) ||
                (*(int *)(iVar4 + 8) <
                 *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + 4 + iVar8 * 0xc)
                 + local_10)) &&
               ((puVar5 = (undefined4 *)
                          FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                       *(undefined4 *)
                                        (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) +
                                        iVar8 * 0xc)), !bVar9 || (*(char *)(puVar5 + 0x55) == '\0'))
               )) {
              iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0x280));
              FUN_00406a34(param_1 + 0x280,PTR_DAT_006eb95c,1,iVar6 + 1);
              *(undefined4 *)(*(int *)(param_1 + 0x280) + iVar6 * 4) =
                   *(undefined4 *)
                    (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + iVar8 * 0xc);
              cVar2 = FUN_006fe88c(param_1,*puVar5,0xffffffff);
              if ((cVar2 != '\0') ||
                 (((*(char *)((int)puVar5 + 0x7d) != '\0' &&
                   ((int)puVar5[5] <= *(int *)(DAT_0078dc08 + 100))) &&
                  (((*(char *)((int)puVar5 + 0x7e) == '\0' || (*PTR_DAT_00787470 != '\0')) &&
                   ((*(char *)((int)puVar5 + 0x7f) == '\0' ||
                    (cVar2 = FUN_00724158(param_1), cVar2 != '\0')))))))) {
                iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0x284));
                FUN_00406a34(param_1 + 0x284,PTR_DAT_006c12a4,1,iVar6 + 1);
                *(undefined4 **)(*(int *)(param_1 + 0x284) + iVar6 * 0xc) = puVar5;
                *(int *)(*(int *)(param_1 + 0x284) + 8 + iVar6 * 0xc) =
                     *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + 4 +
                             iVar8 * 0xc) + local_10;
                if (iVar4 != 0) {
                  piVar1 = (int *)(*(int *)(param_1 + 0x284) + 8 + iVar6 * 0xc);
                  *piVar1 = *piVar1 - *(int *)(iVar4 + 8);
                }
                iVar4 = FUN_00717230(param_1,*puVar5,0);
                piVar1 = (int *)(*(int *)(param_1 + 0x284) + 8 + iVar6 * 0xc);
                *piVar1 = *piVar1 - (iVar4 * puVar5[0x16] * puVar5[0x17] * 3) / 5;
              }
            }
          }
          else if ((iVar4 == 0x51) &&
                  (puVar5 = (undefined4 *)
                            FUN_0070c0e4(param_1,*(undefined4 *)
                                                  (*(int *)(*(int *)(param_1 + 0x664) + 4 +
                                                           iVar3 * 0x38) + iVar8 * 0xc)),
                  (int)puVar5[7] <= *(int *)(param_1 + 0x19c))) {
            iVar4 = FUN_0071057c(param_1,*puVar5);
            if (iVar4 == 0) {
              iVar4 = (int)puVar5[1] >> 0x1f;
              if (*(int *)(param_1 + 0x44) == iVar4) {
                if ((uint)puVar5[1] <= *(uint *)(param_1 + 0x40)) goto LAB_0071ee54;
              }
              else if (iVar4 <= *(int *)(param_1 + 0x44)) goto LAB_0071ee54;
            }
            else {
LAB_0071ee54:
              iVar4 = FUN_0072bbbc(param_1,*(undefined4 *)
                                            (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38)
                                            + iVar8 * 0xc));
              if ((iVar4 < *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar3 * 0x38) + 4 +
                                   iVar8 * 0xc)) &&
                 (local_28 = FUN_00406858(puVar5[0xc]), -1 < local_28 + -1)) {
                local_8 = 0;
                do {
                  iVar4 = FUN_007087d8(param_1,*(undefined4 *)(puVar5[0xc] + local_8 * 0xc));
                  if (((iVar4 == 0) ||
                      (*(int *)(iVar4 + 8) < *(int *)(puVar5[0xc] + 4 + local_8 * 0xc))) &&
                     ((puVar7 = (undefined4 *)
                                FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                             *(undefined4 *)(puVar5[0xc] + local_8 * 0xc)), !bVar9
                      || (*(char *)(puVar7 + 0x55) == '\0')))) {
                    iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0x280));
                    FUN_00406a34(param_1 + 0x280,PTR_DAT_006eb95c,1,iVar6 + 1);
                    *(undefined4 *)(*(int *)(param_1 + 0x280) + iVar6 * 4) =
                         *(undefined4 *)(puVar5[0xc] + local_8 * 0xc);
                    cVar2 = FUN_006fe88c(param_1,*puVar7,0xffffffff);
                    if ((cVar2 != '\0') ||
                       (((*(char *)((int)puVar7 + 0x7d) != '\0' &&
                         ((int)puVar7[5] <= *(int *)(DAT_0078dc08 + 100))) &&
                        (((*(char *)((int)puVar7 + 0x7e) == '\0' || (*PTR_DAT_00787470 != '\0')) &&
                         ((*(char *)((int)puVar7 + 0x7f) == '\0' ||
                          (cVar2 = FUN_00724158(param_1), cVar2 != '\0')))))))) {
                      iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0x284));
                      FUN_00406a34(param_1 + 0x284,PTR_DAT_006c12a4,1,iVar6 + 1);
                      *(undefined4 **)(*(int *)(param_1 + 0x284) + iVar6 * 0xc) = puVar7;
                      *(undefined4 *)(*(int *)(param_1 + 0x284) + 8 + iVar6 * 0xc) =
                           *(undefined4 *)(puVar5[0xc] + 4 + local_8 * 0xc);
                      if (iVar4 != 0) {
                        piVar1 = (int *)(*(int *)(param_1 + 0x284) + 8 + iVar6 * 0xc);
                        *piVar1 = *piVar1 - *(int *)(iVar4 + 8);
                      }
                      iVar4 = FUN_00717230(param_1,*puVar7,0);
                      piVar1 = (int *)(*(int *)(param_1 + 0x284) + 8 + iVar6 * 0xc);
                      *piVar1 = *piVar1 - (iVar4 * puVar7[0x16] * puVar7[0x17] * 3) / 5;
                    }
                  }
                  local_8 = local_8 + 1;
                  local_28 = local_28 + -1;
                } while (local_28 != 0);
              }
            }
          }
          iVar8 = iVar8 + 1;
          local_24 = local_24 + -1;
        } while (local_24 != 0);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  *in_FS_OFFSET = uStack_40;
  return;
}

