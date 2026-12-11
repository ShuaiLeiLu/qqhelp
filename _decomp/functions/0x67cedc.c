// rea decompile_all
// name: FUN_0067cedc
// address: 0x67cedc
// body: available
// range: 0x67cedc-0x67d888 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67cefb (push 0x67d889 followed by fs-segment stack chaining); handler 0x67d889 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067cedc(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined *puVar3;
  char cVar4;
  undefined4 uVar5;
  uint *puVar6;
  undefined4 *puVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *puVar11;
  undefined4 *in_FS_OFFSET;
  bool bVar12;
  byte bVar13;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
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
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 *local_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined *puStack_30;
  undefined1 *puStack_2c;
  undefined *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  bVar13 = 0;
  uStack_1c = local_8 + 4;
  iVar10 = 0x18;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  puStack_20 = &LAB_0067d889;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  piVar1 = *(int **)(param_1 + 0x9b8);
  puStack_28 = (undefined *)0x67cf0e;
  uVar5 = (**(code **)(*piVar1 + 0xcc))();
  piVar1 = (int *)piVar1[0x8f];
  puStack_28 = (undefined *)0x67cf1b;
  puVar6 = (uint *)(**(code **)(*piVar1 + 0x18))(piVar1,uVar5);
  uVar8 = *puVar6;
  puStack_28 = (undefined *)0x67cf27;
  FUN_0040d0a8(uVar8,local_8 + -0xc);
  puStack_28 = (undefined *)0x67cf34;
  FUN_004055a4(local_8 + -0xc,s__cache_SameToPre_0067d8a4);
  puStack_28 = (undefined *)0x67cf3f;
  FUN_00405b74(local_8 + -8,unaff_ESI);
  puStack_28 = (undefined *)0x67cf51;
  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EBX);
  puStack_28 = (undefined *)0x67cf61;
  (**(code **)(**(int **)(param_1 + 0x9d4) + 0xcc))(*(int **)(param_1 + 0x9d4),uVar5);
  if (uVar8 == 0) {
    local_c = 0;
  }
  else {
    piVar1 = *(int **)(param_1 + 0x9b8);
    puStack_28 = (undefined *)0x67cf7c;
    iVar10 = (**(code **)(*piVar1 + 0xcc))();
    piVar1 = (int *)piVar1[0x8f];
    puStack_28 = (undefined *)0x67cf92;
    puVar7 = (undefined4 *)
             (**(code **)(*piVar1 + 0x18))
                       (piVar1,iVar10 - *(int *)(*(int *)(param_1 + 0x9d4) + 0xc));
    local_c = *puVar7;
  }
  puStack_28 = (undefined *)uVar8;
  puVar7 = &DAT_0067d8b8;
  puVar11 = &local_34;
  for (iVar10 = 8; puVar3 = puStack_28, iVar10 != 0; iVar10 = iVar10 + -1) {
    *puVar11 = *puVar7;
    puVar7 = puVar7 + (uint)bVar13 * -2 + 1;
    puVar11 = puVar11 + (uint)bVar13 * -2 + 1;
  }
  uVar8 = *(uint *)PTR_DAT_00787210;
  if (uVar8 < 0x100) {
    local_8[((int)uVar8 >> 3) + -0x2c] = local_8[((int)uVar8 >> 3) + -0x2c] | '\x01' << (uVar8 & 7);
  }
  bVar12 = puStack_28 < 0xff;
  if (puStack_28 < 0x100) {
    bVar12 = ((byte)local_8[((int)puStack_28 >> 3) + -0x2c] >> ((uint)puStack_28 & 7) & 1) != 0;
  }
  if (bVar12) {
    puStack_28 = (undefined *)0x67cfd9;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x9d4),&DAT_0067d8e0);
    puStack_28 = (undefined *)0x67cfe9;
    (**(code **)(**(int **)(param_1 + 0x9d4) + 0xcc))(*(int **)(param_1 + 0x9d4),0);
    puStack_28 = (undefined *)0x67cff6;
    (**(code **)(**(int **)(param_1 + 0x9d4) + 100))(*(int **)(param_1 + 0x9d4),0);
  }
  else {
    if (*(int *)PTR_DAT_00787210 < (int)puStack_28) {
      puStack_28 = &DAT_0067d938;
      puStack_2c = (undefined1 *)0x67d051;
      FUN_0040d0a8((int)puVar3 - *(int *)PTR_DAT_00787210,&local_44);
      puStack_2c = local_44;
      puStack_30 = &DAT_0067d924;
      local_34 = 0x67d066;
      FUN_0040565c(&local_40,3);
      local_34 = 0x67d074;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x9d4),local_40);
    }
    else {
      puStack_28 = &DAT_0067d908;
      puStack_2c = (undefined1 *)0x67d013;
      FUN_0040d0a8(puVar3,&local_3c);
      puStack_2c = local_3c;
      puStack_30 = &DAT_0067d924;
      local_34 = 0x67d028;
      FUN_0040565c(&local_38,3);
      local_34 = 0x67d036;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x9d4),local_38);
    }
    local_34 = 0x67d081;
    (**(code **)(**(int **)(param_1 + 0x9d4) + 100))(*(int **)(param_1 + 0x9d4),1);
    local_34 = 0x67d08b;
    FUN_0040d0a8(puVar3,&local_4c);
    local_34 = 0x67d098;
    FUN_004055a4(&local_4c,s__cache_SameToPre_0067d8a4);
    local_34 = 0x67d0a3;
    FUN_00405b74(&local_48,local_4c);
    local_34 = 0x67d0b5;
    uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_48);
    local_34 = 0x67d0c5;
    (**(code **)(**(int **)(param_1 + 0x9d4) + 0xcc))(*(int **)(param_1 + 0x9d4),uVar5);
  }
  puStack_28 = (undefined *)0x67d0d3;
  (**(code **)(**(int **)(param_1 + 0x9d4) + 0x80))();
  puStack_28 = (undefined *)0x67d0e1;
  uVar8 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  puStack_28 = (undefined *)0x67d0f1;
  (**(code **)(**(int **)(param_1 + 0x9c8) + 100))(*(int **)(param_1 + 0x9c8),uVar8 ^ 1);
  puStack_28 = (undefined *)0x67d0fc;
  FUN_0040d0a8(local_c,&local_54);
  puStack_28 = (undefined *)0x67d109;
  FUN_004055a4(&local_54,s__cache_SeedID_0067d954);
  puStack_28 = (undefined *)0x67d114;
  FUN_00405b74(&local_50,local_54);
  puStack_28 = (undefined *)0x67d126;
  puStack_2c = (undefined1 *)
               (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_50);
  puStack_30 = (undefined *)0x67d132;
  FUN_0040d0a8(puVar3,&local_5c);
  puStack_30 = (undefined *)0x67d13f;
  FUN_004055a4(&local_5c,s__cache_SeedID_0067d954);
  puStack_30 = (undefined *)0x67d14a;
  FUN_00405b74(&local_58,local_5c);
  puStack_30 = (undefined *)0x67d15c;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_58);
  puStack_30 = (undefined *)0x67d167;
  FUN_0040d0a8(local_c,&local_64);
  puStack_30 = (undefined *)0x67d174;
  FUN_004055a4(&local_64,s__cache_SeedIDTwo_0067d96c);
  puStack_30 = (undefined *)0x67d17f;
  FUN_00405b74(&local_60,local_64);
  puStack_30 = (undefined *)0x67d191;
  local_34 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_60);
  local_38 = 0x67d19d;
  FUN_0040d0a8(puVar3,&local_6c);
  local_38 = 0x67d1aa;
  FUN_004055a4(&local_6c,s__cache_SeedIDTwo_0067d96c);
  local_38 = 0x67d1b5;
  FUN_00405b74(&local_68,local_6c);
  local_38 = 0x67d1c7;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_68);
  local_38 = 0x67d1d2;
  FUN_0040d0a8(local_c,&local_74);
  local_38 = 0x67d1df;
  FUN_004055a4(&local_74,s__cache_LandSetCmb_0067d988);
  local_38 = 0x67d1ea;
  FUN_00405b74(&local_70,local_74);
  local_38 = 0x67d1fc;
  local_3c = (undefined1 *)
             (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_70);
  local_40 = 0x67d208;
  FUN_0040d0a8(puVar3,&local_7c);
  local_40 = 0x67d215;
  FUN_004055a4(&local_7c,s__cache_LandSetCmb_0067d988);
  local_40 = 0x67d220;
  FUN_00405b74(&local_78,local_7c);
  local_40 = 0x67d232;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_78);
  local_40 = 0x67d23d;
  FUN_0040d0a8(local_c,&local_84);
  local_40 = 0x67d24a;
  FUN_004055a4(&local_84,s__cache_LandSetCmbTwo_0067d9a4);
  local_40 = 0x67d255;
  FUN_00405b74(&local_80,local_84);
  local_40 = 0x67d267;
  local_44 = (undefined1 *)
             (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_80);
  local_48 = 0x67d276;
  FUN_0040d0a8(puVar3,&local_8c);
  local_48 = 0x67d286;
  FUN_004055a4(&local_8c,s__cache_LandSetCmbTwo_0067d9a4);
  local_48 = 0x67d297;
  FUN_00405b74(&local_88,local_8c);
  local_48 = 0x67d2ac;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_88);
  local_48 = 0x67d2ba;
  FUN_0040d0a8(local_c,&local_94);
  local_48 = 0x67d2ca;
  FUN_004055a4(&local_94,s__cache_AutoPlant_0067d9c4);
  local_48 = 0x67d2db;
  FUN_00405b74(&local_90,local_94);
  local_48 = 0x67d2f0;
  local_48 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_90);
  local_4c = 0x67d2fe;
  FUN_0040d0a8(puVar3,&local_9c);
  local_4c = 0x67d30e;
  FUN_004055a4(&local_9c,s__cache_AutoPlant_0067d9c4);
  local_4c = 0x67d31f;
  FUN_00405b74(&local_98,local_9c);
  uVar5 = local_48;
  local_48 = 0x67d335;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_98,uVar5);
  local_48 = 0x67d342;
  FUN_0040d0a8(puVar3,&local_a4);
  local_48 = 0x67d352;
  FUN_004055a4(&local_a4,s__cache_LandSetCmb_0067d988);
  local_48 = 0x67d363;
  FUN_00405b74(&local_a0,local_a4);
  local_48 = 0x67d378;
  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_a0);
  local_48 = 0x67d388;
  (**(code **)(**(int **)(param_1 + 0x9c4) + 0xd0))(*(int **)(param_1 + 0x9c4),uVar5);
  local_48 = 0x67d391;
  FUN_0067c014(param_1,param_1);
  local_48 = 0x67d39e;
  FUN_0040d0a8(puVar3,&local_ac);
  local_48 = 0x67d3ae;
  FUN_004055a4(&local_ac,s__cache_LandSetCmbTwo_0067d9a4);
  local_48 = 0x67d3bf;
  FUN_00405b74(&local_a8,local_ac);
  local_48 = 0x67d3d4;
  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_a8);
  local_48 = 0x67d3e4;
  (**(code **)(**(int **)(param_1 + 0x9d0) + 0xd0))(*(int **)(param_1 + 0x9d0),uVar5);
  local_48 = 0x67d3f1;
  FUN_0040d0a8(puVar3,&local_b4);
  local_48 = 0x67d401;
  FUN_004055a4(&local_b4,s__cache_AutoPlant_0067d9c4);
  local_48 = 0x67d412;
  FUN_00405b74(&local_b0,local_b4);
  local_48 = 0x67d427;
  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_b0);
  local_48 = 0x67d437;
  (**(code **)(**(int **)(param_1 + 0x9c8) + 0xcc))(*(int **)(param_1 + 0x9c8),uVar5);
  local_48 = 0x67d445;
  cVar4 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
  if (cVar4 == '\0') {
LAB_0067d476:
    uVar5 = 0;
  }
  else {
    local_48 = 0x67d457;
    cVar4 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
    if (cVar4 != '\0') goto LAB_0067d476;
    local_48 = 0x67d469;
    uVar8 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
    if ((1 < uVar8) && (2 < uVar8 - 7)) goto LAB_0067d476;
    uVar5 = 1;
  }
  local_48 = 0x67d487;
  (**(code **)(**(int **)(param_1 + 0x9c0) + 100))(*(int **)(param_1 + 0x9c0),uVar5);
  local_48 = 0x67d495;
  cVar4 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  if (cVar4 == '\0') {
    local_48 = 0x67d4a7;
    cVar4 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
    if (cVar4 == '\0') goto LAB_0067d4ab;
    uVar5 = 1;
  }
  else {
LAB_0067d4ab:
    uVar5 = 0;
  }
  local_48 = 0x67d4bc;
  (**(code **)(**(int **)(param_1 + 0x9c4) + 100))(*(int **)(param_1 + 0x9c4),uVar5);
  local_48 = 0x67d4ca;
  cVar4 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  if (cVar4 == '\0') {
    local_48 = 0x67d4d9;
    cVar4 = (**(code **)(**(int **)(param_1 + 0x9c0) + 0x50))();
    if (cVar4 == '\0') goto LAB_0067d4dd;
    uVar5 = 1;
  }
  else {
LAB_0067d4dd:
    uVar5 = 0;
  }
  local_48 = 0x67d4ee;
  (**(code **)(**(int **)(param_1 + 0x9d0) + 100))(*(int **)(param_1 + 0x9d0),uVar5);
  local_48 = 0x67d4fc;
  cVar4 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  if (cVar4 == '\0') {
    local_48 = 0x67d50e;
    iVar10 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
    if (iVar10 != 1) {
LAB_0067d523:
      local_48 = 0x67d531;
      iVar10 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0xcc))();
      if (iVar10 == 5) {
        local_48 = 0x67d541;
        cVar4 = (**(code **)(**(int **)(param_1 + 0x9c0) + 0x50))();
        if (cVar4 != '\0') goto LAB_0067d549;
      }
      goto LAB_0067d545;
    }
    local_48 = 0x67d51f;
    cVar4 = (**(code **)(**(int **)(param_1 + 0x9c8) + 200))();
    if (cVar4 == '\0') goto LAB_0067d523;
