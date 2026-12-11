// rea decompile_all
// name: FUN_0074ab88
// address: 0x74ab88
// body: available
// range: 0x74ab88-0x74b23c inclusive
// range: 0x74b247-0x74b25c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74abad (push 0x74b25d followed by fs-segment stack chaining); handler 0x74b25d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74abbb (push 0x74b23d followed by fs-segment stack chaining); handler 0x74b23d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074ab88(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x74ab9f;
  iVar3 = FUN_006549a0(PTR_DAT_006542d8,1);
  puStack_24 = &LAB_0074b25d;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_0074b23d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
  if (-1 < local_10 + -1) {
    local_8 = 0;
    do {
      if ((*(char *)(*(int *)(param_1 + 0xa4) + 0x19 + local_8 * 0x68) == '\0') &&
         (FUN_006ebd88(iVar3,*(undefined4 *)(*(int *)(param_1 + 0xa4) + local_8 * 0x68)),
         *(char *)(iVar3 + 5) != '\0')) {
        if (*(int *)(iVar3 + 8) - 7U < 2) {
          iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
          if (-1 < iVar4 + -1) {
            iVar6 = 0;
            bVar7 = true;
            do {
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148),
                           &DAT_0074b274);
              if ((((bVar7) &&
                   (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                   iVar6 * 4),1), iVar5 < 1)) &&
                  (cVar2 = FUN_006fe88c(param_1,**(undefined4 **)
                                                  (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                  iVar6 * 4),0xffffffff), cVar2 != '\0')) &&
                 (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                       **(undefined4 **)
                                         (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                 cVar2 == '\0')) {
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                break;
              }
              iVar6 = iVar6 + 1;
              iVar4 = iVar4 + -1;
              bVar7 = iVar4 == 0;
            } while (!bVar7);
          }
          if ((*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) == 0) &&
             (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1))
          {
            iVar6 = 0;
            bVar7 = true;
            do {
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148),
                           &DAT_0074b274);
              if ((((bVar7) &&
                   (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                   iVar6 * 4),1), iVar5 < 1)) &&
                  (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                        **(undefined4 **)
                                          (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                  cVar2 == '\0')) &&
                 ((cVar2 = FUN_006fe88c(param_1,**(undefined4 **)
                                                  (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                  iVar6 * 4),0xffffffff), cVar2 != '\0' ||
                  (((iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4),
                    *(char *)(iVar5 + 0x7d) != '\0' &&
                    (*(int *)(iVar5 + 0x14) <= *(int *)(DAT_0078dc08 + 100))) &&
                   (((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x7e)
                      == '\0' || (*PTR_DAT_00787470 != '\0')) &&
                    ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x7f)
                      == '\0' || (cVar2 = FUN_00724158(param_1), cVar2 != '\0')))))))))) {
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                break;
              }
              iVar6 = iVar6 + 1;
              iVar4 = iVar4 + -1;
              bVar7 = iVar4 == 0;
            } while (!bVar7);
          }
        }
        else if (*(int *)(iVar3 + 8) == 9) {
          iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
          if (-1 < iVar4 + -1) {
            iVar6 = 0;
            bVar7 = true;
            do {
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148),
                           &DAT_0074b274);
              if ((((bVar7) &&
                   (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                   iVar6 * 4),1), iVar5 < 1)) &&
                  (cVar2 = FUN_006fe88c(param_1,**(undefined4 **)
                                                  (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                  iVar6 * 4),0xffffffff), cVar2 != '\0')) &&
                 (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                       **(undefined4 **)
                                         (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                 cVar2 == '\0')) {
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                break;
              }
              iVar6 = iVar6 + 1;
              iVar4 = iVar4 + -1;
              bVar7 = iVar4 == 0;
            } while (!bVar7);
          }
          if ((*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) == 0) &&
             (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1))
          {
            iVar6 = 0;
            bVar7 = true;
            do {
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148),
                           &DAT_0074b274);
              if ((((bVar7) &&
                   (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                   iVar6 * 4),1), iVar5 < 1)) &&
                  (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                        **(undefined4 **)
                                          (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                  cVar2 == '\0')) &&
                 ((cVar2 = FUN_006fe88c(param_1,**(undefined4 **)
                                                  (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                  iVar6 * 4),0xffffffff), cVar2 != '\0' ||
                  ((((iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4),
                     *(char *)(iVar5 + 0x7d) != '\0' &&
                     (*(int *)(iVar5 + 0x14) <= *(int *)(DAT_0078dc08 + 100))) &&
                    ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x7e)
                      == '\0' || (*PTR_DAT_00787470 != '\0')))) &&
                   ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x7f)
                     == '\0' || (cVar2 = FUN_00724158(param_1), cVar2 != '\0')))))))) {
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                break;
              }
              iVar6 = iVar6 + 1;
              iVar4 = iVar4 + -1;
              bVar7 = iVar4 == 0;
            } while (!bVar7);
          }
          if ((*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) == 0) &&
             (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1))
          {
            iVar6 = 0;
            bVar7 = true;
            do {
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148),
                           &DAT_0074b288);
              if ((((!bVar7) &&
                   (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                   iVar6 * 4),1), iVar5 < 1)) &&
                  (cVar2 = FUN_006fe88c(param_1,**(undefined4 **)
                                                  (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                  iVar6 * 4),0xffffffff), cVar2 != '\0')) &&
                 (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                       **(undefined4 **)
                                         (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                 cVar2 == '\0')) {
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) =
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4);
                break;
              }
              iVar6 = iVar6 + 1;
              iVar4 = iVar4 + -1;
              bVar7 = iVar4 == 0;
            } while (!bVar7);
          }
          if ((*(int *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) == 0) &&
             (iVar4 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4)), -1 < iVar4 + -1))
          {
            iVar6 = 0;
            bVar7 = true;
            do {
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x148),
                           &DAT_0074b288);
              if ((((!bVar7) &&
                   (iVar5 = FUN_00717230(param_1,**(undefined4 **)
                                                   (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                   iVar6 * 4),1), iVar5 < 1)) &&
                  (cVar2 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                        **(undefined4 **)
                                          (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4)),
                  cVar2 == '\0')) &&
                 ((cVar2 = FUN_006fe88c(param_1,**(undefined4 **)
                                                  (*(int *)(*(int *)PTR_DAT_00787630 + 4) +
                                                  iVar6 * 4),0xffffffff), cVar2 != '\0' ||
                  ((((iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4),
                     *(char *)(iVar5 + 0x7d) != '\0' &&
                     (*(int *)(iVar5 + 0x14) <= *(int *)(DAT_0078dc08 + 100))) &&
                    ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x7e)
                      == '\0' || (*PTR_DAT_00787470 != '\0')))) &&
                   ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar6 * 4) + 0x7f)
                     == '\0' || (cVar2 = FUN_00724158(param_1), cVar2 != '\0')))))))) {
                *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8 + local_8 * 0x68) =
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
      local_8 = local_8 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  puStack_20 = &LAB_0074b264;
  puStack_24 = (undefined1 *)0x74b25c;
  FUN_004043ac(iVar3,local_28,puVar1);
  return;
}

