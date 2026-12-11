// rea decompile_all
// name: FUN_00675c90
// address: 0x675c90
// body: available
// range: 0x675c90-0x675fae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x675cb3 (push 0x675ffd followed by fs-segment stack chaining); handler 0x675ffd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x675cc1 (push 0x675fc8 followed by fs-segment stack chaining); handler 0x675fc8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x675cf7 (push 0x675faf followed by fs-segment stack chaining); handler 0x675faf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00675c90(int param_1,char param_2)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  undefined **ppuVar10;
  undefined1 *puVar11;
  undefined *puVar12;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 7;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_20 = &LAB_00675ffd;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_00675fc8;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x675cd8;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x3bc) + 0x218));
  local_34 = (undefined1 *)0x675cec;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x3c0) + 0x218));
  local_38 = &LAB_00675faf;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(param_1 + 0x3c0) + 0xd8))();
  (**(code **)(**(int **)(param_1 + 0x3bc) + 0xd8))();
  if (DAT_0078d95c == 0) {
    DAT_0078d95c = FUN_0040437c(PTR_PTR_00426744,1);
  }
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NC_Sale_00676010,&local_1c);
  FUN_00405564((int)register0x00000010 + -0x18,local_1c);
  FUN_0042b0d4(DAT_0078d95c,unaff_EDI);
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      piVar2 = (int *)FUN_007087d8(*(undefined4 *)PTR_DAT_0078692c,
                                   **(undefined4 **)
                                     (*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4));
      iVar5 = 0;
      if (piVar2 == (int *)0x0) {
        if (param_2 == '\0') {
LAB_00675e4d:
          uVar6 = 1;
          FUN_0040d0a8(**(undefined4 **)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4),
                       &local_24);
          FUN_0042a880(DAT_0078d95c,local_24,&local_20);
          FUN_004056e8(local_20,&DAT_00676060);
          if ((bool)uVar6) {
            puVar12 = &DAT_0067606c;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4) + 0x14),
                         &local_2c);
            ppuVar10 = &PTR_PTR_00676078;
            uVar9 = *(undefined4 *)
                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4) + 0x10);
            puVar8 = &LAB_00676084;
            puVar11 = local_2c;
            FUN_0040d0a8(iVar5,&local_30);
            uVar7 = local_30;
            FUN_0040565c(&local_28,6);
            (**(code **)(**(int **)(param_1 + 0x3c0) + 0xd4))
                      (*(int **)(param_1 + 0x3c0),local_28,
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4),uVar7,
                       puVar8,uVar9,ppuVar10,puVar11,puVar12);
          }
          else {
            puVar12 = &DAT_0067606c;
            FUN_0040d0a8(*(undefined4 *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4) + 0x14),
                         &local_38);
            ppuVar10 = &PTR_PTR_00676078;
            uVar9 = *(undefined4 *)
                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4) + 0x10);
            puVar8 = &LAB_00676084;
            puVar11 = local_38;
            FUN_0040d0a8(iVar5,&local_3c);
            uVar7 = local_3c;
            FUN_0040565c(&local_34,6);
            (**(code **)(**(int **)(param_1 + 0x3bc) + 0xd4))
                      (*(int **)(param_1 + 0x3bc),local_34,
                       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4),uVar7,
                       puVar8,uVar9,ppuVar10,puVar11,puVar12);
          }
        }
      }
      else {
        cVar1 = FUN_0074179c(*(undefined4 *)PTR_DAT_0078692c,*(undefined4 *)*piVar2);
        if ((cVar1 == '\0') && (*(char *)(*piVar2 + 0x25) == '\0')) {
          cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptMill_00676024);
          if ((cVar1 == '\0') || (*(char *)(*piVar2 + 0x24) == '\0')) {
            cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptShop_00676040);
            if ((cVar1 == '\0') ||
               ((*(char *)(*piVar2 + 0x1c) == '\0' && (*(char *)(*piVar2 + 0x1d) == '\0')))) {
              iVar5 = piVar2[2];
              goto LAB_00675e4d;
            }
          }
        }
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar11 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_00675fb6;
  local_38 = (undefined1 *)0x675f9a;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x3c0) + 0x218),local_3c,puVar11);
  local_38 = (undefined1 *)0x675fae;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x3bc) + 0x218));
  return;
}

