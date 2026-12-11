// rea decompile_all
// name: FUN_006b26fc
// address: 0x6b26fc
// body: available
// range: 0x6b26fc-0x6b27d4 inclusive
// range: 0x6b27f1-0x6b29e0 inclusive
// range: 0x6b29eb-0x6b2a8c inclusive
// range: 0x6b2a97-0x6b2b1a inclusive
// range: 0x6b2b25-0x6b2b5c inclusive
// range: 0x6b2b67-0x6b2cd2 inclusive
// range: 0x6b2cdd-0x6b2e1c inclusive
// range: 0x6b2e27-0x6b2f66 inclusive
// range: 0x6b2f71-0x6b30b0 inclusive
// range: 0x6b30bb-0x6b31fa inclusive
// range: 0x6b3205-0x6b3344 inclusive
// range: 0x6b334f-0x6b3358 inclusive
// range: 0x6b3363-0x6b336c inclusive
// range: 0x6b3377-0x6b338a inclusive
// range: 0x6b3392-0x6b3444 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b271d (push 0x6b3445 followed by fs-segment stack chaining); handler 0x6b3445 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2733 (push 0x6b338b followed by fs-segment stack chaining); handler 0x6b338b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2741 (push 0x6b336d followed by fs-segment stack chaining); handler 0x6b336d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b274f (push 0x6b29e1 followed by fs-segment stack chaining); handler 0x6b29e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b29f6 (push 0x6b2a8d followed by fs-segment stack chaining); handler 0x6b2a8d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2aa2 (push 0x6b2b1b followed by fs-segment stack chaining); handler 0x6b2b1b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2b30 (push 0x6b2b5d followed by fs-segment stack chaining); handler 0x6b2b5d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2b90 (push 0x6b3359 followed by fs-segment stack chaining); handler 0x6b3359 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2b9e (push 0x6b2cd3 followed by fs-segment stack chaining); handler 0x6b2cd3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2ce8 (push 0x6b2e1d followed by fs-segment stack chaining); handler 0x6b2e1d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2e32 (push 0x6b2f67 followed by fs-segment stack chaining); handler 0x6b2f67 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b2f7c (push 0x6b30b1 followed by fs-segment stack chaining); handler 0x6b30b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b30c6 (push 0x6b31fb followed by fs-segment stack chaining);
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


