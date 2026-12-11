// rea decompile_all
// name: FUN_00679dd0
// address: 0x679dd0
// body: available
// range: 0x679dd0-0x67a1ff inclusive
// range: 0x67a20a-0x67a23f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x679df1 (push 0x67adca followed by fs-segment stack chaining); handler 0x67adca lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x679dff (push 0x67ac34 followed by fs-segment stack chaining); handler 0x67ac34 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x679e35 (push 0x67a240 followed by fs-segment stack chaining); handler 0x67a240 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x679e43 (push 0x67a200 followed by fs-segment stack chaining); handler 0x67a200 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00679dd0(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 unaff_EBX;
  int iVar4;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined1 auStack_c [8];
  
  local_20 = auStack_c + 8;
  puStack_2c = auStack_c + 8;
  iVar3 = 0x19;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puStack_24 = &LAB_0067adca;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_30 = &LAB_0067ac34;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x679e16;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c));
  puStack_38 = (undefined1 *)0x679e2a;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c));
  puStack_3c = &LAB_0067a240;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_48 = &LAB_0067a200;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = auStack_c + 8;
  puStack_38 = auStack_c + 8;
  (**(code **)(**(int **)(param_1 + 0x5c8) + 0xd8))();
  (**(code **)(**(int **)(param_1 + 0x648) + 0xd8))();
  local_10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x144));
  iVar3 = 0;
  if (-1 < local_10 + -1) {
    iVar4 = 0;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc);
      if ((*(char *)(iVar2 + 0x1d) != '\0') || (*(char *)(iVar2 + 0x1c) != '\0')) {
        (**(code **)(**(int **)(param_1 + 0x5c8) + 0xd4))
                  (*(int **)(param_1 + 0x5c8),0,
                   *(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc);
        (**(code **)(**(int **)(param_1 + 0x648) + 0xd4))
                  (*(int **)(param_1 + 0x648),0,
                   *(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc);
        iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                  (*(int **)(iVar2 + 8),
                   *(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc) + 0x10));
        iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                  (*(int **)(iVar2 + 8),
                   *(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc) + 0x10));
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc) + 0x14),
                     auStack_c + -8);
        iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),unaff_EBX);
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc) + 0x14),
                     auStack_c + -0xc);
        iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),unaff_ESI);
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc) + 0x1d) ==
            '\0') {
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        }
        else {
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_0067ade4);
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_0067ade4);
        }
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + iVar4 * 0xc) + 0x1c) ==
            '\0') {
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        }
        else {
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_0067ade4);
          iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_0067ade4);
        }
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + 8 + iVar4 * 0xc),
                     auStack_c + -0x10);
        iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar3);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),unaff_EDI);
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x144) + 8 + iVar4 * 0xc),
                     &local_20);
        puVar1 = local_20;
        iVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar3);
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),puVar1);
        iVar3 = iVar3 + 1;
      }
      iVar4 = iVar4 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x5c8),1);
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x648),1);
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_4c;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0067a247;
  puStack_3c = (undefined1 *)0x67a22b;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),uStack_40,puVar1);
  puStack_3c = (undefined1 *)0x67a23f;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c));
  return;
}

