// rea decompile_all
// name: FUN_00677d7c
// address: 0x677d7c
// body: available
// range: 0x677d7c-0x67804d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x677da5 (push 0x67809c followed by fs-segment stack chaining); handler 0x67809c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x677db3 (push 0x678067 followed by fs-segment stack chaining); handler 0x678067 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x677de9 (push 0x67804e followed by fs-segment stack chaining); handler 0x67804e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00677d7c(int param_1,char param_2)

{
  int iVar1;
  undefined *puVar2;
  char cVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_EDI;
  undefined4 uVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined *puVar9;
  undefined4 uVar10;
  undefined **ppuVar11;
  undefined1 *puVar12;
  undefined *puVar13;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  puVar2 = PTR_DAT_00787630;
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 7;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_0067809c;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_00678067;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x677dca;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x3ec) + 0x218));
  local_34 = (undefined1 *)0x677dde;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x3f0) + 0x218));
  local_38 = &LAB_0067804e;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(param_1 + 0x3ec) + 0xd8))();
  (**(code **)(**(int **)(param_1 + 0x3f0) + 0xd8))();
  if (DAT_0078d960 == 0) {
    DAT_0078d960 = FUN_0040437c(PTR_PTR_00426744,1);
  }
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NC_SeedsSale_006780b0,&local_1c);
  FUN_00405564((int)register0x00000010 + -0x18,local_1c);
  FUN_0042b0d4(DAT_0078d960,unaff_EDI);
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 4));
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    uVar8 = true;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4) + 0x148),
                   &DAT_006780d4);
      if ((bool)uVar8) {
        cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ExceptMillSeeds_006780e4);
        if ((cVar3 == '\0') ||
           ((iVar1 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4),
            *(char *)(iVar1 + 0x1c) == '\0' && (*(char *)(iVar1 + 0x1d) == '\0')))) {
          puVar4 = (undefined4 *)
                   FUN_007003e0(*(undefined4 *)PTR_DAT_0078692c,
                                **(undefined4 **)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4));
          uVar7 = 0;
          if (puVar4 == (undefined4 *)0x0) {
            uVar8 = true;
            if (param_2 == '\0') goto LAB_00677f0f;
          }
          else {
            uVar8 = *(int *)*puVar4 == 0x28;
            if (!(bool)uVar8) {
              uVar7 = puVar4[1];
LAB_00677f0f:
              FUN_0040d0a8(**(undefined4 **)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4),&local_24);
              FUN_0042a880(DAT_0078d960,local_24,&local_20);
              FUN_004056e8(local_20,&DAT_0067810c);
              if ((bool)uVar8) {
                puVar13 = &DAT_00678118;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4) + 0x14),&local_2c)
                ;
                ppuVar11 = &PTR_PTR_00678124;
                uVar10 = *(undefined4 *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4) + 0x10);
                puVar9 = &DAT_00678130;
                puVar12 = local_2c;
                FUN_0040d0a8(uVar7,&local_30);
                uVar7 = local_30;
                FUN_0040565c(&local_28,6);
                (**(code **)(**(int **)(param_1 + 0x3f0) + 0xd4))
                          (*(int **)(param_1 + 0x3f0),local_28,
                           *(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4),uVar7,puVar9,
                           uVar10,ppuVar11,puVar12,puVar13);
              }
              else {
                puVar13 = &DAT_00678118;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4) + 0x14),&local_38)
                ;
                ppuVar11 = &PTR_PTR_00678124;
                uVar10 = *(undefined4 *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4) + 0x10);
                puVar9 = &DAT_00678130;
                puVar12 = local_38;
                FUN_0040d0a8(uVar7,&local_3c);
                uVar7 = local_3c;
                FUN_0040565c(&local_34,6);
                (**(code **)(**(int **)(param_1 + 0x3ec) + 0xd4))
                          (*(int **)(param_1 + 0x3ec),local_34,
                           *(undefined4 *)(*(int *)(*(int *)puVar2 + 4) + iVar6 * 4),uVar7,puVar9,
                           uVar10,ppuVar11,puVar12,puVar13);
              }
            }
          }
        }
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
      uVar8 = iVar5 == 0;
    } while (!(bool)uVar8);
  }
  puVar12 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_00678055;
  local_38 = (undefined1 *)0x678039;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x3f0) + 0x218),local_3c,puVar12);
  local_38 = (undefined1 *)0x67804d;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x3ec) + 0x218));
  return;
}

