// rea decompile_all
// name: FUN_00676780
// address: 0x676780
// body: available
// range: 0x676780-0x676970 inclusive
// range: 0x676b96-0x676fc6 inclusive
// range: 0x676fd1-0x676ffe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6767a1 (push 0x677036 followed by fs-segment stack chaining); handler 0x677036 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6767c3 (push 0x676fff followed by fs-segment stack chaining); handler 0x676fff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x676bd0 (push 0x676fc7 followed by fs-segment stack chaining); handler 0x676fc7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00676780(int param_1)

{
  undefined1 *puVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 fVar8;
  undefined1 local_68 [4];
  undefined1 local_64 [4];
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined1 local_58 [4];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined2 local_48;
  undefined2 uStack_46;
  undefined2 uStack_44;
  undefined2 uStack_42;
  undefined1 *puStack_40;
  undefined *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  local_20 = local_8 + 4;
  iVar7 = 0xc;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_24 = &LAB_00677036;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (undefined1 *)0x6767b8;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c));
  puStack_30 = &LAB_00676fff;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6767d7;
  local_2c = local_8 + 4;
  (**(code **)(**(int **)(param_1 + 900) + 0xd8))();
  local_10 = 0;
  bVar2 = false;
  puStack_38 = (undefined1 *)0x6767f2;
  iVar7 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x640));
  if (-1 < iVar7 + -1) {
    local_c = 0;
    bVar2 = false;
    do {
      if (0 < *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + 8 + local_c * 0xc)) {
        puStack_38 = (undefined1 *)0x676849;
        (**(code **)(**(int **)(param_1 + 900) + 0xd4))
                  (*(int **)(param_1 + 900),0,
                   *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc));
        puStack_38 = *(undefined1 **)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 4);
        puStack_3c = &DAT_0067704c;
        puStack_40 = (undefined1 *)0x67687a;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + 8 + local_c * 0xc)
                     ,&local_20);
        puStack_40 = local_20;
        uStack_44 = 0x705c;
        uStack_42 = 0x67;
        local_48 = 0x688f;
        uStack_46 = 0x67;
        FUN_0040565c(local_8 + -0x14,4);
        local_48 = (undefined2)unaff_EDI;
        uStack_46 = (undefined2)((uint)unaff_EDI >> 0x10);
        local_4c = 0x6768aa;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x68b3;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        if (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 0x3c) <
            1) {
          local_48 = 0x6925;
          uStack_46 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 8),
                       &local_28);
          local_48 = (undefined2)local_28;
          uStack_46 = (undefined2)((uint)local_28 >> 0x10);
          local_4c = 0x676940;
          iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
          uVar5 = CONCAT22(uStack_46,local_48);
          local_48 = 0x6949;
          uStack_46 = 0x67;
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        }
        else {
          local_48 = 0x68e4;
          uStack_46 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 0x3c
                        ),&local_24);
          local_48 = SUB42(local_24,0);
          uStack_46 = (undefined2)((uint)local_24 >> 0x10);
          local_4c = 0x6768ff;
          iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
          uVar5 = CONCAT22(uStack_46,local_48);
          local_48 = 0x6908;
          uStack_46 = 0x67;
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        }
        fVar8 = (float10)*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) +
                                          local_c * 0xc) + 0x18) / (float10)_DAT_00677064;
        local_50 = SUB104(fVar8,0);
        local_4c = (undefined4)((unkuint10)fVar8 >> 0x20);
        local_48 = (undefined2)((unkuint10)fVar8 >> 0x40);
        local_54 = 0x676971;
        FUN_0040f778(&local_2c);
        local_48 = SUB42(local_2c,0);
        uStack_46 = (undefined2)((uint)local_2c >> 0x10);
        local_4c = 0x67698c;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x6995;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        local_48 = 0x69b0;
        uStack_46 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 0x24),
                     &puStack_30);
        local_48 = SUB42(puStack_30,0);
        uStack_46 = (undefined2)((uint)puStack_30 >> 0x10);
        local_4c = 0x6769cb;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x69d4;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        local_48 = 0x69ef;
        uStack_46 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 0x20),
                     &uStack_34);
        local_48 = (undefined2)uStack_34;
        uStack_46 = (undefined2)((uint)uStack_34 >> 0x10);
        local_4c = 0x676a0a;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x6a13;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        local_48 = 0x6a2e;
        uStack_46 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 0x60),
                     &puStack_38);
        local_48 = SUB42(puStack_38,0);
        uStack_46 = (undefined2)((uint)puStack_38 >> 0x10);
        local_4c = 0x676a49;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x6a52;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        fVar8 = (float10)*(double *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) +
                          0x50);
        local_50 = SUB104(fVar8,0);
        local_4c = (undefined4)((unkuint10)fVar8 >> 0x20);
        local_48 = (undefined2)((unkuint10)fVar8 >> 0x40);
        local_54 = 0x676a79;
        FUN_0040f848(s_0_0000_00677070,&puStack_3c);
        local_48 = SUB42(puStack_3c,0);
        uStack_46 = (undefined2)((uint)puStack_3c >> 0x10);
        local_4c = 0x676a94;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x6a9d;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        fVar8 = (float10)*(double *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) +
                          0x58);
        local_50 = SUB104(fVar8,0);
        local_4c = (undefined4)((unkuint10)fVar8 >> 0x20);
        local_48 = (undefined2)((unkuint10)fVar8 >> 0x40);
        local_54 = 0x676ac4;
        FUN_0040f848(s_0_0000_00677070,&puStack_40);
        local_48 = SUB42(puStack_40,0);
        uStack_46 = (undefined2)((uint)puStack_40 >> 0x10);
        local_4c = 0x676adf;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x6ae8;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        local_48 = 0x6b03;
        uStack_46 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc) + 0x38),
                     &uStack_44);
        local_48 = uStack_44;
        uStack_46 = uStack_42;
        local_4c = 0x676b1e;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_46,local_48);
        local_48 = 0x6b27;
        uStack_46 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        local_48 = 0x6b3b;
        uStack_46 = 0x67;
        puStack_3c = (undefined *)
                     (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FishID_0067707c);
        puVar1 = (undefined1 *)
                 **(undefined4 **)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + local_c * 0xc);
        if ((int)puVar1 >> 0x1f == extraout_EDX && puVar1 == puStack_3c) {
          bVar2 = true;
          puStack_38 = (undefined1 *)0x676b72;
          FUN_00556a24(*(undefined4 *)(param_1 + 900),local_10);
          puStack_38 = (undefined1 *)0x676b89;
          uVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
          puStack_38 = &LAB_00676b93;
          FUN_00495f98(uVar5,&LAB_00677094);
        }
        local_10 = local_10 + 1;
      }
      local_c = local_c + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  puStack_38 = (undefined1 *)0x676bb1;
  iVar7 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 8));
  if (-1 < iVar7 + -1) {
    local_c = 0;
    do {
      puStack_3c = &LAB_00676fc7;
      puStack_40 = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = &puStack_40;
      iVar4 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4);
      if ((((*(int *)(iVar4 + 0x1c) == 0) || (*(char *)(iVar4 + 0x44) != '\0')) ||
          (*(char *)(iVar4 + 0x45) == '\0')) ||
         ((*(int *)(*(int *)PTR_DAT_0078692c + 100) < *(int *)(iVar4 + 8) ||
          (**(int **)(*(int *)PTR_DAT_0078692c + 0x118) < *(int *)(iVar4 + 0x3c))))) {
        *in_FS_OFFSET = puStack_40;
        puStack_38 = local_8 + 4;
      }
      else {
        puStack_38 = local_8 + 4;
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x46) != '\0'
           ) {
          uStack_44 = 0x6c61;
          uStack_42 = 0x67;
          puStack_38 = local_8 + 4;
          cVar3 = FUN_00724158(*(undefined4 *)PTR_DAT_0078692c);
          if ((cVar3 == '\0') || (*(int *)(*(int *)PTR_DAT_0078692c + 0x158) < 2)) {
            *in_FS_OFFSET = puStack_40;
            goto LAB_00676fd1;
          }
        }
        uStack_44 = 0x6ca5;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(param_1 + 900) + 0xd4))
                  (*(int **)(param_1 + 900),0,
                   *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4));
        uStack_44 = 0x6cbc;
        uStack_42 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uStack_44 = 0x6cd8;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                  (*(int **)(iVar4 + 8),
                   *(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 4));
        if (*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x3c) < 1) {
          uStack_44 = 0x6d4a;
          uStack_42 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 8),
                       &local_4c);
          uStack_44 = (undefined2)local_4c;
          uStack_42 = (undefined2)((uint)local_4c >> 0x10);
          local_48 = 0x6d65;
          uStack_46 = 0x67;
          iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
          uVar5 = CONCAT22(uStack_42,uStack_44);
          uStack_44 = 0x6d6e;
          uStack_42 = 0x67;
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        }
        else {
          uStack_44 = 0x6d09;
          uStack_42 = 0x67;
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x3c),
                       &local_48);
          uStack_44 = local_48;
          uStack_42 = uStack_46;
          local_48 = 0x6d24;
          uStack_46 = 0x67;
          iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
          uVar5 = CONCAT22(uStack_42,uStack_44);
          uStack_44 = 0x6d2d;
          uStack_42 = 0x67;
          (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        }
        fVar8 = (float10)*(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) +
                                 0x18) / (float10)_DAT_00677064;
        local_4c = SUB104(fVar8,0);
        local_48 = (undefined2)((unkuint10)fVar8 >> 0x20);
        uStack_46 = (undefined2)((unkuint10)fVar8 >> 0x30);
        uStack_44 = (undefined2)((unkuint10)fVar8 >> 0x40);
        local_50 = 0x676d96;
        FUN_0040f778(&local_50);
        uStack_44 = (undefined2)local_50;
        uStack_42 = (undefined2)((uint)local_50 >> 0x10);
        local_48 = 0x6db1;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6dba;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        uStack_44 = 0x6dd5;
        uStack_42 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x24),
                     &local_54);
        uStack_44 = (undefined2)local_54;
        uStack_42 = (undefined2)((uint)local_54 >> 0x10);
        local_48 = 0x6df0;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6df9;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        uStack_44 = 0x6e14;
        uStack_42 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x20),
                     local_58);
        uStack_44 = local_58._0_2_;
        uStack_42 = local_58._2_2_;
        local_48 = 0x6e2f;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6e38;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        uStack_44 = 0x6e53;
        uStack_42 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x60),
                     local_5c);
        uStack_44 = local_5c._0_2_;
        uStack_42 = local_5c._2_2_;
        local_48 = 0x6e6e;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6e77;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        fVar8 = (float10)*(double *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x48);
        local_4c = SUB104(fVar8,0);
        local_48 = (undefined2)((unkuint10)fVar8 >> 0x20);
        uStack_46 = (undefined2)((unkuint10)fVar8 >> 0x30);
        uStack_44 = (undefined2)((unkuint10)fVar8 >> 0x40);
        local_50 = 0x676e9e;
        FUN_0040f848(s_0_0000_00677070,local_60);
        uStack_44 = local_60._0_2_;
        uStack_42 = local_60._2_2_;
        local_48 = 0x6eb9;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6ec2;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        fVar8 = (float10)*(double *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x58);
        local_4c = SUB104(fVar8,0);
        local_48 = (undefined2)((unkuint10)fVar8 >> 0x20);
        uStack_46 = (undefined2)((unkuint10)fVar8 >> 0x30);
        uStack_44 = (undefined2)((unkuint10)fVar8 >> 0x40);
        local_50 = 0x676ee9;
        FUN_0040f848(s_0_0000_00677070,local_64);
        uStack_44 = local_64._0_2_;
        uStack_42 = local_64._2_2_;
        local_48 = 0x6f04;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6f0d;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        uStack_44 = 0x6f28;
        uStack_42 = 0x67;
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4) + 0x38),
                     local_68);
        uStack_44 = local_68._0_2_;
        uStack_42 = local_68._2_2_;
        local_48 = 0x6f43;
        uStack_46 = 0x67;
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
        uVar5 = CONCAT22(uStack_42,uStack_44);
        uStack_44 = 0x6f4c;
        uStack_42 = 0x67;
        (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar5);
        if (!bVar2) {
          uStack_44 = 0x6f66;
          uStack_42 = 0x67;
          iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FishID_0067707c);
          uStack_44 = (undefined2)extraout_EDX_00;
          uStack_42 = (undefined2)((uint)extraout_EDX_00 >> 0x10);
          local_48 = (undefined2)iVar6;
          uStack_46 = (undefined2)((uint)iVar6 >> 0x10);
          iVar4 = **(int **)(*(int *)(*(int *)PTR_DAT_00787630 + 8) + local_c * 4);
          if (iVar4 >> 0x1f == extraout_EDX_00 && iVar4 == iVar6) {
            uStack_44 = 0x6f99;
            uStack_42 = 0x67;
            FUN_00556a24(*(undefined4 *)(param_1 + 900),local_10);
            uStack_44 = 0x6fb0;
            uStack_42 = 0x67;
            uVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),local_10);
            uStack_44 = 0x6fba;
            uStack_42 = 0x67;
            FUN_00495f98(uVar5,&LAB_00677094);
          }
        }
        local_10 = local_10 + 1;
        *in_FS_OFFSET = puStack_40;
      }
LAB_00676fd1:
      local_c = local_c + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  puVar1 = local_2c;
  *in_FS_OFFSET = uStack_34;
  local_2c = &LAB_00677006;
  puStack_30 = (undefined1 *)0x676ffe;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 900) + 0x22c),uStack_34,puVar1);
  return;
}

