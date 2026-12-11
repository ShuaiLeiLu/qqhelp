// rea decompile_all
// name: FUN_006fdffc
// address: 0x6fdffc
// body: available
// range: 0x6fdffc-0x6fe10c inclusive
// range: 0x6fe117-0x6fe4bd inclusive
// range: 0x6fe4d9-0x6fe506 inclusive
// range: 0x6fe511-0x6fe540 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe01d (push 0x6fe541 followed by fs-segment stack chaining); handler 0x6fe541 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe02b (push 0x6fe507 followed by fs-segment stack chaining); handler 0x6fe507 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe066 (push 0x6fe10d followed by fs-segment stack chaining); handler 0x6fe10d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe145 (push 0x6fe4cf followed by fs-segment stack chaining); handler 0x6fe4cf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe153 (push 0x6fe4be followed by fs-segment stack chaining); handler 0x6fe4be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006fdffc(int param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int iVar9;
  int local_c;
  undefined1 local_8 [4];
  
  local_20 = local_8 + 4;
  local_2c = local_8 + 4;
  iVar8 = 5;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_24 = &LAB_006fe541;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006fe507;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6fe03c;
  iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x134));
  iVar8 = 0;
  if (-1 < iVar4 + -1) {
    local_c = 0;
    iVar9 = iVar4;
    do {
      puStack_3c = &LAB_006fe10d;
      uStack_40 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_40;
      puStack_44 = (undefined1 *)0x6fe083;
      puStack_38 = local_8 + 4;
      iVar5 = FUN_00406858(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 0xa0)
                          );
      if (iVar5 == 0) {
        puStack_44 = (undefined1 *)0x6fe09b;
        FUN_006ef1b8(*(undefined4 *)(*(int *)(param_1 + 0x134) + local_c * 4));
        puStack_44 = &LAB_006fe558;
        puStack_48 = *(undefined1 **)(*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 0x18);
        puStack_4c = &DAT_006fe570;
        FUN_0040565c(local_8 + -0x14,3);
        puStack_44 = (undefined1 *)0x6fe0d1;
        FUN_006d29f8(PTR_DAT_006cc754,unaff_EDI);
      }
      puStack_44 = (undefined1 *)0x6fe0eb;
      iVar5 = FUN_00406858(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 0xc0)
                          );
      if (iVar5 == 0) {
        puStack_44 = (undefined1 *)0x6fe103;
        FUN_006f247c(*(undefined4 *)(*(int *)(param_1 + 0x134) + local_c * 4));
      }
      *in_FS_OFFSET = uStack_40;
      local_c = local_c + 1;
      iVar9 = iVar9 + -1;
    } while (iVar9 != 0);
  }
  if (-1 < iVar4 + -1) {
    local_c = 0;
    iVar9 = iVar4;
    do {
      puStack_3c = &LAB_006fe4cf;
      uStack_40 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_40;
      puStack_48 = &LAB_006fe4be;
      puStack_4c = (undefined *)*in_FS_OFFSET;
      *in_FS_OFFSET = &puStack_4c;
      if ((*PTR_DAT_007867dc != '\0') ||
         (puStack_44 = local_8 + 4, puStack_38 = local_8 + 4, *(char *)(param_1 + 0x668) != '\0')) {
        puStack_44 = local_8 + 4;
        puStack_38 = local_8 + 4;
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_40;
        break;
      }
      while (*(char *)(param_1 + 0x140) != '\0') {
        FUN_006ccbd0(PTR_DAT_006cc700,200);
      }
      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ScanFriendRest_006fe578);
      if (cVar3 != '\0') {
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ScanFriendNum_006fe59c);
        iVar5 = FUN_0040649c(iVar8,iVar8 >> 0x1f);
        if (((extraout_EDX == 0) && (iVar5 == 0)) && (iVar8 != 0)) {
          iVar8 = iVar8 + 1;
          FUN_0040343c();
          uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ScanFriendRestH_006fe5bc);
          iVar5 = FUN_00403acc(uVar6 - 0xf,extraout_EDX_00 - (uint)(uVar6 < 0xf));
          (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ScanFriendNum_006fe59c,&local_28,
                     &DAT_006fe5e0);
          FUN_0040d0a8(iVar5 + 0xf,&local_30);
          FUN_00405b74(&local_2c,local_30);
          FUN_00405c68(&local_24,5);
          FUN_00405564(&local_20,local_24);
          FUN_006d28f8(PTR_DAT_006cc754,local_20,0xff);
          FUN_006ccbd0(PTR_DAT_006cc700,(iVar5 + 0xf) * 1000);
        }
      }
      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LowLevel_006fe604);
      if (cVar3 == '\0') {
LAB_006fe2fd:
        iVar8 = *(int *)(*(int *)(param_1 + 0x134) + local_c * 4);
        if ((((*(char *)(iVar8 + 0xb0) != '\0') || (*(char *)(iVar8 + 0xb1) != '\0')) ||
            ((iVar8 = FUN_00406858(*(undefined4 *)(iVar8 + 0xa0)), iVar8 == 0 ||
             (*(double *)(*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 0xb8) ==
              (double)_DAT_006fe634)))) ||
           ((iVar8 = *(int *)(*(int *)(param_1 + 0x134) + local_c * 4),
            *(double *)(iVar8 + 200) == (double)_DAT_006fe634 &&
            (cVar3 = FUN_006f448c(iVar8), cVar3 != '\0')))) {
          iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NCOneKeySet_006fe63c);
          if ((extraout_EDX_02 == 0 && iVar8 == 2) ||
             (iVar8 = FUN_00406858(*(undefined4 *)
                                    (*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 0xa0)),
             iVar8 != 0)) {
            iVar8 = *(int *)(*(int *)(param_1 + 0x134) + local_c * 4);
            if ((*(char *)(iVar8 + 0xb0) != '\0') ||
               (iVar8 = FUN_00406858(*(undefined4 *)(iVar8 + 0xa0)), iVar8 == 0)) {
              FUN_006ccbd0(PTR_DAT_006cc700,1000);
              puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x134) + local_c * 4);
              (**(code **)*puVar1)(puVar1,0);
            }
          }
          else {
            FUN_006ccbd0(PTR_DAT_006cc700,1000);
            puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x134) + local_c * 4);
            (**(code **)*puVar1)(puVar1,0);
          }
          if ((*(int *)(param_1 + 0x65c) < 3) &&
             ((*(char *)(*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 0xb1) != '\0' ||
              ((iVar8 = *(int *)(*(int *)(param_1 + 0x134) + local_c * 4),
               *(double *)(iVar8 + 200) == (double)_DAT_006fe634 &&
               (cVar3 = FUN_006f448c(iVar8), cVar3 != '\0')))))) {
            (**(code **)(**(int **)(*(int *)(param_1 + 0x134) + local_c * 4) + 4))();
          }
        }
        *in_FS_OFFSET = puStack_4c;
        if (*(int *)(param_1 + 0x138) < local_c) {
          *(int *)(param_1 + 0x138) = local_c;
        }
        return;
      }
      uVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LowLevelNum_006fe61c);
      uVar6 = *(uint *)(*(int *)(*(int *)(param_1 + 0x134) + local_c * 4) + 100);
      iVar5 = (int)uVar6 >> 0x1f;
      if (iVar5 == extraout_EDX_01) {
        if (uVar7 <= uVar6) goto LAB_006fe2fd;
      }
      else if (extraout_EDX_01 <= iVar5) goto LAB_006fe2fd;
      FUN_00404cfc(extraout_EDX_01,uVar7);
      *in_FS_OFFSET = uStack_40;
      local_c = local_c + 1;
      iVar9 = iVar9 + -1;
    } while (iVar9 != 0);
  }
  puVar2 = local_20;
  *(int *)(param_1 + 0x138) = iVar4;
  *(undefined1 *)(DAT_0078dc08 + 0x668) = 1;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006fe548;
  local_24 = (undefined1 *)0x6fe526;
  FUN_004052dc(&local_30,local_28,puVar2);
  local_24 = (undefined1 *)0x6fe533;
  FUN_00405a00(&local_2c,3);
  local_24 = (undefined1 *)0x6fe540;
  FUN_00405300(&local_20,2);
  return;
}

