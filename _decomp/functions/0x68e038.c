// rea decompile_all
// name: FUN_0068e038
// address: 0x68e038
// body: available
// range: 0x68e038-0x68e3a6 inclusive
// range: 0x68e3b1-0x68e7d4 inclusive
// range: 0x68e7df-0x68e843 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68e058 (push 0x68e87a followed by fs-segment stack chaining); handler 0x68e87a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68e066 (push 0x68e855 followed by fs-segment stack chaining); handler 0x68e855 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68e07d (push 0x68e844 followed by fs-segment stack chaining); handler 0x68e844 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68e09f (push 0x68e3a7 followed by fs-segment stack chaining); handler 0x68e3a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68e3bc (push 0x68e7d5 followed by fs-segment stack chaining); handler 0x68e7d5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0068e038(int param_1)

{
  int *piVar1;
  uint uVar2;
  bool bVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  char cVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int iVar11;
  uint uVar12;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar13;
  bool bVar14;
  undefined **ppuVar15;
  undefined1 *puVar16;
  undefined *puVar17;
  undefined2 uVar18;
  undefined2 uStack_4a;
  undefined4 uStack_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int local_c;
  undefined1 local_8 [4];
  
  local_1c = local_8 + 4;
  local_28 = local_8 + 4;
  local_34 = local_8 + 4;
  iVar10 = 8;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_20 = &LAB_0068e87a;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_0068e855;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_c = 0;
  bVar3 = false;
  local_38 = &LAB_0068e844;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_40 = (undefined1 *)0x68e094;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c));
  local_44 = &LAB_0068e3a7;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_40 = local_8 + 4;
  (**(code **)(**(int **)(param_1 + 0x360) + 0xd8))();
  iVar10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xfc));
  if (-1 < iVar10 + -1) {
    iVar11 = 0;
    uVar13 = true;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      piVar7 = (int *)FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,
                                   *(undefined4 *)
                                    (*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + iVar11 * 0x18));
      FUN_004056e8(piVar7[0xb],&DAT_0068e890);
      if ((bool)uVar13) {
        (**(code **)(**(int **)(param_1 + 0x360) + 0xd4))(*(int **)(param_1 + 0x360),0,piVar7);
        uVar18 = (undefined2)piVar7[2];
        puVar17 = &DAT_0068e89c;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + 4 + iVar11 * 0x18),
                     &local_20);
        ppuVar15 = &PTR_LAB_005dbbd3_3_0068e8a8;
        puVar16 = local_20;
        FUN_0040565c(&local_1c,4);
        puVar4 = local_1c;
        iVar8 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
        iVar9 = **(int **)(iVar8 + 8);
        (**(code **)(iVar9 + 0x38))
                  (*(int **)(iVar8 + 8),puVar4,iVar9,ppuVar15,puVar16,puVar17,uVar18);
        if (piVar7[4] < 0) {
          iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
          (**(code **)(**(int **)(iVar9 + 8) + 0x38))(*(int **)(iVar9 + 8),&DAT_0068e8b4);
        }
        else {
          FUN_0040d0a8(piVar7[4],&local_24);
          uVar5 = local_24;
          iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
          (**(code **)(**(int **)(iVar9 + 8) + 0x38))(*(int **)(iVar9 + 8),uVar5);
        }
        iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
        (**(code **)(**(int **)(iVar9 + 8) + 0x38))(*(int **)(iVar9 + 8),0);
        iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
        (**(code **)(**(int **)(iVar9 + 8) + 0x38))(*(int **)(iVar9 + 8),0);
        cVar6 = FUN_00698dc0(*(undefined4 *)PTR_DAT_007871f4,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_00786c48 + 0xfc) + iVar11 * 0x18));
        if (cVar6 == '\0') {
          iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
          (**(code **)(**(int **)(iVar9 + 8) + 0x38))(*(int **)(iVar9 + 8),&DAT_0068e8d0);
        }
        else {
          iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
          (**(code **)(**(int **)(iVar9 + 8) + 0x38))(*(int **)(iVar9 + 8),&DAT_0068e8c4);
        }
        iVar9 = FUN_006ac5d4(*(undefined4 *)PTR_DAT_00786c48,piVar7[0x1b]);
        if (iVar9 == 0) {
          iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
          piVar1 = *(int **)(iVar9 + 8);
          FUN_004055e8(&local_2c,&DAT_0068e8e0,piVar7[0x20]);
          (**(code **)(*piVar1 + 0x38))(piVar1,local_2c);
        }
        else {
          iVar8 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
          piVar1 = *(int **)(iVar8 + 8);
          FUN_004055e8(&local_28,*(undefined4 *)(iVar9 + 4),piVar7[0x20]);
          (**(code **)(*piVar1 + 0x38))(piVar1,local_28);
        }
        iVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimalID_0068e8ec);
        if (extraout_EDX == 0) {
          if (iVar9 != 0) {
LAB_0068e354:
            iVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimalID_0068e8ec);
            if (*piVar7 >> 0x1f == extraout_EDX_00 && *piVar7 == iVar9) {
              bVar3 = true;
              FUN_00556a24(*(undefined4 *)(param_1 + 0x360),local_c);
            }
          }
        }
        else if (0 < extraout_EDX) goto LAB_0068e354;
        local_c = local_c + 1;
      }
      iVar11 = iVar11 + 1;
      iVar10 = iVar10 + -1;
      uVar13 = iVar10 == 0;
    } while (!(bool)uVar13);
  }
  puVar4 = local_40;
  *in_FS_OFFSET = uStack_48;
  local_44 = &LAB_0068e7d5;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_40 = local_8 + 4;
  iVar10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4),0,puVar4);
  if (-1 < iVar10 + -1) {
    uVar12 = 0;
    do {
      bVar14 = (uVar12 & 0x7fffffff) == 0;
      FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + uVar12 * 0x90),
                   &DAT_0068e890);
      if ((bVar14) && (0 < *(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x1c + uVar12 * 0x90)))
      {
        uVar2 = *(uint *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + uVar12 * 0x90);
        iVar9 = (int)uVar2 >> 0x1f;
        iVar11 = *(int *)(*(int *)PTR_DAT_00786c48 + 0x5c);
        if (iVar9 == iVar11) {
          if (uVar2 <= *(uint *)(*(int *)PTR_DAT_00786c48 + 0x58)) {
LAB_0068e44b:
            FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
            if (((*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4a + uVar12 * 0x90) == '\0')
                || (*PTR_DAT_00787470 != '\0')) &&
               ((*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x50 + uVar12 * 0x90) < 1 ||
                (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x49 + uVar12 * 0x90) != '\0')))
               ) {
              (**(code **)(**(int **)(param_1 + 0x360) + 0xd4))
                        (*(int **)(param_1 + 0x360),0,
                         *(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar12 * 0x90);
              if (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4a + uVar12 * 0x90) == '\0')
              {
                iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
                (**(code **)(**(int **)(iVar11 + 8) + 0x38))
                          (*(int **)(iVar11 + 8),
                           *(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + uVar12 * 0x90));
              }
              else {
                iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
                uVar18 = (undefined2)*(undefined4 *)(iVar11 + 8);
                uStack_4a = (undefined2)((uint)*(undefined4 *)(iVar11 + 8) >> 0x10);
                FUN_004055e8(&local_30,&DAT_0068e90c,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + uVar12 * 0x90));
                (**(code **)(*(int *)CONCAT22(uStack_4a,uVar18) + 0x38))
                          ((int *)CONCAT22(uStack_4a,uVar18),local_30);
              }
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + uVar12 * 0x90),
                           &local_34);
              uVar18 = SUB42(local_34,0);
              iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar11 + 8) + 0x38))(*(int **)(iVar11 + 8),uVar18);
              FUN_0040f848(s_0_0000_0068e91c,&local_38);
              uVar18 = SUB42(local_38,0);
              iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar11 + 8) + 0x38))(*(int **)(iVar11 + 8),uVar18);
              FUN_0040f848(s_0_0000_0068e91c,&local_3c);
              uVar18 = (undefined2)local_3c;
              iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar11 + 8) + 0x38))(*(int **)(iVar11 + 8),uVar18);
              iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar11 + 8) + 0x38))(*(int **)(iVar11 + 8),0);
              iVar11 = FUN_006ac5d4(*(undefined4 *)PTR_DAT_00786c48,
                                    *(undefined4 *)
                                     (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x6c + uVar12 * 0x90)
                                   );
              if (iVar11 == 0) {
                iVar11 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
                uVar18 = (undefined2)*(undefined4 *)(iVar11 + 8);
                uStack_4a = (undefined2)((uint)*(undefined4 *)(iVar11 + 8) >> 0x10);
                FUN_004055e8(&local_44,&DAT_0068e8e0,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar12 * 0x90));
                (**(code **)(*(int *)CONCAT22(uStack_4a,uVar18) + 0x38))
                          ((int *)CONCAT22(uStack_4a,uVar18),local_44);
              }
              else {
                iVar9 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_c);
                uVar18 = (undefined2)*(undefined4 *)(iVar9 + 8);
                uStack_4a = (undefined2)((uint)*(undefined4 *)(iVar9 + 8) >> 0x10);
                FUN_004055e8(&local_40,*(undefined4 *)(iVar11 + 4),
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar12 * 0x90));
                (**(code **)(*(int *)CONCAT22(uStack_4a,uVar18) + 0x38))
                          ((int *)CONCAT22(uStack_4a,uVar18),local_40);
              }
              if ((!bVar3) && (iVar11 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x360)), iVar11 == 0)
                 ) {
                iVar11 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                   (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimalID_0068e8ec);
                if (extraout_EDX_01 == 0) {
                  if (iVar11 != 0) {
LAB_0068e772:
                    iVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimalID_0068e8ec
                                      );
                    iVar11 = *(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar12 * 0x90);
                    if (iVar11 >> 0x1f == extraout_EDX_02 && iVar11 == iVar9) {
                      bVar3 = true;
                      FUN_00556a24(*(undefined4 *)(param_1 + 0x360),local_c);
                    }
                  }
                }
                else if (0 < extraout_EDX_01) goto LAB_0068e772;
              }
              local_c = local_c + 1;
            }
          }
        }
        else if (iVar9 <= iVar11) goto LAB_0068e44b;
      }
      uVar12 = uVar12 + 1;
      iVar10 = iVar10 + -1;
    } while (iVar10 != 0);
  }
  *in_FS_OFFSET = uStack_48;
  local_40 = (undefined1 *)0x68e7f3;
  iVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WoAnimalID_0068e8ec);
  if ((extraout_EDX_03 == 0) && (iVar10 == 0)) {
    local_40 = (undefined1 *)0x68e80d;
    FUN_00556a24(*(undefined4 *)(param_1 + 0x360),0);
  }
  local_40 = (undefined1 *)0x68e822;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x360),0);
  puVar4 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_0068e84b;
  local_38 = (undefined1 *)0x68e843;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x360) + 0x22c),local_3c,puVar4);
  return;
}

