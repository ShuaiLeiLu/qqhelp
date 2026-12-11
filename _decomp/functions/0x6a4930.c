// rea decompile_all
// name: FUN_006a4930
// address: 0x6a4930
// body: available
// range: 0x6a4930-0x6a4faa inclusive
// range: 0x6a4fb5-0x6a4fd1 inclusive
// range: 0x6a4fdc-0x6a504e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a495e (push 0x6a504f followed by fs-segment stack chaining); handler 0x6a504f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a496c (push 0x6a4fd2 followed by fs-segment stack chaining); handler 0x6a4fd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a4abc (push 0x6a4fab followed by fs-segment stack chaining); handler 0x6a4fab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a4930(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  int *local_c4;
  int *local_c0;
  int *local_bc;
  int *local_b8;
  undefined4 local_b4;
  int *local_b0;
  int *local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  undefined4 local_60;
  undefined1 local_5c [20];
  undefined4 uStack_48;
  int iStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  int iVar6;
  undefined1 auStack_a [2];
  undefined4 local_8;
  
  iVar5 = 0x18;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x6a4953;
  FUN_00405e38(local_5c,PTR_DAT_006cc510);
  local_20 = &LAB_006a504f;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  puStack_2c = &LAB_006a4fd2;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x6a4985;
  puStack_28 = auStack_a + 6;
  local_1c = auStack_a + 6;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCGetStorage_006a50ac,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a5068);
  uStack_34 = 1;
  puStack_38 = auStack_a + -6;
  puStack_3c = (undefined1 *)0x6a4998;
  FUN_0069a0c4(param_1,0x37,local_5c);
  puStack_3c = (undefined1 *)0x6a49a3;
  FUN_00405b74(&local_60,unaff_EBX);
  puStack_3c = (undefined1 *)0x6a49ae;
  FUN_005e5b04(local_60,auStack_a + -10);
  local_8 = 0;
  puStack_3c = (undefined1 *)0x6a49be;
  iVar5 = (**(code **)(*unaff_ESI + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
    iVar6 = 0;
    local_24 = *(undefined1 **)(iVar5 + 8);
    do {
      puStack_3c = (undefined1 *)0x6a49e0;
      uVar2 = (**(code **)(*unaff_ESI + 0x90))();
      puStack_3c = (undefined1 *)0x6a49eb;
      FUN_005ecadc(uVar2,iVar6,&local_64);
      puStack_3c = (undefined1 *)0x6a49f8;
      iVar5 = (**(code **)(*local_64 + 0x34))(local_64,u_type_006a50c0);
      if (extraout_EDX == 0 && iVar5 == 2) {
LAB_006a4a5c:
        local_8 = local_8 + 1;
      }
      else {
        puStack_3c = (undefined1 *)0x6a4a0d;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        puStack_3c = (undefined1 *)0x6a4a18;
        FUN_005ecadc(uVar2,iVar6,&local_68);
        puStack_3c = (undefined1 *)0x6a4a25;
        iVar5 = (**(code **)(*local_68 + 0x34))(local_68,u_type_006a50c0);
        if (extraout_EDX_00 == 0 && iVar5 == 3) goto LAB_006a4a5c;
        puStack_3c = (undefined1 *)0x6a4a3a;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        puStack_3c = (undefined1 *)0x6a4a45;
        FUN_005ecadc(uVar2,iVar6,&local_6c);
        puStack_3c = (undefined1 *)0x6a4a52;
        iVar5 = (**(code **)(*local_6c + 0x34))(local_6c,u_type_006a50c0);
        if ((extraout_EDX_01 == 0) && (iVar5 == 8)) goto LAB_006a4a5c;
      }
      iVar6 = iVar6 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != (undefined1 *)0x0);
  }
  puStack_3c = (undefined1 *)local_8;
  puStack_40 = (undefined1 *)0x6a4a87;
  FUN_00406a34(param_1 + 0x100,PTR_DAT_00699dd8,1);
  local_1c = (undefined1 *)0x0;
  puStack_3c = (undefined1 *)0x6a4a9a;
  iVar5 = (**(code **)(*unaff_ESI + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
    iVar6 = 0;
    local_24 = *(undefined1 **)(iVar5 + 8);
    do {
      puStack_40 = &LAB_006a4fab;
      iStack_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&iStack_44;
      uStack_48 = 0x6a4aca;
      puStack_3c = auStack_a + 6;
      uVar2 = (**(code **)(*unaff_ESI + 0x90))();
      uStack_48 = 0x6a4ad5;
      FUN_005ecadc(uVar2,iVar6,&local_70);
      uStack_48 = 0x6a4ae2;
      iVar5 = (**(code **)(*local_70 + 0x34))(local_70,u_type_006a50c0);
      if ((extraout_EDX_02 == 0) && (iVar5 == 2)) {
        uStack_48 = 0x6a4aff;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4b0a;
        FUN_005ecadc(uVar2,iVar6,&local_74);
        uStack_48 = 0x6a4b17;
        uVar2 = (**(code **)(*local_74 + 0x34))(local_74,&DAT_006a50d0);
        uStack_48 = 0x6a4b27;
        local_20 = (undefined1 *)FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar2);
        uStack_48 = 0x6a4b35;
        uVar3 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4b40;
        FUN_005ecadc(uVar3,iVar6,&local_78);
        uStack_48 = 0x6a4b4d;
        uVar3 = (**(code **)(*local_78 + 0x34))(local_78,u_price_006a50dc);
        *(undefined4 *)(local_20 + 0x20) = uVar3;
        uStack_48 = 0x6a4b5e;
        uVar3 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4b69;
        FUN_005ecadc(uVar3,iVar6,&local_7c);
        uStack_48 = 0x6a4b76;
        uVar1 = (**(code **)(*local_7c + 0x2c))(local_7c,u_lock_006a50ec);
        iVar5 = (int)local_1c;
        *(undefined1 *)(*(int *)(param_1 + 0x100) + 0x10 + (int)local_1c * 0x18) = uVar1;
        *(undefined4 *)(*(int *)(param_1 + 0x100) + (int)local_1c * 0x18) = uVar2;
        uStack_48 = 0x6a4bad;
        FUN_00405330(*(int *)(param_1 + 0x100) + 4 + (int)local_1c * 0x18,
                     *(undefined4 *)(local_20 + 0xc));
        uStack_48 = 0x6a4bb8;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4bc3;
        FUN_005ecadc(uVar2,iVar6,&local_80);
        uStack_48 = 0x6a4bd0;
        uVar2 = (**(code **)(*local_80 + 0x34))(local_80,u_amount_006a50fc);
        *(undefined4 *)(*(int *)(param_1 + 0x100) + 8 + iVar5 * 0x18) = uVar2;
        uStack_48 = 0x6a4be8;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4bf3;
        FUN_005ecadc(uVar2,iVar6,&local_84);
        uStack_48 = 0x6a4c00;
        uVar2 = (**(code **)(*local_84 + 0x34))(local_84,&PTR_LAB_006a5110);
        *(undefined4 *)(*(int *)(param_1 + 0x100) + 0xc + iVar5 * 0x18) = uVar2;
        uStack_48 = 0x6a4c18;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4c26;
        FUN_005ecadc(uVar2,iVar6,&local_88);
        uStack_48 = 0x6a4c36;
        uVar2 = (**(code **)(*local_88 + 0x34))(local_88,u_price_006a50dc);
        *(undefined4 *)(*(int *)(param_1 + 0x100) + 0x14 + iVar5 * 0x18) = uVar2;
        local_1c = (undefined1 *)((int)local_1c + 1);
      }
      else {
        uStack_48 = 0x6a4c56;
        uVar2 = (**(code **)(*unaff_ESI + 0x90))();
        uStack_48 = 0x6a4c64;
        FUN_005ecadc(uVar2,iVar6,&local_8c);
        uStack_48 = 0x6a4c74;
        iVar5 = (**(code **)(*local_8c + 0x34))(local_8c,u_type_006a50c0);
        if ((extraout_EDX_03 == 0) && (iVar5 == 3)) {
          uStack_48 = 0x6a4c91;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4c9f;
          FUN_005ecadc(uVar2,iVar6,&local_90);
          uStack_48 = 0x6a4caf;
          iVar4 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_006a50d0);
          uStack_48 = 0x6a4cc5;
          local_20 = (undefined1 *)FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,iVar4 + -10000);
          uStack_48 = 0x6a4cd3;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4ce1;
          FUN_005ecadc(uVar2,iVar6,&local_94);
          uStack_48 = 0x6a4cf1;
          uVar2 = (**(code **)(*local_94 + 0x34))(local_94,u_price_006a50dc);
          iVar5 = (int)local_1c;
          *(undefined4 *)(local_20 + 0x1c) = uVar2;
          *(int *)(*(int *)(param_1 + 0x100) + (int)local_1c * 0x18) = iVar4;
          uStack_48 = 0x6a4d1a;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4d28;
          FUN_005ecadc(uVar2,iVar6,&local_98);
          uStack_48 = 0x6a4d38;
          uVar1 = (**(code **)(*local_98 + 0x2c))(local_98,u_lock_006a50ec);
          *(undefined1 *)(*(int *)(param_1 + 0x100) + 0x10 + iVar5 * 0x18) = uVar1;
          uStack_48 = 0x6a4d5d;
          FUN_00405330(*(int *)(param_1 + 0x100) + 4 + iVar5 * 0x18,*(undefined4 *)(local_20 + 8));
          uStack_48 = 0x6a4d68;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4d76;
          FUN_005ecadc(uVar2,iVar6,&local_9c);
          uStack_48 = 0x6a4d86;
          uVar2 = (**(code **)(*local_9c + 0x34))(local_9c,u_amount_006a50fc);
          *(undefined4 *)(*(int *)(param_1 + 0x100) + 8 + iVar5 * 0x18) = uVar2;
          uStack_48 = 0x6a4d9e;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4dac;
          FUN_005ecadc(uVar2,iVar6,&local_a0);
          uStack_48 = 0x6a4dbc;
          uVar2 = (**(code **)(*local_a0 + 0x34))(local_a0,&PTR_LAB_006a5110);
          *(undefined4 *)(*(int *)(param_1 + 0x100) + 0xc + iVar5 * 0x18) = uVar2;
          uStack_48 = 0x6a4dd4;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4de2;
          FUN_005ecadc(uVar2,iVar6,&local_a4);
          uStack_48 = 0x6a4df2;
          uVar2 = (**(code **)(*local_a4 + 0x34))(local_a4,u_price_006a50dc);
          *(undefined4 *)(*(int *)(param_1 + 0x100) + 0x14 + iVar5 * 0x18) = uVar2;
          local_1c = (undefined1 *)((int)local_1c + 1);
        }
        else {
          uStack_48 = 0x6a4e12;
          uVar2 = (**(code **)(*unaff_ESI + 0x90))();
          uStack_48 = 0x6a4e20;
          FUN_005ecadc(uVar2,iVar6,&local_a8);
          uStack_48 = 0x6a4e30;
          iVar5 = (**(code **)(*local_a8 + 0x34))(local_a8,u_type_006a50c0);
          if ((extraout_EDX_04 == 0) && (iVar5 == 8)) {
            uStack_48 = 0x6a4e4d;
            uVar2 = (**(code **)(*unaff_ESI + 0x90))();
            uStack_48 = 0x6a4e5b;
            FUN_005ecadc(uVar2,iVar6,&local_ac);
            uStack_48 = 0x6a4e6b;
            uVar2 = (**(code **)(*local_ac + 0x34))(local_ac,&DAT_006a50d0);
            uStack_48 = 0x6a4e78;
            uVar3 = (**(code **)(*unaff_ESI + 0x90))();
            uStack_48 = 0x6a4e86;
            FUN_005ecadc(uVar3,iVar6,&local_b0);
            uStack_48 = 0x6a4e96;
            uVar1 = (**(code **)(*local_b0 + 0x2c))(local_b0,u_lock_006a50ec);
            iVar5 = (int)local_1c;
            *(undefined1 *)(*(int *)(param_1 + 0x100) + 0x10 + (int)local_1c * 0x18) = uVar1;
            *(undefined4 *)(*(int *)(param_1 + 0x100) + (int)local_1c * 0x18) = uVar2;
            uStack_48 = 0x6a4ec0;
            uVar2 = (**(code **)(*unaff_ESI + 0x90))();
            uStack_48 = 0x6a4ece;
            FUN_005ecadc(uVar2,iVar6,&local_b8);
            uStack_48 = 0x6a4ee4;
            (**(code **)(*local_b8 + 0x4c))(local_b8,u_cName_006a511c,&local_b4);
            uStack_48 = 0x6a4efc;
            FUN_00405564(*(int *)(param_1 + 0x100) + 4 + iVar5 * 0x18,local_b4);
            uStack_48 = 0x6a4f07;
            uVar2 = (**(code **)(*unaff_ESI + 0x90))();
            uStack_48 = 0x6a4f15;
            FUN_005ecadc(uVar2,iVar6,&local_bc);
            uStack_48 = 0x6a4f25;
            uVar2 = (**(code **)(*local_bc + 0x34))(local_bc,u_amount_006a50fc);
            *(undefined4 *)(*(int *)(param_1 + 0x100) + 8 + iVar5 * 0x18) = uVar2;
            uStack_48 = 0x6a4f3d;
            uVar2 = (**(code **)(*unaff_ESI + 0x90))();
            uStack_48 = 0x6a4f4b;
            FUN_005ecadc(uVar2,iVar6,&local_c0);
            uStack_48 = 0x6a4f5b;
            uVar2 = (**(code **)(*local_c0 + 0x34))(local_c0,&PTR_LAB_006a5110);
            *(undefined4 *)(*(int *)(param_1 + 0x100) + 0xc + iVar5 * 0x18) = uVar2;
            uStack_48 = 0x6a4f73;
            uVar2 = (**(code **)(*unaff_ESI + 0x90))();
            uStack_48 = 0x6a4f81;
            FUN_005ecadc(uVar2,iVar6,&local_c4);
            uStack_48 = 0x6a4f91;
            uVar2 = (**(code **)(*local_c4 + 0x34))(local_c4,u_price_006a50dc);
            *(undefined4 *)(*(int *)(param_1 + 0x100) + 0x14 + iVar5 * 0x18) = uVar2;
            local_1c = (undefined1 *)((int)local_1c + 1);
          }
        }
      }
      *in_FS_OFFSET = iStack_44;
      iVar6 = iVar6 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != (undefined1 *)0x0);
  }
  puStack_40 = (undefined1 *)0x6a4fc7;
  puStack_3c = auStack_a + 6;
  FUN_006a47ec();
  iVar5 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x6a4fe4;
  FUN_00407300(auStack_a + -10,puStack_38,iVar5);
  *in_FS_OFFSET = (int)puStack_2c;
  local_24 = &LAB_006a5056;
  puStack_28 = (undefined1 *)0x6a5007;
  FUN_00405f54(&local_c4,PTR_DAT_005e53f8,4);
  puStack_28 = (undefined1 *)0x6a5012;
  FUN_004059e8(&local_b4);
  puStack_28 = (undefined1 *)0x6a5028;
  FUN_00405f54(&local_b0,PTR_DAT_005e53f8,0x14);
  puStack_28 = (undefined1 *)0x6a5030;
  FUN_004059e8(&local_60);
  puStack_28 = (undefined1 *)0x6a503e;
  FUN_00405f08(local_5c,PTR_DAT_006cc510);
  puStack_28 = (undefined1 *)0x6a5046;
  FUN_00407300(auStack_a + -10);
  puStack_28 = (undefined1 *)0x6a504e;
  FUN_004052dc(auStack_a + -6);
  return;
}

