// rea decompile_all
// name: FUN_00683d08
// address: 0x683d08
// body: available
// range: 0x683d08-0x683fb1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x683d2f (push 0x683fe8 followed by fs-segment stack chaining); handler 0x683fe8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x683d3d (push 0x683fc3 followed by fs-segment stack chaining); handler 0x683fc3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x683d5f (push 0x683fb2 followed by fs-segment stack chaining); handler 0x683fb2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00683d08(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puVar1 = PTR_DAT_00787630;
  local_20 = local_8 + 4;
  local_2c = local_8 + 4;
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_00683fe8;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_00683fc3;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x683d54;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x330) + 0x22c));
  puStack_3c = &LAB_00683fb2;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = local_8 + 4;
  (**(code **)(**(int **)(param_1 + 0x330) + 0xd8))();
  local_c = 0;
  local_10 = FUN_00406858(*(undefined4 *)(*(int *)puVar1 + 8));
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar4 = *(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4);
      if ((((*(int *)(iVar4 + 0x1c) == 1) && (*(char *)(iVar4 + 0x44) == '\0')) &&
          (*(char *)(iVar4 + 0x45) != '\0')) &&
         ((*(int *)(iVar4 + 8) <= *(int *)(*(int *)PTR_DAT_0078692c + 100) &&
          (*(int *)(iVar4 + 0x3c) <= **(int **)(*(int *)PTR_DAT_0078692c + 0x118))))) {
        if (*(char *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 0x46) != '\0') {
          cVar3 = FUN_00724158(*(undefined4 *)PTR_DAT_0078692c);
          if ((cVar3 == '\0') || (*(int *)(*(int *)PTR_DAT_0078692c + 0x158) < 2))
          goto LAB_00683f71;
        }
        iVar4 = FUN_004964f8(*(undefined4 *)(*(int *)(param_1 + 0x330) + 0x22c));
        FUN_00496048(iVar4,*(undefined4 *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4));
        FUN_0040d0a8(local_c + 1,local_8 + -0xc);
        FUN_00495f98(iVar4,unaff_EBX);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                  (*(int **)(iVar4 + 8),
                   *(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 4));
        if (*(int *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 0x3c) < 1) {
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 8),
                       local_8 + -0x14);
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),unaff_EDI);
        }
        else {
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 0x3c),
                       local_8 + -0x10);
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),unaff_ESI);
        }
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 0x60),
                     &local_20);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_20);
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 0x24),
                     &local_24);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_24);
        FUN_0040f848(s_0_0000_00684000,&local_28);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_28);
        FUN_0040f848(s_0_0000_00684000,&local_2c);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_2c);
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 8) + iVar5 * 4) + 0x38),
                     &local_30);
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),local_30);
        local_c = local_c + 1;
      }
LAB_00683f71:
      iVar5 = iVar5 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x330),0);
  puVar2 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00683fb9;
  puStack_3c = (undefined1 *)0x683fb1;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x330) + 0x22c),uStack_40,puVar2);
  return;
}

