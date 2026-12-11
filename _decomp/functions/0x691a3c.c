// rea decompile_all
// name: FUN_00691a3c
// address: 0x691a3c
// body: available
// range: 0x691a3c-0x691cf0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x691a5f (push 0x691d3f followed by fs-segment stack chaining); handler 0x691d3f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x691a6d (push 0x691d0a followed by fs-segment stack chaining); handler 0x691d0a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x691aa3 (push 0x691cf1 followed by fs-segment stack chaining); handler 0x691cf1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00691a3c(int param_1,char param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 unaff_EDI;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined1 uVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined **ppuVar9;
  undefined1 *puVar10;
  undefined *puVar11;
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
  iVar2 = 7;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_20 = &LAB_00691d3f;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_00691d0a;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x691a84;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x4c8) + 0x218));
  local_34 = (undefined1 *)0x691a98;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x4d0) + 0x218));
  local_38 = &LAB_00691cf1;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(param_1 + 0x4d0) + 0xd8))();
  (**(code **)(**(int **)(param_1 + 0x4c8) + 0xd8))();
  if (DAT_0078d990 == 0) {
    DAT_0078d990 = FUN_0040437c(PTR_PTR_00426744,1);
  }
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MC_CubSale_00691d54,&local_1c);
  FUN_00405564((int)register0x00000010 + -0x18,local_1c);
  FUN_0042b0d4(DAT_0078d990,unaff_EDI);
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
  if (-1 < iVar2 + -1) {
    uVar3 = 0;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      bVar5 = (uVar3 & 0x7fffffff) == 0;
      FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x80 + uVar3 * 0x90),
                   &DAT_00691d74);
      if (bVar5) {
        iVar1 = FUN_006a5da8(*(undefined4 *)PTR_DAT_00786c48,
                             *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar3 * 0x90))
        ;
        uVar4 = 0;
        if (iVar1 == 0) {
          uVar6 = param_2 == '\0';
          if (!(bool)uVar6) goto LAB_00691cb1;
        }
        else {
          uVar4 = *(undefined4 *)(iVar1 + 4);
          uVar6 = false;
        }
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar3 * 0x90),
                     &local_24);
        FUN_0042a880(DAT_0078d990,local_24,&local_20);
        FUN_004056e8(local_20,&DAT_00691d88);
        if ((bool)uVar6) {
          puVar11 = &DAT_00691d94;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + uVar3 * 0x90)
                       ,&local_2c);
          ppuVar9 = &PTR_PTR_00691da0;
          uVar8 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + uVar3 * 0x90);
          puVar7 = &DAT_00691dac;
          puVar10 = local_2c;
          FUN_0040d0a8(uVar4,&local_30);
          uVar4 = local_30;
          FUN_0040565c(&local_28,6);
          (**(code **)(**(int **)(param_1 + 0x4d0) + 0xd4))
                    (*(int **)(param_1 + 0x4d0),local_28,
                     *(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar3 * 0x90,uVar4,puVar7,uVar8,
                     ppuVar9,puVar10,puVar11);
        }
        else {
          puVar11 = &DAT_00691d94;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + uVar3 * 0x90)
                       ,&local_38);
          ppuVar9 = &PTR_PTR_00691da0;
          uVar8 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + uVar3 * 0x90);
          puVar7 = &DAT_00691dac;
          puVar10 = local_38;
          FUN_0040d0a8(uVar4,&local_3c);
          uVar4 = local_3c;
          FUN_0040565c(&local_34,6);
          (**(code **)(**(int **)(param_1 + 0x4c8) + 0xd4))
                    (*(int **)(param_1 + 0x4c8),local_34,
                     *(int *)(*(int *)PTR_DAT_007871f4 + 4) + uVar3 * 0x90,uVar4,puVar7,uVar8,
                     ppuVar9,puVar10,puVar11);
        }
      }
LAB_00691cb1:
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar10 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_00691cf8;
  local_38 = (undefined1 *)0x691cdc;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x4d0) + 0x218),local_3c,puVar10);
  local_38 = (undefined1 *)0x691cf0;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x4c8) + 0x218));
  return;
}

