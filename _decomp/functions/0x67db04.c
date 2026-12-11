// rea decompile_all
// name: FUN_0067db04
// address: 0x67db04
// body: available
// range: 0x67db04-0x67df7b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67db2b (push 0x67e0b1 followed by fs-segment stack chaining); handler 0x67e0b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67db39 (push 0x67df8d followed by fs-segment stack chaining); handler 0x67df8d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67db69 (push 0x67df7c followed by fs-segment stack chaining); handler 0x67df7c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067db04(int param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined *extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined *local_4c;
  undefined1 *local_48;
  undefined *local_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puVar2 = PTR_DAT_00786530;
  local_20 = local_8 + 4;
  local_2c = local_8 + 4;
  iVar5 = 0x12;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_0067e0b1;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_0067df8d;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  *(undefined4 *)(*(int *)(param_1 + 0x9d4) + 0xc) = 0;
  local_38 = (undefined1 *)0x67db5e;
  FUN_0042a12c(*(undefined4 *)(*(int *)(param_1 + 0x9b8) + 0x23c));
  local_3c = &LAB_0067df7c;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = (undefined *)0x67db7d;
  local_38 = local_8 + 4;
  (**(code **)(**(int **)(param_1 + 0x9b8) + 0xd8))();
  local_10 = 0;
  local_44 = (undefined *)0x67db94;
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0xa0));
  if (-1 < iVar5 + -1) {
    local_c = 0;
    do {
      iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + local_c * 0x68);
      if (iVar1 < *(int *)PTR_DAT_00787210) {
        local_44 = (undefined *)0x67dbd0;
        FUN_0040d0a8(iVar1 + 1,local_8 + -0x10);
        local_44 = (undefined *)0x67dbdd;
        FUN_004055a4(local_8 + -0x10,&DAT_0067e0cc);
        local_44 = (undefined *)0x67dc01;
        (**(code **)(**(int **)(param_1 + 0x9b8) + 0xd4))
                  (*(int **)(param_1 + 0x9b8),unaff_ESI,
                   *(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + local_c * 0x68);
      }
      else {
        local_44 = &DAT_0067e0dc;
        local_48 = (undefined1 *)0x67dc14;
        FUN_0040d0a8(local_10 + 1,&local_20);
        local_48 = local_20;
        local_4c = &DAT_0067e0cc;
        local_50 = 0x67dc29;
        FUN_0040565c(local_8 + -0x14,3);
        local_50 = 0x67dc4d;
        (**(code **)(**(int **)(param_1 + 0x9b8) + 0xd4))
                  (*(int **)(param_1 + 0x9b8),unaff_EDI,
                   *(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + local_c * 0x68);
        local_10 = local_10 + 1;
      }
      local_44 = (undefined *)0x67dc5a;
      FUN_0040d0a8(iVar1,&local_2c);
      local_44 = (undefined *)0x67dc67;
      FUN_004055a4(&local_2c,s__cache_0067e0e8);
      local_44 = (undefined *)0x67dc72;
      FUN_00405b74(&local_28,local_2c);
      local_44 = (undefined *)0x67dc82;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x24))
                (*(int **)(*(int *)puVar2 + 4),local_28,&local_24);
      if (local_24 == (undefined1 *)0x0) {
        local_44 = (undefined *)0x67dc95;
        FUN_005e5b04(&DAT_0067e0f4,&local_30);
        local_44 = local_30;
        local_48 = (undefined1 *)0x67dca3;
        FUN_0040d0a8(iVar1,&local_38);
        local_48 = (undefined1 *)0x67dcb0;
        FUN_004055a4(&local_38,s__cache_0067e0e8);
        local_48 = (undefined1 *)0x67dcbb;
        FUN_00405b74(&local_34,local_38);
        puVar4 = local_44;
        local_44 = (undefined *)0x67dcc9;
        (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x28))
                  (*(int **)(*(int *)puVar2 + 4),local_34,puVar4);
      }
      local_44 = (undefined *)0x67dcd3;
      FUN_0040d0a8(iVar1,&local_40);
      local_44 = (undefined *)0x67dce0;
      FUN_004055a4(&local_40,s__SameToPre_0067e104);
      local_44 = (undefined *)0x67dceb;
      FUN_00405b74(&local_3c,local_40);
      local_44 = (undefined *)0x67dcf8;
      local_44 = (undefined *)
                 (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                           (*(int **)(*(int *)puVar2 + 4),local_3c);
      local_48 = (undefined1 *)0x67dd03;
      FUN_0040d0a8(iVar1,&local_48);
      local_48 = (undefined1 *)0x67dd10;
      FUN_004055a4(&local_48,s__cache_SameToPre_0067e118);
      puVar3 = local_48;
      local_48 = (undefined1 *)0x67dd1b;
      FUN_00405b74(&local_44,puVar3);
      puVar4 = local_44;
      local_44 = (undefined *)0x67dd29;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x30))
                (*(int **)(*(int *)puVar2 + 4),puVar4,puVar4);
      local_44 = (undefined *)0x67dd33;
      FUN_0040d0a8(iVar1,&local_50);
      local_44 = (undefined *)0x67dd40;
      FUN_004055a4(&local_50,s__AutoPlant_0067e134);
      local_44 = (undefined *)0x67dd4b;
      FUN_00405b74(&local_4c,local_50);
      local_44 = (undefined *)0x67dd58;
      local_44 = (undefined *)
                 (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                           (*(int **)(*(int *)puVar2 + 4),local_4c);
      local_48 = (undefined1 *)0x67dd63;
      FUN_0040d0a8(iVar1,&local_58);
      local_48 = (undefined1 *)0x67dd70;
      FUN_004055a4(&local_58,s__cache_AutoPlant_0067e148);
      local_48 = (undefined1 *)0x67dd7b;
      FUN_00405b74(&local_54,local_58);
      puVar4 = local_44;
      local_44 = (undefined *)0x67dd89;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x30))
                (*(int **)(*(int *)puVar2 + 4),local_54,puVar4);
      local_44 = (undefined *)0x67dd93;
      FUN_0040d0a8(iVar1,&local_60);
      local_44 = (undefined *)0x67dda0;
      FUN_004055a4(&local_60,s__SeedID_0067e164);
      local_44 = (undefined *)0x67ddab;
      FUN_00405b74(&local_5c,local_60);
      local_44 = (undefined *)0x67ddb8;
      local_48 = (undefined1 *)
                 (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x34))
                           (*(int **)(*(int *)puVar2 + 4),local_5c);
      local_4c = (undefined *)0x67ddc4;
      FUN_0040d0a8(iVar1,&local_68);
      local_4c = (undefined *)0x67ddd1;
      FUN_004055a4(&local_68,s__cache_SeedID_0067e174);
      local_4c = (undefined *)0x67dddc;
      FUN_00405b74(&local_64,local_68);
      local_4c = (undefined *)0x67dde9;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x38))(*(int **)(*(int *)puVar2 + 4),local_64);
      local_4c = (undefined *)0x67ddf3;
      FUN_0040d0a8(iVar1,&local_70);
      local_4c = (undefined *)0x67de00;
      FUN_004055a4(&local_70,s__SeedIDTwo_0067e18c);
      local_4c = (undefined *)0x67de0b;
      FUN_00405b74(&local_6c,local_70);
      local_4c = (undefined *)0x67de18;
      local_50 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x34))
                           (*(int **)(*(int *)puVar2 + 4),local_6c);
      local_54 = 0x67de24;
      local_4c = extraout_EDX;
      FUN_0040d0a8(iVar1,&local_78);
      local_54 = 0x67de31;
      FUN_004055a4(&local_78,s__cache_SeedIDTwo_0067e1a0);
      local_54 = 0x67de3c;
      FUN_00405b74(&local_74,local_78);
      local_54 = 0x67de49;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x38))(*(int **)(*(int *)puVar2 + 4),local_74);
      local_54 = 0x67de53;
      FUN_0040d0a8(iVar1,&local_80);
      local_54 = 0x67de60;
      FUN_004055a4(&local_80,s__LandSetCmb_0067e1bc);
      local_54 = 0x67de6b;
      FUN_00405b74(&local_7c,local_80);
      local_54 = 0x67de78;
      local_58 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x34))
                           (*(int **)(*(int *)puVar2 + 4),local_7c);
      local_5c = 0x67de87;
      local_54 = extraout_EDX_00;
      FUN_0040d0a8(iVar1,&local_88);
      local_5c = 0x67de97;
      FUN_004055a4(&local_88,s__cache_LandSetCmb_0067e1d0);
      local_5c = 0x67dea5;
      FUN_00405b74(&local_84,local_88);
      local_5c = 0x67deb2;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x38))(*(int **)(*(int *)puVar2 + 4),local_84);
      local_5c = 0x67debf;
      FUN_0040d0a8(iVar1,&local_90);
      local_5c = 0x67decf;
      FUN_004055a4(&local_90,s__LandSetCmbTwo_0067e1ec);
      local_5c = 0x67dee0;
      FUN_00405b74(&local_8c,local_90);
      local_5c = 0x67def0;
      local_60 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x34))
                           (*(int **)(*(int *)puVar2 + 4),local_8c);
      local_64 = 0x67deff;
      local_5c = extraout_EDX_01;
      FUN_0040d0a8(iVar1,&local_98);
      local_64 = 0x67df0f;
      FUN_004055a4(&local_98,s__cache_LandSetCmbTwo_0067e204);
      local_64 = 0x67df20;
      FUN_00405b74(&local_94,local_98);
      local_64 = 0x67df30;
      (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x38))(*(int **)(*(int *)puVar2 + 4),local_94);
      local_c = local_c + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  local_44 = (undefined *)0x67df4f;
  (**(code **)(**(int **)(param_1 + 0x9b8) + 0xd0))(*(int **)(param_1 + 0x9b8),0);
  local_44 = (undefined *)0x67df5a;
  FUN_0067cedc(param_1,param_1);
  puVar3 = local_38;
  *in_FS_OFFSET = local_40;
  local_38 = &LAB_0067df83;
  local_3c = (undefined1 *)0x67df7b;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(param_1 + 0x9b8) + 0x23c),local_40,puVar3);
  return;
}