void FUN_006b26fc(int param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  float10 fVar9;
  char cVar10;
  int iVar11;
  int iVar12;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar13;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  undefined4 unaff_EBX;
  int iVar14;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar15;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 local_68;
  undefined4 local_64;
  undefined1 *local_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined1 *local_50;
  undefined4 local_4c;
  undefined1 *local_48;
  undefined1 *local_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_e [10];
  
  local_20 = auStack_e + 10;
  local_2c = auStack_e + 10;
  local_38 = auStack_e + 10;
  local_44 = auStack_e + 10;
  iVar12 = 0xc;
  do {
    iVar12 = iVar12 + -1;
  } while (iVar12 != 0);
  local_24 = &LAB_006b3445;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006b338b;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_3c = &LAB_006b336d;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_48 = &LAB_006b29e1;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_4c;
  local_50 = (undefined1 *)0x6b2760;
  iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
  if (-1 < iVar12 + -1) {
    iVar14 = 0;
    do {
      if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
        local_50 = (undefined1 *)0x6b2789;
        cVar10 = FUN_006b3fb0(param_1);
        if ((cVar10 != '\0') && (1 < *(int *)(param_1 + 0xe4))) goto LAB_006b27a1;
      }
      else {
LAB_006b27a1:
        if (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) != 3) {
          switch(*(undefined4 *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28)) {
          default:
            goto switchD_006b27ce_caseD_0;
          case 1:
            local_50 = (undefined1 *)0x6b2805;
            cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LevelUpJZ_006b3460);
            break;
          case 2:
            local_50 = (undefined1 *)0x6b2826;
            cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LevelUpJY_006b3478);
            break;
          case 3:
            local_50 = (undefined1 *)0x6b2844;
            cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LevelUpJB_006b3490);
            break;
          case 4:
            local_50 = (undefined1 *)0x6b2862;
            cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LevelUpJL_006b34a8);
            break;
          case 5:
            local_50 = (undefined1 *)0x6b2880;
            cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LevelUpDQ_006b34c0);
            break;
          case 6:
            local_50 = (undefined1 *)0x6b289e;
            cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_LevelUpQYB_006b34d8);
          }
          if (cVar10 != '\0') {
            local_50 = (undefined1 *)0x6b28bc;
            FUN_0040d0a8(*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                         auStack_e + -0xe);
            local_54 = &DAT_006b34f8;
            local_58 = *(undefined4 *)(*(int *)(param_1 + 300) + 0x10 + iVar14 * 0x28);
            local_5c = &DAT_006b34f8;
            local_60 = (undefined1 *)0x6b28eb;
            FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 300) + 4 + iVar14 * 0x28),&local_20);
            local_60 = local_20;
            local_64 = 0x6b28fb;
            FUN_0040565c(auStack_e + -6,5);
            local_64 = 0x6b290b;
            FUN_004055e8(&local_28,unaff_EBX,s__lvup_feather_006b3504);
            local_64 = 0x6b2916;
            FUN_00405b74(&local_24,local_28);
            local_64 = 0x6b2925;
            iVar13 = (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))
                               (*(int **)PTR_DAT_00787528,local_24);
            local_64 = 0x6b2937;
            FUN_004055e8(&local_30,unaff_EBX,s__lvup_piece_006b351c);
            local_64 = 0x6b2942;
            FUN_00405b74(&local_2c,local_30);
            local_64 = 0x6b2951;
            iVar11 = (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))
                               (*(int **)PTR_DAT_00787528,local_2c);
            if ((0 < iVar11 + iVar13) && (iVar13 <= *(int *)(param_1 + 0x13c))) {
              local_50 = (undefined1 *)0x6b297c;
              cVar10 = FUN_006b1acc(param_1,iVar11 - *(int *)(param_1 + 0x134));
              if (cVar10 != '\0') {
                local_50 = (undefined1 *)0x6b299b;
                cVar10 = FUN_006b0df4(param_1,*(undefined1 *)
                                               (*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),iVar14)
                ;
                if (cVar10 != '\0') {
                  *(int *)(param_1 + 0x13c) = *(int *)(param_1 + 0x13c) - iVar13;
                  *(int *)(param_1 + 0x134) = *(int *)(param_1 + 0x134) - iVar11;
                  if (*(int *)(param_1 + 0x134) < 0) {
                    *(undefined4 *)(param_1 + 0x134) = 0;
                  }
                }
              }
            }
          }
        }
      }
