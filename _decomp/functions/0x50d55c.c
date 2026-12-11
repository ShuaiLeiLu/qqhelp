// rea decompile_all
// name: FUN_0050d55c
// address: 0x50d55c
// body: available
// range: 0x50d55c-0x50dcd9 inclusive
// range: 0x50dce1-0x50df5b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50d5ad (push 0x50df5c followed by fs-segment stack chaining); handler 0x50df5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50db65 (push 0x50dcda followed by fs-segment stack chaining); handler 0x50dcda lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0050d55c(int param_1,undefined4 param_2,int *param_3,int param_4,int param_5,uint param_6,
                 char *param_7,int param_8,int *param_9,int *param_10,int param_11)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  HDC pHVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int *piVar13;
  int iVar14;
  int *piVar15;
  int *in_FS_OFFSET;
  byte bVar16;
  int aiStackY_1878 [1485];
  undefined1 *puVar17;
  undefined1 *puVar18;
  DWORD DVar19;
  char *pcStack_114;
  int iStack_110;
  undefined1 *puStack_10c;
  undefined1 *puStack_108;
  undefined1 local_f8 [8];
  undefined1 local_f0 [16];
  int local_e0;
  int local_dc;
  int local_d8;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98 [4];
  int local_88;
  int local_84;
  undefined4 local_80;
  int local_7c;
  int local_78;
  int local_74;
  undefined4 local_70;
  int local_6c;
  int *local_68;
  undefined1 local_64 [59];
  undefined1 local_29;
  int local_28;
  int local_24 [5];
  int local_10;
  int local_c;
  int iStack_8;
  
  bVar16 = 0;
  piVar13 = local_24 + 8;
  local_70 = 0;
  local_24[3] = 0;
  local_88 = *param_9;
  local_84 = param_9[1];
  local_9c = *param_10;
  local_98[0] = param_10[1];
  local_98[1] = param_10[2];
  local_98[2] = param_10[3];
  puStack_108 = (undefined1 *)0x50d5a2;
  local_80 = param_2;
  local_7c = param_1;
  local_68 = param_3;
  FUN_00405e38(local_64,PTR_DAT_004b5dc4);
  puStack_10c = &LAB_0050df5c;
  iStack_110 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_110;
  if (param_7 == (char *)0x0) {
    param_7 = *(char **)PTR_DAT_00786e3c;
  }
  puStack_108 = (undefined1 *)(local_24 + 8);
  if (param_7 == (char *)0x0) goto LAB_0050df2a;
  pcStack_114 = (char *)0x50d5d5;
  puStack_108 = (undefined1 *)(local_24 + 8);
  cVar1 = FUN_005606e4(param_7,local_7c);
  iVar2 = local_7c;
  if (cVar1 == '\0') goto LAB_0050df2a;
  local_c = 0;
  local_10 = 0;
  iVar3 = *(int *)(*(int *)(param_7 + 0x7894) + 8 + local_7c * 300);
  if (iVar3 <= param_11) {
    param_11 = iVar3 + -1;
  }
  if (1 < param_11) {
    param_11 = 1;
  }
  iVar3 = param_11;
  pcStack_114 = param_7;
  local_28 = local_9c;
  local_24[(uint)bVar16 * -2] = local_98[(uint)bVar16 * -2];
  local_6c = param_4;
  local_24[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1] =
       local_98[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1];
  (local_24 + (uint)bVar16 * -2 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1] =
       (local_98 + (uint)bVar16 * -2 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1];
  local_29 = 0;
  if (local_6c == 0xff00ff) {
    local_6c = *(int *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0xc + param_11 * 0x38);
    local_74 = *(int *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0x40 + param_11 * 0x38);
    if (local_74 != 100) {
      local_c = *(int *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0x30 + param_11 * 0x38);
      local_10 = *(int *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0x24 + param_11 * 0x38);
      if (0 < local_c) {
        if ((int)param_6 < 0) {
          param_6 = *(uint *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0x34 + param_11 * 0x38);
        }
        if ((int)param_6 < 0) {
          pcStack_114 = s_PATTERN_0050df74;
          local_24[4] = FUN_00566f04(param_7,local_7c,local_80);
        }
        else if (*(short *)(*(int *)(param_7 + 0x788c) + 0x1e + param_6 * 0x38) == 0) {
          local_24[4] = param_6;
        }
        cVar1 = FUN_005606c0(param_7,local_24[4]);
        if (cVar1 == '\0') {
          local_24[4] = FUN_00567024(param_7,local_7c,local_80);
          local_29 = (uint)local_24[4] < 0x80000000;
        }
      }
      if (local_10 != 0) {
        FUN_00405374(&local_70,
                     *(undefined4 *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0x28 + iVar3 * 0x38)
                    );
        FUN_00406b9c(local_24 + 3,
                     *(undefined4 *)(*(int *)(param_7 + 0x7894) + iVar2 * 300 + 0x2c + iVar3 * 0x38)
                     ,PTR_DAT_004ae694);
      }
    }
  }
  else {
    local_74 = 0;
  }
  if (((char)local_68[8] == '\0') && (local_68[3] == 0xff00ff)) {
    FUN_0050cf68(&param_8);
  }
  else if (local_74 == 0) {
    FUN_0050cf68(&param_8);
  }
  else if (local_74 == 100) {
    iVar2 = FUN_0055aa54(&local_28,1);
    iVar3 = FUN_0055aa68(&local_28,1);
    if (((char)local_68[8] == '\0') || (*local_68 == 0)) {
      FUN_00407b64(0,0,iVar2);
      FUN_00407c24(&local_bc,local_88,local_84);
      if (*local_68 == 0) {
        FUN_005239c8(param_8,&local_28,local_68[3]);
      }
      else {
        iVar14 = local_68[4];
        if ((iVar14 - local_68[1] < 1) || (iVar14 <= local_bc)) {
          local_ac = 0;
        }
        else {
          iVar14 = iVar14 - local_bc;
          iVar8 = local_68[2] + local_84;
          DVar19 = 0xcc0020;
          iVar9 = local_68[1] + local_88;
          local_ac = iVar14;
          FUN_0043b8dc(*local_68,local_68);
          pHVar6 = (HDC)FUN_00436ed0();
          iVar4 = local_28;
          iVar5 = local_24[0];
          iVar10 = iVar3;
          FUN_0043b8dc(param_8);
          pHVar7 = (HDC)FUN_00436ed0();
          BitBlt(pHVar7,iVar4,iVar5,iVar14,iVar10,pHVar6,iVar9,iVar8,DVar19);
        }
        iVar14 = local_68[5];
        if ((iVar14 - local_68[2] < 1) || (iVar14 <= local_b8)) {
          local_a8 = 0;
        }
        else {
          iVar14 = iVar14 - local_b8;
          iVar8 = local_68[2] + local_84;
          DVar19 = 0xcc0020;
          iVar9 = local_68[1] + local_88;
          local_a8 = iVar14;
          FUN_0043b8dc(*local_68,local_68);
          pHVar6 = (HDC)FUN_00436ed0();
          iVar4 = local_28;
          iVar5 = local_24[0];
          iVar10 = iVar2;
          FUN_0043b8dc(param_8);
          pHVar7 = (HDC)FUN_00436ed0();
          BitBlt(pHVar7,iVar4,iVar5,iVar10,iVar14,pHVar6,iVar9,iVar8,DVar19);
        }
        if (local_68[6] < 1) {
LAB_0050d9e4:
          local_a4 = 0;
        }
        else {
          iVar14 = (**(code **)(*(int *)*local_68 + 0x2c))();
          if (local_b4 <= iVar14 - local_68[6]) goto LAB_0050d9e4;
          iVar14 = (**(code **)(*(int *)*local_68 + 0x2c))();
          if (local_b4 < iVar14) {
            iVar14 = (**(code **)(*(int *)*local_68 + 0x2c))();
            iVar8 = local_b4 - (iVar14 - local_68[6]);
            iVar4 = local_68[2] + local_84;
            DVar19 = 0xcc0020;
            iVar5 = (local_68[1] + local_b4) - iVar8;
            local_a4 = iVar8;
            FUN_0043b8dc(*local_68);
            pHVar6 = (HDC)FUN_00436ed0();
            iVar10 = local_24[1] - iVar8;
            iVar14 = local_24[0];
            FUN_0043b8dc(param_8);
            pHVar7 = (HDC)FUN_00436ed0();
            BitBlt(pHVar7,iVar10,iVar14,iVar8,iVar3,pHVar6,iVar5,iVar4,DVar19);
          }
          else {
            local_a4 = 0;
          }
        }
        if (local_68[7] < 1) {
LAB_0050daa1:
          local_a0 = 0;
        }
        else {
          iVar3 = (**(code **)(*(int *)*local_68 + 0x20))();
          if (local_b0 <= iVar3 - local_68[7]) goto LAB_0050daa1;
          iVar3 = (**(code **)(*(int *)*local_68 + 0x20))();
          if (local_b0 < iVar3) {
            iVar3 = (**(code **)(*(int *)*local_68 + 0x20))();
            iVar10 = local_b0 - (iVar3 - local_68[7]);
            iVar14 = (local_68[2] + local_b0) - iVar10;
            DVar19 = 0xcc0020;
            iVar4 = local_68[1] + local_88;
            local_a0 = iVar10;
            FUN_0043b8dc(*local_68);
            pHVar6 = (HDC)FUN_00436ed0();
            iVar5 = local_24[2] - iVar10;
            iVar3 = local_28;
            FUN_0043b8dc(param_8);
            pHVar7 = (HDC)FUN_00436ed0();
            BitBlt(pHVar7,iVar3,iVar5,iVar2,iVar10,pHVar6,iVar4,iVar14,DVar19);
          }
          else {
            local_a0 = 0;
          }
        }
        FUN_00407b64(local_28 + local_ac,local_24[0] + local_a8,local_24[1] - local_a4);
        FUN_005239c8(param_8,local_f0,local_68[3]);
      }
    }
    else if (*local_68 != param_8) {
      iVar4 = local_68[2] + local_84;
      DVar19 = 0xcc0020;
      iVar5 = local_68[1] + local_88;
      FUN_0043b8dc(*local_68);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar14 = local_28;
      FUN_0043b8dc(param_8);
      pHVar7 = (HDC)FUN_00436ed0();
      BitBlt(pHVar7,iVar14,local_24[0],iVar2,iVar3,pHVar6,iVar5,iVar4,DVar19);
    }
  }
  else {
    if (((char)local_68[8] != '\0') || (local_10 + local_c != 0)) {
      uVar11 = FUN_0055aa68(&local_28,1);
      uVar12 = FUN_0055aa54(&local_28,1);
      local_98[3] = FUN_00515d88(uVar12,uVar11);
      iVar2 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)(aiStackY_1878 + 0x5d6);
      FUN_00407c24(&local_28,-local_28,-local_24[0]);
      FUN_0050cf68(local_98 + 3);
      local_28 = local_9c;
      local_24[(uint)bVar16 * -2] = local_98[(uint)bVar16 * -2];
      local_24[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1] =
           local_98[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1];
      (local_24 + (uint)bVar16 * -2 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1] =
           (local_98 + (uint)bVar16 * -2 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1];
      if ((char)local_68[8] == '\0') {
        cVar1 = FUN_0043b9c8(param_8);
        if (cVar1 == '\a') {
          FUN_005239c8(param_8,&local_28,local_68[3],0xff);
        }
        else {
          FUN_0043b8dc(param_8);
          uVar11 = FUN_00436ed0();
          FUN_00510860(uVar11,&local_9c,local_68[3]);
        }
      }
      else if (*local_68 != param_8) {
        DVar19 = 0xcc0020;
        iVar4 = local_68[2] + local_84;
        iVar5 = local_68[1] + local_88;
        FUN_0043b8dc(*local_68);
        pHVar6 = (HDC)FUN_00436ed0();
        iVar10 = FUN_0055aa68(&local_9c,1);
        iVar8 = FUN_0055aa54(&local_9c,1);
        iVar3 = local_9c;
        iVar14 = local_98[0];
        FUN_0043b8dc(param_8);
        pHVar7 = (HDC)FUN_00436ed0();
        BitBlt(pHVar7,iVar3,iVar14,iVar8,iVar10,pHVar6,iVar5,iVar4,DVar19);
      }
      uVar11 = FUN_0055aa68(&local_28,1);
      puVar17 = local_f0;
      uVar12 = FUN_0055aa54(&local_28,1);
      FUN_00407b64(0,0,uVar12,puVar17,uVar11);
      puVar17 = local_f0;
      FUN_00407b80(local_28,local_24[0],local_f8,puVar17);
      puVar18 = local_f8;
      uVar11 = FUN_004034f4();
      FUN_00512efc(param_8,local_98[3],uVar11,puVar18,puVar17);
      *in_FS_OFFSET = iVar2;
      FUN_00414340(local_98 + 3,iVar2,piVar13);
      return;
    }
    if (local_74 == 0) {
      local_78 = local_68[3];
    }
    else if (local_74 == 100) {
      local_78 = local_6c;
    }
    else {
      local_78 = FUN_00515eb8(local_68[3],local_6c);
    }
    cVar1 = FUN_0043b9c8(param_8);
    if (cVar1 == '\a') {
      FUN_005239c8(param_8,&local_28,local_78);
    }
    else {
      FUN_0043b8dc(param_8);
      uVar11 = FUN_00436ed0();
      FUN_00510860(uVar11,&local_28,local_78);
    }
  }
  if ((int)param_6 < 0) {
    param_6 = *(uint *)(*(int *)(param_7 + 0x7894) + local_7c * 300 + 0x34 + param_11 * 0x38);
    if ((int)param_6 < 0) {
      local_24[4] = FUN_00566f04(param_7,local_7c,local_80);
    }
    else if (*(short *)(*(int *)(param_7 + 0x788c) + 0x1e + param_6 * 0x38) == 0) {
      local_24[4] = param_6;
    }
  }
  if (param_11 == 0) {
    if (((param_6 != 0xffffffff) &&
        (0 < *(short *)(*(int *)(param_7 + 0x788c) + 0x1e + param_6 * 0x38))) &&
       (*(short *)(*(int *)(param_7 + 0x788c) + 0x22 + param_6 * 0x38) == 10)) {
      piVar13 = local_68;
      piVar15 = &local_e0;
      for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
        *piVar15 = *piVar13;
        piVar13 = piVar13 + (uint)bVar16 * -2 + 1;
        piVar15 = piVar15 + (uint)bVar16 * -2 + 1;
      }
      local_dc = local_dc + local_88;
      local_d8 = local_d8 + local_84;
      FUN_00516968(param_8,&local_9c,&local_e0);
    }
  }
  else if (((param_5 != -1) && (0 < *(short *)(*(int *)(param_7 + 0x788c) + 0x1e + param_5 * 0x38)))
          && (*(short *)(*(int *)(param_7 + 0x788c) + 0x22 + param_5 * 0x38) == 10)) {
    piVar13 = local_68;
    piVar15 = &local_e0;
    for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
      *piVar15 = *piVar13;
      piVar13 = piVar13 + (uint)bVar16 * -2 + 1;
      piVar15 = piVar15 + (uint)bVar16 * -2 + 1;
    }
    local_dc = local_dc + local_88;
    local_d8 = local_d8 + local_84;
    FUN_00516968(param_8,&local_9c,&local_e0);
  }
LAB_0050df2a:
  puVar17 = puStack_10c;
  *in_FS_OFFSET = (int)pcStack_114;
  puStack_10c = &LAB_0050df63;
  iStack_110 = 0x50df3f;
  FUN_004052dc(&local_70,pcStack_114,puVar17);
  iStack_110 = 0x50df4d;
  FUN_00405f08(local_64,PTR_DAT_004b5dc4);
  iStack_110 = 0x50df5b;
  FUN_00406b60(local_24 + 3,PTR_DAT_004ae694);
  return;
}

