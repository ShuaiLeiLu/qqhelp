// rea decompile_all
// name: FUN_00537b50
// address: 0x537b50
// body: available
// range: 0x537b50-0x5397c2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x537b75 (push 0x5397c3 followed by fs-segment stack chaining); handler 0x5397c3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00537b50(int param_1)

{
  char cVar1;
  HWND pHVar2;
  BOOL BVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  HDC pHVar9;
  int iVar10;
  HDC hdc;
  HICON pHVar11;
  HMENU pHVar12;
  uint uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined2 extraout_var;
  undefined4 *puVar16;
  ushort uVar17;
  undefined4 *puVar18;
  int *in_FS_OFFSET;
  byte bVar19;
  undefined1 *puVar20;
  int x;
  int y;
  undefined1 *puVar21;
  undefined1 *puVar22;
  UINT UVar23;
  undefined1 *puVar24;
  int *piVar25;
  HBRUSH pHVar26;
  tagRECT *ptVar27;
  undefined4 uVar28;
  DWORD rop;
  UINT UVar29;
  int iStack_1b0;
  undefined1 *puStack_1ac;
  int *piStack_1a8;
  undefined1 local_198 [16];
  undefined1 local_188 [16];
  undefined1 local_178 [16];
  undefined1 local_168 [16];
  undefined1 local_158 [16];
  undefined1 local_148 [36];
  undefined4 local_124;
  undefined4 local_120;
  undefined1 local_11c [16];
  undefined1 local_10c [8];
  undefined4 local_104;
  undefined4 local_100;
  char local_dc;
  undefined1 local_db;
  undefined4 local_d8;
  int local_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  undefined1 local_b5;
  int local_b4;
  undefined4 local_b0 [6];
  undefined4 local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  undefined4 local_84;
  undefined4 local_80;
  int local_7c;
  int local_78;
  undefined4 local_74 [8];
  undefined1 local_54;
  char local_4e;
  char local_4d;
  int local_4c;
  int local_48;
  UINT local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  uint local_20;
  undefined4 local_1c;
  int local_18;
  tagRECT local_14;
  
  bVar19 = 0;
  piStack_1a8 = local_74 + 0x1c;
  local_b0[0] = 0;
  puStack_1ac = &LAB_005397c3;
  iStack_1b0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_1b0;
  local_b5 = 1;
  piVar25 = local_74 + 0x1c;
  local_18 = param_1;
  if (((((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x40) == 0) &&
       (piVar25 = local_74 + 0x1c, (*(uint *)(param_1 + 0x244) & 0x80) != 0x80)) &&
      (piVar25 = local_74 + 0x1c, (*(uint *)(param_1 + 0x244) & 0x200) != 0x200)) &&
     (piVar25 = local_74 + 0x1c, -1 < *(int *)(*(int *)(param_1 + 0xc0) + 0x34))) {
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar3 = IsIconic(pHVar2);
    if ((BVar3 == 0) || (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == *(int *)(local_18 + 0x264))) {
      local_4e = '\0';
    }
    else {
      local_4e = '\x01';
    }
    uVar4 = FUN_00460b1c(*(undefined4 *)(local_18 + 0x264));
    local_94 = FUN_00530854(uVar4,*(undefined4 *)(local_18 + 0x280),0);
    local_90 = FUN_00532494(local_18,1);
    local_90 = local_90 + local_94 * 2;
    FUN_0053d1fc(local_18,&local_3c);
    uVar4 = FUN_00460b1c(*(undefined4 *)(local_18 + 0x264));
    iVar5 = FUN_00530854(uVar4,*(undefined4 *)(local_18 + 0x280),0);
    iVar6 = FUN_00532494(local_18,1);
    local_88 = iVar5 + iVar6 + local_38;
    if (local_4e == '\0') {
      iVar5 = *(int *)(*(int *)(local_18 + 0x264) + 0x4c);
    }
    else {
      iVar5 = (local_88 - local_38) + 2;
    }
    if (*(int *)(local_18 + 0x280) != 0) {
      iVar6 = FUN_00530968(*(int *)(local_18 + 0x280));
      iVar7 = FUN_0053092c(*(undefined4 *)(local_18 + 0x280));
      iVar5 = iVar5 + iVar6 + iVar7 + local_38 + local_30;
    }
    local_b4 = FUN_0053afd0(local_18);
    local_4c = FUN_0056d940(*(undefined4 *)(local_18 + 0xc0));
    local_98 = FUN_0043da8c(*(undefined1 *)(local_18 + 0x25c),
                            *(int *)(*(int *)(local_4c + 0x7894) + 8 +
                                    *(int *)(*(int *)(local_18 + 0xc0) + 0x34) * 300) + -1);
    if ((*(int *)(local_18 + 0x280) == 0) || (*(int *)(*(int *)(local_4c + 0x7888) + 0x44) != 1)) {
      local_4d = '\0';
    }
    else {
      local_4d = '\x01';
    }
    iVar6 = *(int *)(local_18 + 0xc0);
    if (*(int *)(iVar6 + 0x4c) == 0) {
      if (*(int *)(local_18 + 0x280) == 0) {
        uVar4 = FUN_00515d88(local_b4,iVar5);
        *(undefined4 *)(iVar6 + 0x4c) = uVar4;
      }
      else {
        uVar4 = FUN_00515d88(local_b4,iVar5);
        *(undefined4 *)(iVar6 + 0x4c) = uVar4;
      }
      FUN_0043b8dc(*(undefined4 *)(iVar6 + 0x4c));
      FUN_00436ed0();
      FUN_0056d4ac(*(undefined4 *)(local_18 + 0xc0),0);
      uVar28 = 0;
      puVar20 = local_11c;
      uVar4 = FUN_00408bc8(0,CONCAT22(extraout_var,0x24));
      FUN_0055a8c8(0xa100,uVar4,1,puVar20,uVar28);
      if ((*(byte *)(*(int *)(local_18 + 0x264) + 0x1c) & 1) == 0) {
        FUN_0051cb88(*(int *)(local_18 + 0x264),local_11c);
      }
    }
    if ((((*(char *)(*(int *)(local_18 + 0x264) + 0x22f) != '\x02') ||
         (iVar6 = FUN_00474718(*(int *)(local_18 + 0x264)), iVar6 == 0)) ||
        (iVar6 = FUN_00474718(*(undefined4 *)(local_18 + 0x264)), *(char *)(iVar6 + 0x22b) != '\x02'
        )) || ((iVar6 = FUN_00474718(*(undefined4 *)(local_18 + 0x264)),
               (*(byte *)(iVar6 + 0x2f4) & 4) == 0 ||
               (piVar25 = piStack_1a8, *(char *)(local_18 + 0x24a) == '\0')))) {
      local_1c = 0;
      uVar4 = FUN_00460b1c(*(undefined4 *)(local_18 + 0x264));
      local_2c = FUN_00530800(uVar4,*(undefined4 *)(local_18 + 0x280),1);
      FUN_00407b64(local_3c,local_38,local_b4 - local_34,&local_84,iVar5 - local_30);
      local_b5 = 1;
      if (*(char *)(*(int *)(local_18 + 0xc0) + 0x80) != '\0') {
        FUN_0053d8bc(local_18);
        *(undefined1 *)(local_18 + 0x30) = 1;
        local_54 = 0;
        piVar25 = *(int **)(*(int *)(local_18 + 0xc0) + 0x4c);
        (**(code **)(*piVar25 + 0x40))(piVar25,local_b4);
        piVar25 = *(int **)(*(int *)(local_18 + 0xc0) + 0x4c);
        (**(code **)(*piVar25 + 0x34))(piVar25,iVar5);
        cVar1 = FUN_005606e4(local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x34));
        if (cVar1 != '\0') {
          if (*(int *)(*(int *)(local_18 + 0x264) + 0x30) == 0) {
            puVar16 = (undefined4 *)PTR_DAT_00786d20;
            puVar18 = local_74;
            for (iVar6 = 9; iVar6 != 0; iVar6 = iVar6 + -1) {
              *puVar18 = *puVar16;
              puVar16 = puVar16 + (uint)bVar19 * -2 + 1;
              puVar18 = puVar18 + (uint)bVar19 * -2 + 1;
            }
          }
          else {
            local_d8 = 0;
            FUN_00407b80(0,0,&local_124);
            local_104 = local_124;
            local_100 = local_120;
            local_db = 0;
            FUN_0050c97c(local_10c,*(undefined4 *)(*(int *)(local_18 + 0x264) + 0x30),0);
            if (local_dc == '\x03') {
              *(undefined1 *)(*(int *)(local_18 + 0xc0) + 0x28) = 1;
              local_b5 = 0;
              piVar25 = piStack_1a8;
              goto LAB_005397aa;
            }
            FUN_0050c930(local_10c,local_74);
          }
          iVar6 = *(int *)(local_18 + 0xc0);
          if ((*(ushort *)(iVar6 + 0x56) & 1) == 1) {
            if (*(int *)(local_18 + 0x280) == 0) {
              iVar7 = FUN_00532494(local_18,1);
              iVar8 = FUN_00532308(local_18,1);
              iVar7 = iVar7 + iVar8;
              iVar8 = FUN_00539f1c(local_18);
              iVar10 = FUN_0053a60c(local_18);
              iVar7 = iVar7 + iVar8 * iVar10 + 1;
              puVar20 = local_158;
              uVar4 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
              FUN_00407b64(0,0,uVar4,puVar20,iVar7);
              puVar20 = local_158;
              uVar4 = FUN_0053c738(local_18);
              FUN_0043b8dc(*(undefined4 *)(iVar6 + 0x4c));
              uVar28 = FUN_00436ed0();
              FUN_00510860(uVar28,puVar20,uVar4);
              uVar4 = *(undefined4 *)(local_18 + 0xc0);
              puVar20 = local_158;
              uVar28 = local_98;
              uVar14 = FUN_00532308(local_18,1);
              FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
              uVar15 = FUN_00436ed0();
              FUN_004c2530(uVar15,&local_84,uVar14,puVar20,uVar28,uVar4);
            }
            else {
              uVar28 = 0xff;
              iVar7 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
              iVar7 = iVar7 - local_30;
              puVar20 = local_158;
              iVar8 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
              FUN_00407b64(local_3c,local_38,iVar8 - local_34,puVar20,iVar7);
              puVar20 = local_158;
              uVar4 = FUN_0053c738(local_18);
              FUN_005239c8(*(undefined4 *)(iVar6 + 0x4c),puVar20,uVar4,uVar28);
              if ((local_4d == '\0') && (-1 < *(int *)(*(int *)(local_18 + 0xc0) + 0x30))) {
                uVar4 = *(undefined4 *)(local_18 + 0xc0);
                puVar20 = local_158;
                uVar28 = local_98;
                uVar14 = FUN_00532308(local_18,1);
                FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
                uVar15 = FUN_00436ed0();
                FUN_004c2530(uVar15,&local_84,uVar14,puVar20,uVar28,uVar4);
              }
            }
          }
          else {
            cVar1 = FUN_005314f0(local_18);
            if ((cVar1 == '\0') &&
               ((*(int *)(*(int *)(local_18 + 0x264) + 0x30) == 0 || (local_4d != '\0')))) {
              FUN_00407b80(*(undefined4 *)(*(int *)(local_18 + 0x264) + 0x40),
                           *(undefined4 *)(*(int *)(local_18 + 0x264) + 0x44),&local_124,&local_84,
                           local_98);
              FUN_0050d55c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x34),
                           *(undefined4 *)(*(int *)(local_18 + 0xc0) + 8),local_74,0xff00ff,
                           0xffffffff,0xffffffff,local_4c,
                           *(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124);
              iVar6 = *(int *)(local_4c + 0x7894) + *(int *)(*(int *)(local_18 + 0xc0) + 0x34) * 300
              ;
              cVar1 = FUN_005606c0(local_4c,*(undefined4 *)(iVar6 + 0x8c));
              if (cVar1 != '\0') {
                uVar4 = 1;
                iVar7 = *(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x8c) * 0x38;
                FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),0,0,local_148);
                puVar20 = local_148;
                FUN_00407b80(local_84,local_80,&local_124,puVar20,iVar7,uVar4);
                FUN_00525ecc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124,local_98,
                             puVar20,iVar7,uVar4);
              }
              cVar1 = FUN_005606c0(local_4c,*(undefined4 *)(iVar6 + 0x90));
              if (cVar1 != '\0') {
                uVar4 = 1;
                iVar7 = *(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x90) * 0x38;
                FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),0,0,local_148);
                puVar20 = local_148;
                iVar8 = FUN_004b5f40(*(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x90) * 0x38);
                FUN_00407b80(local_7c - iVar8,local_80,&local_124,puVar20,iVar7,uVar4);
                FUN_00525ecc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124,local_98,
                             puVar20,iVar7,uVar4);
              }
              cVar1 = FUN_005606c0(local_4c,*(undefined4 *)(iVar6 + 0x94));
              if (cVar1 != '\0') {
                uVar4 = 1;
                iVar7 = *(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x94) * 0x38;
                FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),0,0,local_148);
                puVar20 = local_148;
                iVar8 = FUN_004b5f78(*(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x94) * 0x38);
                FUN_00407b80(0,local_78 - iVar8,&local_124,puVar20,iVar7,uVar4);
                FUN_00525ecc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124,local_98,
                             puVar20,iVar7,uVar4);
              }
              cVar1 = FUN_005606c0(local_4c,*(undefined4 *)(iVar6 + 0x98));
              if (cVar1 != '\0') {
                uVar4 = 1;
                iVar7 = *(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x98) * 0x38;
                FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),0,0,local_148);
                puVar20 = local_148;
                iVar8 = FUN_004b5f78(*(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x98) * 0x38);
                iVar6 = FUN_004b5f40(*(int *)(local_4c + 0x788c) + *(int *)(iVar6 + 0x98) * 0x38);
                FUN_00407b80(local_7c - iVar6,local_78 - iVar8,&local_124,puVar20,iVar7,uVar4);
                FUN_00525ecc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124,local_98,
                             puVar20,iVar7,uVar4);
              }
            }
            else {
              puVar16 = &local_84;
              uVar4 = local_98;
              FUN_00407b80(*(undefined4 *)(*(int *)(local_18 + 0x264) + 0x40),
                           *(undefined4 *)(*(int *)(local_18 + 0x264) + 0x44),&local_124,puVar16,
                           local_98);
              FUN_0050ef70(*(undefined4 *)(local_18 + 0xc0),local_74,0,0,0,
                           CONCAT31((int3)((uint)*(int *)(local_18 + 0x264) >> 8),
                                    *(int *)(*(int *)(local_18 + 0x264) + 0x30) != 0),
                           *(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124,puVar16,
                           uVar4);
            }
          }
          cVar1 = FUN_00530b60(local_18);
          if ((cVar1 != '\0') &&
             (cVar1 = FUN_0056b7b0(*(undefined4 *)(local_18 + 0xc0)), cVar1 != '\0')) {
            iVar6 = *(int *)(local_18 + 0xc0);
            *(undefined1 *)(iVar6 + 0x80) = 0;
            FUN_0043b8dc(*(undefined4 *)(iVar6 + 0x4c));
            uVar4 = FUN_00436ed0();
            FUN_00530bb0(uVar4,local_18);
          }
          puVar16 = local_74;
          uVar4 = FUN_00539e28(local_18);
          uVar28 = FUN_00539d90(local_18);
          FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),uVar28,uVar4,puVar16);
          if (local_4d == '\0') {
            FUN_00536d44();
          }
          cVar1 = FUN_005307a4(local_18);
          if ((((cVar1 != '\0') && (cVar1 = FUN_00539c8c(local_18), cVar1 != '\0')) &&
              (iVar6 = FUN_0053a60c(local_18), 0 < iVar6)) &&
             ((*(char *)(local_18 + 0x68) != '\0' && (*(char *)(local_4c + 0x58) != '\0')))) {
            local_8c = -1;
            if (*(int *)(local_18 + 0x58) != 0) {
              local_8c = FUN_00566eac(local_4c,*(undefined4 *)(local_18 + 0x58));
            }
            if (local_8c < 0) {
              local_8c = FUN_00566eac(local_4c,s_MENULINE_005397e0);
            }
            cVar1 = FUN_005606e4(local_4c,local_8c);
            if (cVar1 != '\0') {
              uVar28 = 1;
              uVar4 = local_98;
              iVar6 = FUN_00539f1c(local_18);
              iVar7 = FUN_0053a60c(local_18);
              iVar7 = iVar6 * iVar7 + local_88 + 1;
              puVar20 = local_158;
              iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
              FUN_00407b64(local_3c,local_88,iVar6 - local_34,puVar20,iVar7);
              puVar20 = local_158;
              FUN_00407b80(local_3c,local_88,&local_124,puVar20,uVar4,uVar28);
              FUN_0050e9fc(local_8c,*(undefined4 *)(local_18 + 0x58),local_74,0xffffffff,0xffffffff,
                           local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),&local_124,
                           puVar20,uVar4,uVar28);
            }
            (**(code **)(**(int **)(local_18 + 0x260) + 0x40))
                      (*(int **)(local_18 + 0x260),(local_b4 - local_3c) - local_34);
            iVar6 = FUN_00539f1c(local_18);
            iVar7 = FUN_0053a60c(local_18);
            (**(code **)(**(int **)(local_18 + 0x260) + 0x34))
                      (*(int **)(local_18 + 0x260),iVar6 * iVar7 + 1);
            iVar6 = FUN_00539f1c(local_18);
            iVar7 = FUN_0053a60c(local_18);
            iVar8 = FUN_00539e28(local_18);
            iVar6 = ((iVar8 - iVar6 * iVar7) - *(int *)(*(int *)(local_18 + 0x264) + 0x16c)) + -1;
            rop = 0xcc0020;
            local_40 = iVar6;
            iVar7 = FUN_00539d90(local_18);
            iVar7 = iVar7 - *(int *)(*(int *)(local_18 + 0x264) + 0x16c);
            FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
            pHVar9 = (HDC)FUN_00436ed0();
            iVar8 = (**(code **)(**(int **)(local_18 + 0x260) + 0x20))();
            iVar10 = (**(code **)(**(int **)(local_18 + 0x260) + 0x2c))();
            y = 0;
            x = 0;
            FUN_0043b8dc(*(undefined4 *)(local_18 + 0x260));
            hdc = (HDC)FUN_00436ed0();
            BitBlt(hdc,x,y,iVar10,iVar8,pHVar9,iVar7,iVar6,rop);
            cVar1 = FUN_0051d990();
            if ((cVar1 != '\0') && (*(int *)PTR_DAT_007872e8 == local_18)) {
              iVar6 = FUN_00474718(*(undefined4 *)(local_18 + 0x264));
              iVar6 = FUN_0043d03c(*(undefined4 *)(iVar6 + 0x240));
              if (iVar6 == 0) {
                if (*(int *)PTR_DAT_00787294 == 0) {
                  UVar29 = 3;
                  pHVar26 = (HBRUSH)0x0;
                  UVar23 = 0;
                  iVar6 = FUN_0053a60c(local_18);
                  iVar6 = iVar6 + -2;
                  iVar7 = FUN_0053a60c(local_18);
                  iVar7 = iVar7 + -2;
                  pHVar11 = LoadIconA((HINSTANCE)0x0,&DAT_00007f00);
                  iVar8 = local_88 + 1;
                  iVar10 = local_2c + 1 + local_3c;
                  FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
                  pHVar9 = (HDC)FUN_00436ed0();
                  DrawIconEx(pHVar9,iVar10,iVar8,pHVar11,iVar7,iVar6,UVar23,pHVar26,UVar29);
                }
                else {
                  UVar29 = 3;
                  pHVar26 = (HBRUSH)0x0;
                  UVar23 = 0;
                  iVar6 = FUN_0053a60c(local_18);
                  iVar6 = iVar6 + -2;
                  iVar7 = FUN_0053a60c(local_18);
                  iVar7 = iVar7 + -2;
                  pHVar11 = (HICON)FUN_0043d03c(*(undefined4 *)PTR_DAT_00787294);
                  iVar8 = local_88 + 1;
                  iVar10 = local_2c + 1 + local_3c;
                  FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
                  pHVar9 = (HDC)FUN_00436ed0();
                  DrawIconEx(pHVar9,iVar10,iVar8,pHVar11,iVar7,iVar6,UVar23,pHVar26,UVar29);
                }
              }
              else {
                UVar29 = 3;
                pHVar26 = (HBRUSH)0x0;
                UVar23 = 0;
                iVar6 = FUN_0053a60c(local_18);
                iVar6 = iVar6 + -2;
                iVar7 = FUN_0053a60c(local_18);
                iVar7 = iVar7 + -2;
                iVar8 = FUN_00474718(*(undefined4 *)(local_18 + 0x264));
                pHVar11 = (HICON)FUN_0043d03c(*(undefined4 *)(iVar8 + 0x240));
                iVar8 = local_88 + 1;
                iVar10 = local_2c + 1 + local_3c;
                FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
                pHVar9 = (HDC)FUN_00436ed0();
                DrawIconEx(pHVar9,iVar10,iVar8,pHVar11,iVar7,iVar6,UVar23,pHVar26,UVar29);
              }
            }
            local_28 = local_2c + local_3c;
            local_40 = local_88;
            local_20 = 0xffffffff;
            local_24 = 0;
            local_44 = 0;
            FUN_0053b3f8(local_18);
            while (iVar6 = FUN_0046c608(*(undefined4 *)
                                         (*(int *)(*(int *)(local_18 + 0x264) + 0x248) + 0x34)),
                  local_24 < iVar6) {
              if (((local_2c + local_3c == local_28) && (*(int *)PTR_DAT_007872e8 == local_18)) &&
                 (cVar1 = FUN_0051d990(), cVar1 != '\0')) {
                ptVar27 = &local_14;
                UVar23 = 0;
                pHVar12 = (HMENU)(**(code **)(**(int **)(*(int *)(local_18 + 0x264) + 0x248) + 0x34)
                                 )();
                pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_18 + 0x264));
                GetMenuItemRect(pHVar2,pHVar12,UVar23,ptVar27);
                iVar6 = FUN_0055aa54(&local_14,0);
                local_28 = local_28 + iVar6;
                local_44 = local_44 + 1;
              }
              else {
                local_c0 = FUN_0046c618(*(undefined4 *)
                                         (*(int *)(*(int *)(local_18 + 0x264) + 0x248) + 0x34),
                                        local_24);
                if ((*(byte *)(local_c0 + 0x3f) == local_20) ||
                   (cVar1 = FUN_00536a68(*(undefined1 *)(local_c0 + 0x3f)), cVar1 != '\0')) {
                  local_24 = local_24 + 1;
                }
                else if (*(char *)(local_c0 + 0x3e) == '\0') {
                  local_24 = local_24 + 1;
                }
                else {
                  if ((*(short *)(local_c0 + 0xa2) == 0) || (*(short *)(local_c0 + 0x9a) == 0)) {
                    iVar6 = thunk_FUN_0046cbc8(local_c0);
                    if (*(char *)(iVar6 + 0x40) == '\0') {
                      *(undefined1 *)(local_18 + 0xd1) = 0;
                      FUN_0053b3f8(local_18);
                    }
                    else {
                      FUN_00520dbc(*(undefined4 *)(local_4c + 0x44),
                                   *(undefined4 *)(*(int *)(local_18 + 0x264) + 0x248),1);
                    }
                  }
                  ptVar27 = &local_14;
                  UVar23 = local_44;
                  pHVar12 = (HMENU)(**(code **)(**(int **)(*(int *)(local_18 + 0x264) + 0x248) +
                                               0x34))();
                  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_18 + 0x264));
                  GetMenuItemRect(pHVar2,pHVar12,UVar23,ptVar27);
                  local_bc = FUN_0055aa54(&local_14,0);
                  iVar6 = FUN_0053092c(*(undefined4 *)(local_18 + 0x280));
                  iVar6 = (iVar6 - *(int *)(*(int *)(local_18 + 0x264) + 0x44)) + local_38 +
                          (uint)*(byte *)(local_18 + 0x220) * 4;
                  iVar7 = FUN_00530968(*(undefined4 *)(local_18 + 0x280));
                  FUN_00407c24(&local_14,
                               (iVar7 - *(int *)(*(int *)(local_18 + 0x264) + 0x40)) + local_3c,
                               iVar6);
                  if (*(short *)(local_c0 + 0x9a) != 0) {
                    ptVar27 = &local_14;
                    uVar4 = CONCAT22((short)((uint)ptVar27 >> 0x10),DAT_005397ec);
                    uVar28 = FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
                    (**(code **)(local_c0 + 0x98))
                              (*(undefined4 *)(local_c0 + 0x9c),local_c0,uVar28,uVar4,ptVar27);
                  }
                  local_28 = local_28 + local_bc;
                  local_24 = local_24 + 1;
                  local_44 = local_44 + 1;
                }
              }
            }
            FUN_00536a68(0x7fffffff);
          }
          if ((local_4d == '\0') && (*(int *)(local_18 + 0x280) != 0)) {
            FUN_0053706c();
          }
          if ((*(char *)(*(int *)(local_18 + 0x264) + 0x22f) == '\x02') &&
             (*(int *)(local_18 + 600) != 0)) {
            iVar6 = FUN_0051ce6c(*(undefined4 *)(local_18 + 0x264),3,0);
            iVar7 = FUN_00532308(local_18,1);
            local_d4 = iVar6 + iVar7 + local_3c;
            iVar6 = *(int *)(local_18 + 0x264);
            iVar7 = FUN_0051ce6c(iVar6,1,0);
            iVar8 = FUN_00539f1c(local_18);
            iVar10 = FUN_0053a60c(local_18);
            iVar8 = iVar8 * iVar10;
            uVar13 = FUN_00539c8c(local_18);
            local_d0 = iVar7 + iVar8 * (uVar13 & 0x7f) + local_88 + *(int *)(iVar6 + 0x16c);
            iVar6 = FUN_0053a60c(local_18);
            if (iVar6 != 0) {
              local_d0 = local_d0 + 1;
            }
            iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
            iVar7 = FUN_00532308(local_18,1);
            iVar8 = FUN_0051ce6c(*(undefined4 *)(local_18 + 0x264),4,0);
            local_cc = ((iVar6 - iVar7) - iVar8) - local_34;
            iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
            iVar7 = FUN_00532308(local_18,1);
            iVar8 = FUN_0051ce6c(*(undefined4 *)(local_18 + 0x264),2,0);
            local_c8 = ((iVar6 - iVar7) - iVar8) - local_30;
            FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),0,0);
            local_8c = FUN_00566eac(local_4c,s_MDIAREA_005397f8);
            piStack_1a8 = (int *)local_158;
            puStack_1ac = (undefined1 *)0x538c42;
            FUN_00407b64(local_d4,local_d0,local_cc);
            piStack_1a8 = &local_d4;
            puStack_1ac = (undefined1 *)0x538c60;
            FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
            puStack_1ac = (undefined1 *)0x538c65;
            puStack_1ac = (undefined1 *)FUN_00436ed0();
            iStack_1b0 = local_4c;
            FUN_0050e894(local_8c,s_MDIAREA_005397f8,local_74);
          }
          iVar6 = *(int *)(local_18 + 0x280);
          if (iVar6 != 0) {
            if (*(char *)(local_18 + 0x25c) == '\0') {
              uVar4 = *(undefined4 *)(local_4c + 0x7a8c);
              *(undefined4 *)(iVar6 + 0x2c) = uVar4;
            }
            else {
              uVar4 = *(undefined4 *)(local_4c + 0x7a88);
              *(undefined4 *)(iVar6 + 0x2c) = uVar4;
            }
            if (*(int *)(*(int *)(local_18 + 0x280) + 0x2c) != 0) {
              local_8c = FUN_0054bbc8(*(int *)(local_18 + 0x280),
                                      CONCAT31((int3)((uint)uVar4 >> 8),1));
              if (local_4d == '\0') {
                if (*(int *)(local_4c + 0x78a0) < 0) {
                  iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                  local_2c = (int)(iVar6 - 1U) >> 1;
                  if (local_2c < 0) {
                    local_2c = local_2c + (uint)((iVar6 - 1U & 1) != 0);
                  }
                  uVar4 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x20))();
                  puVar20 = local_158;
                  uVar28 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                  FUN_00407b64(0,0,uVar28,puVar20,uVar4);
                  puVar20 = local_158;
                  FUN_00407b64(local_2c,local_2c,local_2c,local_168,local_2c);
                  puVar24 = local_168;
                  piVar25 = &local_3c;
                  FUN_00407b64(1,1,1,local_178,1);
                  puVar22 = local_178;
                  uVar28 = 0;
                  uVar4 = 0;
                  FUN_00407b64(0,0,local_b4,local_188,iVar5);
                  FUN_0050f8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                               *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),local_188,uVar4,
                               uVar28,puVar22,piVar25,puVar24,puVar20);
                }
                else {
                  uVar4 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x20))();
                  puVar20 = local_158;
                  uVar28 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                  FUN_00407b64(0,0,uVar28,puVar20,uVar4);
                  puVar20 = local_158;
                  iVar6 = *(int *)(local_4c + 0x78a0);
                  FUN_00407b64((int)*(short *)(*(int *)(local_4c + 0x788c) + 0x2c + iVar6 * 0x38),
                               (int)*(short *)(*(int *)(local_4c + 0x788c) + 0x2e + iVar6 * 0x38),
                               (int)*(short *)(*(int *)(local_4c + 0x788c) + 0x30 + iVar6 * 0x38),
                               local_168,
                               (int)*(short *)(*(int *)(local_4c + 0x788c) + 0x32 + iVar6 * 0x38));
                  puVar24 = local_168;
                  piVar25 = &local_3c;
                  FUN_00407b64((int)*(short *)(*(int *)(local_4c + 0x788c) + 0x22 +
                                              *(int *)(local_4c + 0x78a0) * 0x38),
                               (int)*(short *)(*(int *)(local_4c + 0x788c) + 0x22 +
                                              *(int *)(local_4c + 0x78a0) * 0x38),
                               (int)*(short *)(*(int *)(local_4c + 0x788c) + 0x22 +
                                              *(int *)(local_4c + 0x78a0) * 0x38),local_178,
                               (int)*(short *)(*(int *)(local_4c + 0x788c) + 0x22 +
                                              *(int *)(local_4c + 0x78a0) * 0x38));
                  puVar22 = local_178;
                  uVar4 = CONCAT31((int3)((uint)(*(int *)(local_4c + 0x78a0) * 7) >> 8),
                                   *(short *)(*(int *)(local_4c + 0x788c) + 0x22 +
                                             *(int *)(local_4c + 0x78a0) * 0x38) != 0);
                  uVar28 = 0;
                  FUN_00407b64(0,0,local_b4,local_188,iVar5);
                  FUN_0050f8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                               *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),local_188,uVar28,
                               uVar4,puVar22,piVar25,puVar24,puVar20);
                }
                cVar1 = FUN_005606c0(local_4c,local_48);
                if (cVar1 != '\0') {
                  local_48 = *(int *)(*(int *)(local_4c + 0x7894) + 0x88 + local_48 * 300);
                }
                cVar1 = FUN_005606c0(local_4c,local_48);
                if (cVar1 == '\0') {
                  if (-1 < *(int *)(*(int *)(local_18 + 0xc0) + 0x30)) {
                    iVar5 = FUN_00406858(*(undefined4 *)(local_4c + 0x788c));
                    if (*(int *)(*(int *)(local_18 + 0xc0) + 0x30) < iVar5) {
                      local_28 = FUN_00568140(local_4c,*(undefined4 *)
                                                        (*(int *)(local_18 + 0xc0) + 0x30));
                      uVar4 = FUN_00568190(local_4c,*(undefined4 *)
                                                     (*(int *)(local_18 + 0xc0) + 0x30));
                      iVar5 = FUN_0043da8c(uVar4,8);
                      iVar5 = iVar5 + local_38;
                      ptVar27 = &local_14;
                      uVar4 = FUN_005680d4(local_4c,*(undefined4 *)
                                                     (*(int *)(local_18 + 0xc0) + 0x30));
                      iVar6 = FUN_0043da8c(uVar4,8);
                      FUN_00407b64(local_3c,local_38,iVar6 + local_3c,ptVar27,iVar5);
                      FUN_00522d78(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                                   *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),&local_14,0xd,
                                   local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30),
                                   &local_3c);
                      iVar5 = FUN_00568190(local_4c,*(undefined4 *)
                                                     (*(int *)(local_18 + 0xc0) + 0x30));
                      iVar5 = iVar5 + local_38;
                      ptVar27 = &local_14;
                      iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
                      iVar6 = iVar6 - local_34;
                      iVar7 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
                      FUN_00407b64((iVar7 - local_34) - local_28,local_38,iVar6,ptVar27,iVar5);
                      iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                      uVar4 = FUN_0043db50(0,(iVar5 - local_34) - local_28);
                      FUN_00407b80(uVar4,local_38,&local_124);
                      FUN_00522d78(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                                   *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),&local_14,0xe,
                                   local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30),
                                   &local_124);
                    }
                  }
                }
                else {
                  local_28 = FUN_00568140(local_4c,local_48);
                  iVar5 = FUN_00568190(local_4c,local_48);
                  iVar5 = iVar5 + local_38;
                  ptVar27 = &local_14;
                  iVar6 = FUN_005680d4(local_4c,local_48);
                  FUN_00407b64(local_3c,local_38,iVar6 + local_3c,ptVar27,iVar5);
                  FUN_00522d78(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                               *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),&local_14,0xd,
                               local_4c,local_48,&local_3c);
                  iVar5 = FUN_00568190(local_4c,local_48);
                  iVar5 = iVar5 + local_38;
                  ptVar27 = &local_14;
                  iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
                  iVar6 = iVar6 - local_34;
                  iVar7 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
                  FUN_00407b64((iVar7 - local_34) - local_28,local_38,iVar6,ptVar27,iVar5);
                  iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                  FUN_00407b80((iVar5 - local_34) - local_28,local_38,&local_124);
                  FUN_00522d78(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                               *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),&local_14,0xe,
                               local_4c,local_48,&local_124);
                }
                iVar5 = *(int *)(*(int *)(local_18 + 0xc0) + 0x30);
                if ((-1 < iVar5) &&
                   (iVar6 = FUN_00406858(*(undefined4 *)(local_4c + 0x788c)), iVar5 < iVar6)) {
                  local_40 = FUN_00568084(local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30)
                                         );
                  local_28 = FUN_00568140(local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30)
                                         );
                  iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
                  iVar5 = iVar5 - local_30;
                  ptVar27 = &local_14;
                  iVar6 = FUN_005680d4(local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30));
                  iVar6 = iVar6 + local_3c;
                  iVar7 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
                  FUN_00407b64(local_3c,(iVar7 - local_30) - local_40,iVar6,ptVar27,iVar5);
                  iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x20))();
                  uVar4 = FUN_0043db50(0,(iVar5 - local_30) - local_40);
                  FUN_00407b80(local_3c,uVar4,&local_124);
                  FUN_00522d78(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                               *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),&local_14,0x10,
                               local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30),&local_124
                              );
                  iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
                  iVar5 = iVar5 - local_30;
                  ptVar27 = &local_14;
                  iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
                  iVar6 = iVar6 - local_34;
                  iVar7 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
                  iVar7 = (iVar7 - local_30) - local_40;
                  iVar8 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x2c))();
                  FUN_00407b64((iVar8 - local_34) - local_28,iVar7,iVar6,ptVar27,iVar5);
                  iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x20))();
                  uVar4 = FUN_0043db50(0,(iVar5 - local_30) - local_40);
                  iVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                  uVar28 = FUN_0043db50(0,(iVar5 - local_34) - local_28);
                  FUN_00407b80(uVar28,uVar4,&local_124);
                  FUN_00522d78(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                               *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),&local_14,0x11,
                               local_4c,*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x30),&local_124
                              );
                }
              }
              else {
                local_20 = *(uint *)(local_4c + 0x78a0);
                uVar17 = *(ushort *)(*(int *)(local_4c + 0x788c) + 0x22 + local_20 * 0x38) & 1;
                uVar4 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x20))();
                puVar20 = local_158;
                uVar28 = (**(code **)(**(int **)(*(int *)(local_18 + 0x280) + 0x2c) + 0x2c))();
                FUN_00407b64(0,0,uVar28,puVar20,uVar4);
                puVar20 = local_158;
                iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
                iVar7 = FUN_00532494(local_18,1);
                iVar8 = iVar6 - iVar7 >> 1;
                if (iVar8 < 0) {
                  iVar8 = iVar8 + (uint)((iVar6 - iVar7 & 1U) != 0);
                }
                uVar4 = FUN_0043da8c((int)*(short *)(*(int *)(local_4c + 0x788c) + 0x32 +
                                                    local_20 * 0x38),iVar8,
                                     *(int *)(local_4c + 0x788c),puVar20);
                puVar24 = local_168;
                iVar6 = (**(code **)(**(int **)(*(int *)(local_18 + 0xc0) + 0x4c) + 0x20))();
                iVar7 = FUN_00532494(local_18,1);
                iVar8 = iVar6 - iVar7 >> 1;
                if (iVar8 < 0) {
                  iVar8 = iVar8 + (uint)((iVar6 - iVar7 & 1U) != 0);
                }
                iVar6 = FUN_00532494(local_18,CONCAT31((int3)((uint)iVar8 >> 8),1));
                uVar28 = FUN_0043da8c((int)*(short *)(*(int *)(local_4c + 0x788c) + 0x2e +
                                                     local_20 * 0x38),iVar8 + iVar6,
                                      *(int *)(local_4c + 0x788c),puVar24,uVar4);
                FUN_00407b64((int)*(short *)(*(int *)(local_4c + 0x788c) + 0x2c + local_20 * 0x38),
                             uVar28,(int)*(short *)(*(int *)(local_4c + 0x788c) + 0x30 +
                                                   local_20 * 0x38),puVar24,uVar4);
                puVar24 = local_168;
                iVar6 = FUN_00532308(local_18,1);
                iVar6 = iVar6 + local_30 + 2;
                puVar22 = local_178;
                iVar7 = FUN_00532308(local_18,1);
                iVar7 = iVar7 + local_34;
                iVar8 = FUN_00532308(local_18,1);
                FUN_00407b64(iVar8 + local_3c,local_38 + local_8c,iVar7,puVar22,iVar6);
                puVar22 = local_178;
                FUN_00407b64(uVar17,uVar17,uVar17,local_188,uVar17);
                puVar21 = local_188;
                uVar28 = 0;
                uVar4 = 0;
                FUN_00407b64(0,0,local_b4,local_198,iVar5);
                FUN_0050f8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),
                             *(undefined4 *)(*(int *)(local_18 + 0x280) + 0x2c),local_198,uVar4,
                             uVar28,puVar21,puVar22,puVar24,puVar20);
                FUN_00536d44();
                FUN_0053706c();
              }
            }
          }
          if (*(int *)(local_18 + 0x280) == 0) {
            FUN_0053706c();
          }
          iVar5 = FUN_00532494(local_18,1);
          if ((iVar5 != 0) && (*(char *)(local_18 + 0x68) != '\0')) {
            FUN_0053bbdc(local_18,1);
            FUN_00535208(local_18);
          }
        }
        *(undefined1 *)(local_18 + 0x24a) = 0;
        uVar4 = FUN_00539e28(local_18);
        uVar28 = FUN_00539d90(local_18);
        FUN_00407b80(uVar28,uVar4,&local_124);
        FUN_0056df7c(*(undefined4 *)(local_18 + 0xc0),*(undefined4 *)(local_18 + 0x264),&local_124);
        *(undefined1 *)(*(int *)(local_18 + 0xc0) + 0x80) = 0;
        if ((*(short *)(*(int *)(local_18 + 0x264) + 0x2ba) != 0) &&
           (cVar1 = FUN_0056b7b0(*(undefined4 *)(local_18 + 0xc0)), cVar1 != '\0')) {
          FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          uVar4 = FUN_00436ed0();
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c));
          uVar28 = FUN_00436ed0();
          uVar14 = FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          FUN_00436f50(uVar14,uVar28);
          FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          pHVar9 = (HDC)FUN_00436ed0();
          local_c4 = SaveDC(pHVar9);
          uVar28 = FUN_00539e28(local_18);
          uVar14 = FUN_00539d90(local_18);
          FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          uVar15 = FUN_00436ed0();
          FUN_00458aec(uVar15,uVar14,uVar28);
          FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          FUN_004369bc();
          iVar5 = *(int *)(local_18 + 0x264);
          (**(code **)(iVar5 + 0x2b8))(*(undefined4 *)(iVar5 + 700),iVar5);
          FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          FUN_00436da4();
          iVar5 = local_c4;
          FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          pHVar9 = (HDC)FUN_00436ed0();
          RestoreDC(pHVar9,iVar5);
          uVar28 = FUN_00474900(*(undefined4 *)(local_18 + 0x264));
          FUN_00436f50(uVar28,uVar4);
        }
        *(undefined1 *)(local_18 + 0x4a) = 1;
        *(undefined1 *)(*(int *)(local_18 + 0xc0) + 0x80) = 0;
      }
      *(undefined1 *)(*(int *)(local_18 + 0xc0) + 0x28) = 0;
      piVar25 = piStack_1a8;
    }
  }
LAB_005397aa:
  piStack_1a8 = piVar25;
  piVar25 = piStack_1a8;
  *in_FS_OFFSET = iStack_1b0;
  piStack_1a8 = (int *)&LAB_005397ca;
  puStack_1ac = (undefined1 *)0x5397c2;
  FUN_004052dc(local_b0,iStack_1b0,piVar25);
  return;
}

