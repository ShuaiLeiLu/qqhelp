// rea decompile_all
// name: FUN_006fc5f0
// address: 0x6fc5f0
// body: available
// range: 0x6fc5f0-0x6fc8cc inclusive
// range: 0x6fc8d4-0x6fc9b8 inclusive
// range: 0x6fc9c0-0x6fca5d inclusive
// range: 0x6fca65-0x6fcbaf inclusive
// range: 0x6fcbb7-0x6fcbc0 inclusive
// range: 0x6fcbdc-0x6fcbf1 inclusive
// range: 0x6fcc0d-0x6fcd97 inclusive
// range: 0x6fcda2-0x6fcdb7 inclusive
// range: 0x6fcdc2-0x6fcdfb inclusive
// range: 0x6fce06-0x6fce73 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc61e (push 0x6fce74 followed by fs-segment stack chaining); handler 0x6fce74 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc62c (push 0x6fcbf2 followed by fs-segment stack chaining); handler 0x6fcbf2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc7e0 (push 0x6fcbc1 followed by fs-segment stack chaining); handler 0x6fcbc1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc838 (push 0x6fc8cd followed by fs-segment stack chaining); handler 0x6fc8cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc8df (push 0x6fc9b9 followed by fs-segment stack chaining); handler 0x6fc9b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fc9cb (push 0x6fca5e followed by fs-segment stack chaining); handler 0x6fca5e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fca70 (push 0x6fcbb0 followed by fs-segment stack chaining); handler 0x6fcbb0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fcc18 (push 0x6fcdb8 followed by fs-segment stack chaining); handler 0x6fcdb8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fcc8f (push 0x6fcd98 followed by fs-segment stack chaining); handler 0x6fcd98 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fcdd5 (push 0x6fcdfc followed by fs-segment stack chaining); handler 0x6fcdfc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. 
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


