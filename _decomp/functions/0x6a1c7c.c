// rea decompile_all
// name: FUN_006a1c7c
// address: 0x6a1c7c
// body: available
// range: 0x6a1c7c-0x6a2079 inclusive
// range: 0x6a2084-0x6a208d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a1c94 (push 0x6a207a followed by fs-segment stack chaining); handler 0x6a207a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_006a1c7c(void)

{
  int *piVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar9;
  int in_stack_00000004;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 local_5;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = 0;
  puStack_28 = &LAB_006a207a;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoGoldAnimal_006a2094);
  if (cVar3 == '\0') {
    *in_FS_OFFSET = uStack_2c;
  }
  else {
    if (0 < *(int *)(*(int *)(in_stack_00000004 + -4) + 0xc4)) {
      iVar4 = FUN_006a1774(&DAT_006a20bc);
      if (iVar4 < 1) {
        iVar4 = FUN_006a1830(&DAT_006a20bc);
        if (0 < iVar4) {
          FUN_006a0e04(*(undefined4 *)(in_stack_00000004 + -4),iVar4,
                       *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xc4));
          *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xc4) = 0;
          local_5 = 1;
        }
      }
      else {
        iVar4 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xfc));
        if (-1 < iVar4 + -1) {
          iVar7 = 0;
          uVar9 = 1;
LAB_006a1d05:
          iVar5 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,
                               *(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) + iVar7 * 0x18));
          FUN_004056e8(*(undefined4 *)(iVar5 + 0x2c),&DAT_006a20bc);
          if (((!(bool)uVar9) ||
              (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) + 4 + iVar7 * 0x18) < 1))
             || (cVar3 = FUN_00698dc0(*(undefined4 *)PTR_DAT_007871f4,
                                      *(undefined4 *)
                                       (*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) +
                                       iVar7 * 0x18)), cVar3 != '\0')) goto LAB_006a1e48;
          uVar2 = *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) + iVar7 * 0x18);
          cVar3 = FUN_006a6394(*(undefined4 *)(in_stack_00000004 + -4),uVar2,0xffffffff);
          if (cVar3 == '\0') goto LAB_006a1e48;
          iVar6 = FUN_006a5da8(*(undefined4 *)(in_stack_00000004 + -4),uVar2);
          iVar5 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0xc4);
          iVar8 = *(int *)(iVar6 + 4);
          if (iVar8 < iVar5) {
            if (-1 < iVar8 + -1) {
              do {
                FUN_006a6d04(*(undefined4 *)(in_stack_00000004 + -4),uVar2,1);
                iVar8 = iVar8 + -1;
              } while (iVar8 != 0);
            }
            piVar1 = (int *)(*(int *)(in_stack_00000004 + -4) + 0xc4);
            *piVar1 = *piVar1 - *(int *)(iVar6 + 4);
            *(undefined4 *)(iVar6 + 4) = 0;
            local_5 = 1;
            goto LAB_006a1e48;
          }
          if (-1 < iVar5 + -1) {
            do {
              FUN_006a6d04(*(undefined4 *)(in_stack_00000004 + -4),uVar2,1);
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          *(int *)(iVar6 + 4) =
               *(int *)(iVar6 + 4) - *(int *)(*(int *)(in_stack_00000004 + -4) + 0xc4);
          *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xc4) = 0;
          local_5 = 1;
        }
      }
    }
LAB_006a1e96:
    if (0 < *(int *)(*(int *)(in_stack_00000004 + -4) + 200)) {
      iVar4 = FUN_006a1774(&DAT_006a20cc);
      if (iVar4 < 1) {
        iVar4 = FUN_006a1830(&DAT_006a20cc);
        if (0 < iVar4) {
          FUN_006a0e04(*(undefined4 *)(in_stack_00000004 + -4),iVar4,
                       *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 200));
          *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 200) = 0;
          local_5 = 1;
        }
      }
      else {
        iVar4 = FUN_00406858(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0xfc));
        if (-1 < iVar4 + -1) {
          iVar7 = 0;
          uVar9 = 1;
LAB_006a1edf:
          iVar5 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,
                               *(undefined4 *)
                                (*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) + iVar7 * 0x18));
          FUN_004056e8(*(undefined4 *)(iVar5 + 0x2c),&DAT_006a20cc);
          if (((!(bool)uVar9) ||
              (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) + 4 + iVar7 * 0x18) < 1))
             || (cVar3 = FUN_00698dc0(*(undefined4 *)PTR_DAT_007871f4,
                                      *(undefined4 *)
                                       (*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) +
                                       iVar7 * 0x18)), cVar3 != '\0')) goto LAB_006a2022;
          uVar2 = *(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0xfc) + iVar7 * 0x18);
          cVar3 = FUN_006a6394(*(undefined4 *)(in_stack_00000004 + -4),uVar2,0xffffffff);
          if (cVar3 == '\0') goto LAB_006a2022;
          iVar6 = FUN_006a5da8(*(undefined4 *)(in_stack_00000004 + -4),uVar2);
          iVar5 = *(int *)(*(int *)(in_stack_00000004 + -4) + 200);
          iVar8 = *(int *)(iVar6 + 4);
          if (iVar8 < iVar5) {
            if (-1 < iVar8 + -1) {
              do {
                FUN_006a6d04(*(undefined4 *)(in_stack_00000004 + -4),uVar2,1);
                iVar8 = iVar8 + -1;
              } while (iVar8 != 0);
            }
            piVar1 = (int *)(*(int *)(in_stack_00000004 + -4) + 200);
            *piVar1 = *piVar1 - *(int *)(iVar6 + 4);
            *(undefined4 *)(iVar6 + 4) = 0;
            local_5 = 1;
            goto LAB_006a2022;
          }
          if (-1 < iVar5 + -1) {
            do {
              FUN_006a6d04(*(undefined4 *)(in_stack_00000004 + -4),uVar2,1);
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          *(int *)(iVar6 + 4) =
               *(int *)(iVar6 + 4) - *(int *)(*(int *)(in_stack_00000004 + -4) + 200);
          *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 200) = 0;
          local_5 = 1;
        }
      }
    }
LAB_006a2070:
    *in_FS_OFFSET = uStack_2c;
  }
  return local_5;
LAB_006a1e48:
  iVar7 = iVar7 + 1;
  iVar4 = iVar4 + -1;
  uVar9 = 0;
  if (iVar4 == 0) goto LAB_006a1e96;
  goto LAB_006a1d05;
LAB_006a2022:
  iVar7 = iVar7 + 1;
  iVar4 = iVar4 + -1;
  uVar9 = 0;
  if (iVar4 == 0) goto LAB_006a2070;
  goto LAB_006a1edf;
}

