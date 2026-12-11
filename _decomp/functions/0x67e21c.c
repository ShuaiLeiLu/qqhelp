// rea decompile_all
// name: FUN_0067e21c
// address: 0x67e21c
// body: available
// range: 0x67e21c-0x67e4c6 inclusive
// range: 0x67e508-0x67f059 inclusive
// range: 0x67f09b-0x67f8de inclusive
// range: 0x67f8e6-0x67f90b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67e23c (push 0x67f90c followed by fs-segment stack chaining); handler 0x67f90c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67e2ae (push 0x67f8df followed by fs-segment stack chaining); handler 0x67f8df lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067e21c(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 unaff_EBX;
  int iVar8;
  int iVar9;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 fVar10;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined1 local_dc [4];
  undefined1 local_d8 [4];
  undefined1 local_d4 [4];
  undefined1 local_d0 [4];
  undefined1 local_cc [4];
  undefined1 local_c8 [4];
  undefined1 local_c4 [4];
  undefined1 local_c0 [4];
  undefined1 local_bc [4];
  undefined1 local_b8 [4];
  undefined1 local_b4 [4];
  undefined1 local_b0 [4];
  undefined1 local_ac [4];
  undefined1 local_a8 [4];
  undefined1 local_a4 [4];
  undefined1 local_a0 [4];
  undefined1 local_9c [4];
  undefined1 local_98 [4];
  undefined1 local_94 [4];
  undefined1 local_90 [4];
  undefined1 local_8c [4];
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined1 local_68 [4];
  undefined1 local_64 [4];
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined1 local_58 [4];
  undefined1 local_54 [4];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined2 local_44;
  undefined2 uStack_42;
  undefined **local_40;
  undefined1 *local_3c;
  undefined *local_38;
  undefined2 local_34;
  undefined2 uStack_32;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 auStack_a [6];
  
  local_1c = auStack_a + 6;
  iVar7 = 0x1c;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_20 = &LAB_0067f90c;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x67e253;
  iVar7 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c));
  if (0 < iVar7) {
    local_28 = (undefined1 *)0x67e268;
    iVar7 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
    puVar3 = local_1c;
    if (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar7 * 0x68) ==
        *(int *)(*(int *)(param_1 + 0x9cc) + 0xc)) {
      *in_FS_OFFSET = local_24;
      local_1c = &LAB_0067f913;
      local_20 = (undefined1 *)0x67f903;
      FUN_00405300(&local_e4,0x34,puVar3);
      local_20 = (undefined1 *)0x67f90b;
      FUN_004052dc(auStack_a + -6);
      return;
    }
  }
  local_28 = (undefined1 *)0x67e2a3;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c));
  local_2c = &LAB_0067f8df;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = 0xe2c2;
  uStack_32 = 0x67;
  local_28 = auStack_a + 6;
  (**(code **)(**(int **)(param_1 + 0x9cc) + 0xd8))();
  iVar9 = 0;
  local_34 = 0xe2d6;
  uStack_32 = 0x67;
  iVar7 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x13c));
  if (-1 < iVar7 + -1) {
    iVar8 = 0;
    do {
      local_34 = 0xe2f1;
      uStack_32 = 0x67;
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar6 = *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8);
      if (*(char *)(iVar6 + 0x25) == '\0') {
        local_34 = 0xe31c;
        uStack_32 = 0x67;
        iVar5 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
        if (*(int *)(iVar6 + 0x18) <=
            *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar5 * 0x68)) {
          local_34 = 0xe363;
          uStack_32 = 0x67;
          (**(code **)(**(int **)(param_1 + 0x9cc) + 0xd4))
                    (*(int **)(param_1 + 0x9cc),0,
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8));
          uVar1 = *(undefined4 *)
                   (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x10);
          local_34 = (undefined2)uVar1;
          uStack_32 = (undefined2)((uint)uVar1 >> 0x10);
          local_38 = &DAT_0067f924;
          local_3c = (undefined1 *)0x67e394;
          FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + 4 + iVar8 * 8),
                       &local_1c);
          local_3c = local_1c;
          local_40 = &PTR_LAB_0067f930;
          local_44 = 0xe3a9;
          uStack_42 = 0x67;
          FUN_0040565c(auStack_a + -0xe,4);
          local_44 = (undefined2)unaff_EDI;
          uStack_42 = (undefined2)((uint)unaff_EDI >> 0x10);
          local_48 = 0x67e3c3;
          iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
          uVar1 = CONCAT22(uStack_42,local_44);
          local_44 = 0xe3cc;
          uStack_42 = 0x67;
          (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
          local_44 = 0xe3e7;
          uStack_42 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x14),
                       &local_20);
          local_44 = SUB42(local_20,0);
          uStack_42 = (undefined2)((uint)local_20 >> 0x10);
          local_48 = 0x67e401;
          iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
          uVar1 = CONCAT22(uStack_42,local_44);
          local_44 = 0xe40a;
          uStack_42 = 0x67;
          (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
          local_44 = 0xe428;
          uStack_42 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x150),
                       &local_24);
          local_44 = (undefined2)local_24;
          uStack_42 = (undefined2)((uint)local_24 >> 0x10);
          local_48 = 0x67e442;
          iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
          uVar1 = CONCAT22(uStack_42,local_44);
          local_44 = 0xe44b;
          uStack_42 = 0x67;
          (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
          local_44 = 0xe45c;
          uStack_42 = 0x67;
          iVar6 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
          if (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x18) <
              *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar6 * 0x68)) {
            local_44 = 0xe49c;
            uStack_42 = 0x67;
            iVar6 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
            switch(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar6 * 0x68))
            {
            case 0:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x90);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e532;
              FUN_0040f848(s_0_0000_0067f93c,&local_28);
              local_44 = SUB42(local_28,0);
              uStack_42 = (undefined2)((uint)local_28 >> 0x10);
              local_48 = 0x67e54c;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe555;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x98);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e57f;
              FUN_0040f848(s_0_0000_0067f93c,&local_2c);
              local_44 = SUB42(local_2c,0);
              uStack_42 = (undefined2)((uint)local_2c >> 0x10);
              local_48 = 0x67e599;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe5a2;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            case 1:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xa8);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e5d1;
              FUN_0040f848(s_0_0000_0067f93c,&local_30);
              local_44 = (undefined2)local_30;
              uStack_42 = (undefined2)((uint)local_30 >> 0x10);
              local_48 = 0x67e5eb;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe5f4;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xb0);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e61e;
              FUN_0040f848(s_0_0000_0067f93c,&local_34);
              local_44 = local_34;
              uStack_42 = uStack_32;
              local_48 = 0x67e638;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe641;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            case 2:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xc0);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e670;
              FUN_0040f848(s_0_0000_0067f93c,&local_38);
              local_44 = SUB42(local_38,0);
              uStack_42 = (undefined2)((uint)local_38 >> 0x10);
              local_48 = 0x67e68a;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe693;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 200);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e6bd;
              FUN_0040f848(s_0_0000_0067f93c,&local_3c);
              local_44 = SUB42(local_3c,0);
              uStack_42 = (undefined2)((uint)local_3c >> 0x10);
              local_48 = 0x67e6d7;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe6e0;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            default:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x90);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e98b;
              FUN_0040f848(s_0_0000_0067f93c,local_60);
              local_44 = local_60._0_2_;
              uStack_42 = local_60._2_2_;
              local_48 = 0x67e9a5;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe9ae;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x98);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e9d8;
              FUN_0040f848(s_0_0000_0067f93c,local_64);
              local_44 = local_64._0_2_;
              uStack_42 = local_64._2_2_;
              local_48 = 0x67e9f2;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe9fb;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            case 4:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xd8);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e70f;
              FUN_0040f848(s_0_0000_0067f93c,&local_40);
              local_44 = SUB42(local_40,0);
              uStack_42 = (undefined2)((uint)local_40 >> 0x10);
              local_48 = 0x67e729;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe732;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xe0);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e75c;
              FUN_0040f848(s_0_0000_0067f93c,&local_44);
              local_48 = 0x67e776;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe77f;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            case 8:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xf0);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e7ae;
              FUN_0040f848(s_0_0000_0067f93c,&local_48);
              local_44 = (undefined2)local_48;
              uStack_42 = (undefined2)((uint)local_48 >> 0x10);
              local_48 = 0x67e7c8;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe7d1;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0xf8);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e7fb;
              FUN_0040f848(s_0_0000_0067f93c,&local_4c);
              local_44 = (undefined2)local_4c;
              uStack_42 = (undefined2)((uint)local_4c >> 0x10);
              local_48 = 0x67e815;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe81e;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            case 0x10:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x108);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e84d;
              FUN_0040f848(s_0_0000_0067f93c,&local_50);
              local_44 = (undefined2)local_50;
              uStack_42 = (undefined2)((uint)local_50 >> 0x10);
              local_48 = 0x67e867;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe870;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x110);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e89a;
              FUN_0040f848(s_0_0000_0067f93c,local_54);
              local_44 = local_54._0_2_;
              uStack_42 = local_54._2_2_;
              local_48 = 0x67e8b4;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe8bd;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              break;
            case 0x20:
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x120);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e8ec;
              FUN_0040f848(s_0_0000_0067f93c,local_58);
              local_44 = local_58._0_2_;
              uStack_42 = local_58._2_2_;
              local_48 = 0x67e906;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe90f;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              fVar10 = (float10)*(double *)
                                 (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                                 0x128);
              local_4c = SUB104(fVar10,0);
              local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
              local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
              local_50 = 0x67e939;
              FUN_0040f848(s_0_0000_0067f93c,local_5c);
              local_44 = local_5c._0_2_;
              uStack_42 = local_5c._2_2_;
              local_48 = 0x67e953;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_42,local_44);
              local_44 = 0xe95c;
              uStack_42 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
            }
          }
          else {
            fVar10 = (float10)*(double *)
                               (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                               0x90);
            local_4c = SUB104(fVar10,0);
            local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
            local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
            local_50 = 0x67ea2a;
            FUN_0040f848(s_0_0000_0067f93c,local_68);
            local_44 = local_68._0_2_;
            uStack_42 = local_68._2_2_;
            local_48 = 0x67ea44;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            uVar1 = CONCAT22(uStack_42,local_44);
            local_44 = 0xea4d;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
            fVar10 = (float10)*(double *)
                               (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                               0x98);
            local_4c = SUB104(fVar10,0);
            local_48 = (undefined4)((unkuint10)fVar10 >> 0x20);
            local_44 = (undefined2)((unkuint10)fVar10 >> 0x40);
            local_50 = 0x67ea77;
            FUN_0040f848(s_0_0000_0067f93c,local_6c);
            local_44 = local_6c._0_2_;
            uStack_42 = local_6c._2_2_;
            local_48 = 0x67ea91;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            uVar1 = CONCAT22(uStack_42,local_44);
            local_44 = 0xea9a;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
          }
          local_44 = 0xeab5;
          uStack_42 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x58),
                       local_70);
          local_44 = local_70._0_2_;
          uStack_42 = local_70._2_2_;
          local_48 = 0x67eacf;
          iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
          uVar1 = CONCAT22(uStack_42,local_44);
          local_44 = 0xead8;
          uStack_42 = 0x67;
          (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
          if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x1d) ==
              '\0') {
            local_44 = 0xeb29;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = 0xeb33;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),0);
          }
          else {
            local_44 = 0xeb04;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = 0xeb11;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),&DAT_0067f94c);
          }
          if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x1c) ==
              '\0') {
            local_44 = 0xeb84;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = 0xeb8e;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),0);
          }
          else {
            local_44 = 0xeb5f;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = 0xeb6c;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),&DAT_0067f94c);
          }
          local_44 = 0xebac;
          uStack_42 = 0x67;
          cVar4 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                               **(undefined4 **)
                                 (*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8));
          if (cVar4 == '\0') {
            local_44 = 0xebeb;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = 0xebf8;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),&DAT_0067f964);
          }
          else {
            local_44 = 0xebc6;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = 0xebd3;
            uStack_42 = 0x67;
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),&DAT_0067f958);
          }
          iVar6 = *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x134)
          ;
          if (iVar6 < 1) {
            local_44 = 0xecdc;
            uStack_42 = 0x67;
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
            local_44 = (undefined2)*(undefined4 *)(iVar6 + 8);
            uStack_42 = (undefined2)((uint)*(undefined4 *)(iVar6 + 8) >> 0x10);
            local_48 = 0x67ed03;
            FUN_004055e8(&local_7c,&DAT_0067f974,
                         *(undefined4 *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) + 0x148)
                        );
            piVar2 = (int *)CONCAT22(uStack_42,local_44);
            local_44 = 0xed0c;
            uStack_42 = 0x67;
            (**(code **)(*piVar2 + 0x38))(piVar2,local_7c);
          }
          else {
            local_44 = 0xec29;
            uStack_42 = 0x67;
            iVar6 = FUN_00708768(*(undefined4 *)PTR_DAT_0078692c,iVar6);
            if (iVar6 == 0) {
              local_44 = 0xec94;
              uStack_42 = 0x67;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              local_44 = (undefined2)*(undefined4 *)(iVar6 + 8);
              uStack_42 = (undefined2)((uint)*(undefined4 *)(iVar6 + 8) >> 0x10);
              local_48 = 0x67ecbb;
              FUN_004055e8(&local_78,&DAT_0067f974,
                           *(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                            0x148));
              piVar2 = (int *)CONCAT22(uStack_42,local_44);
              local_44 = 0xecc4;
              uStack_42 = 0x67;
              (**(code **)(*piVar2 + 0x38))(piVar2,local_78);
            }
            else {
              local_44 = 0xec48;
              uStack_42 = 0x67;
              iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              local_44 = (undefined2)*(undefined4 *)(iVar5 + 8);
              uStack_42 = (undefined2)((uint)*(undefined4 *)(iVar5 + 8) >> 0x10);
              local_48 = 0x67ec70;
              FUN_004055e8(&local_74,*(undefined4 *)(iVar6 + 4),
                           *(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x13c) + iVar8 * 8) +
                            0x148));
              piVar2 = (int *)CONCAT22(uStack_42,local_44);
              local_44 = 0xec79;
              uStack_42 = 0x67;
              (**(code **)(*piVar2 + 0x38))(piVar2,local_74);
            }
          }
          iVar9 = iVar9 + 1;
        }
      }
      iVar8 = iVar8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  local_34 = 0xed26;
  uStack_32 = 0x67;
  iVar7 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
  if (-1 < iVar7 + -1) {
    iVar8 = 0;
    do {
      iVar6 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4);
      if ((*(char *)(iVar6 + 0x7d) != '\0') &&
         (*(int *)(iVar6 + 0x14) <= *(int *)(*(int *)PTR_DAT_0078692c + 100))) {
        local_34 = 0xed76;
        uStack_32 = 0x67;
        iVar5 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
        if (*(int *)(iVar6 + 0x18) <=
            *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar5 * 0x68)) {
          local_34 = 0xeda6;
          uStack_32 = 0x67;
          FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0,PTR_DAT_00787630);
          if ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x7e) ==
               '\0') || (*PTR_DAT_00787470 != '\0')) {
            if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x7f) !=
                '\0') {
              local_34 = 0xede6;
              uStack_32 = 0x67;
              cVar4 = FUN_00724158(*(undefined4 *)PTR_DAT_0078692c);
              if (cVar4 == '\0') goto LAB_0067f873;
            }
            if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x25) ==
                '\0') {
              local_34 = 0xee0d;
              uStack_32 = 0x67;
              FUN_004052dc(auStack_a + -6);
              local_34 = 0xee2d;
              uStack_32 = 0x67;
              (**(code **)(**(int **)(param_1 + 0x9cc) + 0xd4))
                        (*(int **)(param_1 + 0x9cc),0,
                         *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4));
              iVar6 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4);
              if (*(char *)(iVar6 + 0x7e) == '\0') {
                if (*(char *)(iVar6 + 0x80) == '\0') {
                  if (*(char *)(iVar6 + 0x7f) == '\0') {
                    local_34 = 0xef43;
                    uStack_32 = 0x67;
                    iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                    local_34 = 0xef5c;
                    uStack_32 = 0x67;
                    (**(code **)(**(int **)(iVar6 + 8) + 0x38))
                              (*(int **)(iVar6 + 8),
                               *(undefined4 *)
                                (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10
                                ));
                  }
                  else {
                    local_34 = 0xeefb;
                    uStack_32 = 0x67;
                    iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                    local_34 = (undefined2)*(undefined4 *)(iVar6 + 8);
                    uStack_32 = (undefined2)((uint)*(undefined4 *)(iVar6 + 8) >> 0x10);
                    local_38 = (undefined *)0x67ef1f;
                    FUN_004055e8(&local_88,s__VIP__0067f9a4,
                                 *(undefined4 *)
                                  (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                  0x10));
                    piVar2 = (int *)CONCAT22(uStack_32,local_34);
                    local_34 = 0xef2b;
                    uStack_32 = 0x67;
                    (**(code **)(*piVar2 + 0x38))(piVar2,local_88);
                  }
                }
                else {
                  local_34 = 0xeeaa;
                  uStack_32 = 0x67;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  local_34 = (undefined2)*(undefined4 *)(iVar6 + 8);
                  uStack_32 = (undefined2)((uint)*(undefined4 *)(iVar6 + 8) >> 0x10);
                  local_38 = (undefined *)0x67eecb;
                  FUN_004055e8(&local_84,&DAT_0067f994,
                               *(undefined4 *)
                                (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10
                                ));
                  piVar2 = (int *)CONCAT22(uStack_32,local_34);
                  local_34 = 0xeed4;
                  uStack_32 = 0x67;
                  (**(code **)(*piVar2 + 0x38))(piVar2,local_84);
                }
              }
              else {
                local_34 = 0xee56;
                uStack_32 = 0x67;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = (undefined2)*(undefined4 *)(iVar6 + 8);
                uStack_32 = (undefined2)((uint)*(undefined4 *)(iVar6 + 8) >> 0x10);
                local_38 = (undefined *)0x67ee77;
                FUN_004055e8(&local_80,&DAT_0067f984,
                             *(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10))
                ;
                piVar2 = (int *)CONCAT22(uStack_32,local_34);
                local_34 = 0xee80;
                uStack_32 = 0x67;
                (**(code **)(*piVar2 + 0x38))(piVar2,local_80);
              }
              local_34 = 0xef77;
              uStack_32 = 0x67;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x14),
                           local_8c);
              local_34 = local_8c._0_2_;
              uStack_32 = local_8c._2_2_;
              local_38 = (undefined *)0x67ef94;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_32,local_34);
              local_34 = 0xef9d;
              uStack_32 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              local_34 = 0xefbb;
              uStack_32 = 0x67;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x150),
                           local_90);
              local_34 = local_90._0_2_;
              uStack_32 = local_90._2_2_;
              local_38 = (undefined *)0x67efd8;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_32,local_34);
              local_34 = 0xefe1;
              uStack_32 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              local_34 = 0xeff2;
              uStack_32 = 0x67;
              iVar6 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
              if (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x18) <
                  *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar6 * 0x68)) {
                local_34 = 0xf02f;
                uStack_32 = 0x67;
                iVar6 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
                switch(*(undefined4 *)
                        (*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar6 * 0x68)) {
                case 0:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x88);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f0c5;
                  FUN_0040f848(s_0_0000_0067f93c,local_94);
                  local_34 = local_94._0_2_;
                  uStack_32 = local_94._2_2_;
                  local_38 = (undefined *)0x67f0e2;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf0eb;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x98);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f115;
                  FUN_0040f848(s_0_0000_0067f93c,local_98);
                  local_34 = local_98._0_2_;
                  uStack_32 = local_98._2_2_;
                  local_38 = (undefined *)0x67f132;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf13b;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                case 1:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xa0);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f16a;
                  FUN_0040f848(s_0_0000_0067f93c,local_9c);
                  local_34 = local_9c._0_2_;
                  uStack_32 = local_9c._2_2_;
                  local_38 = (undefined *)0x67f187;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf190;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xb0);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f1ba;
                  FUN_0040f848(s_0_0000_0067f93c,local_a0);
                  local_34 = local_a0._0_2_;
                  uStack_32 = local_a0._2_2_;
                  local_38 = (undefined *)0x67f1d7;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf1e0;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                case 2:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xb8);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f20f;
                  FUN_0040f848(s_0_0000_0067f93c,local_a4);
                  local_34 = local_a4._0_2_;
                  uStack_32 = local_a4._2_2_;
                  local_38 = (undefined *)0x67f22c;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf235;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     200);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f25f;
                  FUN_0040f848(s_0_0000_0067f93c,local_a8);
                  local_34 = local_a8._0_2_;
                  uStack_32 = local_a8._2_2_;
                  local_38 = (undefined *)0x67f27c;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf285;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                default:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x88);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f548;
                  FUN_0040f848(s_0_0000_0067f93c,local_cc);
                  local_34 = local_cc._0_2_;
                  uStack_32 = local_cc._2_2_;
                  local_38 = (undefined *)0x67f565;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf56e;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x98);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f598;
                  FUN_0040f848(s_0_0000_0067f93c,local_d0);
                  local_34 = local_d0._0_2_;
                  uStack_32 = local_d0._2_2_;
                  local_38 = (undefined *)0x67f5b5;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf5be;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                case 4:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xd0);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f2b4;
                  FUN_0040f848(s_0_0000_0067f93c,local_ac);
                  local_34 = local_ac._0_2_;
                  uStack_32 = local_ac._2_2_;
                  local_38 = (undefined *)0x67f2d1;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf2da;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xe0);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f304;
                  FUN_0040f848(s_0_0000_0067f93c,local_b0);
                  local_34 = local_b0._0_2_;
                  uStack_32 = local_b0._2_2_;
                  local_38 = (undefined *)0x67f321;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf32a;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                case 8:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xe8);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f359;
                  FUN_0040f848(s_0_0000_0067f93c,local_b4);
                  local_34 = local_b4._0_2_;
                  uStack_32 = local_b4._2_2_;
                  local_38 = (undefined *)0x67f376;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf37f;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0xf8);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f3a9;
                  FUN_0040f848(s_0_0000_0067f93c,local_b8);
                  local_34 = local_b8._0_2_;
                  uStack_32 = local_b8._2_2_;
                  local_38 = (undefined *)0x67f3c6;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf3cf;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                case 0x10:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x100);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f3fe;
                  FUN_0040f848(s_0_0000_0067f93c,local_bc);
                  local_34 = local_bc._0_2_;
                  uStack_32 = local_bc._2_2_;
                  local_38 = (undefined *)0x67f41b;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf424;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x110);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f44e;
                  FUN_0040f848(s_0_0000_0067f93c,local_c0);
                  local_34 = local_c0._0_2_;
                  uStack_32 = local_c0._2_2_;
                  local_38 = (undefined *)0x67f46b;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf474;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  break;
                case 0x20:
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x118);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f4a3;
                  FUN_0040f848(s_0_0000_0067f93c,local_c4);
                  local_34 = local_c4._0_2_;
                  uStack_32 = local_c4._2_2_;
                  local_38 = (undefined *)0x67f4c0;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf4c9;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                  fVar10 = (float10)*(double *)
                                     (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                     0x128);
                  local_3c = SUB104(fVar10,0);
                  local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                  local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                  local_40 = (undefined **)0x67f4f3;
                  FUN_0040f848(s_0_0000_0067f93c,local_c8);
                  local_34 = local_c8._0_2_;
                  uStack_32 = local_c8._2_2_;
                  local_38 = (undefined *)0x67f510;
                  iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                  uVar1 = CONCAT22(uStack_32,local_34);
                  local_34 = 0xf519;
                  uStack_32 = 0x67;
                  (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                }
              }
              else {
                fVar10 = (float10)*(double *)
                                   (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                   0x88);
                local_3c = SUB104(fVar10,0);
                local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                local_40 = (undefined **)0x67f5ed;
                FUN_0040f848(s_0_0000_0067f93c,local_d4);
                local_34 = local_d4._0_2_;
                uStack_32 = local_d4._2_2_;
                local_38 = (undefined *)0x67f60a;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                uVar1 = CONCAT22(uStack_32,local_34);
                local_34 = 0xf613;
                uStack_32 = 0x67;
                (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
                fVar10 = (float10)*(double *)
                                   (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) +
                                   0x98);
                local_3c = SUB104(fVar10,0);
                local_38 = (undefined *)((unkuint10)fVar10 >> 0x20);
                local_34 = (undefined2)((unkuint10)fVar10 >> 0x40);
                local_40 = (undefined **)0x67f63d;
                FUN_0040f848(s_0_0000_0067f93c,local_d8);
                local_34 = local_d8._0_2_;
                uStack_32 = local_d8._2_2_;
                local_38 = (undefined *)0x67f65a;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                uVar1 = CONCAT22(uStack_32,local_34);
                local_34 = 0xf663;
                uStack_32 = 0x67;
                (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              }
              local_34 = 0xf67e;
              uStack_32 = 0x67;
              FUN_0040d0a8(*(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x58),
                           local_dc);
              local_34 = local_dc._0_2_;
              uStack_32 = local_dc._2_2_;
              local_38 = (undefined *)0x67f69b;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              uVar1 = CONCAT22(uStack_32,local_34);
              local_34 = 0xf6a4;
              uStack_32 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),uVar1);
              if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x1d) ==
                  '\0') {
                local_34 = 0xf6f2;
                uStack_32 = 0x67;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = 0xf6fc;
                uStack_32 = 0x67;
                (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),0);
              }
              else {
                local_34 = 0xf6cd;
                uStack_32 = 0x67;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = 0xf6da;
                uStack_32 = 0x67;
                (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),&DAT_0067f94c);
              }
              if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x1c) ==
                  '\0') {
                local_34 = 0xf74a;
                uStack_32 = 0x67;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = 0xf754;
                uStack_32 = 0x67;
                (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),0);
              }
              else {
                local_34 = 0xf725;
                uStack_32 = 0x67;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = 0xf732;
                uStack_32 = 0x67;
                (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),&DAT_0067f94c);
              }
              iVar6 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4);
              if (*(char *)(iVar6 + 0x24) == '\0') {
                if (*(char *)(iVar6 + 0x26) != '\0') {
                  local_34 = 0xf78f;
                  uStack_32 = 0x67;
                  FUN_004055a4(auStack_a + -6,&LAB_0067f9c0);
                }
              }
              else {
                local_34 = 0xf774;
                uStack_32 = 0x67;
                FUN_004055a4(auStack_a + -6,&DAT_0067f9b4);
              }
              local_34 = 0xf7a5;
              uStack_32 = 0x67;
              iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
              local_34 = 0xf7b0;
              uStack_32 = 0x67;
              (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),unaff_EBX);
              iVar6 = *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x134)
              ;
              if (iVar6 < 1) {
                local_34 = 0xf83f;
                uStack_32 = 0x67;
                iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = (undefined2)*(undefined4 *)(iVar6 + 8);
                uStack_32 = (undefined2)((uint)*(undefined4 *)(iVar6 + 8) >> 0x10);
                local_38 = (undefined *)0x67f866;
                FUN_004055e8(&local_e4,&DAT_0067f974,
                             *(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x148)
                            );
                piVar2 = (int *)CONCAT22(uStack_32,local_34);
                local_34 = 0xf872;
                uStack_32 = 0x67;
                (**(code **)(*piVar2 + 0x38))(piVar2,local_e4);
              }
              else {
                local_34 = 0xf7da;
                uStack_32 = 0x67;
                iVar6 = FUN_00708768(*(undefined4 *)PTR_DAT_0078692c,iVar6);
                local_34 = 0xf7f3;
                uStack_32 = 0x67;
                iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),iVar9);
                local_34 = (undefined2)*(undefined4 *)(iVar5 + 8);
                uStack_32 = (undefined2)((uint)*(undefined4 *)(iVar5 + 8) >> 0x10);
                local_38 = (undefined *)0x67f81b;
                FUN_004055e8(&local_e0,*(undefined4 *)(iVar6 + 4),
                             *(undefined4 *)
                              (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x148)
                            );
                piVar2 = (int *)CONCAT22(uStack_32,local_34);
                local_34 = 0xf827;
                uStack_32 = 0x67;
                (**(code **)(*piVar2 + 0x38))(piVar2,local_e0);
              }
              iVar9 = iVar9 + 1;
            }
          }
        }
      }
LAB_0067f873:
      iVar8 = iVar8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  local_34 = 0xf88e;
  uStack_32 = 0x67;
  iVar9 = (**(code **)(**(int **)(param_1 + 0x9b8) + 0xcc))();
  iVar7 = *(int *)(param_1 + 0x9cc);
  *(undefined4 *)(iVar7 + 0xc) =
       *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x14 + iVar9 * 0x68);
  local_34 = 0xf8bd;
  uStack_32 = 0x67;
  FUN_006e60a0(PTR_DAT_006cc700,iVar7,0);
  puVar3 = local_28;
  *in_FS_OFFSET = local_30;
  local_28 = (undefined1 *)0x67f8e6;
  local_2c = (undefined1 *)0x67f8de;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x9cc) + 0x22c),local_30,puVar3);
  return;
}

