// rea decompile_all
// name: FUN_007037b8
// address: 0x7037b8
// body: available
// range: 0x7037b8-0x703e51 inclusive
// range: 0x703e5c-0x703f4b inclusive
// range: 0x703fdf-0x703ff9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7037d8 (push 0x703ffa followed by fs-segment stack chaining); handler 0x703ffa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7037f2 (push 0x703fd5 followed by fs-segment stack chaining); handler 0x703fd5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x703800 (push 0x703fc4 followed by fs-segment stack chaining); handler 0x703fc4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70380e (push 0x703e52 followed by fs-segment stack chaining); handler 0x703e52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x703e76 (push 0x703f4c followed by fs-segment stack chaining); handler 0x703f4c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007037b8(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int extraout_EDX;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined *local_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined4 local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined4 *local_28;
  int *local_24;
  undefined4 uStack_20;
  undefined1 *local_1c;
  int local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined4 *)((int)register0x00000010 + -4);
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_40 = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = 10;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uStack_20 = 0x3ffa;
  local_2c = &LAB_00703fd5;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_38 = &LAB_00703fc4;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_44 = &LAB_00703e52;
  local_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_48;
  if ((*(char *)(param_1 + 0x154) != '\0') || (*(char *)(param_1 + 0x111) != '\0')) {
    *in_FS_OFFSET = local_48;
    local_40 = (undefined1 *)0x703836;
    local_34 = (undefined1 *)((int)register0x00000010 + -4);
    local_28 = (undefined4 *)((int)register0x00000010 + -4);
    FUN_00404cfc(0,local_48,(int)register0x00000010 + -4);
    *in_FS_OFFSET = local_30;
LAB_00703fdf:
    puVar2 = local_1c;
    *in_FS_OFFSET = local_24;
    local_1c = &LAB_00704001;
    uStack_20 = 0x703ff9;
    FUN_00405300(&local_54,0xb,puVar2);
    return;
  }
  local_1c = *(undefined1 **)(*(int *)(param_1 + 0x118) + 0xc);
  iVar6 = 0;
  local_4c = (undefined1 *)0x703862;
  iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0xc0));
  if (-1 < iVar4 + -1) {
    iVar7 = 0;
    do {
      iVar6 = iVar6 + *(int *)(*(int *)(*(int *)(param_1 + 0xc0) + 0xc + iVar7 * 0x40) + 0x38);
      iVar7 = iVar7 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  local_4c = (undefined1 *)0x703899;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuyFish_00704010);
  puVar2 = local_40;
  if ((cVar3 != '\0') && (iVar6 < (int)local_1c)) {
    iVar6 = (int)local_1c - iVar6;
    if (iVar6 == 0) {
      *in_FS_OFFSET = local_48;
      local_40 = (undefined1 *)0x7038cb;
      FUN_00404cfc(0,local_48,puVar2);
      *in_FS_OFFSET = local_30;
      goto LAB_00703fdf;
    }
    local_4c = (undefined1 *)0x7038ec;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SelectedFish_0070402c);
    local_c = iVar6;
    if (cVar3 == '\0') {
      local_4c = (undefined1 *)0x703947;
      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_TopMoneyFish_00704060);
      if (cVar3 == '\0') {
        local_4c = (undefined1 *)0x703973;
        cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_TopDQFish_00704080);
        if (cVar3 == '\0') {
          local_50 = (undefined1 *)0x703991;
          local_4c = (undefined1 *)((int)register0x00000010 + -4);
          local_28 = (undefined4 *)FUN_007035d0();
          uVar5 = *local_28;
        }
        else {
          local_50 = (undefined1 *)0x70397d;
          local_4c = (undefined1 *)((int)register0x00000010 + -4);
          local_28 = (undefined4 *)FUN_007035d0();
          uVar5 = *local_28;
        }
      }
      else {
        local_50 = (undefined1 *)0x703951;
        local_4c = (undefined1 *)((int)register0x00000010 + -4);
        local_28 = (undefined4 *)FUN_00703458();
        uVar5 = *local_28;
      }
    }
    else {
      local_4c = (undefined1 *)0x703904;
      uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FishID_0070404c);
      local_4c = (undefined1 *)0x703916;
      local_28 = (undefined4 *)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar5);
      if (local_28 == (undefined4 *)0x0) {
        local_50 = (undefined1 *)0x703925;
        local_4c = (undefined1 *)((int)register0x00000010 + -4);
        local_28 = (undefined4 *)FUN_007035d0();
        uVar5 = *local_28;
      }
    }
    do {
      local_50 = (undefined1 *)0x7039a6;
      local_4c = (undefined1 *)((int)register0x00000010 + -4);
      iVar4 = FUN_00703304(uVar5);
      if (iVar4 < 0) {
        if (0 < iVar6) {
          local_4c = (undefined1 *)0x703a40;
          cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FishBag_00704098);
          if (cVar3 != '\0') {
            local_4c = (undefined1 *)0x703a56;
            iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x640));
            if (-1 < iVar4 + -1) {
              iVar7 = 0;
              do {
                while( true ) {
                  local_50 = (undefined1 *)0x703b0c;
                  local_4c = (undefined1 *)((int)register0x00000010 + -4);
                  cVar3 = FUN_00703368(**(undefined4 **)(*(int *)(param_1 + 0x640) + iVar7 * 0xc));
                  puVar2 = local_4c;
                  if (((cVar3 != '\0') ||
                      (iVar6 < *(int *)(*(int *)(*(int *)(param_1 + 0x640) + iVar7 * 0xc) + 0x38)))
                     || (*(int *)(*(int *)(param_1 + 0x640) + 8 + iVar7 * 0xc) < 1)) break;
                  local_4c = &DAT_007040b0;
                  local_50 = *(undefined1 **)(*(int *)(*(int *)(param_1 + 0x640) + iVar7 * 0xc) + 4)
                  ;
                  local_54 = &DAT_007040e8;
                  FUN_0040565c(&local_34,3,puVar2);
                  local_4c = (undefined1 *)0x703aa1;
                  FUN_006d28f8(PTR_DAT_006cc754,local_34,0xff);
                  uVar5 = **(undefined4 **)(*(int *)(param_1 + 0x640) + iVar7 * 0xc);
                  local_4c = (undefined1 *)0x703abd;
                  FUN_007041f4(param_1,uVar5);
                  piVar1 = (int *)(*(int *)(param_1 + 0x640) + 8 + iVar7 * 0xc);
                  *piVar1 = *piVar1 + -1;
                  iVar6 = iVar6 - *(int *)(*(int *)(*(int *)(param_1 + 0x640) + iVar7 * 0xc) + 0x38)
                  ;
                  local_c = local_c - *(int *)(*(int *)(*(int *)(param_1 + 0x640) + iVar7 * 0xc) +
                                              0x38);
                  uStack_20 = CONCAT13(1,(undefined3)uStack_20);
                }
                iVar7 = iVar7 + 1;
                iVar4 = iVar4 + -1;
              } while (iVar4 != 0);
            }
          }
        }
      }
      else {
        while ((*(int *)(*(int *)(*(int *)(param_1 + 0x640) + iVar4 * 0xc) + 0x38) <= iVar6 &&
               (0 < *(int *)(*(int *)(param_1 + 0x640) + 8 + iVar4 * 0xc)))) {
          local_4c = (undefined1 *)0x7039ba;
          FUN_007041f4(param_1,uVar5);
          piVar1 = (int *)(*(int *)(param_1 + 0x640) + 8 + iVar4 * 0xc);
          *piVar1 = *piVar1 + -1;
          iVar6 = iVar6 - *(int *)(*(int *)(*(int *)(param_1 + 0x640) + iVar4 * 0xc) + 0x38);
          local_c = local_c - *(int *)(*(int *)(*(int *)(param_1 + 0x640) + iVar4 * 0xc) + 0x38);
          uStack_20 = CONCAT13(1,(undefined3)uStack_20);
        }
      }
      if (0 < local_c / (int)local_28[0xe]) {
        if (*(char *)((int)local_28 + 0x45) == '\0') {
          local_4c = (undefined1 *)0x703b6b;
          FUN_00405374(&local_2c,local_28[1]);
          local_50 = (undefined1 *)0x703b71;
          local_4c = (undefined1 *)((int)register0x00000010 + -4);
          local_28 = (undefined4 *)FUN_007035d0();
          puVar2 = local_4c;
          uVar5 = *local_28;
          local_4c = &DAT_007040f4;
          local_50 = local_2c;
          local_54 = &LAB_00704108;
          FUN_0040565c(&local_38,5,puVar2,&DAT_007040e8,local_28[1]);
          local_4c = (undefined1 *)0x703bb4;
          FUN_006d28f8(PTR_DAT_006cc754,local_38,0xff);
        }
        else {
          local_4c = (undefined1 *)0x703bcd;
          cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_SelectedFish_0070402c);
          if (cVar3 == '\0') {
            local_4c = &DAT_007040f4;
            local_50 = (undefined1 *)local_28[1];
            local_54 = &LAB_00704144;
            FUN_0040565c(&local_48,3);
            local_4c = (undefined1 *)0x703de2;
            FUN_006d28f8(PTR_DAT_006cc754,local_48,0xff);
            local_4c = (undefined1 *)0x703e00;
            FUN_00702614(param_1,*local_28,local_c / (int)local_28[0xe]);
            iVar6 = iVar6 - (local_c / (int)local_28[0xe]) * local_28[0xe];
            local_c = local_c - (local_c / (int)local_28[0xe]) * local_28[0xe];
            uStack_20._0_3_ = CONCAT12(1,(undefined2)uStack_20);
            uStack_20 = CONCAT13(1,(undefined3)uStack_20);
          }
          else {
            local_4c = (undefined1 *)0x703be9;
            iVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FishID_0070404c);
            uVar8 = extraout_EDX == 0 && iVar4 == 0;
            if ((bool)uVar8) {
              local_4c = (undefined1 *)0x703cdc;
              FUN_00405374(&local_2c,local_28[1]);
              local_50 = (undefined1 *)0x703ce2;
              local_4c = (undefined1 *)((int)register0x00000010 + -4);
              local_28 = (undefined4 *)FUN_007035d0();
              puVar2 = local_4c;
              uVar5 = *local_28;
              local_4c = (undefined1 *)0x703cfc;
              FUN_004056e8(local_2c,local_28[1],puVar2);
              if ((bool)uVar8) {
                local_4c = &DAT_0070416c;
                local_50 = (undefined1 *)local_28[1];
                local_54 = &DAT_007040e8;
                FUN_0040565c(&local_40,3);
                local_4c = (undefined1 *)0x703d31;
                FUN_006d28f8(PTR_DAT_006cc754,local_40,0xff);
                local_4c = (undefined1 *)0x703d4f;
                FUN_00702614(param_1,*local_28,local_c / (int)local_28[0xe]);
                iVar6 = iVar6 - (local_c / (int)local_28[0xe]) * local_28[0xe];
                local_c = local_c - (local_c / (int)local_28[0xe]) * local_28[0xe];
                uStack_20._0_3_ = CONCAT12(1,(undefined2)uStack_20);
                uStack_20 = CONCAT13(1,(undefined3)uStack_20);
              }
              else {
                local_4c = &DAT_007040f4;
                local_50 = local_2c;
                local_54 = &LAB_007041a0;
                FUN_0040565c(&local_44,3);
                local_4c = (undefined1 *)0x703db1;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
              }
            }
            else {
              if (**(int **)(param_1 + 0x118) < (int)local_28[0xf]) {
LAB_00703c39:
                local_50 = (undefined1 *)0x703c3f;
                local_4c = (undefined1 *)((int)register0x00000010 + -4);
                local_28 = (undefined4 *)FUN_007035d0();
                uVar5 = *local_28;
              }
              else {
                if (*(char *)((int)local_28 + 0x46) != '\0') {
                  local_4c = (undefined1 *)0x703c1b;
                  cVar3 = FUN_00724158(param_1);
                  if ((cVar3 == '\0') || (*(int *)(param_1 + 0x158) < 2)) goto LAB_00703c39;
                }
                if (*(int *)(param_1 + 100) < (int)local_28[2]) goto LAB_00703c39;
              }
              local_4c = &DAT_007040f4;
              local_50 = (undefined1 *)local_28[1];
              local_54 = &LAB_00704144;
              FUN_0040565c(&local_3c,3);
              local_4c = (undefined1 *)0x703c7a;
              FUN_006d28f8(PTR_DAT_006cc754,local_3c,0xff);
              local_4c = (undefined1 *)0x703c98;
              FUN_00702614(param_1,*local_28,local_c / (int)local_28[0xe]);
              iVar6 = iVar6 - (local_c / (int)local_28[0xe]) * local_28[0xe];
              local_c = local_c - (local_c / (int)local_28[0xe]) * local_28[0xe];
              uStack_20._0_3_ = CONCAT12(1,(undefined2)uStack_20);
              uStack_20 = CONCAT13(1,(undefined3)uStack_20);
            }
          }
        }
      }
      local_4c = (undefined1 *)local_28[0xe];
    } while (local_c / (int)local_4c != 0);
  }
  puVar2 = local_40;
  *in_FS_OFFSET = local_48;
  local_40 = (undefined1 *)0x703e68;
  local_24 = (int *)FUN_0040437c(PTR_PTR_00426744,1,puVar2);
  local_44 = &LAB_00703f4c;
  local_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_48;
  local_4c = (undefined1 *)0x703e87;
  local_40 = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0xc0));
  if (-1 < iVar6 + -1) {
    iVar4 = 0;
    do {
      local_4c = (undefined1 *)0x703ea5;
      cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOHarvestFish_007041c4);
      if (((cVar3 == '\0') ||
          (*(char *)(*(int *)(*(int *)(param_1 + 0xc0) + 0xc + iVar4 * 0x40) + 0x65) == '\0')) &&
         (0 < *(int *)(*(int *)(param_1 + 0xc0) + 0x10 + iVar4 * 0x40))) {
        local_4c = (undefined1 *)0x703eea;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0xc0) + iVar4 * 0x40),&local_4c);
        puVar2 = local_4c;
        local_4c = (undefined1 *)0x703ef5;
        (**(code **)(*local_24 + 0x38))(local_24,puVar2);
      }
      iVar4 = iVar4 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  local_4c = (undefined1 *)0x703f01;
  iVar6 = (**(code **)(*local_24 + 0x14))();
  if (0 < iVar6) {
    local_4c = (undefined1 *)0x703f10;
    FUN_0042a4a4(local_24,&local_30);
    local_4c = (undefined1 *)0x0;
    local_50 = (undefined1 *)0x703f1d;
    FUN_0042a4a4(local_24,&local_50);
    puVar2 = local_50;
    local_50 = (undefined1 *)0x703f2a;
    FUN_0070435c(param_1,puVar2,0);
    local_50 = (undefined1 *)0x703f32;
    FUN_00704804(param_1);
    uStack_20 = CONCAT13(1,(undefined3)uStack_20);
  }
  puVar2 = local_40;
  *in_FS_OFFSET = local_48;
  local_40 = &LAB_00703f53;
  local_44 = (undefined1 *)0x703f4b;
  FUN_004043ac(local_24,local_48,puVar2);
  return;
}