switchD_006b27ce_caseD_0:
      iVar14 = iVar14 + 1;
      iVar12 = iVar12 + -1;
    } while (iVar12 != 0);
  }
  puVar3 = local_44;
  uVar2 = local_4c;
  *in_FS_OFFSET = local_4c;
  local_48 = &LAB_006b2a8d;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_4c;
  local_50 = (undefined1 *)0x6b2a07;
  local_44 = auStack_e + 10;
  iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300),uVar2,puVar3);
  if (-1 < iVar12 + -1) {
    iVar14 = 0;
    fVar15 = in_ST0;
    fVar4 = in_ST1;
    fVar5 = in_ST2;
    fVar6 = in_ST3;
    fVar7 = in_ST4;
    fVar8 = in_ST5;
    fVar9 = in_ST6;
    do {
      in_ST6 = in_ST7;
      in_ST5 = fVar9;
      in_ST4 = fVar8;
      in_ST3 = fVar7;
      in_ST2 = fVar6;
      in_ST1 = fVar5;
      in_ST0 = fVar4;
      local_50 = (undefined1 *)0x6b2a1b;
      FUN_006dd1dc(PTR_DAT_006cc7a8);
      in_ST7 = in_ST6;
      if ((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= fVar15) {
        iVar13 = *(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28);
        if (iVar13 == 2) {
          local_50 = (undefined1 *)0x6b2a6c;
          FUN_006b09e4(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                       *(undefined1 *)(*(int *)(param_1 + 300) + iVar14 * 0x28));
        }
        else if (iVar13 == 3) {
          local_50 = (undefined1 *)0x6b2a7c;
          FUN_006b1d04(param_1);
        }
      }
      iVar14 = iVar14 + 1;
      iVar12 = iVar12 + -1;
      fVar15 = in_ST0;
      fVar4 = in_ST1;
      fVar5 = in_ST2;
      fVar6 = in_ST3;
      fVar7 = in_ST4;
      fVar8 = in_ST5;
      fVar9 = in_ST6;
    } while (iVar12 != 0);
  }
  puVar3 = local_44;
  *in_FS_OFFSET = local_4c;
  local_48 = &LAB_006b2b1b;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_4c;
  local_50 = (undefined1 *)0x6b2ab6;
  local_44 = auStack_e + 10;
  FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_38,puVar3);
  local_50 = (undefined1 *)0x6b2ac3;
  FUN_004055a4(&local_38,s__lvlup_power_006b3530);
  local_50 = (undefined1 *)0x6b2ace;
  FUN_00405b74(&local_34,local_38);
  local_50 = (undefined1 *)0x6b2add;
  local_54 = (undefined *)
             (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))(*(int **)PTR_DAT_0078761c,local_34);
  iVar12 = (int)*(undefined **)(param_1 + 0x138) >> 0x1f;
  if (iVar12 == extraout_EDX) {
    if (*(undefined **)(param_1 + 0x138) < local_54) goto LAB_006b2b11;
  }
  else if (iVar12 < extraout_EDX) goto LAB_006b2b11;
  local_50 = (undefined1 *)0x6b2b04;
  cVar10 = FUN_006b2414(param_1,local_54);
  if (cVar10 != '\0') {
    *(int *)(param_1 + 0x130) = *(int *)(param_1 + 0x130) + 1;
  }
