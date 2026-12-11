// rea decompile_all
// name: FUN_0070049c
// address: 0x70049c
// body: available
// range: 0x70049c-0x70092a inclusive
// range: 0x700946-0x700970 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7004bc (push 0x700971 followed by fs-segment stack chaining); handler 0x700971 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7004ca (push 0x70093c followed by fs-segment stack chaining); handler 0x70093c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70052f (push 0x70092b followed by fs-segment stack chaining); handler 0x70092b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070049c(int param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  bool bVar4;
  undefined1 *puVar5;
  char cVar6;
  undefined4 uVar7;
  int *piVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar13;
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
  iVar12 = 6;
  do {
    iVar12 = iVar12 + -1;
  } while (iVar12 != 0);
  local_20 = &LAB_00700971;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_0070093c;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x7004e1;
  cVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSale_00700984);
  puVar5 = local_1c;
  if (cVar6 == '\0') {
    *in_FS_OFFSET = local_30;
    *in_FS_OFFSET = local_24;
    local_1c = &LAB_00700978;
    local_20 = (undefined1 *)0x700960;
    FUN_00405300(&local_34,6,puVar5);
    local_20 = (undefined1 *)0x700968;
    FUN_004059e8(&local_1c);
    local_20 = (undefined1 *)0x700970;
    FUN_004052dc((int)register0x00000010 + -0x18);
    return;
  }
  bVar4 = false;
  local_34 = (undefined1 *)0x700502;
  uVar7 = FUN_0040437c(PTR_PTR_00426744,1);
  local_34 = (undefined1 *)0x700511;
  piVar8 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_34 = (undefined1 *)0x700522;
  iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 0x144));
  puStack_38 = &LAB_0070092b;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NC_Sale_0070099c,&local_1c);
  FUN_00405564((int)register0x00000010 + -0x18,local_1c);
  FUN_0042b0d4(uVar7,unaff_EDI);
  iVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_KeepLow_007009b0);
  if (extraout_EDX == 0) {
    if (iVar9 == 0) {
LAB_0070072e:
      bVar4 = false;
      if (-1 < iVar12 + -1) {
        iVar9 = 0;
        bVar4 = false;
        do {
          uVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                             (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_KeepLow_007009b0);
          uVar2 = *(uint *)(*(int *)(param_1 + 0x144) + 8 + iVar9 * 0xc);
          uVar13 = (int)uVar2 >> 0x1f == extraout_EDX_01;
          if ((bool)uVar13) {
            uVar13 = uVar2 == uVar10;
            if (uVar10 < uVar2) {
LAB_0070077e:
              FUN_0040d0a8(**(undefined4 **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc),&local_2c);
              FUN_0042a880(uVar7,local_2c,&local_28);
              FUN_004056e8(local_28,&DAT_007009c8);
              if ((((((bool)uVar13) && (**(int **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc) != 0x28)
                    ) && (*(char *)(*(int *)(*(int *)(param_1 + 0x144) + iVar9 * 0xc) + 0x25) ==
                          '\0')) &&
                  (cVar6 = FUN_0074179c(param_1,**(undefined4 **)
                                                  (*(int *)(param_1 + 0x144) + iVar9 * 0xc)),
                  cVar6 == '\0')) &&
                 (((cVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptMill_007009d0
                                      ), cVar6 == '\0' ||
                   (*(char *)(*(int *)(*(int *)(param_1 + 0x144) + iVar9 * 0xc) + 0x24) == '\0')) &&
                  ((cVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptShop_007009ec
                                      ), cVar6 == '\0' ||
                   ((iVar11 = *(int *)(*(int *)(param_1 + 0x144) + iVar9 * 0xc),
                    *(char *)(iVar11 + 0x1c) == '\0' && (*(char *)(iVar11 + 0x1d) == '\0')))))))) {
                puVar3 = *(undefined4 **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc);
                if (*(char *)(puVar3 + 0x55) == '\0') {
                  FUN_0040d0a8(**(undefined4 **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc),&local_30)
                  ;
                  (**(code **)(*piVar8 + 0x38))(piVar8,local_30);
                  bVar4 = true;
                }
                else {
                  FUN_00700134(param_1,*puVar3,
                               *(undefined4 *)(*(int *)(param_1 + 0x144) + 8 + iVar9 * 0xc));
                }
              }
            }
          }
          else if (extraout_EDX_01 < (int)uVar2 >> 0x1f) goto LAB_0070077e;
          iVar9 = iVar9 + 1;
          iVar12 = iVar12 + -1;
        } while (iVar12 != 0);
      }
      iVar12 = (**(code **)(*piVar8 + 0x14))();
      if (0 < iVar12) {
        FUN_0042a4a4(piVar8,&local_34);
        FUN_00700a04(param_1,local_34);
      }
      goto LAB_007008e7;
    }
  }
  else if (extraout_EDX < 1) goto LAB_0070072e;
  if (-1 < iVar12 + -1) {
    iVar9 = 0;
    bVar4 = false;
    do {
      uVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_KeepLow_007009b0);
      uVar2 = *(uint *)(*(int *)(param_1 + 0x144) + 8 + iVar9 * 0xc);
      uVar13 = (int)uVar2 >> 0x1f == extraout_EDX_00;
      if ((bool)uVar13) {
        uVar13 = uVar2 == uVar10;
        if (uVar10 < uVar2) {
LAB_007005d9:
          FUN_0040d0a8(**(undefined4 **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc),&local_24);
          FUN_0042a880(uVar7,local_24,&local_20);
          FUN_004056e8(local_20,&DAT_007009c8);
          if ((((((bool)uVar13) && (**(int **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc) != 0x28)) &&
               (*(char *)(*(int *)(*(int *)(param_1 + 0x144) + iVar9 * 0xc) + 0x25) == '\0')) &&
              ((cVar6 = FUN_0074179c(param_1,**(undefined4 **)
                                               (*(int *)(param_1 + 0x144) + iVar9 * 0xc)),
               cVar6 == '\0' &&
               ((cVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                   (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptMill_007009d0),
                cVar6 == '\0' ||
                (*(char *)(*(int *)(*(int *)(param_1 + 0x144) + iVar9 * 0xc) + 0x24) == '\0'))))))
             && ((cVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptShop_007009ec),
                 cVar6 == '\0' ||
                 ((iVar11 = *(int *)(*(int *)(param_1 + 0x144) + iVar9 * 0xc),
                  *(char *)(iVar11 + 0x1c) == '\0' && (*(char *)(iVar11 + 0x1d) == '\0')))))) {
            iVar11 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_KeepLow_007009b0);
            FUN_00700134(param_1,**(undefined4 **)(*(int *)(param_1 + 0x144) + iVar9 * 0xc),
                         *(int *)(*(int *)(param_1 + 0x144) + 8 + iVar9 * 0xc) - iVar11);
            iVar11 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_KeepLow_007009b0);
            piVar1 = (int *)(*(int *)(param_1 + 0x144) + 8 + iVar9 * 0xc);
            *piVar1 = *piVar1 - iVar11;
            bVar4 = true;
          }
        }
      }
      else if (extraout_EDX_00 < (int)uVar2 >> 0x1f) goto LAB_007005d9;
      iVar9 = iVar9 + 1;
      iVar12 = iVar12 + -1;
    } while (iVar12 != 0);
  }
LAB_007008e7:
  puVar5 = local_34;
  *in_FS_OFFSET = uStack_3c;
  local_34 = &DAT_00700932;
  puStack_38 = (undefined1 *)0x700900;
  FUN_0072bc60(DAT_0078dc08,0,puVar5);
  *(undefined1 *)(DAT_0078dc08 + 0x657) = 0;
  if (bVar4) {
    puStack_38 = (undefined1 *)0x70091a;
    FUN_006ff420(param_1);
  }
  puStack_38 = (undefined1 *)0x700922;
  FUN_004043ac(piVar8);
  puStack_38 = (undefined1 *)0x70092a;
  FUN_004043ac(uVar7);
  return;
}