void FUN_006fc5f0(int param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int *unaff_EBX;
  int iVar6;
  int iVar7;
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
  undefined4 local_88;
  undefined1 local_84 [8];
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 uStack_54;
  int iStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 *puStack_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  int local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int iVar8;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 0x18;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x6fc613;
  local_8 = param_1;
  FUN_00405e38(local_84,PTR_DAT_006cc4e0);
  local_20 = &LAB_006fce74;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = &LAB_006fcbf2;
  local_30 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_7c = 0;
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_34 = (undefined1 *)0x6fc661;
  local_28 = local_84 + 0x80;
  local_1c = local_84 + 0x80;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCBag_006fcee8,
               s_http___farm__s_qq_com_cgi_bin_cg_006fce8c);
  local_34 = (undefined1 *)0x1;
  puStack_38 = &local_c;
  puStack_3c = (undefined1 *)0x6fc676;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x38),local_84);
  puStack_3c = (undefined1 *)0x6fc684;
  FUN_00405b74(&local_88,local_c);
  puStack_3c = (undefined1 *)0x6fc692;
  FUN_005e5b04(local_88,local_84 + 0x74);
  iVar6 = 0;
  iVar7 = 0;
  iVar5 = 0;
  local_1c = (undefined1 *)0x0;
  puStack_3c = (undefined1 *)0x6fc6ab;
  iVar3 = (**(code **)(*unaff_EBX + 0x90))();
  if (-1 < *(int *)(iVar3 + 8) + -1) {
    iVar8 = 0;
    local_34 = (undefined1 *)*(int *)(iVar3 + 8);
    do {
      puStack_3c = (undefined1 *)0x6fc6c9;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      puStack_3c = (undefined1 *)0x6fc6d7;
      FUN_005ecadc(uVar4,iVar8,&local_8c);
      puStack_3c = (undefined1 *)0x6fc6e7;
      iVar3 = (**(code **)(*local_8c + 0x34))(local_8c,u_type_006fcef4);
      if (iVar3 == 1) {
        iVar6 = iVar6 + 1;
      }
      else if (iVar3 == 3) {
        iVar7 = iVar7 + 1;
      }
      else if (iVar3 == 0x17) {
        iVar5 = iVar5 + 1;
      }
      else if (iVar3 == 0x18) {
        local_1c = (undefined1 *)((int)local_1c + 1);
      }
      iVar8 = iVar8 + 1;
      local_34 = (undefined1 *)((int)local_34 + -1);
    } while (local_34 != (undefined1 *)0x0);
  }
  local_20 = (undefined1 *)0x0;
  local_24 = 0;
  local_28 = (undefined1 *)0x0;
  local_2c = (undefined1 *)0x0;
  *(undefined4 *)(local_8 + 0x64c) = 0xffffffff;
  *(undefined4 *)(local_8 + 0x650) = 0xffffffff;
  puStack_40 = (undefined4 *)0x6fc756;
  puStack_3c = (undefined1 *)iVar6;
  FUN_00406a34(local_8 + 0x13c,PTR_DAT_006c127c,1);
  puStack_40 = (undefined4 *)0x6fc772;
  puStack_3c = (undefined1 *)iVar7;
  FUN_00406a34(local_8 + 0x638,PTR_DAT_006eb62c,1);
  puStack_40 = (undefined4 *)0x6fc791;
  puStack_3c = (undefined1 *)iVar5;
  FUN_00406a34(local_8 + 0x640,PTR_DAT_006eb658,1);
  puStack_3c = local_1c;
  puStack_40 = (undefined4 *)0x6fc7b0;
  FUN_00406a34(local_8 + 0x63c,PTR_DAT_006eb6b0,1);
  puStack_3c = (undefined1 *)0x6fc7be;
  iVar5 = (**(code **)(*unaff_EBX + 0x90))();
  local_34 = *(undefined1 **)(iVar5 + 8);
  if (-1 < (int)local_34 + -1) {
    iVar5 = 0;
    do {
      puStack_40 = (undefined4 *)&LAB_006fcbc1;
      puStack_44 = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&puStack_44;
      puStack_48 = (undefined1 *)0x6fc7ee;
      puStack_3c = local_84 + 0x80;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      puStack_48 = (undefined1 *)0x6fc7fc;
      FUN_005ecadc(uVar4,iVar5,&local_90);
      puStack_48 = (undefined1 *)0x6fc80c;
      iVar3 = (**(code **)(*local_90 + 0x34))(local_90,u_type_006fcef4);
      if (iVar3 == 1) {
        puStack_4c = &LAB_006fc8cd;
        iStack_50 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_50;
        uStack_54 = 0x6fc846;
        puStack_48 = local_84 + 0x80;
        uVar4 = (**(code **)(*unaff_EBX + 0x90))();
        uStack_54 = 0x6fc854;
        FUN_005ecadc(uVar4,iVar5,&local_94);
        uStack_54 = 0x6fc864;
        uVar4 = (**(code **)(*local_94 + 0x34))(local_94,&DAT_006fcf04);
        uStack_54 = 0x6fc874;
        uVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
        *(undefined4 *)(*(int *)(local_8 + 0x13c) + (int)local_20 * 8) = uVar4;
        uStack_54 = 0x6fc88e;
        uVar4 = (**(code **)(*unaff_EBX + 0x90))();
        uStack_54 = 0x6fc89c;
        FUN_005ecadc(uVar4,iVar5,&local_98);
        uStack_54 = 0x6fc8ac;
        uVar4 = (**(code **)(*local_98 + 0x34))(local_98,u_amount_006fcf10);
        *(undefined4 *)(*(int *)(local_8 + 0x13c) + 4 + (int)local_20 * 8) = uVar4;
        *in_FS_OFFSET = iStack_50;
        return;
      }
      if (iVar3 == 3) {
        puStack_4c = &LAB_006fc9b9;
        iStack_50 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_50;
        uStack_54 = 0x6fc8ed;
        puStack_48 = local_84 + 0x80;
        uVar4 = (**(code **)(*unaff_EBX + 0x90))();
        uStack_54 = 0x6fc8fb;
        FUN_005ecadc(uVar4,iVar5,&local_9c);
        uStack_54 = 0x6fc90b;
        uVar4 = (**(code **)(*local_9c + 0x34))(local_9c,&DAT_006fcf24);
        uStack_54 = 0x6fc915;
        uVar4 = FUN_00705744(local_8,uVar4);
        *(undefined4 *)(*(int *)(local_8 + 0x638) + local_24 * 8) = uVar4;
        uStack_54 = 0x6fc92f;
        uVar4 = (**(code **)(*unaff_EBX + 0x90))();
        uStack_54 = 0x6fc93d;
        FUN_005ecadc(uVar4,iVar5,&local_a0);
        uStack_54 = 0x6fc94d;
        uVar4 = (**(code **)(*local_a0 + 0x34))(local_a0,u_amount_006fcf10);
        *(undefined4 *)(*(int *)(local_8 + 0x638) + 4 + local_24 * 8) = uVar4;
        if ((*(int *)(local_8 + 0x64c) < 0) &&
           (0 < *(int *)(*(int *)(*(int *)(local_8 + 0x638) + local_24 * 8) + 8))) {
          *(int *)(local_8 + 0x64c) = local_24;
        }
        if (-1 < *(int *)(local_8 + 0x64c)) {
          *in_FS_OFFSET = iStack_50;
          return;
        }
        uStack_54 = 0x6fc99b;
        FUN_00404cfc();
        *in_FS_OFFSET = (int)puStack_44;
      }
      else {
        if (iVar3 == 0x17) {
          puStack_4c = &LAB_006fca5e;
          iStack_50 = *in_FS_OFFSET;
          *in_FS_OFFSET = (int)&iStack_50;
          uStack_54 = 0x6fc9d9;
          puStack_48 = local_84 + 0x80;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          uStack_54 = 0x6fc9e7;
          FUN_005ecadc(uVar4,iVar5,&local_a4);
          uStack_54 = 0x6fc9f7;
          uVar4 = (**(code **)(*local_a4 + 0x34))(local_a4,&DAT_006fcf30);
          uStack_54 = 0x6fca05;
          uVar4 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar4);
          puVar2 = local_28;
          *(undefined4 *)(*(int *)(local_8 + 0x640) + (int)local_28 * 0xc) = uVar4;
          uStack_54 = 0x6fca22;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          uStack_54 = 0x6fca30;
          FUN_005ecadc(uVar4,iVar5,&local_a8);
          uStack_54 = 0x6fca40;
          uVar4 = (**(code **)(*local_a8 + 0x34))(local_a8,u_amount_006fcf10);
          *(undefined4 *)(*(int *)(local_8 + 0x640) + 8 + (int)puVar2 * 0xc) = uVar4;
          *in_FS_OFFSET = iStack_50;
          return;
        }
        if (iVar3 == 0x18) {
          puStack_4c = &LAB_006fcbb0;
          iStack_50 = *in_FS_OFFSET;
          *in_FS_OFFSET = (int)&iStack_50;
          uStack_54 = 0x6fca7e;
          puStack_48 = local_84 + 0x80;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          uStack_54 = 0x6fca8c;
          FUN_005ecadc(uVar4,iVar5,&local_ac);
          uStack_54 = 0x6fca9c;
          uVar4 = (**(code **)(*local_ac + 0x34))(local_ac,&DAT_006fcf30);
          uStack_54 = 0x6fcaa6;
          uVar4 = FUN_007057b8(local_8,uVar4);
          *(undefined4 *)(*(int *)(local_8 + 0x63c) + (int)local_2c * 8) = uVar4;
          uStack_54 = 0x6fcac0;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          uStack_54 = 0x6fcace;
          FUN_005ecadc(uVar4,iVar5,&local_b0);
          uStack_54 = 0x6fcade;
          uVar4 = (**(code **)(*local_b0 + 0x34))(local_b0,u_amount_006fcf10);
          *(undefined4 *)(*(int *)(local_8 + 0x63c) + 4 + (int)local_2c * 8) = uVar4;
          uStack_54 = 0x6fcb0a;
          iVar3 = FUN_004058e0(&DAT_006fcf40,
                               *(undefined4 *)
                                (*(int *)(*(int *)(local_8 + 0x63c) + (int)local_2c * 8) + 4));
          if (iVar3 < 1) {
            if ((*(int *)(local_8 + 0x650) < 0) &&
               (0 < *(int *)(*(int *)(*(int *)(local_8 + 0x63c) + (int)local_2c * 8) + 8))) {
              *(undefined1 **)(local_8 + 0x650) = local_2c;
LAB_006fcb63:
              iVar5 = *(int *)(*(int *)(*(int *)(local_8 + 0x63c) + (int)local_2c * 8) + 8);
              if ((iVar5 < *(int *)(*(int *)(*(int *)(local_8 + 0x63c) +
                                            *(int *)(local_8 + 0x650) * 8) + 8)) && (0 < iVar5)) {
                *(undefined1 **)(local_8 + 0x650) = local_2c;
              }
              *in_FS_OFFSET = iStack_50;
              return;
            }
            if (-1 < *(int *)(local_8 + 0x650)) goto LAB_006fcb63;
            uStack_54 = 0x6fcb59;
            FUN_00404cfc();
            *in_FS_OFFSET = (int)puStack_44;
          }
          else {
            uStack_54 = 0x6fcb13;
            FUN_00404cfc();
            *in_FS_OFFSET = (int)puStack_44;
          }
        }
        else {
          *in_FS_OFFSET = (int)puStack_44;
        }
      }
      iVar5 = iVar5 + 1;
      local_34 = (undefined1 *)((int)local_34 + -1);
    } while (local_34 != (undefined1 *)0x0);
  }
  *in_FS_OFFSET = (int)puStack_38;
  local_34 = &LAB_006fcdb8;
  puStack_38 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_38;
  puStack_3c = (undefined1 *)0x6fcc31;
  local_30 = local_84 + 0x80;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetBag_006fcfb4,
               s_http___farm__s_qq_com_cgi_bin_cg_006fcf78);
  puStack_3c = (undefined1 *)0x1;
  puStack_40 = &local_c;
  puStack_44 = (undefined1 *)0x6fcc46;
  FUN_006ebda4(local_8,CONCAT22(extraout_var_00,0x16),local_84);
  puStack_44 = (undefined1 *)0x6fcc54;
  FUN_00405b74(&local_b4,local_c);
  puStack_44 = (undefined1 *)0x6fcc62;
  FUN_005e5b04(local_b4,local_84 + 0x74);
  puStack_44 = (undefined1 *)0x6fcc6d;
  iVar5 = (**(code **)(*unaff_EBX + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
    iVar3 = 0;
    local_34 = *(undefined1 **)(iVar5 + 8);
    do {
      puStack_48 = &LAB_006fcd98;
      puStack_4c = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&puStack_4c;
      iStack_50 = 0x6fcc9d;
      puStack_44 = local_84 + 0x80;
      uVar4 = (**(code **)(*unaff_EBX + 0x90))();
      iStack_50 = 0x6fccab;
      FUN_005ecadc(uVar4,iVar3,&local_b8);
      iStack_50 = 0x6fccbb;
      iVar5 = (**(code **)(*local_b8 + 0x34))(local_b8,u_type_006fcef4);
      if ((extraout_EDX == 0) && (iVar5 == 1)) {
        iStack_50 = 0x6fccd8;
        uVar4 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_50 = 0x6fcce6;
        FUN_005ecadc(uVar4,iVar3,&local_bc);
        iStack_50 = 0x6fccf6;
        uVar4 = (**(code **)(*local_bc + 0x34))(local_bc,&DAT_006fcf04);
        iStack_50 = 0x6fcd06;
        local_30 = (undefined1 *)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
        if (local_30 != (undefined1 *)0x0) {
          iStack_50 = 0x6fcd27;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          iStack_50 = 0x6fcd35;
          FUN_005ecadc(uVar4,iVar3,&local_c0);
          iStack_50 = 0x6fcd45;
          uVar4 = (**(code **)(*local_c0 + 0x34))(local_c0,u_price_006fcfc0);
          *(undefined4 *)(local_30 + 0x54) = uVar4;
          iStack_50 = 0x6fcd56;
          uVar4 = (**(code **)(*unaff_EBX + 0x90))();
          iStack_50 = 0x6fcd64;
          FUN_005ecadc(uVar4,iVar3,&local_c4);
          iStack_50 = 0x6fcd74;
          iVar5 = (**(code **)(*local_c4 + 0x34))(local_c4,u_isLock_006fcfd0);
          if ((extraout_EDX_00 == 0) && (iVar5 == 1)) {
            local_30[0x27] = 1;
          }
          else {
            local_30[0x27] = 0;
          }
          goto LAB_006fcd8e;
        }
        *in_FS_OFFSET = (int)puStack_4c;
      }
      else {
LAB_006fcd8e:
        *in_FS_OFFSET = (int)puStack_4c;
      }
      iVar3 = iVar3 + 1;
      local_34 = local_34 + -1;
    } while (local_34 != (undefined1 *)0x0);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = (int)puStack_40;
  puStack_38 = (undefined4 *)0x6fcdca;
  FUN_00407300(local_84 + 0x74,puStack_40,puVar1);
  puStack_3c = &LAB_006fcdfc;
  puStack_40 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_40;
  puStack_48 = (undefined1 *)0x6fcdde;
  puStack_44 = local_84 + 0x80;
  puStack_38 = (undefined4 *)(local_84 + 0x80);
  FUN_006fc3d0();
  puStack_48 = (undefined1 *)0x6fcde5;
  puStack_44 = local_84 + 0x80;
  FUN_006fc4cc();
  puStack_44 = (undefined1 *)0x6fcdf2;
  FUN_006c2e80(*(undefined4 *)PTR_DAT_00787630);
  *in_FS_OFFSET = (int)puStack_40;
  *in_FS_OFFSET = (int)local_34;
  local_2c = &LAB_006fce7b;
  local_30 = (undefined1 *)0x6fce29;
  FUN_00405f54(&local_c4,PTR_DAT_005e53f8,4);
  local_30 = (undefined1 *)0x6fce34;
  FUN_004059e8(&local_b4);
  local_30 = (undefined1 *)0x6fce4a;
  FUN_00405f54(&local_b0,PTR_DAT_005e53f8,10);
  local_30 = (undefined1 *)0x6fce55;
  FUN_004059e8(&local_88);
  local_30 = (undefined1 *)0x6fce63;
  FUN_00405f08(local_84,PTR_DAT_006cc4e0);
  local_30 = (undefined1 *)0x6fce6b;
  FUN_00407300(local_84 + 0x74);
  local_30 = (undefined1 *)0x6fce73;
  FUN_004052dc(&local_c);
  return;
}

