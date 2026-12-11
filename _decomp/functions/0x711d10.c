// rea decompile_all
// name: FUN_00711d10
// address: 0x711d10
// body: available
// range: 0x711d10-0x7120ed inclusive
// range: 0x7120f8-0x712121 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x711d2e (push 0x712122 followed by fs-segment stack chaining); handler 0x712122 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x711d41 (push 0x7120ee followed by fs-segment stack chaining); handler 0x7120ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00711d10(int param_1)

{
  bool bVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  int extraout_EDX;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int local_2c;
  int local_28;
  int local_24;
  int local_1c;
  undefined4 *local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_8 = 0;
  puStack_40 = &LAB_00712122;
  local_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_44;
  local_c = 0;
  puStack_4c = &LAB_007120ee;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x664));
  iVar4 = iVar4 + -1;
  if (-1 < iVar4) {
    do {
      cVar3 = FUN_00716f94(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar4 * 0x38),1);
      if (((cVar3 != '\0') &&
          (cVar3 = FUN_00716a58(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar4 * 0x38)),
          cVar3 != '\0')) &&
         (local_24 = FUN_00406858(*(undefined4 *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38)),
         -1 < local_24 + -1)) {
        iVar9 = 0;
        do {
          if (*(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38) + 8 + iVar9 * 0xc) ==
              0x51) {
            iVar5 = FUN_0072bbbc(param_1,*(undefined4 *)
                                          (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38) +
                                          iVar9 * 0xc));
            if ((iVar5 < *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38) + 4 +
                                 iVar9 * 0xc)) &&
               (local_18 = (undefined4 *)
                           FUN_0070c0e4(param_1,*(undefined4 *)
                                                 (*(int *)(*(int *)(param_1 + 0x664) + 4 +
                                                          iVar4 * 0x38) + iVar9 * 0xc)),
               (int)local_18[7] <= *(int *)(param_1 + 0x19c))) {
              iVar5 = FUN_0071057c(param_1,*local_18);
              if (iVar5 == 0) {
                iVar5 = (int)local_18[1] >> 0x1f;
                if (*(int *)(param_1 + 0x44) == iVar5) {
                  if ((uint)local_18[1] <= *(uint *)(param_1 + 0x40)) goto LAB_00711e79;
                }
                else if (iVar5 <= *(int *)(param_1 + 0x44)) goto LAB_00711e79;
              }
              else {
LAB_00711e79:
                local_14 = FUN_00406858(local_1c);
                iVar5 = FUN_00406858(local_18[0xc]);
                FUN_00406a34(&local_1c,PTR_DAT_00711c14,1,iVar5 + local_14);
                local_28 = FUN_00406858(local_18[0xc]);
                if (-1 < local_28 + -1) {
                  local_10 = 0;
                  do {
                    *(undefined4 *)(local_1c + (local_14 + local_10) * 4) =
                         *(undefined4 *)(local_18[0xc] + local_10 * 0xc);
                    local_10 = local_10 + 1;
                    local_28 = local_28 + -1;
                  } while (local_28 != 0);
                }
                cVar3 = FUN_00711928(param_1,*(undefined4 *)
                                              (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38
                                                       ) + iVar9 * 0xc),1);
                if (cVar3 != '\0') {
                  local_c = *(undefined4 *)
                             (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar4 * 0x38) + iVar9 * 0xc);
                  *in_FS_OFFSET = uStack_50;
                  goto LAB_007120f8;
                }
              }
            }
          }
          iVar9 = iVar9 + 1;
          local_24 = local_24 + -1;
        } while (local_24 != 0);
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  FUN_00406a34(&local_8,PTR_DAT_00711c3c,1,*(undefined4 *)(*(int *)PTR_DAT_007876d8 + 8));
  iVar4 = *(int *)(*(int *)PTR_DAT_007876d8 + 8) + -1;
  if (-1 < iVar4) {
    do {
      uVar6 = FUN_00428d5c(*(undefined4 *)PTR_DAT_007876d8,iVar4);
      *(undefined4 *)(local_8 + iVar4 * 4) = uVar6;
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  FUN_00711c64();
  local_24 = FUN_00406858(local_8);
  if (-1 < local_24 + -1) {
    iVar4 = 0;
    do {
      local_18 = *(undefined4 **)(local_8 + iVar4 * 4);
      cVar3 = FUN_00716f94(param_1,local_18[6],1);
      if ((cVar3 != '\0') && ((int)local_18[7] <= *(int *)(param_1 + 0x19c))) {
        uVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_WorkEdt_00712138);
        iVar9 = extraout_EDX;
        uVar8 = FUN_0072bbbc(param_1,*local_18);
        if ((int)uVar8 >> 0x1f == iVar9) {
          if (uVar8 < uVar7) {
LAB_00712022:
            iVar9 = FUN_0071057c(param_1,*local_18);
            if (iVar9 == 0) {
              iVar9 = (int)local_18[1] >> 0x1f;
              if (iVar9 == *(int *)(param_1 + 0x44)) {
                if ((uint)local_18[1] <= *(uint *)(param_1 + 0x40)) goto LAB_0071204e;
              }
              else if (iVar9 <= *(int *)(param_1 + 0x44)) goto LAB_0071204e;
            }
            else {
LAB_0071204e:
              cVar3 = FUN_00711928(param_1,*local_18,1);
              if (cVar3 != '\0') {
                bVar1 = false;
                local_28 = FUN_00406858(local_1c);
                if (-1 < local_28 + -1) {
                  iVar9 = 0;
                  do {
                    local_2c = FUN_00406858(local_18[0xc]);
                    if (-1 < local_2c + -1) {
                      local_10 = 0;
                      do {
                        if (*(int *)(local_1c + iVar9 * 4) ==
                            *(int *)(local_18[0xc] + local_10 * 0xc)) {
                          bVar1 = true;
                        }
                        if (bVar1) break;
                        local_10 = local_10 + 1;
                        local_2c = local_2c + -1;
                      } while (local_2c != 0);
                    }
                    if (bVar1) break;
                    iVar9 = iVar9 + 1;
                    local_28 = local_28 + -1;
                  } while (local_28 != 0);
                }
                if (!bVar1) {
                  local_c = *local_18;
                  break;
                }
              }
            }
          }
        }
        else if ((int)uVar8 >> 0x1f < iVar9) goto LAB_00712022;
      }
      iVar4 = iVar4 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  *in_FS_OFFSET = uStack_50;
LAB_007120f8:
  puVar2 = puStack_3c;
  *in_FS_OFFSET = local_44;
  puStack_3c = &LAB_00712129;
  puStack_40 = (undefined1 *)0x712113;
  FUN_00406b60(&local_1c,PTR_DAT_00711c14,puVar2);
  puStack_40 = (undefined1 *)0x712121;
  FUN_00406b60(&local_8,PTR_DAT_00711c3c);
  return;
}

