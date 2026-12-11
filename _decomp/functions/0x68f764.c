// rea decompile_all
// name: FUN_0068f764
// address: 0x68f764
// body: available
// range: 0x68f764-0x68f97a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68f783 (push 0x68f9b1 followed by fs-segment stack chaining); handler 0x68f9b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68f791 (push 0x68f98c followed by fs-segment stack chaining); handler 0x68f98c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68f7b3 (push 0x68f97b followed by fs-segment stack chaining); handler 0x68f97b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0068f764(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uVar6;
  undefined **ppuVar7;
  undefined4 uVar8;
  undefined *puVar9;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_0068f9b1;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &LAB_0068f98c;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x68f7a8;
  local_8 = param_1;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x428) + 0x23c));
  puStack_44 = &LAB_0068f97b;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x428) + 0xd8))();
  (**(code **)(**(int **)(local_8 + 0x428) + 0xd4))(*(int **)(local_8 + 0x428),&DAT_0068f9c8,0);
  local_c = 1;
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007871f4 + 4));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    local_10 = iVar2;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      bVar5 = *(char *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4b + iVar4 * 0x90) == '\0';
      if ((((!bVar5) &&
           (FUN_004056e8(*(undefined4 *)
                          (*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x2c + iVar4 * 0x90),
                         &DAT_0068f9d8), bVar5)) &&
          (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x4c + iVar4 * 0x90) <=
           *(int *)(*(int *)PTR_DAT_00786c48 + 0xb8))) &&
         (*(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x54 + iVar4 * 0x90) == 0)) {
        puVar9 = &DAT_0068f9e4;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 0x10 + iVar4 * 0x90),
                     &local_18);
        ppuVar7 = &PTR_PTR_0068f9f0;
        uVar6 = *(undefined4 *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + 8 + iVar4 * 0x90);
        uVar8 = local_18;
        FUN_0040565c(&local_14,4);
        (**(code **)(**(int **)(local_8 + 0x428) + 0xd4))
                  (*(int **)(local_8 + 0x428),local_14,
                   *(int *)(*(int *)PTR_DAT_007871f4 + 4) + iVar4 * 0x90,uVar6,ppuVar7,uVar8,puVar9)
        ;
        iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_PeResearchID_0068f9f8);
        iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_007871f4 + 4) + iVar4 * 0x90);
        if (iVar2 >> 0x1f == extraout_EDX && iVar2 == iVar3) {
          (**(code **)(**(int **)(local_8 + 0x428) + 0xd0))(*(int **)(local_8 + 0x428),local_c);
        }
        local_c = local_c + 1;
      }
      iVar4 = iVar4 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  iVar2 = (**(code **)(**(int **)(local_8 + 0x428) + 0xcc))();
  if (iVar2 == -1) {
    (**(code **)(**(int **)(local_8 + 0x428) + 0xd0))(*(int **)(local_8 + 0x428),0);
  }
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_0068f982;
  puStack_44 = (undefined1 *)0x68f97a;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(local_8 + 0x428) + 0x23c),uStack_48,puVar1);
  return;
}