LAB_006b2b11:
  *in_FS_OFFSET = local_4c;
  local_48 = &LAB_006b2b5d;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_4c;
  local_50 = (undefined1 *)0x6b2b47;
  local_44 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleFly_006b3544);
  if (cVar10 != '\0') {
    local_50 = (undefined1 *)0x6b2b53;
    FUN_006b21a4(param_1);
  }
  puVar3 = local_38;
  *in_FS_OFFSET = local_4c;
  if (*(char *)(param_1 + 0x144) != '\0') {
    *in_FS_OFFSET = local_40;
    local_38 = (undefined1 *)0x6b2b80;
    FUN_00404cfc(0,local_40,puVar3);
    puVar3 = local_20;
    *in_FS_OFFSET = local_28;
    local_20 = &LAB_006b344f;
    local_24 = (undefined1 *)0x6b33a7;
    FUN_004052dc(&local_68,local_28,puVar3);
    local_24 = (undefined1 *)0x6b33af;
    FUN_004059e8(&local_64);
    local_24 = (undefined1 *)0x6b33b7;
    FUN_004052dc(&local_60);
    local_24 = (undefined1 *)0x6b33bf;
    FUN_004059e8(&local_5c);
    local_24 = (undefined1 *)0x6b33c7;
    FUN_004052dc(&local_58);
    local_24 = (undefined1 *)0x6b33cf;
    FUN_004059e8(&local_54);
    local_24 = (undefined1 *)0x6b33d7;
    FUN_004052dc(&local_50);
    local_24 = (undefined1 *)0x6b33df;
    FUN_004059e8(&local_4c);
    local_24 = (undefined1 *)0x6b33e7;
    FUN_004052dc(&local_48);
    local_24 = (undefined1 *)0x6b33ef;
    FUN_004059e8(&local_44);
    local_24 = (undefined1 *)0x6b33f7;
    FUN_004052dc(&local_40);
    local_24 = (undefined1 *)0x6b33ff;
    FUN_004059e8(&local_3c);
    local_24 = (undefined1 *)0x6b3407;
    FUN_004052dc(&local_38);
    local_24 = (undefined1 *)0x6b340f;
    FUN_004059e8(&local_34);
    local_24 = (undefined1 *)0x6b3417;
    FUN_004052dc(&local_30);
    local_24 = (undefined1 *)0x6b341f;
    FUN_004059e8(&local_2c);
    local_24 = (undefined1 *)0x6b3427;
    FUN_004052dc(&local_28);
    local_24 = (undefined1 *)0x6b342f;
    FUN_004059e8(&local_24);
    local_24 = (undefined1 *)0x6b343c;
    FUN_00405300(&local_20,2);
    local_24 = (undefined1 *)0x6b3444;
    FUN_004052dc(auStack_e + -6);
    return;
  }
  local_48 = &LAB_006b3359;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_4c;
  local_54 = &LAB_006b2cd3;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  local_5c = (undefined *)0x6b2bb5;
  local_50 = auStack_e + 10;
  local_44 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BirdJZ_006b3560);
  if (cVar10 != '\0') {
    local_5c = (undefined *)0x6b2bcb;
    iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
    if (-1 < iVar12 + -1) {
      iVar14 = 0;
      fVar15 = in_ST0;
      fVar4 = in_ST1;
      fVar5 = in_ST2;
      fVar6 = in_ST3;
      fVar7 = in_ST4;
      fVar8 = in_ST5;
      fVar9 = in_ST6;
      do {
        in_ST6 = in_ST7;
        in_ST5 = fVar9;
        in_ST4 = fVar8;
        in_ST3 = fVar7;
        in_ST2 = fVar6;
        in_ST1 = fVar5;
        in_ST0 = fVar4;
        local_5c = (undefined *)0x6b2be3;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        in_ST7 = in_ST6;
        if (((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= fVar15) &&
           (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) == 1)) {
          local_5c = (undefined *)0x6b2c21;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_40);
          local_5c = (undefined *)0x6b2c2e;
          FUN_004055a4(&local_40,s__slot_006b3578);
          local_5c = (undefined *)0x6b2c39;
          FUN_00405b74(&local_3c,local_40);
          local_5c = (undefined *)0x6b2c48;
          local_60 = (undefined1 *)
                     (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))
                               (*(int **)PTR_DAT_0078761c,local_3c);
          iVar13 = (int)*(undefined1 **)(param_1 + 0x140) >> 0x1f;
          if (iVar13 == extraout_EDX_00) {
            if (*(undefined1 **)(param_1 + 0x140) < local_60) {
LAB_006b2c67:
              if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
                local_5c = (undefined *)0x6b2c7f;
                cVar10 = FUN_006b3fb0(param_1,local_60);
                if ((cVar10 == '\0') || (*(int *)(param_1 + 0xe4) < 2)) goto LAB_006b2cc1;
              }
              if (*(int *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28) == 1) {
                local_5c = (undefined *)0x6b2cbb;
                FUN_006b1670(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                             iVar14);
              }
            }
          }
          else if (iVar13 < extraout_EDX_00) goto LAB_006b2c67;
        }
LAB_006b2cc1:
        iVar14 = iVar14 + 1;
        iVar12 = iVar12 + -1;
        fVar15 = in_ST0;
        fVar4 = in_ST1;
        fVar5 = in_ST2;
        fVar6 = in_ST3;
        fVar7 = in_ST4;
        fVar8 = in_ST5;
        fVar9 = in_ST6;
      } while (iVar12 != 0);
    }
  }
  *in_FS_OFFSET = local_58;
  local_54 = &LAB_006b2e1d;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  local_5c = (undefined *)0x6b2cff;
  local_50 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BirdJB_006b3584);
  if (cVar10 != '\0') {
    local_5c = (undefined *)0x6b2d15;
    iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
    if (-1 < iVar12 + -1) {
      iVar14 = 0;
      fVar15 = in_ST0;
      fVar4 = in_ST1;
      fVar5 = in_ST2;
      fVar6 = in_ST3;
      fVar7 = in_ST4;
      fVar8 = in_ST5;
      fVar9 = in_ST6;
      do {
        in_ST6 = in_ST7;
        in_ST5 = fVar9;
        in_ST4 = fVar8;
        in_ST3 = fVar7;
        in_ST2 = fVar6;
        in_ST1 = fVar5;
        in_ST0 = fVar4;
        local_5c = (undefined *)0x6b2d2d;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        in_ST7 = in_ST6;
        if (((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= fVar15) &&
           (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) == 1)) {
          local_5c = (undefined *)0x6b2d6b;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_48);
          local_5c = (undefined *)0x6b2d78;
          FUN_004055a4(&local_48,s__slot_006b3578);
          local_5c = (undefined *)0x6b2d83;
          FUN_00405b74(&local_44,local_48);
          local_5c = (undefined *)0x6b2d92;
          local_60 = (undefined1 *)
                     (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))
                               (*(int **)PTR_DAT_0078761c,local_44);
          iVar13 = (int)*(undefined1 **)(param_1 + 0x140) >> 0x1f;
          if (iVar13 == extraout_EDX_01) {
            if (*(undefined1 **)(param_1 + 0x140) < local_60) {
LAB_006b2db1:
              if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
                local_5c = (undefined *)0x6b2dc9;
                cVar10 = FUN_006b3fb0(param_1,local_60);
                if ((cVar10 == '\0') || (*(int *)(param_1 + 0xe4) < 2)) goto LAB_006b2e0b;
              }
              if (*(int *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28) == 3) {
                local_5c = (undefined *)0x6b2e05;
                FUN_006b1670(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                             iVar14);
              }
            }
          }
          else if (iVar13 < extraout_EDX_01) goto LAB_006b2db1;
        }
