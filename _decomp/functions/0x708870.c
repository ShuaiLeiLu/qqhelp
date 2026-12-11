// rea decompile_all
// name: FUN_00708870
// address: 0x708870
// body: available
// range: 0x708870-0x708bcb inclusive
// range: 0x708be7-0x708c11 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x708890 (push 0x708c12 followed by fs-segment stack chaining); handler 0x708c12 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70889e (push 0x708bdd followed by fs-segment stack chaining); handler 0x708bdd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7088f3 (push 0x708bcc followed by fs-segment stack chaining); handler 0x708bcc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00708870(int param_1)

{
  uint uVar1;
  undefined4 *puVar2;
  bool bVar3;
  undefined1 *puVar4;
  char cVar5;
  undefined4 uVar6;
  int *piVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar12;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar11 = 6;
  do {
    iVar11 = iVar11 + -1;
  } while (iVar11 != 0);
  local_20 = &LAB_00708c12;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_00708bdd;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x7088b5;
  cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SeedsAutoSale_00708c24);
  puVar4 = local_1c;
  if (cVar5 == '\0') {
    *in_FS_OFFSET = local_30;
    *in_FS_OFFSET = local_24;
    local_1c = &LAB_00708c19;
    local_20 = (undefined1 *)0x708c01;
    FUN_00405300(&local_34,6,puVar4);
    local_20 = (undefined1 *)0x708c09;
    FUN_004059e8(&local_1c);
    local_20 = (undefined1 *)0x708c11;
    FUN_004052dc((int)register0x00000010 + -0x18);
    return;
  }
  bVar3 = false;
  local_34 = (undefined1 *)0x7088d6;
  uVar6 = FUN_0040437c(PTR_PTR_00426744,1);
  local_34 = (undefined1 *)0x7088e5;
  piVar7 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_38 = &LAB_00708bcc;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  iVar11 = FUN_00406858(*(undefined4 *)(param_1 + 0x13c));
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NC_SeedsSale_00708c44,&local_1c);
  FUN_00405564((int)register0x00000010 + -0x18,local_1c);
  FUN_0042b0d4(uVar6,unaff_EDI);
  iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SeedsKeepLow_00708c64);
  if (extraout_EDX == 0) {
    if (iVar8 == 0) {
LAB_00708a72:
      bVar3 = false;
      if (-1 < iVar11 + -1) {
        iVar8 = 0;
        bVar3 = false;
        do {
          uVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SeedsKeepLow_00708c64);
          uVar1 = *(uint *)(*(int *)(param_1 + 0x13c) + 4 + iVar8 * 8);
          uVar12 = (int)uVar1 >> 0x1f == extraout_EDX_01;
          if ((bool)uVar12) {
            uVar12 = uVar1 == uVar9;
            if (uVar9 < uVar1) {
LAB_00708abf:
              FUN_0040d0a8(**(undefined4 **)(*(int *)(param_1 + 0x13c) + iVar8 * 8),&local_2c);
              FUN_0042a880(uVar6,local_2c,&local_28);
              FUN_004056e8(local_28,&DAT_00708c88);
              if (((((bool)uVar12) && (**(int **)(*(int *)(param_1 + 0x13c) + iVar8 * 8) != 0x28))
                  && ((cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                          u_ExceptMillSeeds_00708c90), cVar5 == '\0' ||
                      ((iVar10 = *(int *)(*(int *)(param_1 + 0x13c) + iVar8 * 8),
                       *(char *)(iVar10 + 0x1c) == '\0' && (*(char *)(iVar10 + 0x1d) == '\0'))))))
                 && (puVar2 = *(undefined4 **)(*(int *)(param_1 + 0x13c) + iVar8 * 8),
                    *(char *)((int)puVar2 + 0x25) == '\0')) {
                FUN_0040d0a8(*puVar2,&local_30);
                (**(code **)(*piVar7 + 0x38))(piVar7,local_30);
                bVar3 = true;
              }
            }
          }
          else if (extraout_EDX_01 < (int)uVar1 >> 0x1f) goto LAB_00708abf;
          iVar8 = iVar8 + 1;
          iVar11 = iVar11 + -1;
        } while (iVar11 != 0);
      }
      iVar11 = (**(code **)(*piVar7 + 0x14))();
      if (0 < iVar11) {
        FUN_0042a4a4(piVar7,&local_34);
        FUN_00708cb0(param_1,local_34);
      }
      goto LAB_00708b88;
    }
  }
  else if (extraout_EDX < 1) goto LAB_00708a72;
  if (-1 < iVar11 + -1) {
    iVar8 = 0;
    bVar3 = false;
    do {
      uVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SeedsKeepLow_00708c64);
      uVar1 = *(uint *)(*(int *)(param_1 + 0x13c) + 4 + iVar8 * 8);
      uVar12 = (int)uVar1 >> 0x1f == extraout_EDX_00;
      if ((bool)uVar12) {
        uVar12 = uVar1 == uVar9;
        if (uVar9 < uVar1) {
LAB_007089aa:
          FUN_0040d0a8(**(undefined4 **)(*(int *)(param_1 + 0x13c) + iVar8 * 8),&local_24);
          FUN_0042a880(uVar6,local_24,&local_20);
          FUN_004056e8(local_20,&DAT_00708c88);
          if ((((bool)uVar12) && (**(int **)(*(int *)(param_1 + 0x13c) + iVar8 * 8) != 0x28)) &&
             (((cVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                   u_ExceptMillSeeds_00708c90), cVar5 == '\0' ||
               ((iVar10 = *(int *)(*(int *)(param_1 + 0x13c) + iVar8 * 8),
                *(char *)(iVar10 + 0x1c) == '\0' && (*(char *)(iVar10 + 0x1d) == '\0')))) &&
              (puVar2 = *(undefined4 **)(*(int *)(param_1 + 0x13c) + iVar8 * 8),
              *(char *)((int)puVar2 + 0x25) == '\0')))) {
            iVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SeedsKeepLow_00708c64);
            FUN_006fff40(param_1,*puVar2,
                         *(int *)(*(int *)(param_1 + 0x13c) + 4 + iVar8 * 8) - iVar10);
            bVar3 = true;
          }
        }
      }
      else if (extraout_EDX_00 < (int)uVar1 >> 0x1f) goto LAB_007089aa;
      iVar8 = iVar8 + 1;
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
  }
LAB_00708b88:
  puVar4 = local_34;
  *in_FS_OFFSET = uStack_3c;
  local_34 = &DAT_00708bd3;
  puStack_38 = (undefined1 *)0x708b9d;
  FUN_004043ac(piVar7,uStack_3c,puVar4);
  puStack_38 = (undefined1 *)0x708ba5;
  FUN_004043ac(uVar6);
  puStack_38 = (undefined1 *)0x708bb1;
  FUN_0072bc60(DAT_0078dc08,0);
  *(undefined1 *)(DAT_0078dc08 + 0x657) = 0;
  if (bVar3) {
    puStack_38 = (undefined1 *)0x708bcb;
    FUN_006fc5f0(param_1);
  }
  return;
}