LAB_0067d549:
    uVar5 = 1;
  }
  else {
LAB_0067d545:
    uVar5 = 0;
  }
  local_48 = 0x67d556;
  (**(code **)(**(int **)(param_1 + 0x9cc) + 100))(*(int **)(param_1 + 0x9cc),uVar5);
  local_48 = 0x67d564;
  cVar4 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  if (cVar4 != '\0') {
    local_48 = 0x67d57a;
    iVar10 = (**(code **)(**(int **)(param_1 + 0x9c4) + 0xcc))();
    if (iVar10 == 1) {
      local_48 = 0x67d58e;
      FUN_0040d0a8(puVar3,&local_bc);
      local_48 = 0x67d59e;
      FUN_004055a4(&local_bc,s__cache_SeedID_0067d954);
      local_48 = 0x67d5af;
      FUN_00405b74(&local_b8,local_bc);
      local_48 = 0x67d5c4;
      uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_b8);
      local_48 = 0x67d5d2;
      iVar10 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
      if (iVar10 != 0) {
        piVar1 = *(int **)(param_1 + 0x9b8);
        local_48 = 0x67d5eb;
        uVar5 = (**(code **)(*piVar1 + 0xcc))();
        piVar1 = (int *)piVar1[0x8f];
        local_48 = 0x67d5f8;
        iVar9 = (**(code **)(*piVar1 + 0x18))(piVar1,uVar5);
        if (*(int *)(iVar10 + 0x18) <= *(int *)(iVar9 + 0x14)) goto LAB_0067d720;
      }
      local_48 = 0x40140;
      local_4c = 0x67d622;
      FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,&DAT_0067d9e0,&DAT_0067d9d8);
      local_4c = 0x67d632;
      (**(code **)(**(int **)(param_1 + 0x9d4) + 0xcc))(*(int **)(param_1 + 0x9d4),0);
      local_48 = 0x67d63b;
      FUN_0067da0c(param_1,param_1);
    }
    else {
      local_48 = 0x67d64e;
      iVar10 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0xcc))();
      if (iVar10 == 5) {
        local_48 = 0x67d662;
        cVar4 = (**(code **)(**(int **)(param_1 + 0x9d0) + 0x50))();
        if (cVar4 != '\0') {
          local_48 = 0x67d677;
          FUN_0040d0a8(puVar3,&local_c4);
          local_48 = 0x67d687;
          FUN_004055a4(&local_c4,s__cache_SeedIDTwo_0067d96c);
          local_48 = 0x67d698;
          FUN_00405b74(&local_c0,local_c4);
          local_48 = 0x67d6ad;
          uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_c0);
          local_48 = 0x67d6bb;
          iVar10 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
          if (iVar10 != 0) {
            piVar1 = *(int **)(param_1 + 0x9b8);
            local_48 = 0x67d6d4;
            uVar5 = (**(code **)(*piVar1 + 0xcc))();
            piVar1 = (int *)piVar1[0x8f];
            local_48 = 0x67d6e1;
            iVar9 = (**(code **)(*piVar1 + 0x18))(piVar1,uVar5);
            if (*(int *)(iVar10 + 0x18) <= *(int *)(iVar9 + 0x14)) goto LAB_0067d720;
          }
          local_48 = 0x40140;
          local_4c = 0x67d707;
          FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,&DAT_0067d9e0,&DAT_0067d9d8);
          local_4c = 0x67d717;
          (**(code **)(**(int **)(param_1 + 0x9d4) + 0xcc))(*(int **)(param_1 + 0x9d4),0);
          local_48 = 0x67d720;
          FUN_0067da0c(param_1,param_1);
        }
      }
    }
  }