LAB_006b2e0b:
        iVar14 = iVar14 + 1;
        iVar12 = iVar12 + -1;
        fVar15 = in_ST0;
        fVar4 = in_ST1;
        fVar5 = in_ST2;
        fVar6 = in_ST3;
        fVar7 = in_ST4;
        fVar8 = in_ST5;
        fVar9 = in_ST6;
      } while (iVar12 != 0);
    }
  }
  *in_FS_OFFSET = local_58;
  local_54 = &LAB_006b2f67;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  local_5c = (undefined *)0x6b2e49;
  local_50 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BirdJY_006b3598);
  if (cVar10 != '\0') {
    local_5c = (undefined *)0x6b2e5f;
    iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
    if (-1 < iVar12 + -1) {
      iVar14 = 0;
      fVar15 = in_ST0;
      fVar4 = in_ST1;
      fVar5 = in_ST2;
      fVar6 = in_ST3;
      fVar7 = in_ST4;
      fVar8 = in_ST5;
      fVar9 = in_ST6;
      do {
        in_ST6 = in_ST7;
        in_ST5 = fVar9;
        in_ST4 = fVar8;
        in_ST3 = fVar7;
        in_ST2 = fVar6;
        in_ST1 = fVar5;
        in_ST0 = fVar4;
        local_5c = (undefined *)0x6b2e77;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        in_ST7 = in_ST6;
        if (((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= fVar15) &&
           (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) == 1)) {
          local_5c = (undefined *)0x6b2eb5;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_50);
          local_5c = (undefined *)0x6b2ec2;
          FUN_004055a4(&local_50,s__slot_006b3578);
          local_5c = (undefined *)0x6b2ecd;
          FUN_00405b74(&local_4c,local_50);
          local_5c = (undefined *)0x6b2edc;
          local_60 = (undefined1 *)
                     (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))
                               (*(int **)PTR_DAT_0078761c,local_4c);
          iVar13 = (int)*(undefined1 **)(param_1 + 0x140) >> 0x1f;
          if (iVar13 == extraout_EDX_02) {
            if (*(undefined1 **)(param_1 + 0x140) < local_60) {
LAB_006b2efb:
              if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
                local_5c = (undefined *)0x6b2f13;
                cVar10 = FUN_006b3fb0(param_1,local_60);
                if ((cVar10 == '\0') || (*(int *)(param_1 + 0xe4) < 2)) goto LAB_006b2f55;
              }
              if (*(int *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28) == 2) {
                local_5c = (undefined *)0x6b2f4f;
                FUN_006b1670(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                             iVar14);
              }
            }
          }
          else if (iVar13 < extraout_EDX_02) goto LAB_006b2efb;
        }
