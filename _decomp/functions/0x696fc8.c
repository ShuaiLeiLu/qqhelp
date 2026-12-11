// rea decompile_all
// name: FUN_00696fc8
// address: 0x696fc8
// body: available
// range: 0x696fc8-0x6971bb inclusive
// range: 0x697205-0x6973f3 inclusive
// range: 0x697436-0x697491 inclusive
// range: 0x69749c-0x697508 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x696ff1 (push 0x697509 followed by fs-segment stack chaining); handler 0x697509 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x696fff (push 0x697492 followed by fs-segment stack chaining); handler 0x697492 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x697143 (push 0x6971bc followed by fs-segment stack chaining); handler 0x6971bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69737b (push 0x6973f4 followed by fs-segment stack chaining); handler 0x6973f4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00696fc8(int param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined1 **ppuVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined *unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined *local_50;
  undefined *local_4c;
  int local_48;
  undefined4 local_44;
  undefined1 *local_40;
  undefined1 **local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 uStack_24;
  undefined4 local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  uStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0xd;
  do {
    local_c = 0;
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_00697509;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_34 = &LAB_00697492;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  local_3c = (undefined1 **)0x69700c;
  local_8 = param_1;
  FUN_00405928(&local_c,0);
  local_3c = (undefined1 **)0x697014;
  uVar4 = thunk_FUN_004057a8(&local_c);
  local_3c = (undefined1 **)0x69701f;
  FUN_00403188(param_2,uVar4,0);
  local_3c = (undefined1 **)0x697026;
  FUN_00402f10(param_2);
  local_3c = (undefined1 **)0x697031;
  FUN_005826d4(local_c,&local_30);
  if (local_30 != (undefined1 *)0x0) {
    local_3c = (undefined1 **)0x697042;
    FUN_00405374(&local_c,local_30);
  }
  local_3c = (undefined1 **)0x69704f;
  local_34 = (undefined1 *)FUN_004058e0(&DAT_00697520,local_c);
  if (local_34 == (undefined1 *)0x0) {
    local_3c = (undefined1 **)0x697067;
    FUN_00405b74(&local_38,local_c);
    local_3c = (undefined1 **)0x697072;
    FUN_005e5b04(local_38,&local_10);
    local_3c = (undefined1 **)0x69707f;
    iVar5 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00697528);
    if (iVar5 == 0) {
      local_3c = (undefined1 **)0x697215;
      (**(code **)(*local_10 + 0x4c))(local_10,&LAB_00697590,&local_4c);
      bVar7 = true;
      local_3c = (undefined1 **)0x69721f;
      FUN_00405cb0(local_4c);
      if (!bVar7) {
        local_3c = (undefined1 **)0x697235;
        (**(code **)(*local_10 + 0x4c))(local_10,&LAB_00697590,&local_54);
        local_3c = (undefined1 **)0x697240;
        FUN_00405564(&local_50,local_54);
        local_3c = (undefined1 **)0x697251;
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x30c),local_50);
      }
    }
    else if (iVar5 == 1) {
      local_3c = (undefined1 **)0x697098;
      puVar6 = (undefined4 *)FUN_00402ee0(8);
      local_3c = (undefined1 **)0x6970aa;
      (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00697530,&local_3c);
      ppuVar2 = local_3c;
      local_3c = (undefined1 **)0x6970b5;
      FUN_00405564((int)register0x00000010 + -0x20,ppuVar2);
      local_3c = (undefined1 **)0x6970c2;
      local_2c = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00697538);
      *puVar6 = local_2c;
      puVar6[1] = extraout_EDX;
      local_3c = (undefined1 **)0x6970e3;
      (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00697540,&local_40);
      local_3c = (undefined1 **)0x6970ee;
      FUN_00405564(&local_14,local_40);
      local_3c = (undefined1 **)0x6970fe;
      (**(code **)(*local_10 + 0x4c))(local_10,&DAT_0069754c,&local_44);
      local_3c = (undefined1 **)0x697109;
      FUN_00405564((int)register0x00000010 + -0x18,local_44);
      local_3c = (undefined1 **)0x697119;
      (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00697558,&local_48);
      local_3c = (undefined1 **)0x697124;
      FUN_00405564((int)register0x00000010 + -0x1c,local_48);
      local_3c = (undefined1 **)0x697138;
      FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c));
      local_40 = &LAB_006971bc;
      local_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_44;
      local_48 = 0x69715a;
      local_3c = (undefined1 **)((int)register0x00000010 + -4);
      iVar5 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c));
      local_48 = 0x697166;
      FUN_00495f98(iVar5,unaff_EDI);
      local_48 = 0x69716f;
      FUN_00496048(iVar5,puVar6);
      local_48 = local_14;
      local_4c = &DAT_00697568;
      local_54 = &DAT_0069757c;
      local_5c = 0x69718f;
      local_58 = unaff_ESI;
      local_50 = unaff_EBX;
      FUN_0040565c(&local_30,5);
      local_5c = 0x69719a;
      (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_30);
      puVar1 = local_50;
      *in_FS_OFFSET = local_58;
      local_50 = &DAT_006971c3;
      local_54 = (undefined *)0x6971bb;
      FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_58,puVar1);
      return;
    }
  }
  else {
    while (0 < (int)local_34) {
      local_3c = &local_30;
      local_40 = (undefined1 *)0x697274;
      FUN_004057fc(local_c,1,local_34);
      local_3c = (undefined1 **)0x697284;
      FUN_0040583c(&local_c,1,local_34);
      local_3c = (undefined1 **)0x697291;
      local_34 = (undefined1 *)FUN_004058e0(&DAT_00697520,local_c);
      local_3c = (undefined1 **)0x69729f;
      FUN_00405b74(&local_58,local_30);
      local_3c = (undefined1 **)0x6972aa;
      FUN_005e5b04(local_58,&local_10);
      local_3c = (undefined1 **)0x6972b7;
      iVar5 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00697528);
      if (iVar5 == 0) {
        local_3c = (undefined1 **)0x697446;
        (**(code **)(*local_10 + 0x4c))(local_10,&LAB_00697590,&local_6c);
        bVar7 = true;
        local_3c = (undefined1 **)0x697450;
        FUN_00405cb0(local_6c);
        if (!bVar7) {
          local_3c = (undefined1 **)0x697462;
          (**(code **)(*local_10 + 0x4c))(local_10,&LAB_00697590,&local_74);
          local_3c = (undefined1 **)0x69746d;
          FUN_00405564(&local_70,local_74);
          local_3c = (undefined1 **)0x69747e;
          FUN_0045a1e0(*(undefined4 *)(local_8 + 0x30c),local_70);
        }
      }
      else if (iVar5 == 1) {
        local_3c = (undefined1 **)0x6972d0;
        puVar6 = (undefined4 *)FUN_00402ee0(8);
        local_3c = (undefined1 **)0x6972e2;
        (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00697530,&local_5c);
        local_3c = (undefined1 **)0x6972ed;
        FUN_00405564((int)register0x00000010 + -0x20,local_5c);
        local_3c = (undefined1 **)0x6972fa;
        local_2c = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00697538);
        *puVar6 = local_2c;
        puVar6[1] = extraout_EDX_00;
        local_3c = (undefined1 **)0x69731b;
        (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00697540,&local_60);
        local_3c = (undefined1 **)0x697326;
        FUN_00405564(&local_14,local_60);
        local_3c = (undefined1 **)0x697336;
        (**(code **)(*local_10 + 0x4c))(local_10,&DAT_0069754c,&local_64);
        local_3c = (undefined1 **)0x697341;
        FUN_00405564((int)register0x00000010 + -0x18,local_64);
        local_3c = (undefined1 **)0x697351;
        (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00697558,&local_68);
        local_3c = (undefined1 **)0x69735c;
        FUN_00405564((int)register0x00000010 + -0x1c,local_68);
        local_3c = (undefined1 **)0x697370;
        FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c));
        local_40 = &LAB_006973f4;
        local_44 = *in_FS_OFFSET;
        *in_FS_OFFSET = &local_44;
        local_48 = 0x697392;
        local_3c = (undefined1 **)((int)register0x00000010 + -4);
        iVar5 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c));
        local_48 = 0x69739e;
        FUN_00495f98(iVar5,unaff_EDI);
        local_48 = 0x6973a7;
        FUN_00496048(iVar5,puVar6);
        local_48 = local_14;
        local_4c = &DAT_00697568;
        local_54 = &DAT_0069757c;
        local_5c = 0x6973c7;
        local_58 = unaff_ESI;
        local_50 = unaff_EBX;
        FUN_0040565c(&local_30,5);
        local_5c = 0x6973d2;
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_30);
        puVar1 = local_50;
        *in_FS_OFFSET = local_58;
        local_50 = &DAT_006973fb;
        local_54 = (undefined *)0x6973f3;
        FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x2f8) + 0x22c),local_58,puVar1);
        return;
      }
    }
  }
  puVar3 = local_30;
  *in_FS_OFFSET = local_38;
  local_30 = (undefined1 *)0x6974a4;
  FUN_00407300(&local_10,local_38,puVar3);
  puVar3 = uStack_24;
  *in_FS_OFFSET = local_2c;
  uStack_24 = &LAB_00697510;
  local_28 = (undefined1 *)0x6974b9;
  FUN_004059e8(&local_74,local_2c,puVar3);
  local_28 = (undefined1 *)0x6974c1;
  FUN_004052dc(&local_70);
  local_28 = (undefined1 *)0x6974ce;
  FUN_00405a00(&local_6c,7);
  local_28 = (undefined1 *)0x6974d6;
  FUN_004052dc(&local_50);
  local_28 = (undefined1 *)0x6974e3;
  FUN_00405a00(&local_4c,6);
  local_28 = (undefined1 *)0x6974eb;
  FUN_004052dc(&local_30);
  local_28 = (undefined1 *)0x6974f8;
  FUN_00405300((int)register0x00000010 + -0x20,4);
  local_28 = (undefined1 *)0x697500;
  FUN_00407300(&local_10);
  local_28 = (undefined1 *)0x697508;
  FUN_004052dc(&local_c);
  return;
}