LAB_0067d720:
  local_48 = 0x67d727;
  FUN_0067e21c(param_1);
  local_48 = 0x67d72e;
  FUN_00682ccc(param_1);
  puVar2 = local_3c;
  *in_FS_OFFSET = local_44;
  local_3c = &LAB_0067d893;
  local_40 = 0x67d746;
  FUN_004052dc(&local_c4,local_44,puVar2);
  local_40 = 0x67d751;
  FUN_004059e8(&local_c0);
  local_40 = 0x67d75c;
  FUN_004052dc(&local_bc);
  local_40 = 0x67d767;
  FUN_004059e8(&local_b8);
  local_40 = 0x67d772;
  FUN_004052dc(&local_b4);
  local_40 = 0x67d77d;
  FUN_004059e8(&local_b0);
  local_40 = 0x67d788;
  FUN_004052dc(&local_ac);
  local_40 = 0x67d793;
  FUN_004059e8(&local_a8);
  local_40 = 0x67d79e;
  FUN_004052dc(&local_a4);
  local_40 = 0x67d7a9;
  FUN_004059e8(&local_a0);
  local_40 = 0x67d7b4;
  FUN_004052dc(&local_9c);
  local_40 = 0x67d7bf;
  FUN_004059e8(&local_98);
  local_40 = 0x67d7ca;
  FUN_004052dc(&local_94);
  local_40 = 0x67d7d5;
  FUN_004059e8(&local_90);
  local_40 = 0x67d7e0;
  FUN_004052dc(&local_8c);
  local_40 = 0x67d7eb;
  FUN_004059e8(&local_88);
  local_40 = 0x67d7f3;
  FUN_004052dc(&local_84);
  local_40 = 0x67d7fb;
  FUN_004059e8(&local_80);
  local_40 = 0x67d803;
  FUN_004052dc(&local_7c);
  local_40 = 0x67d80b;
  FUN_004059e8(&local_78);
  local_40 = 0x67d813;
  FUN_004052dc(&local_74);
  local_40 = 0x67d81b;
  FUN_004059e8(&local_70);
  local_40 = 0x67d823;
  FUN_004052dc(&local_6c);
  local_40 = 0x67d82b;
  FUN_004059e8(&local_68);
  local_40 = 0x67d833;
  FUN_004052dc(&local_64);
  local_40 = 0x67d83b;
  FUN_004059e8(&local_60);
  local_40 = 0x67d843;
  FUN_004052dc(&local_5c);
  local_40 = 0x67d84b;
  FUN_004059e8(&local_58);
  local_40 = 0x67d853;
  FUN_004052dc(&local_54);
  local_40 = 0x67d85b;
  FUN_004059e8(&local_50);
  local_40 = 0x67d863;
  FUN_004052dc(&local_4c);
  local_40 = 0x67d86b;
  FUN_004059e8(&local_48);
  local_40 = 0x67d878;
  FUN_00405300(&local_44,4);
  local_40 = 0x67d880;
  FUN_004052dc(local_8 + -0xc);
  local_40 = 0x67d888;
  FUN_004059e8(local_8 + -8);
  return;
}