LAB_006b2f55:
        iVar14 = iVar14 + 1;
        iVar12 = iVar12 + -1;
        fVar15 = in_ST0;
        fVar4 = in_ST1;
        fVar5 = in_ST2;
        fVar6 = in_ST3;
        fVar7 = in_ST4;
        fVar8 = in_ST5;
        fVar9 = in_ST6;
      } while (iVar12 != 0);
    }
  }
  *in_FS_OFFSET = local_58;
  local_54 = &LAB_006b30b1;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  local_5c = (undefined *)0x6b2f93;
  local_50 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BirdJL_006b35ac);
  if (cVar10 != '\0') {
    local_5c = (undefined *)0x6b2fa9;
    iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
    if (-1 < iVar12 + -1) {
      iVar14 = 0;
      fVar15 = in_ST0;
      fVar4 = in_ST1;
      fVar5 = in_ST2;
      fVar6 = in_ST3;
      fVar7 = in_ST4;
      fVar8 = in_ST5;
      fVar9 = in_ST6;
      do {
        in_ST6 = in_ST7;
        in_ST5 = fVar9;
        in_ST4 = fVar8;
        in_ST3 = fVar7;
        in_ST2 = fVar6;
        in_ST1 = fVar5;
        in_ST0 = fVar4;
        local_5c = (undefined *)0x6b2fc1;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        in_ST7 = in_ST6;
        if (((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= fVar15) &&
           (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) == 1)) {
          local_5c = (undefined *)0x6b2fff;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_58);
          local_5c = (undefined *)0x6b300c;
          FUN_004055a4(&local_58,s__slot_006b3578);
          local_5c = (undefined *)0x6b3017;
          FUN_00405b74(&local_54,local_58);
          local_5c = (undefined *)0x6b3026;
          local_60 = (undefined1 *)
                     (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))
                               (*(int **)PTR_DAT_0078761c,local_54);
          iVar13 = (int)*(undefined1 **)(param_1 + 0x140) >> 0x1f;
          if (iVar13 == extraout_EDX_03) {
            if (*(undefined1 **)(param_1 + 0x140) < local_60) {
LAB_006b3045:
              if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
                local_5c = (undefined *)0x6b305d;
                cVar10 = FUN_006b3fb0(param_1,local_60);
                if ((cVar10 == '\0') || (*(int *)(param_1 + 0xe4) < 2)) goto LAB_006b309f;
              }
              if (*(int *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28) == 4) {
                local_5c = (undefined *)0x6b3099;
                FUN_006b1670(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                             iVar14);
              }
            }
          }
          else if (iVar13 < extraout_EDX_03) goto LAB_006b3045;
        }
LAB_006b309f:
        iVar14 = iVar14 + 1;
        iVar12 = iVar12 + -1;
        fVar15 = in_ST0;
        fVar4 = in_ST1;
        fVar5 = in_ST2;
        fVar6 = in_ST3;
        fVar7 = in_ST4;
        fVar8 = in_ST5;
        fVar9 = in_ST6;
      } while (iVar12 != 0);
    }
  }
  *in_FS_OFFSET = local_58;
  local_54 = &LAB_006b31fb;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  local_5c = (undefined *)0x6b30dd;
  local_50 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BirdDQ_006b35c0);
  if (cVar10 != '\0') {
    local_5c = (undefined *)0x6b30f3;
    iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
    if (-1 < iVar12 + -1) {
      iVar14 = 0;
      fVar15 = in_ST0;
      fVar4 = in_ST1;
      fVar5 = in_ST2;
      fVar6 = in_ST3;
      fVar7 = in_ST4;
      fVar8 = in_ST5;
      fVar9 = in_ST6;
      do {
        in_ST6 = in_ST7;
        in_ST5 = fVar9;
        in_ST4 = fVar8;
        in_ST3 = fVar7;
        in_ST2 = fVar6;
        in_ST1 = fVar5;
        in_ST0 = fVar4;
        local_5c = (undefined *)0x6b310b;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        in_ST7 = in_ST6;
        if (((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= fVar15) &&
           (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) == 1)) {
          local_5c = (undefined *)0x6b3149;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_60);
          local_5c = (undefined *)0x6b3156;
          FUN_004055a4(&local_60,s__slot_006b3578);
          local_5c = (undefined *)0x6b3161;
          FUN_00405b74(&local_5c,local_60);
          puVar1 = local_5c;
          local_5c = (undefined *)0x6b3170;
          local_60 = (undefined1 *)
                     (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))
                               (*(int **)PTR_DAT_0078761c,puVar1);
          iVar13 = (int)*(undefined1 **)(param_1 + 0x140) >> 0x1f;
          if (iVar13 == extraout_EDX_04) {
            if (*(undefined1 **)(param_1 + 0x140) < local_60) {
LAB_006b318f:
              if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
                local_5c = (undefined *)0x6b31a7;
                cVar10 = FUN_006b3fb0(param_1,local_60);
                if ((cVar10 == '\0') || (*(int *)(param_1 + 0xe4) < 2)) goto LAB_006b31e9;
              }
              if (*(int *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28) == 5) {
                local_5c = (undefined *)0x6b31e3;
                FUN_006b1670(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                             iVar14);
              }
            }
          }
          else if (iVar13 < extraout_EDX_04) goto LAB_006b318f;
        }
