// rea decompile_all
// name: FUN_00727498
// address: 0x727498
// body: available
// range: 0x727498-0x727ad0 inclusive
// range: 0x727adb-0x727e21 inclusive
// range: 0x727e2c-0x727e35 inclusive
// range: 0x727e40-0x727ef0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7274c7 (push 0x727ef1 followed by fs-segment stack chaining); handler 0x727ef1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7274d5 (push 0x727e36 followed by fs-segment stack chaining); handler 0x727e36 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x727571 (push 0x727ad1 followed by fs-segment stack chaining); handler 0x727ad1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x727ae6 (push 0x727e22 followed by fs-segment stack chaining); handler 0x727e22 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00727498(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 unaff_EBX;
  int iVar7;
  int *unaff_ESI;
  int iVar8;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  int *local_108;
  int *local_104;
  int *local_100;
  int *local_fc;
  int *local_f8;
  int *local_f4;
  int *local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  int *local_e0;
  int *local_dc;
  int *local_d8;
  int *local_d4;
  int *local_d0;
  int *local_cc;
  int *local_c8;
  int *local_c4;
  int *local_c0;
  int *local_bc;
  int *local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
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
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_54;
  int local_50;
  int iStack_4c;
  int iStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_e [2];
  int local_c;
  undefined1 local_8 [4];
  
  iVar6 = 0x20;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = (undefined1 *)0x7274bc;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  local_24 = &LAB_00727ef1;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar9 = 1;
  puStack_30 = &LAB_00727e36;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_54 = 0;
  local_50 = 0;
  uStack_38 = 0x727518;
  puStack_2c = local_8 + 4;
  local_20 = local_8 + 4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPHero_00727f4c,
               s_http___nc_qzone_qq_com_cgi_bin_m_00727f0c);
  uStack_38 = 1;
  puStack_3c = auStack_e + -6;
  puStack_40 = (undefined1 *)0x72752d;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x81),local_74);
  puStack_40 = (undefined1 *)0x727538;
  FUN_00405b74(&local_78,unaff_EBX);
  puStack_40 = (undefined1 *)0x727543;
  FUN_005e5b04(local_78,auStack_e + -10);
  puStack_40 = (undefined1 *)0x727553;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_00727f5c,&local_7c);
  puStack_40 = (undefined1 *)0x727560;
  FUN_00405cb0(local_7c,&DAT_00727f6c);
  if ((bool)uVar9) {
    puStack_44 = &LAB_00727ad1;
    iStack_48 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_48;
    iStack_4c = 0x727587;
    puStack_40 = local_8 + 4;
    FUN_00406b60(param_1 + 0x330,PTR_DAT_006ebac0);
    iStack_4c = 0x72759a;
    FUN_00406b60(param_1 + 0x5a8,PTR_DAT_006ebb38);
    iStack_4c = 0x7275ab;
    iVar6 = (**(code **)(**(int **)(param_1 + 0x308) + 0x90))();
    iStack_4c = *(undefined4 *)(iVar6 + 8);
    local_50 = 0x7275c7;
    FUN_00406a34(param_1 + 0x5a8,PTR_DAT_006ebb38,1);
    iStack_4c = 0x7275db;
    iVar6 = (**(code **)(**(int **)(param_1 + 0x308) + 0x90))();
    iVar6 = *(int *)(iVar6 + 8);
    if (-1 < iVar6 + -1) {
      iVar7 = 0;
      do {
        iStack_4c = 0x7275fe;
        uVar3 = (**(code **)(**(int **)(param_1 + 0x308) + 0x90))();
        iStack_4c = 0x727608;
        FUN_005ecadc(uVar3,iVar7,&local_80);
        iStack_4c = 0x727613;
        uVar3 = (**(code **)(*local_80 + 0x80))();
        *(undefined4 *)(*(int *)(param_1 + 0x5a8) + iVar7 * 4) = uVar3;
        iStack_4c = 0x727630;
        uVar3 = (**(code **)(**(int **)(param_1 + 0x308) + 0x90))();
        iStack_4c = 0x72763a;
        FUN_005ecadc(uVar3,iVar7,&local_84);
        iStack_4c = 0x727645;
        iVar4 = (**(code **)(*local_84 + 0x80))();
        if (extraout_EDX == 0) {
          if (iVar4 != 0) {
LAB_0072765b:
            iStack_4c = 0x727668;
            iVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
            if (-1 < (int)(*(undefined1 **)(iVar4 + 8) + -1)) {
              iVar8 = 0;
              local_20 = *(undefined1 **)(iVar4 + 8);
              do {
                iStack_4c = 0x72768b;
                uVar3 = (**(code **)(**(int **)(param_1 + 0x308) + 0x90))();
                iStack_4c = 0x727698;
                FUN_005ecadc(uVar3,iVar7,&local_88);
                iStack_4c = 0x7276a6;
                local_50 = (**(code **)(*local_88 + 0x80))();
                local_54 = 0x7276b5;
                iStack_4c = extraout_EDX_00;
                uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                local_54 = 0x7276c2;
                FUN_005ecadc(uVar3,iVar8,&local_8c);
                local_54 = 0x7276d2;
                iVar4 = (**(code **)(*local_8c + 0x34))(local_8c,u_heroIndex_00727f84);
                if (extraout_EDX_01 == iStack_4c && iVar4 == local_50) {
                  iStack_4c = 0x7276f1;
                  iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0x330),local_50);
                  iStack_4c = iVar4 + 1;
                  local_50 = 0x727711;
                  FUN_00406a34(param_1 + 0x330,PTR_DAT_006ebac0,1);
                  iStack_4c = 0x727721;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x72772e;
                  FUN_005ecadc(uVar3,iVar8,&local_90);
                  iStack_4c = 0x72773e;
                  uVar3 = (**(code **)(*local_90 + 0x34))(local_90,u_heroId_00727f9c);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x72775b;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x727768;
                  FUN_005ecadc(uVar3,iVar8,&local_94);
                  iStack_4c = 0x727778;
                  uVar3 = (**(code **)(*local_94 + 0x34))(local_94,u_heroIndex_00727f84);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 4 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x727796;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x7277a3;
                  FUN_005ecadc(uVar3,iVar8,&local_98);
                  iStack_4c = 0x7277b3;
                  iVar5 = (**(code **)(*local_98 + 0x5c))(local_98,u_spriteLevel_00727fb0);
                  if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
                    local_c = 0;
                    local_24 = *(undefined1 **)(iVar5 + 8);
                    do {
                      iStack_4c = 0x7277d3;
                      uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                      iStack_4c = 0x7277e0;
                      FUN_005ecadc(uVar3,iVar8,&local_a0);
                      iStack_4c = 0x7277f0;
                      uVar3 = (**(code **)(*local_a0 + 0x5c))(local_a0,u_spriteLevel_00727fb0);
                      iStack_4c = 0x7277fe;
                      FUN_005ecadc(uVar3,local_c,&local_9c);
                      iStack_4c = 0x72780c;
                      iVar5 = (**(code **)(*local_9c + 0x80))();
                      if (extraout_EDX_02 != -1 || iVar5 != -1) {
                        piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0xc + iVar4 * 0x34);
                        *piVar1 = *piVar1 + 5;
                      }
                      local_c = local_c + 1;
                      local_24 = local_24 + -1;
                    } while (local_24 != (undefined1 *)0x0);
                  }
                  iStack_4c = 0x72783d;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x72784a;
                  FUN_005ecadc(uVar3,iVar8,&local_a4);
                  iStack_4c = 0x72785a;
                  uVar3 = (**(code **)(*local_a4 + 0x34))(local_a4,u_heroLevel_00727fcc);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 8 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x727878;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x727885;
                  FUN_005ecadc(uVar3,iVar8,&local_a8);
                  iStack_4c = 0x727895;
                  uVar3 = (**(code **)(*local_a8 + 0x34))(local_a8,u_heroExp_00727fe4);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x30 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x7278c1;
                  FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x330) + iVar4 * 0x34),&local_b4);
                  iStack_4c = 0x7278d1;
                  FUN_004055a4(&local_b4,s__name_00727ffc);
                  iStack_4c = 0x7278e2;
                  FUN_00405b74(&local_b0,local_b4);
                  iStack_4c = 0x7278fa;
                  (**(code **)(**(int **)PTR_DAT_0078668c + 0x4c))
                            (*(int **)PTR_DAT_0078668c,local_b0,&local_ac);
                  iStack_4c = 0x727916;
                  FUN_00405564(*(int *)(param_1 + 0x330) + 0x10 + iVar4 * 0x34,local_ac);
                  iStack_4c = 0x727923;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x727930;
                  FUN_005ecadc(uVar3,iVar8,&local_b8);
                  iStack_4c = 0x727940;
                  uVar3 = (**(code **)(*local_b8 + 0x34))(local_b8,u_leftPhysical_00728008);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x14 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x72795e;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x72796b;
                  FUN_005ecadc(uVar3,iVar8,&local_bc);
                  iStack_4c = 0x72797b;
                  uVar3 = (**(code **)(*local_bc + 0x34))(local_bc,&PTR_DAT_00728028);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x18 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x727999;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x7279a6;
                  FUN_005ecadc(uVar3,iVar8,&local_c0);
                  iStack_4c = 0x7279b6;
                  uVar3 = (**(code **)(*local_c0 + 0x34))(local_c0,&PTR_DAT_00728040);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x1c + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x7279d4;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x7279e1;
                  FUN_005ecadc(uVar3,iVar8,&local_c4);
                  iStack_4c = 0x7279f1;
                  uVar3 = (**(code **)(*local_c4 + 0x34))(local_c4,u_attack_00728064);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x20 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x727a0f;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x727a1c;
                  FUN_005ecadc(uVar3,iVar8,&local_c8);
                  iStack_4c = 0x727a2c;
                  uVar3 = (**(code **)(*local_c8 + 0x34))(local_c8,u_attackCanAdd_00728078);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x24 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x727a4a;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x727a57;
                  FUN_005ecadc(uVar3,iVar8,&local_cc);
                  iStack_4c = 0x727a67;
                  uVar3 = (**(code **)(*local_cc + 0x34))(local_cc,u_defend_00728098);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x28 + iVar4 * 0x34) = uVar3;
                  iStack_4c = 0x727a85;
                  uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
                  iStack_4c = 0x727a92;
                  FUN_005ecadc(uVar3,iVar8,&local_d0);
                  iStack_4c = 0x727aa2;
                  uVar3 = (**(code **)(*local_d0 + 0x34))(local_d0,u_defendCanAdd_007280ac);
                  *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x2c + iVar4 * 0x34) = uVar3;
                }
                iVar8 = iVar8 + 1;
                local_20 = local_20 + -1;
              } while (local_20 != (undefined1 *)0x0);
            }
          }
        }
        else if (0 < extraout_EDX) goto LAB_0072765b;
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    puVar2 = puStack_40;
    *in_FS_OFFSET = iStack_48;
    puStack_44 = &LAB_00727e22;
    iStack_48 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_48;
    iStack_4c = 0x727afc;
    puStack_40 = local_8 + 4;
    FUN_00406b60(param_1 + 0x5a0,PTR_DAT_006ebb10,puVar2);
    iStack_4c = 0x727b09;
    iVar6 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
    iStack_4c = *(undefined4 *)(iVar6 + 8);
    local_50 = 0x727b25;
    FUN_00406a34(param_1 + 0x5a0,PTR_DAT_006ebb10,1);
    iStack_4c = 0x727b35;
    iVar6 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
    iVar6 = *(int *)(iVar6 + 8);
    if (-1 < iVar6 + -1) {
      iVar7 = 0;
      do {
        iStack_4c = 0x727b54;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727b61;
        FUN_005ecadc(uVar3,iVar7,&local_d4);
        iStack_4c = 0x727b71;
        uVar3 = (**(code **)(*local_d4 + 0x34))(local_d4,u_heroId_00727f9c);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727b8d;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727b9a;
        FUN_005ecadc(uVar3,iVar7,&local_d8);
        iStack_4c = 0x727baa;
        uVar3 = (**(code **)(*local_d8 + 0x34))(local_d8,u_heroIndex_00727f84);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 4 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727bc4;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727bd1;
        FUN_005ecadc(uVar3,iVar7,&local_dc);
        iStack_4c = 0x727be1;
        uVar3 = (**(code **)(*local_dc + 0x34))(local_dc,u_heroLevel_00727fcc);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 8 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727bfb;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727c08;
        FUN_005ecadc(uVar3,iVar7,&local_e0);
        iStack_4c = 0x727c18;
        uVar3 = (**(code **)(*local_e0 + 0x34))(local_e0,u_heroExp_00727fe4);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x30 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727c3c;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x5a0) + iVar7 * 0x34),&local_ec);
        iStack_4c = 0x727c4c;
        FUN_004055a4(&local_ec,s__name_00727ffc);
        iStack_4c = 0x727c5d;
        FUN_00405b74(&local_e8,local_ec);
        iStack_4c = 0x727c75;
        (**(code **)(**(int **)PTR_DAT_0078668c + 0x4c))
                  (*(int **)PTR_DAT_0078668c,local_e8,&local_e4);
        iStack_4c = 0x727c8d;
        FUN_00405564(*(int *)(param_1 + 0x5a0) + 0x10 + iVar7 * 0x34,local_e4);
        iStack_4c = 0x727c9a;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727ca7;
        FUN_005ecadc(uVar3,iVar7,&local_f0);
        iStack_4c = 0x727cb7;
        uVar3 = (**(code **)(*local_f0 + 0x34))(local_f0,u_leftPhysical_00728008);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x14 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727cd1;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727cde;
        FUN_005ecadc(uVar3,iVar7,&local_f4);
        iStack_4c = 0x727cee;
        uVar3 = (**(code **)(*local_f4 + 0x34))(local_f4,&PTR_DAT_00728028);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x18 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727d08;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727d15;
        FUN_005ecadc(uVar3,iVar7,&local_f8);
        iStack_4c = 0x727d25;
        uVar3 = (**(code **)(*local_f8 + 0x34))(local_f8,&PTR_DAT_00728040);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x1c + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727d3f;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727d4c;
        FUN_005ecadc(uVar3,iVar7,&local_fc);
        iStack_4c = 0x727d5c;
        uVar3 = (**(code **)(*local_fc + 0x34))(local_fc,u_attack_00728064);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x20 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727d76;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727d83;
        FUN_005ecadc(uVar3,iVar7,&local_100);
        iStack_4c = 0x727d93;
        uVar3 = (**(code **)(*local_100 + 0x34))(local_100,u_attackCanAdd_00728078);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x24 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727dad;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727dba;
        FUN_005ecadc(uVar3,iVar7,&local_104);
        iStack_4c = 0x727dca;
        uVar3 = (**(code **)(*local_104 + 0x34))(local_104,u_defend_00728098);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x28 + iVar7 * 0x34) = uVar3;
        iStack_4c = 0x727de4;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,u_hero_00727f74);
        iStack_4c = 0x727df1;
        FUN_005ecadc(uVar3,iVar7,&local_108);
        iStack_4c = 0x727e01;
        uVar3 = (**(code **)(*local_108 + 0x34))(local_108,u_defendCanAdd_007280ac);
        *(undefined4 *)(*(int *)(param_1 + 0x5a0) + 0x2c + iVar7 * 0x34) = uVar3;
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    *in_FS_OFFSET = iStack_48;
  }
  *in_FS_OFFSET = (int)puStack_3c;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00727efb;
  puStack_2c = (undefined1 *)0x727e63;
  FUN_00405f54(&local_108,PTR_DAT_005e53f8,7);
  puStack_2c = (undefined1 *)0x727e6e;
  FUN_004052dc(&local_ec);
  puStack_2c = (undefined1 *)0x727e7e;
  FUN_00405a00(&local_e8,2);
  puStack_2c = (undefined1 *)0x727e94;
  FUN_00405f54(&local_e0,PTR_DAT_005e53f8,0xb);
  puStack_2c = (undefined1 *)0x727e9f;
  FUN_004052dc(&local_b4);
  puStack_2c = (undefined1 *)0x727eaf;
  FUN_00405a00(&local_b0,2);
  puStack_2c = (undefined1 *)0x727ec5;
  FUN_00405f54(&local_a8,PTR_DAT_005e53f8,0xb);
  puStack_2c = (undefined1 *)0x727ed2;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x727ee0;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x727ee8;
  FUN_00407300(auStack_e + -10);
  puStack_2c = (undefined1 *)0x727ef0;
  FUN_004052dc(auStack_e + -6);
  return;
}

