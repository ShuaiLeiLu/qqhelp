// rea decompile_all
// name: FUN_005eb060
// address: 0x5eb060
// body: available
// range: 0x5eb060-0x5eb10f inclusive
// range: 0x5eb13c-0x5eb40a inclusive
// range: 0x5eb430-0x5eb65b inclusive
// range: 0x5eb663-0x5eb860 inclusive
// range: 0x5eb868-0x5eb897 inclusive
// range: 0x5eb8bc-0x5ebbf0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eb0a2 (push 0x5ebbf1 followed by fs-segment stack chaining); handler 0x5ebbf1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eb326 (push 0x5eb40b followed by fs-segment stack chaining); handler 0x5eb40b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eb56b (push 0x5eb65c followed by fs-segment stack chaining); handler 0x5eb65c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eb6a2 (push 0x5eb8b5 followed by fs-segment stack chaining); handler 0x5eb8b5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eb6dc (push 0x5eb898 followed by fs-segment stack chaining); handler 0x5eb898 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eb749 (push 0x5eb861 followed by fs-segment stack chaining); handler 0x5eb861 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005eb060(int *param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  char cVar1;
  byte bVar2;
  bool bVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int *local_74;
  undefined4 local_70;
  int *local_6c;
  undefined4 local_68;
  undefined4 local_64;
  int *local_60;
  undefined *local_5c;
  int *local_58;
  undefined *local_54;
  int *local_50;
  undefined4 local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar9 = 0xf;
  do {
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  LOCK();
  UNLOCK();
  local_10 = (int *)0x0;
  local_20 = (int *)0x5eb087;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_1);
  local_20 = (int *)0x5eb08f;
  FUN_00407374(local_c);
  local_20 = (int *)0x5eb097;
  FUN_00405e18(&local_10);
  local_24 = &LAB_005ebbf1;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  bVar3 = true;
  if (local_8 == (int *)0x0) {
    local_2c = param_4;
    local_30 = (int *)0x5eb0c2;
    local_20 = (int *)((int)register0x00000010 + -4);
    cVar1 = FUN_005ea7a8(u_required_005ebc08,local_c,0);
    if (cVar1 != '\0') {
      if (param_4[3] != 0) {
        local_2c = (int *)0x5eb0e7;
        (*(code *)param_4[3])(param_4[2],1,local_10);
      }
      bVar3 = false;
    }
  }
  else {
    local_2c = param_4;
    local_30 = (int *)0x5eb0fc;
    local_20 = (int *)((int)register0x00000010 + -4);
    uVar4 = FUN_005ea1b8(local_c);
    switch(uVar4 & 0x7f) {
    default:
      if (param_4[3] != 0) {
        local_2c = (int *)0x5ebae4;
        (*(code *)param_4[3])(param_4[2],0,local_10);
      }
      bVar3 = false;
      break;
    case 1:
      local_2c = (int *)0x5eb144;
      cVar1 = FUN_005e5b5c(local_8);
      if (cVar1 == '\a') {
        local_2c = param_4;
        local_30 = (int *)0x5eb160;
        (**(code **)(*local_8 + 0x8c))(local_8,&local_38);
        local_30 = (int *)0x5eb168;
        uVar8 = FUN_00405b94(local_38);
        local_30 = (int *)0x5eb173;
        cVar1 = FUN_005eabb4(uVar8,local_c,local_10);
        if (cVar1 != '\0') {
          local_2c = param_4;
          local_30 = (int *)0x5eb199;
          cVar1 = FUN_005eae30(local_8,local_c,local_10);
          if (cVar1 != '\0') {
            bVar3 = true;
            break;
          }
        }
        bVar3 = false;
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb1c8;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 2:
      local_2c = (int *)0x5eb235;
      cVar1 = FUN_005e5b5c(local_8);
      if (cVar1 == '\x04') {
        local_2c = param_4;
        local_30 = (int *)0x5eb251;
        cVar1 = FUN_005eae30(local_8,local_c,local_10);
        bVar3 = cVar1 != '\0';
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb280;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 3:
      local_2c = (int *)0x5eb291;
      cVar1 = FUN_005e5b5c(local_8);
      if ((byte)(cVar1 - 2U) < 2) {
        local_2c = param_4;
        local_30 = (int *)0x5eb2af;
        cVar1 = FUN_005eae30(local_8,local_c,local_10);
        bVar3 = cVar1 != '\0';
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb2de;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 4:
      local_2c = (int *)0x5eb943;
      cVar1 = FUN_005e5b5c(local_8);
      if ((byte)(cVar1 - 2U) < 3) {
        local_2c = param_4;
        local_30 = (int *)0x5eb961;
        cVar1 = FUN_005eae30(local_8,local_c,local_10);
        bVar3 = cVar1 != '\0';
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb990;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 5:
      local_2c = (int *)0x5eb9a1;
      cVar1 = FUN_005e5b5c(local_8);
      if (((byte)(cVar1 - 2U) < 3) || (cVar1 == '\a')) {
        local_2c = param_4;
        local_30 = (int *)0x5eb9c3;
        (**(code **)(*local_8 + 0x8c))(local_8,&local_7c);
        local_30 = (int *)0x5eb9cb;
        uVar8 = FUN_00405b94(local_7c);
        local_30 = (int *)0x5eb9d6;
        cVar1 = FUN_005eabb4(uVar8,local_c,local_10);
        if (cVar1 != '\0') {
          local_2c = param_4;
          local_30 = (int *)0x5eb9fc;
          cVar1 = FUN_005eae30(local_8,local_c,local_10);
          if (cVar1 != '\0') {
            bVar3 = true;
            break;
          }
        }
        bVar3 = false;
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eba2b;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 6:
      local_2c = (int *)0x5eb1d9;
      cVar1 = FUN_005e5b5c(local_8);
      if (cVar1 == '\x01') {
        local_2c = param_4;
        local_30 = (int *)0x5eb1f5;
        cVar1 = FUN_005eae30(local_8,local_c,local_10);
        bVar3 = cVar1 != '\0';
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb224;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 7:
      local_2c = (int *)0x5eb2ef;
      cVar1 = FUN_005e5b5c(local_8);
      if (cVar1 != '\0') {
        if (cVar1 == '\x05') {
          local_2c = (int *)0x5eb30a;
          uVar8 = (**(code **)(*local_8 + 0x94))();
          local_2c = (int *)0x5eb318;
          uVar8 = FUN_005eda5c(PTR_PTR_005e4edc,1,uVar8);
          local_30 = (int *)&LAB_005eb40b;
          local_34 = (int *)*in_FS_OFFSET;
          *in_FS_OFFSET = &local_34;
          local_38 = (int *)0x5eb331;
          local_2c = (int *)((int)register0x00000010 + -4);
          FUN_005eda88(uVar8);
          local_38 = (int *)0x5eb339;
          iVar9 = FUN_005edac0(uVar8);
          piVar5 = local_2c;
          while (iVar9 != 0) {
            local_38 = param_4;
            local_3c = (int *)0x5eb355;
            local_2c = piVar5;
            FUN_005ea430(*(undefined4 *)(iVar9 + 0x14),local_c,(int)register0x00000010 + -0x1c);
            piVar5 = local_38;
            local_38 = (int *)0x5eb360;
            cVar1 = FUN_005e5b38(unaff_EDI,5,piVar5);
            if (cVar1 == '\0') {
              if (param_4[3] != 0) {
                local_38 = local_10;
                local_3c = (int *)&DAT_005ebc20;
                local_40 = *(int **)(iVar9 + 0x14);
                local_44 = (int *)0x5eb3c4;
                FUN_00405c68(&local_44,3);
                piVar5 = local_44;
                local_44 = (int *)0x5eb3d7;
                (*(code *)param_4[3])(param_4[2],4,piVar5);
              }
            }
            else {
              local_38 = param_4;
              local_3c = (int *)0x5eb372;
              FUN_005edbc8(iVar9,&local_3c);
              local_40 = local_10;
              local_44 = (int *)&DAT_005ebc20;
              local_48 = *(int **)(iVar9 + 0x14);
              local_4c = 0x5eb38e;
              FUN_00405c68(&local_40,3);
              piVar5 = local_3c;
              local_3c = (int *)0x5eb39a;
              FUN_005eb060(piVar5,unaff_EDI,local_40);
            }
            local_38 = (int *)0x5eb3e3;
            FUN_005edadc(uVar8);
            local_38 = (int *)0x5eb3eb;
            iVar9 = FUN_005edac0(uVar8);
            piVar5 = local_2c;
          }
          *in_FS_OFFSET = local_34;
          local_2c = (int *)&DAT_005eb412;
          local_30 = (int *)0x5eb40a;
          FUN_004043ac(uVar8,local_34,piVar5);
          return;
        }
        bVar3 = false;
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb454;
          (*(code *)param_4[3])(param_4[2],0,local_10);
        }
      }
      break;
    case 8:
      local_2c = (int *)0x5eb461;
      cVar1 = FUN_005e5b5c(local_8);
      if (cVar1 == '\x06') {
        local_2c = param_4;
        local_30 = (int *)0x5eb47d;
        FUN_005ea07c(u_sequence_005ebc24,local_c,&local_24);
        if (local_24 != (undefined1 *)0x0) {
          local_2c = (int *)0x5eb490;
          cVar1 = FUN_005e5b5c(local_24);
          if (cVar1 != '\0') {
            if (cVar1 == '\x05') {
              local_2c = (int *)0x5eb4ab;
              iVar9 = (**(code **)(*local_8 + 0x90))();
              iVar9 = *(int *)(iVar9 + 8);
              if (-1 < iVar9 + -1) {
                do {
                  local_2c = param_4;
                  local_30 = (int *)0x5eb4ca;
                  uVar8 = (**(code **)(*local_8 + 0x90))();
                  local_30 = (int *)0x5eb4d5;
                  FUN_005ecadc(uVar8,local_2c,&local_48);
                  local_30 = local_48;
                  local_34 = local_10;
                  local_38 = (int *)&DAT_005ebc3c;
                  local_3c = (int *)0x5eb4ec;
                  FUN_0040d0a8(local_2c,&local_54);
                  local_3c = (int *)0x5eb4f7;
                  FUN_00405b74(&local_50,local_54);
                  local_3c = local_50;
                  local_40 = (int *)&DAT_005ebc44;
                  local_44 = (int *)0x5eb50c;
                  FUN_00405c68(&local_4c,4);
                  piVar5 = local_30;
                  local_30 = (int *)0x5eb518;
                  bVar2 = FUN_005eb060(piVar5,local_24,local_4c);
                  bVar3 = (bool)(bVar2 & bVar3);
                  iVar9 = iVar9 + -1;
                } while (iVar9 != 0);
              }
              local_2c = param_4;
              local_30 = (int *)0x5eb538;
              cVar1 = FUN_005ea7a8(u_unique_005ebc48,local_24,0);
              if (cVar1 != '\0') {
                local_2c = (int *)0x5eb54f;
                iVar9 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
                if (iVar9 != 0) {
                  iVar9 = iVar9 + 0x1c;
                }
                local_2c = (int *)0x5eb560;
                FUN_00407318(&local_30,iVar9);
                local_30 = (int *)&LAB_005eb65c;
                local_34 = (int *)*in_FS_OFFSET;
                *in_FS_OFFSET = &local_34;
                local_38 = (int *)0x5eb579;
                local_2c = (int *)((int)register0x00000010 + -4);
                iVar9 = (**(code **)(*local_8 + 0x90))();
                iVar9 = *(int *)(iVar9 + 8);
                if (-1 < iVar9 + -1) {
                  local_2c = (int *)0x0;
                  do {
                    local_38 = (int *)0x5eb598;
                    uVar8 = (**(code **)(*local_8 + 0x90))();
                    local_38 = (int *)0x5eb5a3;
                    FUN_005ecadc(uVar8,local_2c,&local_58);
                    local_38 = (int *)0x5eb5b1;
                    (**(code **)(*local_58 + 0x8c))(local_58,&local_28);
                    bVar3 = true;
                    local_38 = (int *)0x5eb5bb;
                    FUN_00405cb0(local_28);
                    if (!bVar3) {
                      local_38 = (int *)0x5eb5c8;
                      piVar5 = (int *)(**(code **)(*local_30 + 0x94))();
                      local_38 = (int *)0x5eb5d6;
                      iVar6 = (**(code **)(*piVar5 + 0x10))(piVar5,local_28,DAT_005ebc58);
                      if (iVar6 == 0) {
                        local_38 = (int *)0x5eb5e7;
                        (**(code **)(*local_30 + 0x28))(local_30,local_28,0);
                      }
                      else if (param_4[3] != 0) {
                        local_38 = local_10;
                        local_3c = (int *)&DAT_005ebc3c;
                        local_40 = (int *)0x5eb609;
                        FUN_0040d0a8(local_2c,&local_64);
                        local_40 = (int *)0x5eb614;
                        FUN_00405b74(&local_60,local_64);
                        local_40 = local_60;
                        local_44 = (int *)&DAT_005ebc44;
                        local_48 = (int *)0x5eb629;
                        FUN_00405c68(&local_5c,4);
                        local_48 = (int *)0x5eb63c;
                        (*(code *)param_4[3])(param_4[2],5,local_5c);
                      }
                    }
                    local_2c = (int *)((int)local_2c + 1);
                    iVar9 = iVar9 + -1;
                  } while (iVar9 != 0);
                }
                piVar5 = local_2c;
                *in_FS_OFFSET = local_34;
                local_2c = (int *)0x5eb663;
                local_30 = (int *)0x5eb65b;
                FUN_00407300(&local_30,local_34,piVar5);
                return;
              }
              local_2c = param_4;
              local_30 = (int *)0x5eb66f;
              cVar1 = FUN_005ea1b8(local_24);
              if (cVar1 == '\a') {
                local_2c = (int *)0x5eb686;
                iVar9 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
                if (iVar9 != 0) {
                  iVar9 = iVar9 + 0x1c;
                }
                local_2c = (int *)0x5eb697;
                FUN_00407318(&local_34,iVar9);
                local_30 = (int *)&LAB_005eb8b5;
                local_34 = (int *)*in_FS_OFFSET;
                *in_FS_OFFSET = &local_34;
                local_38 = param_4;
                local_3c = (int *)0x5eb6b4;
                local_2c = (int *)((int)register0x00000010 + -4);
                FUN_005ea85c(local_34,local_24);
                piVar5 = local_38;
                local_38 = (int *)0x5eb6c0;
                uVar8 = (**(code **)(*local_34 + 0x94))(local_34,*local_34,piVar5);
                local_38 = (int *)0x5eb6ce;
                uVar8 = FUN_005eda5c(PTR_PTR_005e4edc,1,uVar8);
                local_3c = (int *)&LAB_005eb898;
                local_40 = (int *)*in_FS_OFFSET;
                *in_FS_OFFSET = &local_40;
                local_44 = (int *)0x5eb6e7;
                local_38 = (int *)((int)register0x00000010 + -4);
                FUN_005eda88(uVar8);
                local_44 = (int *)0x5eb6ef;
                iVar9 = FUN_005edac0(uVar8);
                piVar5 = local_38;
                while( true ) {
                  if (iVar9 == 0) {
                    *in_FS_OFFSET = local_40;
                    local_38 = (int *)&LAB_005eb89f;
                    local_3c = (int *)0x5eb897;
                    FUN_004043ac(uVar8,local_40,piVar5);
                    return;
                  }
                  local_44 = param_4;
                  local_48 = (int *)0x5eb707;
                  local_38 = piVar5;
                  FUN_005edbc8(iVar9,&local_68);
                  local_48 = (int *)0x5eb716;
                  cVar1 = FUN_005ea7a8(u_unique_005ebc48,local_68,0);
                  if (cVar1 != '\0') break;
                  local_44 = (int *)0x5eb870;
                  FUN_005edadc(uVar8);
                  local_44 = (int *)0x5eb878;
                  iVar9 = FUN_005edac0(uVar8);
                  piVar5 = local_38;
                }
                local_44 = (int *)0x5eb72d;
                iVar6 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
                if (iVar6 != 0) {
                  iVar6 = iVar6 + 0x1c;
                }
                local_44 = (int *)0x5eb73e;
                FUN_00407318(&local_30,iVar6);
                local_48 = (int *)&LAB_005eb861;
                local_4c = *in_FS_OFFSET;
                *in_FS_OFFSET = &local_4c;
                local_50 = (int *)0x5eb757;
                local_44 = (int *)((int)register0x00000010 + -4);
                iVar6 = (**(code **)(*local_8 + 0x90))();
                iVar6 = *(int *)(iVar6 + 8);
                if (-1 < iVar6 + -1) {
                  local_2c = (int *)0x0;
                  do {
                    local_50 = (int *)0x5eb776;
                    uVar8 = (**(code **)(*local_8 + 0x90))();
                    local_50 = (int *)0x5eb781;
                    FUN_005ecadc(uVar8,local_2c,&local_20);
                    if (local_20 != (int *)0x0) {
                      local_50 = (int *)0x5eb796;
                      uVar8 = (**(code **)(*local_20 + 0x94))();
                      local_50 = (int *)0x5eb7a1;
                      FUN_005edd7c(uVar8,*(undefined4 *)(iVar9 + 0x14),&local_6c);
                      local_50 = (int *)0x5eb7af;
                      (**(code **)(*local_6c + 0x8c))(local_6c,&local_28);
                      bVar3 = true;
                      local_50 = (int *)0x5eb7b9;
                      FUN_00405cb0(local_28);
                      if (!bVar3) {
                        local_50 = (int *)0x5eb7ca;
                        piVar5 = (int *)(**(code **)(*local_30 + 0x94))();
                        local_50 = (int *)0x5eb7d8;
                        iVar7 = (**(code **)(*piVar5 + 0x10))(piVar5,local_28,DAT_005ebc58);
                        if (iVar7 == 0) {
                          local_50 = (int *)0x5eb7e9;
                          (**(code **)(*local_30 + 0x28))(local_30,local_28,0);
                        }
                        else if (param_4[3] != 0) {
                          local_50 = local_10;
                          local_54 = &DAT_005ebc3c;
                          local_58 = (int *)0x5eb80b;
                          FUN_0040d0a8(local_2c,&local_78);
                          local_58 = (int *)0x5eb816;
                          FUN_00405b74(&local_74,local_78);
                          local_58 = local_74;
                          local_5c = &DAT_005ebc60;
                          local_60 = *(int **)(iVar9 + 0x14);
                          local_64 = 0x5eb82e;
                          FUN_00405c68(&local_70,5);
                          local_64 = 0x5eb841;
                          (*(code *)param_4[3])(param_4[2],5,local_70);
                        }
                      }
                    }
                    local_2c = (int *)((int)local_2c + 1);
                    iVar6 = iVar6 + -1;
                  } while (iVar6 != 0);
                }
                piVar5 = local_44;
                *in_FS_OFFSET = local_4c;
                local_44 = (int *)0x5eb868;
                local_48 = (int *)0x5eb860;
                FUN_00407300(&local_30,local_4c,piVar5);
                return;
              }
            }
            else {
              bVar3 = false;
              if (param_4[3] != 0) {
                local_2c = (int *)0x5eb8dc;
                (*(code *)param_4[3])(param_4[2],0,local_10);
              }
            }
          }
        }
        if (bVar3 != false) {
          local_2c = param_4;
          local_30 = (int *)0x5eb8f1;
          iVar9 = (**(code **)(*local_8 + 0x90))();
          local_30 = (int *)0x5eb8ff;
          cVar1 = FUN_005eabb4(*(undefined4 *)(iVar9 + 8),local_c,local_10);
          if (cVar1 != '\0') {
            bVar3 = true;
            break;
          }
        }
        bVar3 = false;
      }
      else {
        bVar3 = false;
        if (param_4[3] != 0) {
          local_2c = (int *)0x5eb936;
          (*(code *)param_4[3])(param_4[2],0,local_10);
        }
      }
      break;
    case 9:
      local_2c = (int *)0x5eba3c;
      cVar1 = FUN_005e5b5c(local_8);
      if (((byte)(cVar1 - 1U) < 4) || ((byte)(cVar1 - 1U) == 6)) {
        local_2c = param_4;
        local_30 = (int *)0x5eba5d;
        (**(code **)(*local_8 + 0x8c))(local_8,&local_80);
        local_30 = (int *)0x5eba65;
        uVar8 = FUN_00405b94(local_80);
        local_30 = (int *)0x5eba70;
        cVar1 = FUN_005eabb4(uVar8,local_c,local_10);
        if (cVar1 != '\0') {
          local_2c = param_4;
          local_30 = (int *)0x5eba96;
          cVar1 = FUN_005eae30(local_8,local_c,local_10);
          if (cVar1 != '\0') {
            bVar3 = true;
            break;
          }
        }
        bVar3 = false;
      }
      else {
        if (param_4[3] != 0) {
          local_2c = (int *)0x5ebac2;
          (*(code *)param_4[3])(param_4[2],2,local_10);
        }
        bVar3 = false;
      }
      break;
    case 10:
      break;
    }
  }
  if (bVar3 != false) {
    local_2c = param_4;
    local_30 = (int *)0x5ebb00;
    FUN_005eaa3c(local_8,local_c,local_10);
  }
  piVar5 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_005ebbfb;
  local_24 = (undefined1 *)0x5ebb28;
  FUN_00405a00(&local_80,2,piVar5);
  local_24 = (undefined1 *)0x5ebb30;
  FUN_004052dc(&local_78);
  local_24 = (undefined1 *)0x5ebb3d;
  FUN_00405a00(&local_74,2);
  local_24 = (undefined1 *)0x5ebb50;
  FUN_00405f54(&local_6c,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x5ebb58;
  FUN_004052dc(&local_64);
  local_24 = (undefined1 *)0x5ebb65;
  FUN_00405a00(&local_60,2);
  local_24 = (undefined1 *)0x5ebb6d;
  FUN_00407300(&local_58);
  local_24 = (undefined1 *)0x5ebb75;
  FUN_004052dc(&local_54);
  local_24 = (undefined1 *)0x5ebb82;
  FUN_00405a00(&local_50,2);
  local_24 = (undefined1 *)0x5ebb8a;
  FUN_00407300(&local_48);
  local_24 = (undefined1 *)0x5ebb97;
  FUN_00405a00(&local_44,2);
  local_24 = (undefined1 *)0x5ebb9f;
  FUN_00407300(&local_3c);
  local_24 = (undefined1 *)0x5ebba7;
  FUN_004059e8(&local_38);
  local_24 = (undefined1 *)0x5ebbba;
  FUN_00405f54(&local_34,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x5ebbc2;
  FUN_004059e8(&local_28);
  local_24 = (undefined1 *)0x5ebbd5;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,3);
  local_24 = (undefined1 *)0x5ebbdd;
  FUN_004059e8(&local_10);
  local_24 = (undefined1 *)0x5ebbf0;
  FUN_00405f54(&local_c,PTR_DAT_005e53f8,2);
  return;
}