LAB_006b31e9:
        iVar14 = iVar14 + 1;
        iVar12 = iVar12 + -1;
        fVar15 = in_ST0;
        fVar4 = in_ST1;
        fVar5 = in_ST2;
        fVar6 = in_ST3;
        fVar7 = in_ST4;
        fVar8 = in_ST5;
        fVar9 = in_ST6;
      } while (iVar12 != 0);
    }
  }
  *in_FS_OFFSET = local_58;
  local_54 = &LAB_006b3345;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  local_5c = (undefined *)0x6b3227;
  local_50 = auStack_e + 10;
  cVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                     (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BirdQYB_006b35d4);
  if (cVar10 != '\0') {
    local_5c = (undefined *)0x6b323d;
    iVar12 = FUN_00406858(*(undefined4 *)(param_1 + 300));
    if (-1 < iVar12 + -1) {
      iVar14 = 0;
      do {
        local_5c = (undefined *)0x6b3255;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        fVar15 = in_ST7;
        if (((float10)*(double *)(*(int *)(param_1 + 300) + 0x20 + iVar14 * 0x28) <= in_ST0) &&
           (*(int *)(*(int *)(param_1 + 300) + 0x14 + iVar14 * 0x28) == 1)) {
          local_5c = (undefined *)0x6b3293;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x130),&local_68);
          local_5c = (undefined *)0x6b32a0;
          FUN_004055a4(&local_68,s__slot_006b3578);
          local_5c = (undefined *)0x6b32ab;
          FUN_00405b74(&local_64,local_68);
          local_5c = (undefined *)0x6b32ba;
          local_60 = (undefined1 *)
                     (**(code **)(**(int **)PTR_DAT_0078761c + 0x34))
                               (*(int **)PTR_DAT_0078761c,local_64);
          iVar13 = (int)*(undefined1 **)(param_1 + 0x140) >> 0x1f;
          if (iVar13 == extraout_EDX_05) {
            if (*(undefined1 **)(param_1 + 0x140) < local_60) {
LAB_006b32d9:
              if (*(char *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28) == '\a') {
                local_5c = (undefined *)0x6b32f1;
                cVar10 = FUN_006b3fb0(param_1,local_60);
                if ((cVar10 == '\0') || (*(int *)(param_1 + 0xe4) < 2)) goto LAB_006b3333;
              }
              if (*(int *)(*(int *)(param_1 + 300) + 0x18 + iVar14 * 0x28) == 6) {
                local_5c = (undefined *)0x6b332d;
                FUN_006b1670(param_1,*(undefined1 *)(*(int *)(param_1 + 300) + 1 + iVar14 * 0x28),
                             iVar14);
              }
            }
          }
          else if (iVar13 < extraout_EDX_05) goto LAB_006b32d9;
        }
LAB_006b3333:
        iVar14 = iVar14 + 1;
        iVar12 = iVar12 + -1;
        in_ST0 = in_ST1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        in_ST7 = fVar15;
      } while (iVar12 != 0);
    }
  }
  *in_FS_OFFSET = local_58;
  *in_FS_OFFSET = local_4c;
  *in_FS_OFFSET = local_40;
  *in_FS_OFFSET = local_34;
  return;
}

