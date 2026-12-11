// rea decompile_all
// name: FUN_006af230
// address: 0x6af230
// body: available
// range: 0x6af230-0x6af5d9 inclusive
// range: 0x6af5f5-0x6af5fe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6af259 (push 0x6af5da followed by fs-segment stack chaining); handler 0x6af5da lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_006af230(int param_1)

{
  int *piVar1;
  byte bVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar6;
  float10 fVar7;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_c;
  byte local_5;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = 0;
  bVar2 = 0;
  if (*(char *)(param_1 + 0x1bc) == '\0') {
    puStack_28 = &LAB_006af5da;
    uStack_2c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2c;
    local_c = FUN_00406858(*(undefined4 *)(param_1 + 0x10));
    if (-1 < local_c + -1) {
      iVar5 = 0;
      do {
        fVar6 = in_ST0;
        fVar7 = in_ST1;
        if (*(char *)(*(int *)(param_1 + 0x10) + 9 + iVar5 * 0x28) == '\x01') {
          fVar6 = in_ST1;
          fVar7 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          in_ST7 = in_ST6;
          if (in_ST0 < (float10)*(double *)(*(int *)(param_1 + 0x10) + 0x10 + iVar5 * 0x28))
          goto LAB_006af2cb;
          FUN_006e23a0(PTR_DAT_006cc7a8,s_beginHighHarvest_006af608,0);
          bVar2 = FUN_006a0124(param_1,*(undefined4 *)
                                        (*(int *)(*(int *)(param_1 + 0x10) + 4 + iVar5 * 0x28) +
                                        0x1c),
                               *(undefined1 *)(*(int *)(param_1 + 0x10) + iVar5 * 0x28));
          local_5 = bVar2 | local_5;
          in_ST0 = fVar6;
          in_ST1 = fVar7;
        }
        else {
LAB_006af2cb:
          in_ST1 = fVar7;
          if (*(char *)(*(int *)(param_1 + 0x10) + 9 + iVar5 * 0x28) == '\0') {
            cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoFeedHigh_006af620);
            in_ST1 = fVar7;
            if (cVar3 != '\0') {
              cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_CoinsBuyFeed_006af640);
              if ((cVar3 != '\0') && (*(int *)(*(int *)(param_1 + 0x10) + 0x18 + iVar5 * 0x28) < 1))
              {
                cVar3 = FUN_0069fd68(param_1,*(undefined4 *)
                                              (*(int *)(*(int *)(param_1 + 0x10) + 4 + iVar5 * 0x28)
                                              + 0x1c),5,1);
                if (cVar3 != '\0') {
                  piVar1 = (int *)(*(int *)(param_1 + 0x10) + 0x18 + iVar5 * 0x28);
                  *piVar1 = *piVar1 + 1;
                  local_5 = 1;
                }
              }
              cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_DQBuyFeed_006af660);
              if ((cVar3 != '\0') && (*(int *)(*(int *)(param_1 + 0x10) + 0x18 + iVar5 * 0x28) < 1))
              {
                cVar3 = FUN_0069fd68(param_1,*(undefined4 *)
                                              (*(int *)(*(int *)(param_1 + 0x10) + 4 + iVar5 * 0x28)
                                              + 0x1c),1,1);
                if (cVar3 != '\0') {
                  piVar1 = (int *)(*(int *)(param_1 + 0x10) + 0x18 + iVar5 * 0x28);
                  *piVar1 = *piVar1 + 1;
                  local_5 = 1;
                }
              }
              in_ST0 = fVar6;
              in_ST1 = fVar7;
              if (0 < *(int *)(*(int *)(param_1 + 0x10) + 0x18 + iVar5 * 0x28)) {
                cVar3 = FUN_006a044c(param_1,*(undefined4 *)
                                              (*(int *)(*(int *)(param_1 + 0x10) + 4 + iVar5 * 0x28)
                                              + 0x1c),
                                     *(undefined1 *)(*(int *)(param_1 + 0x10) + iVar5 * 0x28));
                in_ST0 = fVar6;
                in_ST1 = fVar7;
                if (cVar3 != '\0') {
                  in_ST1 = in_ST2;
                  in_ST2 = in_ST3;
                  in_ST3 = in_ST4;
                  in_ST4 = in_ST5;
                  in_ST5 = in_ST6;
                  FUN_006dd1dc(PTR_DAT_006cc7a8);
                  FUN_004ad568();
                  in_ST6 = in_ST5;
                  in_ST7 = in_ST5;
                  uVar4 = FUN_0043d9a8();
                  *(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c + iVar5 * 0x28) = uVar4;
                  local_5 = 1;
                  in_ST0 = fVar7;
                  if (iVar5 == 0) {
                    if (*(int *)(param_1 + 0x110) < 1) {
                      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                         &PTR_LAB_0075003f_2_006af678);
                      in_ST0 = fVar7;
                      if (((cVar3 != '\0') && (0 < *(int *)(param_1 + 0x114))) &&
                         (*(int *)(*(int *)(param_1 + 0x10) + 0x1c) <= *(int *)(param_1 + 0x114))) {
                        FUN_006a0b58(param_1,*(undefined4 *)
                                              (*(int *)(*(int *)(param_1 + 0x10) + 4) + 0x1c),
                                     **(undefined1 **)(param_1 + 0x10),0,
                                     (short)*(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c));
                        in_ST0 = fVar7;
                      }
                    }
                    else {
                      FUN_006a0b58(param_1,*(undefined4 *)
                                            (*(int *)(*(int *)(param_1 + 0x10) + 4) + 0x1c),
                                   **(undefined1 **)(param_1 + 0x10),1,
                                   (short)*(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c));
                      in_ST0 = fVar7;
                    }
                  }
                }
              }
              goto LAB_006af5c6;
            }
          }
          in_ST0 = fVar6;
          if ((iVar5 == 0) && (*(char *)(*(int *)(param_1 + 0x10) + 9) == '\x01')) {
            cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_006af678)
            ;
            in_ST0 = fVar6;
            if (cVar3 != '\0') {
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = in_ST7;
              FUN_006dd1dc(PTR_DAT_006cc7a8);
              in_ST7 = in_ST6;
              if (fVar6 < (float10)*(double *)(*(int *)(param_1 + 0x10) + 0x10)) {
                in_ST0 = in_ST1;
                in_ST1 = in_ST2;
                in_ST2 = in_ST3;
                in_ST3 = in_ST4;
                in_ST4 = in_ST5;
                in_ST5 = in_ST6;
                FUN_006dd1dc(PTR_DAT_006cc7a8);
                FUN_004ad568();
                in_ST6 = in_ST5;
                in_ST7 = in_ST5;
                uVar4 = FUN_0043d9a8();
                *(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c) = uVar4;
                if (*(int *)(param_1 + 0x110) < 1) {
                  if ((0 < *(int *)(param_1 + 0x114)) &&
                     (*(int *)(*(int *)(param_1 + 0x10) + 0x1c) <= *(int *)(param_1 + 0x114))) {
                    FUN_006a0b58(param_1,*(undefined4 *)
                                          (*(int *)(*(int *)(param_1 + 0x10) + 4) + 0x1c),
                                 **(undefined1 **)(param_1 + 0x10),0,
                                 (short)*(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c));
                  }
                }
                else {
                  FUN_006a0b58(param_1,*(undefined4 *)
                                        (*(int *)(*(int *)(param_1 + 0x10) + 4) + 0x1c),
                               **(undefined1 **)(param_1 + 0x10),1,
                               (short)*(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c));
                }
              }
            }
          }
        }
LAB_006af5c6:
        iVar5 = iVar5 + 1;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
    *in_FS_OFFSET = uStack_2c;
    bVar2 = local_5;
  }
  return bVar2;
}

