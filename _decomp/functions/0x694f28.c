// rea decompile_all
// name: FUN_00694f28
// address: 0x694f28
// body: available
// range: 0x694f28-0x69535a inclusive
// range: 0x695365-0x695386 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x694f49 (push 0x6953a9 followed by fs-segment stack chaining); handler 0x6953a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x694f6b (push 0x695387 followed by fs-segment stack chaining); handler 0x695387 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x694f79 (push 0x69535b followed by fs-segment stack chaining); handler 0x69535b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00694f28(int param_1)

{
  uint uVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_EBX;
  uint uVar7;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined1 local_8 [4];
  
  local_20 = local_8 + 4;
  iVar5 = 6;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_006953a9;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined1 *)0x694f60;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c));
  local_30 = &LAB_00695387;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  puStack_3c = &LAB_0069535b;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_38 = local_8 + 4;
  local_2c = local_8 + 4;
  (**(code **)(**(int **)(param_1 + 0x30c) + 0xd8))();
  local_c = 0;
  local_10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
  if (-1 < local_10 + -1) {
    uVar7 = 0;
    do {
      bVar8 = (uVar7 & 0x7fffffff) == 0;
      FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + uVar7 * 0x90),
                   &DAT_006953c0);
      if ((bVar8) &&
         (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x49 + uVar7 * 0x90) != '\0')) {
        uVar1 = *(uint *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + uVar7 * 0x90);
        iVar6 = (int)uVar1 >> 0x1f;
        iVar5 = *(int *)(*(int *)PTR_DAT_00786c48 + 0x5c);
        if (iVar6 == iVar5) {
          if (uVar1 <= *(uint *)(*(int *)PTR_DAT_00786c48 + 0x58)) {
LAB_00695017:
            FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
            if ((*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4a + uVar7 * 0x90) == '\0') ||
               (*PTR_DAT_00787470 != '\0')) {
              FUN_0040d0a8(local_c + 1,local_8 + -0xc);
              (**(code **)(**(int **)(param_1 + 0x30c) + 0xd4))
                        (*(int **)(param_1 + 0x30c),unaff_EBX,
                         *(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar7 * 0x90);
              if (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4a + uVar7 * 0x90) == '\0') {
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
                (**(code **)(**(int **)(iVar5 + 8) + 0x38))
                          (*(int **)(iVar5 + 8),
                           *(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + uVar7 * 0x90));
              }
              else {
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
                piVar2 = *(int **)(iVar5 + 8);
                FUN_004055e8(local_8 + -0x10,&DAT_006953cc,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + uVar7 * 0x90));
                (**(code **)(*piVar2 + 0x38))(piVar2,unaff_ESI);
              }
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + uVar7 * 0x90),
                           local_8 + -0x14);
              iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),unaff_EDI);
              if (*(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x88 + uVar7 * 0x90) == '\0') {
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x14 + uVar7 * 0x90),
                             &local_24);
                puVar4 = local_24;
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
                (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar4);
              }
              else {
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x18 + uVar7 * 0x90),
                             &local_20);
                puVar4 = local_20;
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
                (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar4);
              }
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x1c + uVar7 * 0x90),&local_28
                          );
              uVar3 = local_28;
              iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
              FUN_0040f848(s_0_0000_006953dc,&local_2c);
              puVar4 = local_2c;
              iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar4);
              FUN_0040f848(s_0_0000_006953dc,&local_30);
              puVar4 = local_30;
              iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar4);
              if (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x6c + uVar7 * 0x90) < 1) {
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
                piVar2 = *(int **)(iVar5 + 8);
                FUN_004055e8(&local_38,&DAT_006953ec,
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar7 * 0x90));
                (**(code **)(*piVar2 + 0x38))(piVar2,local_38);
              }
              else {
                iVar5 = FUN_006ac5d4(*(undefined4 *)PTR_DAT_00786c48,
                                     *(undefined4 *)
                                      (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x6c + uVar7 * 0x90)
                                    );
                FUN_004055e8(&local_34,*(undefined4 *)(iVar5 + 4),
                             *(undefined4 *)
                              (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar7 * 0x90));
                uVar3 = local_34;
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_c);
                (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
              }
              local_c = local_c + 1;
            }
          }
        }
        else if (iVar6 <= iVar5) goto LAB_00695017;
      }
      uVar7 = uVar7 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x30c),0);
  puVar4 = local_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = local_34;
  local_2c = &LAB_0069538e;
  local_30 = (undefined1 *)0x695386;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x30c) + 0x22c),local_34,puVar4);
  return;
}

