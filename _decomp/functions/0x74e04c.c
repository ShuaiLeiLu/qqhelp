// rea decompile_all
// name: FUN_0074e04c
// address: 0x74e04c
// body: available
// range: 0x74e04c-0x74e465 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74e077 (push 0x74e5a2 followed by fs-segment stack chaining); handler 0x74e5a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74e085 (push 0x74e477 followed by fs-segment stack chaining); handler 0x74e477 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74e0b1 (push 0x74e466 followed by fs-segment stack chaining); handler 0x74e466 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074e04c(int param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *extraout_EDX;
  int *extraout_EDX_00;
  undefined4 unaff_ESI;
  int iVar6;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_9c;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  int *local_8c;
  undefined4 local_88;
  int *local_84;
  undefined4 local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int *local_68;
  undefined4 local_64;
  undefined4 local_60;
  int *local_5c;
  int *local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  undefined4 local_3c;
  int *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  int *local_24;
  int *local_20;
  undefined4 local_1c;
  int iVar7;
  
  iVar5 = 0x13;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x74e06c;
  FUN_00407374(param_2);
  local_20 = (int *)&LAB_0074e5a2;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_0074e477;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x74e094;
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_34 = (undefined1 *)0x74e0a3;
  local_24 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_38 = &DAT_0074e466;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_40 = (int *)0x74e0be;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042b26c(local_20,0x2c);
  local_40 = (int *)0x74e0c8;
  FUN_0042b26c(local_24,0x5f);
  local_40 = (int *)0x74e0d5;
  FUN_005e5b04(&DAT_0074e5b8,&local_2c);
  local_40 = (int *)0x74e0e5;
  FUN_00407318(param_1 + 0x69c,local_2c);
  local_40 = (int *)0x74e0f3;
  (**(code **)(*param_2 + 0xb0))(param_2,&local_30);
  local_40 = (int *)0x74e109;
  (**(code **)(**(int **)(param_1 + 0x69c) + 0x28))
            (*(int **)(param_1 + 0x69c),&DAT_0074e5c4,local_30);
  *(undefined4 *)(param_1 + 0x6a0) = 10;
  *(undefined4 *)(param_1 + 0x6a4) = 5;
  local_40 = (int *)0x74e12e;
  iVar5 = (**(code **)(*param_2 + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
    iVar7 = 0;
    local_28 = *(undefined1 **)(iVar5 + 8);
    do {
      local_40 = (int *)0x74e150;
      uVar2 = (**(code **)(*param_2 + 0x90))();
      local_40 = (int *)0x74e15b;
      FUN_005ecadc(uVar2,iVar7,&local_38);
      local_40 = (int *)0x74e16b;
      (**(code **)(*local_38 + 0x4c))(local_38,u_npc_id_0074e5d0,&local_34);
      local_40 = (int *)0x74e176;
      FUN_00405564((int)register0x00000010 + -0x18,local_34);
      local_40 = (int *)0x74e181;
      uVar2 = (**(code **)(*param_2 + 0x90))();
      local_40 = (int *)0x74e18c;
      FUN_005ecadc(uVar2,iVar7,&local_40);
      piVar3 = local_40;
      iVar5 = *local_40;
      local_40 = (int *)0x74e19c;
      (**(code **)(iVar5 + 0x4c))(piVar3,u_name_0074e5e4,&local_3c);
      local_40 = (int *)0x74e1a7;
      FUN_00405564(&local_1c,local_3c);
      local_40 = (int *)0x74e1b2;
      uVar2 = (**(code **)(*param_2 + 0x90))();
      local_40 = (int *)0x74e1bd;
      FUN_005ecadc(uVar2,iVar7,&local_48);
      local_40 = (int *)0x74e1cb;
      (**(code **)(*local_48 + 0xb0))(local_48,&local_44);
      local_40 = local_44;
      local_44 = (int *)0x74e1da;
      FUN_00405b74(&local_4c,unaff_EDI);
      piVar3 = local_40;
      local_40 = (int *)0x74e1ec;
      (**(code **)(**(int **)(param_1 + 0x69c) + 0x28))(*(int **)(param_1 + 0x69c),local_4c,piVar3);
      local_40 = (int *)0x74e200;
      (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
                (*(int **)PTR_DAT_00786944,u_role_0074e5f4,&local_5c);
      local_40 = local_5c;
      local_44 = (int *)0x74e214;
      FUN_004055e8(&local_64,&DAT_0074e608,unaff_EDI);
      local_44 = (int *)0x74e21f;
      FUN_00405b74(&local_60,local_64);
      piVar3 = local_40;
      iVar5 = *local_40;
      local_40 = (int *)0x74e22b;
      (**(code **)(iVar5 + 0x24))(piVar3,local_60,&local_58);
      local_40 = (int *)0x74e23b;
      (**(code **)(*local_58 + 0x4c))(local_58,u_likeItems_0074e610,&local_54);
      local_40 = (int *)0x74e246;
      FUN_00405564(&local_50,local_54);
      local_40 = (int *)0x74e251;
      FUN_0042b0d4(local_20,local_50);
      local_40 = (int *)0x74e25c;
      FUN_00405b74(&local_6c,unaff_EDI);
      local_40 = (int *)0x74e270;
      (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                (*(int **)(param_1 + 0x69c),local_6c,&local_68);
      local_40 = local_68;
      local_44 = (int *)0x74e281;
      FUN_005e5b04(&DAT_0074e628,&local_70);
      piVar3 = local_40;
      iVar5 = *local_40;
      local_40 = (int *)0x74e28f;
      (**(code **)(iVar5 + 0x28))(piVar3,u_likeItems_0074e610,local_70);
      local_40 = (int *)0x74e297;
      iVar5 = (**(code **)(*local_20 + 0x14))();
      if (-1 < iVar5 + -1) {
        iVar6 = 0;
        do {
          local_40 = (int *)0x74e2b2;
          (**(code **)(*local_20 + 0xc))(local_20,iVar6,&local_74);
          local_40 = (int *)0x74e2bd;
          FUN_0042b0d4(local_24,local_74);
          local_40 = (int *)0x74e2cd;
          (**(code **)(*local_24 + 0xc))(local_24,1,(int)register0x00000010 + -0x14);
          local_40 = (int *)0x74e2e1;
          (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
                    (*(int **)PTR_DAT_00786944,u_product_0074e634,&local_7c);
          local_40 = local_7c;
          local_44 = (int *)0x74e2f0;
          FUN_00405b74(&local_80,unaff_ESI);
          piVar3 = local_40;
          iVar4 = *local_40;
          local_40 = (int *)0x74e2fc;
          (**(code **)(iVar4 + 0x24))(piVar3,local_80,&local_78);
          local_40 = local_78;
          local_44 = (int *)0x74e30e;
          FUN_00405b74(&local_88,unaff_EDI);
          local_44 = (int *)0x74e325;
          (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                    (*(int **)(param_1 + 0x69c),local_88,&local_84);
          local_44 = (int *)0x74e332;
          uVar2 = (**(code **)(*local_84 + 0x5c))(local_84,u_likeItems_0074e610);
          piVar3 = local_40;
          local_40 = (int *)0x74e338;
          FUN_005ec858(uVar2,piVar3);
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      local_40 = (int *)0x74e351;
      iVar5 = (**(code **)(**(int **)PTR_DAT_00786944 + 0x5c))
                        (*(int **)PTR_DAT_00786944,u_roleHanGandu_0074e648);
      iVar5 = *(int *)(iVar5 + 8);
      if (-1 < iVar5 + -1) {
        iVar6 = 0;
        do {
          local_40 = (int *)0x74e36e;
          FUN_00405b74(&local_90,unaff_EDI);
          local_40 = (int *)0x74e388;
          (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                    (*(int **)(param_1 + 0x69c),local_90,&local_8c);
          local_40 = (int *)0x74e398;
          local_44 = (int *)(**(code **)(*local_8c + 0x34))(local_8c,u_favor_lv_0074e668);
          local_48 = (int *)0x74e3ab;
          local_40 = extraout_EDX;
          uVar2 = (**(code **)(**(int **)PTR_DAT_00786944 + 0x5c))
                            (*(int **)PTR_DAT_00786944,u_roleHanGandu_0074e648);
          local_48 = (int *)0x74e3b8;
          FUN_005ecadc(uVar2,iVar6,&local_94);
          local_48 = (int *)0x74e3c6;
          piVar3 = (int *)(**(code **)(*local_94 + 0x80))();
          if (extraout_EDX_00 == local_40) {
            if (piVar3 <= local_44) {
LAB_0074e3d9:
              local_40 = (int *)0x74e3e7;
              FUN_00405b74(&local_9c,unaff_EDI);
              local_40 = (int *)0x74e401;
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_9c,&local_98);
              local_40 = (int *)0x74e411;
              (**(code **)(*local_98 + 0x34))(local_98,u_favor_flag_0074e680);
              local_40 = (int *)0x74e416;
              iVar4 = FUN_0074e034();
              if (iVar4 < iVar6 + 1) {
                local_40 = (int *)0x74e427;
                uVar2 = FUN_0040d250(unaff_EDI,0);
                local_40 = (int *)0x74e434;
                FUN_0075353c(param_1,uVar2,iVar6 + 1);
              }
            }
          }
          else if ((int)extraout_EDX_00 <= (int)local_40) goto LAB_0074e3d9;
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      iVar7 = iVar7 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != (undefined1 *)0x0);
  }
  puVar1 = local_34;
  *in_FS_OFFSET = local_3c;
  local_34 = &LAB_0074e46d;
  local_38 = (int *)0x74e45d;
  FUN_004043ac(local_24,local_3c,puVar1);
  local_38 = (int *)0x74e465;
  FUN_004043ac(local_20);
  return;
}

