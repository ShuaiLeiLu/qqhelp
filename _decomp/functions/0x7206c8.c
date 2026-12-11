// rea decompile_all
// name: FUN_007206c8
// address: 0x7206c8
// body: available
// range: 0x7206c8-0x720fef inclusive
// range: 0x720ffa-0x721027 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7206e3 (push 0x721028 followed by fs-segment stack chaining); handler 0x721028 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7206f1 (push 0x720ff0 followed by fs-segment stack chaining); handler 0x720ff0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007206c8(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_00721028;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_00720ff0;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
  if (-1 < iVar4 + -1) {
    local_8 = 0;
    local_c = iVar4;
    do {
      uVar1 = *(undefined4 *)(*(int *)(param_1 + 0xa0) + local_8 * 0x68);
      if (*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + local_8 * 0x68) == '\0') {
        FUN_0040d0a8(uVar1,&local_14);
        FUN_004055a4(&local_14,s__AutoPlant_00721040);
        FUN_00405b74(&local_10,local_14);
        cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_10);
        if (cVar3 != '\0') {
          FUN_0040d0a8(uVar1,&local_1c);
          FUN_004055a4(&local_1c,s__LandSetCmb_00721054);
          FUN_00405b74(&local_18,local_1c);
          iVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_18);
          if (iVar4 - 7U < 2) {
            iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
            if (-1 < iVar4 + -1) {
              iVar6 = 0;
              bVar7 = true;
              do {
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148)
                             ,&DAT_00721068);
                if ((((((bVar7) &&
                       (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                       (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                       iVar6 * 4),1), iVar5 < 1)) &&
                      (cVar3 = FUN_006fe88c(param_1,**(undefined4 **)
                                                      (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                      iVar6 * 4),0xffffffff), cVar3 != '\0')) &&
                     ((cVar3 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                            **(undefined4 **)
                                              (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                      cVar3 == '\0' &&
                      (cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                                      (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                      iVar6 * 4)), cVar3 == '\0')))) &&
                    (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x25)
                     == '\0')) &&
                   (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x18) <=
                    *(int *)(*(int *)(param_1 + 0xa0) + 0x14 + local_8 * 0x68))) {
                  *(undefined4 *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                  break;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
                bVar7 = iVar4 == 0;
              } while (!bVar7);
            }
            if ((*(int *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) == 0) &&
               (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1
               )) {
              iVar6 = 0;
              bVar7 = true;
              do {
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148)
                             ,&DAT_00721068);
                if ((((((bVar7) &&
                       (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                       (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                       iVar6 * 4),1), iVar5 < 1)) &&
                      (cVar3 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                            **(undefined4 **)
                                              (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                      cVar3 == '\0')) &&
                     ((cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                                      (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                      iVar6 * 4)), cVar3 == '\0' &&
                      (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x25
                                ) == '\0')))) &&
                    ((cVar3 = FUN_006fe88c(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4),0xffffffff), cVar3 != '\0' ||
                     ((((iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4),
                        *(char *)(iVar5 + 0x7d) != '\0' &&
                        (*(int *)(iVar5 + 0x14) <= *(int *)(DAT_0078dc08 + 100))) &&
                       ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                  0x7e) == '\0' || (*PTR_DAT_00787470 != '\0')))) &&
                      ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                 0x7f) == '\0' || (cVar3 = FUN_00724158(param_1), cVar3 != '\0')))))
                     ))) && (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                     0x18) <=
                             *(int *)(*(int *)(param_1 + 0xa0) + 0x14 + local_8 * 0x68))) {
                  *(undefined4 *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                  break;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
                bVar7 = iVar4 == 0;
              } while (!bVar7);
            }
          }
          else if (iVar4 == 9) {
            iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
            if (-1 < iVar4 + -1) {
              iVar6 = 0;
              bVar7 = true;
              do {
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148)
                             ,&DAT_00721068);
                if ((((bVar7) &&
                     (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4),1), iVar5 < 1)) &&
                    (cVar3 = FUN_006fe88c(param_1,**(undefined4 **)
                                                    (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                    iVar6 * 4),0xffffffff), cVar3 != '\0')) &&
                   (((cVar3 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                           **(undefined4 **)
                                             (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                     cVar3 == '\0' &&
                     (cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4)), cVar3 == '\0')) &&
                    ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x25)
                      == '\0' &&
                     (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x18)
                      <= *(int *)(*(int *)(param_1 + 0xa0) + 0x14 + local_8 * 0x68))))))) {
                  *(undefined4 *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                  break;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
                bVar7 = iVar4 == 0;
              } while (!bVar7);
            }
            if ((*(int *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) == 0) &&
               (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1
               )) {
              iVar6 = 0;
              bVar7 = true;
              do {
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148)
                             ,&DAT_00721068);
                if ((((((bVar7) &&
                       (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                       (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                       iVar6 * 4),1), iVar5 < 1)) &&
                      (cVar3 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                            **(undefined4 **)
                                              (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                      cVar3 == '\0')) &&
                     ((cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                                      (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                      iVar6 * 4)), cVar3 == '\0' &&
                      (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x25
                                ) == '\0')))) &&
                    ((cVar3 = FUN_006fe88c(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4),0xffffffff), cVar3 != '\0' ||
                     ((((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                  0x7d) != '\0' &&
                        (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                 0x14) <= *(int *)(DAT_0078dc08 + 100))) &&
                       ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                  0x7e) == '\0' || (*PTR_DAT_00787470 != '\0')))) &&
                      ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                 0x7f) == '\0' || (cVar3 = FUN_00724158(param_1), cVar3 != '\0')))))
                     ))) && (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                     0x18) <=
                             *(int *)(*(int *)(param_1 + 0xa0) + 0x14 + local_8 * 0x68))) {
                  *(undefined4 *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                  break;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
                bVar7 = iVar4 == 0;
              } while (!bVar7);
            }
            if ((*(int *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) == 0) &&
               (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1
               )) {
              iVar6 = 0;
              bVar7 = true;
              do {
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148)
                             ,&DAT_0072107c);
                if ((((!bVar7) &&
                     (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4),1), iVar5 < 1)) &&
                    (cVar3 = FUN_006fe88c(param_1,**(undefined4 **)
                                                    (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                    iVar6 * 4),0xffffffff), cVar3 != '\0')) &&
                   (((cVar3 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                           **(undefined4 **)
                                             (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                     cVar3 == '\0' &&
                     (cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4)), cVar3 == '\0')) &&
                    ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x25)
                      == '\0' &&
                     (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x18)
                      <= *(int *)(*(int *)(param_1 + 0xa0) + 0x14 + local_8 * 0x68))))))) {
                  *(undefined4 *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                  break;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
                bVar7 = iVar4 == 0;
              } while (!bVar7);
            }
            if ((*(int *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) == 0) &&
               (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1
               )) {
              iVar6 = 0;
              bVar7 = true;
              do {
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148)
                             ,&DAT_0072107c);
                if (((((!bVar7) &&
                      (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                      (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                      iVar6 * 4),1), iVar5 < 1)) &&
                     (cVar3 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                           **(undefined4 **)
                                             (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                     cVar3 == '\0')) &&
                    ((cVar3 = FUN_0074179c(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4)), cVar3 == '\0' &&
                     (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x25)
                      == '\0')))) &&
                   (((cVar3 = FUN_006fe88c(param_1,**(undefined4 **)
                                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                     iVar6 * 4),0xffffffff), cVar3 != '\0' ||
                     ((((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                  0x7d) != '\0' &&
                        (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                 0x14) <= *(int *)(DAT_0078dc08 + 100))) &&
                       ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                  0x7e) == '\0' || (*PTR_DAT_00787470 != '\0')))) &&
                      ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                 0x7f) == '\0' || (cVar3 = FUN_00724158(param_1), cVar3 != '\0')))))
                     ) && (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) +
                                   0x18) <=
                           *(int *)(*(int *)(param_1 + 0xa0) + 0x14 + local_8 * 0x68))))) {
                  *(undefined4 *)(*(int *)(param_1 + 0xa0) + 8 + local_8 * 0x68) =
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                  break;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
                bVar7 = iVar4 == 0;
              } while (!bVar7);
            }
          }
        }
      }
      local_8 = local_8 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0072102f;
  puStack_30 = (undefined1 *)0x72100f;
  FUN_004052dc(&local_1c,uStack_34,puVar2);
  puStack_30 = (undefined1 *)0x721017;
  FUN_004059e8(&local_18);
  puStack_30 = (undefined1 *)0x72101f;
  FUN_004052dc(&local_14);
  puStack_30 = (undefined1 *)0x721027;
  FUN_004059e8(&local_10);
  return;
}

