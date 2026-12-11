// rea decompile_all
// name: FUN_006d9078
// address: 0x6d9078
// body: available
// range: 0x6d9078-0x6d9439 inclusive
// range: 0x6d9452-0x6d952b inclusive
// range: 0x6d9536-0x6d954b inclusive
// range: 0x6d956f-0x6d95f7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d90a0 (push 0x6d95f8 followed by fs-segment stack chaining); handler 0x6d95f8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d90ae (push 0x6d955d followed by fs-segment stack chaining); handler 0x6d955d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9129 (push 0x6d954c followed by fs-segment stack chaining); handler 0x6d954c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d91a8 (push 0x6d943a followed by fs-segment stack chaining); handler 0x6d943a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d9475 (push 0x6d952c followed by fs-segment stack chaining); handler 0x6d952c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006d9078(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined1 **ppuVar4;
  undefined1 *puVar5;
  int iVar6;
  int iVar7;
  int *in_FS_OFFSET;
  undefined4 local_6c;
  int local_68;
  int local_64;
  int *local_60;
  int *local_5c;
  undefined4 local_58;
  int *local_54;
  int *local_50;
  int local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int local_3c;
  int *local_38;
  undefined1 *local_34;
  undefined1 **local_30;
  int *local_2c;
  undefined1 *local_28;
  int local_24;
  undefined1 *local_20;
  int *local_1c;
  int iVar8;
  int iVar9;
  int *local_c;
  undefined4 local_8;
  
  iVar6 = 0xd;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_1c = (int *)0x6d9095;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = &LAB_006d95f8;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = (int *)&LAB_006d955d;
  local_30 = (undefined1 **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_34 = (undefined1 *)0x6d90bc;
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (int *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_3c,local_8);
  local_34 = (undefined1 *)0x6d90c7;
  FUN_005e5b04(local_3c,&local_c);
  if (DAT_0078dafc == 0) {
    local_34 = (undefined1 *)0x6d90dc;
    DAT_0078dafc = FUN_0040437c(PTR_PTR_004260e0,1);
  }
  if (local_c != (int *)0x0) {
    local_34 = (undefined1 *)0x6d90f4;
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_virtual_006d9610);
    if (iVar6 != 0) {
      local_34 = (undefined1 *)0x6d9111;
      local_2c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
      local_34 = (undefined1 *)0x6d911e;
      FUN_0042b26c(local_2c,0x2c);
      local_38 = (int *)&LAB_006d954c;
      local_3c = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_3c;
      local_40 = (int *)0x6d9139;
      local_34 = (undefined1 *)((int)register0x00000010 + -4);
      iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_virtual_006d9610);
      if (-1 < (int)*(undefined1 ***)(iVar6 + 8) + -1) {
        iVar9 = 0;
        local_30 = *(undefined1 ***)(iVar6 + 8);
        do {
          local_40 = (int *)0x6d915d;
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_virtual_006d9610);
          local_40 = (int *)0x6d9168;
          FUN_005ecadc(uVar2,iVar9,&local_40);
          iVar6 = *local_40;
          local_40 = (int *)0x6d9173;
          iVar6 = (**(code **)(iVar6 + 0x90))();
          if (-1 < (int)(*(undefined1 **)(iVar6 + 8) + -1)) {
            iVar8 = 0;
            local_34 = *(undefined1 **)(iVar6 + 8);
            do {
              local_40 = (int *)0x6d919a;
              local_1c = (int *)FUN_0040637c(8,PTR_DAT_006cc540);
              local_44 = (int *)&LAB_006d943a;
              local_48 = (int *)*in_FS_OFFSET;
              *in_FS_OFFSET = (int)&local_48;
              local_4c = 0x6d91b8;
              local_40 = (int *)((int)register0x00000010 + -4);
              uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_virtual_006d9610);
              local_4c = 0x6d91c3;
              FUN_005ecadc(uVar2,iVar9,&local_48);
              local_4c = 0x6d91ce;
              uVar2 = (**(code **)(*local_48 + 0x90))();
              local_4c = 0x6d91d9;
              FUN_005ecadc(uVar2,iVar8,&local_44);
              local_4c = 0x6d91e6;
              iVar6 = (**(code **)(*local_44 + 0x34))(local_44,&DAT_006d9624);
              *local_1c = iVar6;
              local_4c = 0x6d91f8;
              uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_virtual_006d9610);
              local_4c = 0x6d9203;
              FUN_005ecadc(uVar2,iVar9,&local_54);
              local_4c = 0x6d920e;
              uVar2 = (**(code **)(*local_54 + 0x90))();
              local_4c = 0x6d9219;
              FUN_005ecadc(uVar2,iVar8,&local_50);
              local_4c = 0x6d9229;
              (**(code **)(*local_50 + 0x4c))(local_50,u_name_006d9630,&local_4c);
              iVar6 = local_4c;
              local_4c = 0x6d9237;
              FUN_00405564(local_1c + 1,iVar6);
              local_4c = 0x6d9244;
              FUN_00428b94(DAT_0078dafc,local_1c);
              if (*local_1c - 0x5ddU < 0x32) {
                local_4c = 0x6d925f;
                (**(code **)(*local_2c + 0x44))();
                local_4c = 0x6d926c;
                uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_virtual_006d9610);
                local_4c = 0x6d9277;
                FUN_005ecadc(uVar2,iVar9,&local_60);
                local_4c = 0x6d9282;
                uVar2 = (**(code **)(*local_60 + 0x90))();
                local_4c = 0x6d928d;
                FUN_005ecadc(uVar2,iVar8,&local_5c);
                local_4c = 0x6d929d;
                (**(code **)(*local_5c + 0x4c))(local_5c,u_desc_006d9640,&local_58);
                local_2c = (int *)0x6d92aa;
                FUN_00405ba0(&local_58,&DAT_006d9650);
                local_2c = (int *)0x6d92b5;
                FUN_00405564(&local_28,local_58);
                local_2c = (int *)0x1;
                local_30 = &local_20;
                local_34 = (undefined1 *)0x6d92cd;
                FUN_00582b5c(local_28,&DAT_006d9668,&DAT_006d965c);
                local_34 = (undefined1 *)0x1;
                local_38 = &local_24;
                local_3c = 0x6d92e5;
                uVar2 = FUN_00582b5c(local_28,&DAT_006d9688,&DAT_006d967c);
                local_3c = CONCAT31((int3)((uint)uVar2 >> 8),DAT_006d9694);
                local_40 = &local_64;
                local_44 = (int *)0x6d92fe;
                FUN_00413aa4(local_24,&DAT_006d96a0,0);
                local_44 = (int *)0x6d9309;
                uVar2 = FUN_00405374(&local_24,local_64);
                local_44 = (int *)CONCAT31((int3)((uint)uVar2 >> 8),DAT_006d9694);
                local_48 = &local_68;
                local_4c = 0x6d9325;
                FUN_00413aa4(local_24,&LAB_006d96bc,&DAT_006d96b0);
                local_4c = 0x6d9330;
                FUN_00405374(&local_24,local_68);
                local_4c = 0x6d933b;
                FUN_0042b0d4(local_2c,local_24);
                local_4c = 0x6d9343;
                cVar1 = FUN_00582904(local_20);
                if (cVar1 != '\0') {
                  local_4c = 0x6d9353;
                  iVar6 = (**(code **)(*local_2c + 0x14))();
                  if (0 < iVar6) {
                    local_4c = 0x6d9365;
                    iVar6 = FUN_00406858(DAT_0078db00);
                    local_4c = iVar6 + 1;
                    local_50 = (int *)0x6d9382;
                    FUN_00406a34(&DAT_0078db00,PTR_DAT_006cc884,1);
                    *(int *)(DAT_0078db00 + iVar6 * 0x18) = *local_1c;
                    local_4c = 0x6d93ac;
                    FUN_00405330(DAT_0078db00 + 4 + iVar6 * 0x18,local_1c[1]);
                    local_4c = 0x6d93b9;
                    uVar2 = FUN_0040d250(local_20,999);
                    *(undefined4 *)(DAT_0078db00 + 0x10 + iVar6 * 0x18) = uVar2;
                    local_4c = 0x6d93cb;
                    local_4c = (**(code **)(*local_2c + 0x14))();
                    local_50 = (int *)0x6d93e5;
                    FUN_00406a34(DAT_0078db00 + 0x14 + iVar6 * 0x18,PTR_DAT_006cc608,1);
                    local_4c = 0x6d93f0;
                    piVar3 = (int *)(**(code **)(*local_2c + 0x14))();
                    if (-1 < (int)((int)piVar3 + -1)) {
                      iVar7 = 0;
                      local_38 = piVar3;
                      do {
                        local_4c = 0x6d9408;
                        (**(code **)(*local_2c + 0xc))(local_2c,iVar7,&local_6c);
                        local_4c = 0x6d9415;
                        uVar2 = FUN_0040d250(local_6c,999);
                        *(undefined4 *)(*(int *)(DAT_0078db00 + 0x14 + iVar6 * 0x18) + iVar7 * 4) =
                             uVar2;
                        iVar7 = iVar7 + 1;
                        local_38 = (int *)((int)local_38 + -1);
                      } while (local_38 != (int *)0x0);
                    }
                  }
                }
              }
              *in_FS_OFFSET = (int)local_48;
              iVar8 = iVar8 + 1;
              local_34 = local_34 + -1;
            } while (local_34 != (undefined1 *)0x0);
          }
          iVar9 = iVar9 + 1;
          local_30 = (undefined1 **)((int)local_30 + -1);
        } while (local_30 != (undefined1 **)0x0);
      }
      local_44 = (int *)&LAB_006d952c;
      local_48 = (int *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_48;
      local_4c = 0x6d9482;
      local_40 = (int *)((int)register0x00000010 + -4);
      ppuVar4 = (undefined1 **)FUN_00406858(DAT_0078db00);
      if (-1 < (int)ppuVar4 + -1) {
        iVar6 = 0;
        local_30 = ppuVar4;
        do {
          local_4c = 0x6d94ab;
          puVar5 = (undefined1 *)FUN_00406858(*(undefined4 *)(DAT_0078db00 + 0x14 + iVar6 * 0x18));
          if (-1 < (int)(puVar5 + -1)) {
            iVar9 = 0;
            local_34 = puVar5;
            do {
              iVar8 = *(int *)(*(int *)(DAT_0078db00 + 0x14 + iVar6 * 0x18) + iVar9 * 4);
              local_4c = 0x6d94dc;
              iVar7 = FUN_00406858((&DAT_0078db00)[iVar8 * 2]);
              local_4c = iVar7 + 1;
              local_50 = (int *)0x6d94f9;
              FUN_00406a34(&DAT_0078db00 + iVar8 * 2,PTR_DAT_006cc658,1);
              *(int *)((&DAT_0078db00)[iVar8 * 2] + iVar7 * 4) = DAT_0078db00 + iVar6 * 0x18;
              iVar9 = iVar9 + 1;
              local_34 = local_34 + -1;
            } while (local_34 != (undefined1 *)0x0);
          }
          iVar6 = iVar6 + 1;
          local_30 = (undefined1 **)((int)local_30 + -1);
        } while (local_30 != (undefined1 **)0x0);
      }
      puVar5 = local_34;
      *in_FS_OFFSET = (int)local_48;
      *in_FS_OFFSET = local_3c;
      local_34 = &DAT_006d9553;
      local_38 = (int *)0x6d954b;
      FUN_004043ac(local_2c,local_3c,puVar5);
      return;
    }
  }
  piVar3 = local_1c;
  *in_FS_OFFSET = (int)local_30;
  *in_FS_OFFSET = local_24;
  local_1c = (int *)&LAB_006d9602;
  local_20 = (undefined1 *)0x6d9589;
  FUN_00405300(&local_6c,3,piVar3);
  local_20 = (undefined1 *)0x6d959c;
  FUN_00405f54(&local_60,PTR_DAT_005e53f8,2);
  local_20 = (undefined1 *)0x6d95a4;
  FUN_004059e8(&local_58);
  local_20 = (undefined1 *)0x6d95b7;
  FUN_00405f54(&local_54,PTR_DAT_005e53f8,2);
  local_20 = (undefined1 *)0x6d95bf;
  FUN_004059e8(&local_4c);
  local_20 = (undefined1 *)0x6d95d2;
  FUN_00405f54(&local_48,PTR_DAT_005e53f8,3);
  local_20 = (undefined1 *)0x6d95da;
  FUN_004059e8(&local_3c);
  local_20 = (undefined1 *)0x6d95e7;
  FUN_00405300(&local_28,3);
  local_20 = (undefined1 *)0x6d95ef;
  FUN_00407300(&local_c);
  local_20 = (undefined1 *)0x6d95f7;
  FUN_004052dc(&local_8);
  return;
}

