// rea decompile_all
// name: FUN_006da92c
// address: 0x6da92c
// body: available
// range: 0x6da92c-0x6dade4 inclusive
// range: 0x6dadfd-0x6dae12 inclusive
// range: 0x6dae1d-0x6dae88 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da954 (push 0x6dae89 followed by fs-segment stack chaining); handler 0x6dae89 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da962 (push 0x6dae13 followed by fs-segment stack chaining); handler 0x6dae13 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da9fb (push 0x6dade5 followed by fs-segment stack chaining); handler 0x6dade5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006da92c(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int extraout_EDX;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  undefined4 local_3c;
  int *local_38;
  undefined1 *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  undefined4 *local_20;
  undefined1 *local_1c;
  int iVar8;
  int *local_c;
  undefined4 local_8;
  
  iVar6 = 0xe;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_1c = (undefined1 *)0x6da949;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = &DAT_006dae89;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = (int *)&LAB_006dae13;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x6da970;
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_20,local_8);
  local_34 = (undefined1 *)0x6da97b;
  FUN_005e5b04(local_20,&local_c);
  if (DAT_0078db68 == 0) {
    local_34 = (undefined1 *)0x6da990;
    DAT_0078db68 = FUN_0040437c(PTR_PTR_004260e0,1);
  }
  if (local_c != (int *)0x0) {
    local_34 = (undefined1 *)0x6da9a8;
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
    if (iVar6 != 0) {
      local_34 = (undefined1 *)0x6da9c6;
      iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
      if (-1 < (int)(*(undefined1 **)(iVar6 + 8) + -1)) {
        iVar8 = 0;
        local_1c = *(undefined1 **)(iVar6 + 8);
        do {
          local_34 = (undefined1 *)0x6da9ed;
          puVar2 = (undefined4 *)FUN_0040637c(0x38,PTR_DAT_006cc5cc);
          local_38 = (int *)&LAB_006dade5;
          local_3c = *in_FS_OFFSET;
          *in_FS_OFFSET = &local_3c;
          local_40 = (int *)0x6daa0b;
          local_34 = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6daa16;
          FUN_005ecadc(uVar3,iVar8,&local_24);
          local_40 = (int *)0x6daa23;
          uVar3 = (**(code **)(*local_24 + 0x34))(local_24,&DAT_006daeb0);
          *puVar2 = uVar3;
          local_40 = (int *)0x6daa35;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6daa40;
          FUN_005ecadc(uVar3,iVar8,&local_28);
          local_40 = (int *)0x6daa4d;
          uVar3 = (**(code **)(*local_28 + 0x34))(local_28,u_buy_coupon_006daebc);
          puVar2[1] = uVar3;
          local_40 = (int *)0x6daa60;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6daa6b;
          FUN_005ecadc(uVar3,iVar8,&local_2c);
          local_40 = (int *)0x6daa78;
          uVar3 = (**(code **)(*local_2c + 0x34))(local_2c,&PTR_DAT_006daed8);
          puVar2[7] = uVar3;
          local_40 = (int *)0x6daa8b;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6daa96;
          FUN_005ecadc(uVar3,iVar8,&local_30);
          local_40 = (int *)0x6daaa3;
          uVar3 = (**(code **)(*local_30 + 0x34))(local_30,u_worktime_006daef8);
          puVar2[8] = uVar3;
          local_40 = (int *)0x6daab6;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6daac1;
          FUN_005ecadc(uVar3,iVar8,&local_38);
          local_40 = (int *)0x6daad1;
          (**(code **)(*local_38 + 0x4c))(local_38,u_name_006daf10,&local_34);
          local_40 = (int *)0x6daadf;
          FUN_00405564(puVar2 + 4,local_34);
          local_40 = (int *)0x6daaec;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6daaf7;
          FUN_005ecadc(uVar3,iVar8,&local_40);
          piVar1 = local_40;
          iVar6 = *local_40;
          local_40 = (int *)0x6dab07;
          (**(code **)(iVar6 + 0x4c))(piVar1,u_desc_006daf20,&local_3c);
          local_40 = (int *)0x6dab15;
          FUN_00405564(puVar2 + 3,local_3c);
          local_40 = (int *)0x6dab22;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6dab2d;
          FUN_005ecadc(uVar3,iVar8,&local_44);
          local_40 = (int *)0x6dab3a;
          iVar6 = (**(code **)(*local_44 + 0x34))(local_44,u_show_006daf30);
          *(bool *)(puVar2 + 5) = extraout_EDX == 0 && iVar6 == 1;
          *(undefined1 *)((int)puVar2 + 0x15) = 0;
          local_40 = (int *)0x6dab5f;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6dab6a;
          FUN_005ecadc(uVar3,iVar8,&local_48);
          local_40 = (int *)0x6dab77;
          iVar6 = (**(code **)(*local_48 + 0x5c))(local_48,u_materials_006daf40);
          local_40 = *(int **)(iVar6 + 8);
          local_44 = (int *)0x6dab91;
          FUN_00406a34(puVar2 + 0xc,PTR_DAT_006cc584,1);
          local_40 = (int *)0x6daba1;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6dabac;
          FUN_005ecadc(uVar3,iVar8,&local_4c);
          local_40 = (int *)0x6dabb9;
          iVar6 = (**(code **)(*local_4c + 0x5c))(local_4c,u_materials_006daf40);
          iVar6 = *(int *)(iVar6 + 8);
          if (-1 < iVar6 + -1) {
            iVar7 = 0;
            do {
              local_40 = (int *)0x6dabd5;
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
              local_40 = (int *)0x6dabe0;
              FUN_005ecadc(uVar3,iVar8,&local_54);
              local_40 = (int *)0x6dabed;
              uVar3 = (**(code **)(*local_54 + 0x5c))(local_54,u_materials_006daf40);
              local_40 = (int *)0x6dabf7;
              FUN_005ecadc(uVar3,iVar7,&local_50);
              local_40 = (int *)0x6dac04;
              uVar3 = (**(code **)(*local_50 + 0x34))(local_50,u_itemid_006daf58);
              *(undefined4 *)(puVar2[0xc] + iVar7 * 0xc) = uVar3;
              local_40 = (int *)0x6dac1d;
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
              local_40 = (int *)0x6dac28;
              FUN_005ecadc(uVar3,iVar8,&local_5c);
              local_40 = (int *)0x6dac35;
              uVar3 = (**(code **)(*local_5c + 0x5c))(local_5c,u_materials_006daf40);
              local_40 = (int *)0x6dac3f;
              FUN_005ecadc(uVar3,iVar7,&local_58);
              local_40 = (int *)0x6dac4c;
              uVar3 = (**(code **)(*local_58 + 0x34))(local_58,&PTR_LAB_006daf6c);
              *(undefined4 *)(puVar2[0xc] + 4 + iVar7 * 0xc) = uVar3;
              local_40 = (int *)0x6dac71;
              iVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                   *(undefined4 *)(puVar2[0xc] + iVar7 * 0xc));
              if (iVar4 != 0) {
                *(undefined1 *)(iVar4 + 0x1c) = 1;
                local_40 = (int *)0x6dac8c;
                iVar5 = FUN_00406858(*(undefined4 *)(iVar4 + 0x20));
                local_40 = (int *)(iVar5 + 1);
                local_44 = (int *)0x6daca8;
                FUN_00406a34(iVar4 + 0x20,PTR_DAT_006c11e4,1);
                *(undefined4 **)(*(int *)(iVar4 + 0x20) + iVar5 * 4) = puVar2;
              }
              iVar7 = iVar7 + 1;
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
          }
          local_40 = (int *)0x6daccc;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6dacd7;
          FUN_005ecadc(uVar3,iVar8,&local_60);
          local_40 = (int *)0x6dace4;
          iVar6 = (**(code **)(*local_60 + 0x5c))(local_60,u_product_006daf78);
          local_40 = *(int **)(iVar6 + 8);
          local_44 = (int *)0x6dacfe;
          FUN_00406a34(puVar2 + 0xd,PTR_DAT_006cc5a8,1);
          local_40 = (int *)0x6dad0e;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
          local_40 = (int *)0x6dad19;
          FUN_005ecadc(uVar3,iVar8,&local_64);
          local_40 = (int *)0x6dad26;
          iVar6 = (**(code **)(*local_64 + 0x5c))(local_64,u_product_006daf78);
          iVar6 = *(int *)(iVar6 + 8);
          if (-1 < iVar6 + -1) {
            iVar7 = 0;
            do {
              local_40 = (int *)0x6dad42;
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
              local_40 = (int *)0x6dad4d;
              FUN_005ecadc(uVar3,iVar8,&local_6c);
              local_40 = (int *)0x6dad5a;
              uVar3 = (**(code **)(*local_6c + 0x5c))(local_6c,u_product_006daf78);
              local_40 = (int *)0x6dad64;
              FUN_005ecadc(uVar3,iVar7,&local_68);
              local_40 = (int *)0x6dad71;
              uVar3 = (**(code **)(*local_68 + 0x34))(local_68,u_itemid_006daf58);
              *(undefined4 *)(puVar2[0xd] + iVar7 * 0xc) = uVar3;
              local_40 = (int *)0x6dad8a;
              uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_formula_006dae9c);
              local_40 = (int *)0x6dad95;
              FUN_005ecadc(uVar3,iVar8,&local_74);
              local_40 = (int *)0x6dada2;
              uVar3 = (**(code **)(*local_74 + 0x5c))(local_74,u_product_006daf78);
              local_40 = (int *)0x6dadac;
              FUN_005ecadc(uVar3,iVar7,&local_70);
              local_40 = (int *)0x6dadb9;
              uVar3 = (**(code **)(*local_70 + 0x34))(local_70,&PTR_LAB_006daf6c);
              *(undefined4 *)(puVar2[0xd] + 4 + iVar7 * 0xc) = uVar3;
              iVar7 = iVar7 + 1;
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
          }
          local_40 = (int *)0x6daddb;
          FUN_00428b94(DAT_0078db68,puVar2);
          *in_FS_OFFSET = local_3c;
          iVar8 = iVar8 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != (undefined1 *)0x0);
      }
      piVar1 = local_28;
      *in_FS_OFFSET = local_30;
      local_28 = (int *)0x6dae25;
      FUN_00407300(&local_c,local_30,piVar1);
      goto LAB_006dae25;
    }
  }
  *in_FS_OFFSET = local_30;
LAB_006dae25:
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006dae90;
  local_20 = (undefined4 *)0x6dae45;
  FUN_00405f54(&local_74,PTR_DAT_005e53f8,0xe);
  local_20 = (undefined4 *)0x6dae4d;
  FUN_004059e8(&local_3c);
  local_20 = (undefined4 *)0x6dae55;
  FUN_00407300(&local_38);
  local_20 = (undefined4 *)0x6dae5d;
  FUN_004059e8(&local_34);
  local_20 = (undefined4 *)0x6dae70;
  FUN_00405f54(&local_30,PTR_DAT_005e53f8,4);
  local_20 = (undefined4 *)0x6dae78;
  FUN_004059e8(&local_20);
  local_20 = (undefined4 *)0x6dae80;
  FUN_00407300(&local_c);
  local_20 = (undefined4 *)0x6dae88;
  FUN_004052dc(&local_8);
  return;
}

