// rea decompile_all
// name: FUN_004d1598
// address: 0x4d1598
// body: available
// range: 0x4d1598-0x4d18ae inclusive
// range: 0x4d18b6-0x4d1da8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d173f (push 0x4d18af followed by fs-segment stack chaining); handler 0x4d18af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004d1598(int *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  HDC pHVar6;
  uint uVar7;
  HDC pHVar8;
  undefined3 uVar9;
  int *piVar10;
  int iVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  int aiStackY_1824 [1504];
  undefined1 *puVar13;
  int iVar14;
  undefined8 uVar15;
  longlong lVar16;
  int *piVar17;
  int iVar18;
  int iVar19;
  int *piVar20;
  DWORD DVar21;
  undefined1 local_74 [2];
  undefined1 auStack_72 [14];
  undefined4 local_64;
  undefined1 local_60 [8];
  int local_58;
  int local_54;
  int local_50;
  undefined4 local_4c;
  int local_48;
  int local_44 [4];
  int *local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  char local_1d;
  int local_1c;
  int local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  int *local_8;
  
  bVar12 = 0;
  piVar20 = local_44 + 0x10;
  piVar17 = local_44 + 0x10;
  if (((param_1[0xf] == 0) && (*(char *)((int)param_1 + 0x39) != '\0')) ||
     (((char)param_1[0xc] == '\0' && ((*(byte *)(param_1 + 0x10) & 2) != 0)))) {
    if (param_1[5] < 0) {
      local_14 = 0xffffff;
    }
    else {
      local_14 = *(undefined4 *)(*(int *)(param_1[6] + 0x7894) + 0xc + param_1[5] * 300);
    }
  }
  else {
    local_14 = 0x1fffffff;
  }
  local_c = param_1;
  if (((param_1[2] != 0) && (-1 < param_1[3])) &&
     (iVar2 = FUN_004d1498(param_1[2]), param_1[3] < iVar2)) {
    piVar10 = param_1 + (uint)bVar12 * -2 + 8;
    local_48 = param_1[7];
    local_44[(uint)bVar12 * -2] = *piVar10;
    local_44[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] = piVar10[(uint)bVar12 * -2 + 1];
    (local_44 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
         (piVar10 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
    iVar2 = param_1[2];
    cVar1 = FUN_00404544(iVar2,PTR_PTR_004d274c);
    if ((cVar1 != '\0') || (cVar1 = FUN_00404544(iVar2,DAT_007750d8), cVar1 != '\0')) {
      iVar5 = *param_1;
      if (iVar5 == 0) {
        if (((char)param_1[0xc] == '\0') && ((*(byte *)(param_1 + 0x10) & 1) != 0)) {
          uVar3 = CONCAT31((int3)((uint)param_1[3] >> 8),1);
        }
        else {
          uVar3 = 0;
        }
        uVar3 = FUN_0055a910(uVar3,0x32,0);
        uVar4 = FUN_0055a910(param_1[0xf] == 0,param_1[0xd],0);
        FUN_0043db50(uVar4,uVar3);
        iVar5 = param_1[0xf] + (uint)*(byte *)(param_1 + 0xe);
        uVar15 = CONCAT44(param_1[0xb],
                          CONCAT31((int3)((uint)param_1[0xb] >> 8),
                                   *(undefined1 *)((int)param_1 + 0x41)));
        uVar3 = local_14;
        uVar4 = FUN_00436ed0(param_1[1]);
        FUN_004d2bcc(iVar2,uVar4,local_48,uVar15,iVar5,uVar3);
        return;
      }
      if (((char)param_1[0xc] == '\0') && ((*(byte *)(param_1 + 0x10) & 1) != 0)) {
        uVar3 = CONCAT31((int3)((uint)param_1[3] >> 8),1);
      }
      else {
        uVar3 = 0;
      }
      uVar3 = FUN_0055a910(uVar3,0x32,0);
      uVar4 = FUN_0055a910(param_1[0xf] == 0,param_1[0xd],0);
      FUN_0043db50(uVar4,uVar3);
      FUN_004d2928(iVar2,iVar5,local_48,local_60,
                   CONCAT31((int3)((uint)param_1[0xb] >> 8),*(undefined1 *)((int)param_1 + 0x41)),
                   param_1[0xb],param_1[0xf] + (uint)*(byte *)(param_1 + 0xe),local_14);
      return;
    }
    local_8 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    uVar3 = *in_FS_OFFSET;
    *in_FS_OFFSET = local_74 + -0x18;
    if (*param_1 == 0) {
      FUN_00467e90(param_1[2],param_1[1],local_48);
    }
    else {
      FUN_004d14c4();
      piVar20 = piVar17;
      if ((char)param_1[0xc] == '\0') {
        if ((*(byte *)(param_1 + 0x10) & 2) != 0) {
          uVar4 = FUN_0043b8dc(local_8);
          local_64 = FUN_00436e38(uVar4,0,0);
          FUN_00510c40(local_8,local_64);
          piVar20 = piVar17;
        }
        if ((*(byte *)(param_1 + 0x10) & 1) == 0) {
          FUN_00515364(*param_1,local_8,local_48,local_10,local_44[0]);
        }
        else {
          piVar17 = local_8;
          (**(code **)(*local_8 + 0x20))();
          uVar4 = (**(code **)(*local_8 + 0x2c))();
          FUN_0042742c(0,0,uVar4);
          FUN_005128fc(*param_1,local_48,local_44[0],0xff00ff,0,0x3fe00000,local_74,piVar17);
        }
      }
      else {
        if ((param_1[0xf] == 0) && (*(char *)((int)param_1 + 0x39) != '\0')) {
          uVar4 = FUN_0043b8dc(local_8);
          local_64 = FUN_00436e38(uVar4,0,0);
          FUN_00510c40(local_8,local_64);
          piVar20 = piVar17;
        }
        if ((param_1[0xf] == 0) && (0 < param_1[0xd])) {
          piVar17 = local_8;
          (**(code **)(*local_8 + 0x20))();
          uVar4 = (**(code **)(*local_8 + 0x2c))();
          FUN_0042742c(0,0,uVar4);
          FUN_005128fc(*param_1,local_48,local_44[0],0xff00ff,
                       (double)((float)param_1[0xd] / _DAT_004d1dac),local_74,piVar17);
        }
        else {
          FUN_00515364(*param_1,local_8,local_48,local_10,local_44[0]);
        }
      }
    }
    *in_FS_OFFSET = uVar3;
    FUN_00414340(&local_8,uVar3,piVar20);
    return;
  }
  if ((int *)param_1[4] == (int *)0x0) {
    return;
  }
  cVar1 = (**(code **)(*(int *)param_1[4] + 0x1c))();
  if (cVar1 != '\0') {
    return;
  }
  cVar1 = FUN_0043b9c8(param_1[4]);
  if (((cVar1 == '\0') || ((char)param_1[0xc] == '\0')) ||
     ((cVar1 = FUN_0043b9c8(param_1[4]), cVar1 == '\a' &&
      ((*(int *)PTR_DAT_00786e3c == 0 ||
       (cVar1 = FUN_00569920(*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0xc4),0), cVar1 != '\0')))))
     ) {
    piVar20 = (int *)param_1[4];
    local_1c = piVar20[4];
    local_18 = piVar20[5];
    piVar20[4] = 0;
    piVar20[5] = 0;
    (**(code **)(*piVar20 + 0x6c))(piVar20,0);
    iVar2 = (**(code **)(*(int *)param_1[4] + 100))();
    if ((iVar2 != 0) && (cVar1 = FUN_0043b9c8(param_1[4]), cVar1 == '\a')) {
      local_1d = '\0';
      cVar1 = FUN_0050b4d0(param_1[4],&local_28,&local_30);
      if ((cVar1 != '\0') && (iVar2 = (**(code **)(*(int *)param_1[4] + 0x20))(), -1 < iVar2 + -1))
      {
        local_24 = 0;
        do {
          local_2c = local_30 * local_24 + local_28;
          iVar5 = (**(code **)(*(int *)param_1[4] + 0x2c))();
          if (-1 < iVar5 + -1) {
            iVar11 = 0;
            do {
              if (*(char *)(local_2c + 3 + iVar11 * 4) != '\0') {
                local_1d = '\x01';
                break;
              }
              iVar11 = iVar11 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          local_24 = local_24 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      if (local_1d == '\0') {
        FUN_0043c8ec(param_1[4],6);
      }
    }
    iVar2 = param_1[4];
    *(int *)(iVar2 + 0x10) = local_1c;
    *(int *)(iVar2 + 0x14) = local_18;
  }
  cVar1 = FUN_0043b9c8(param_1[4]);
  if (cVar1 == '\a') {
    iVar2 = FUN_0055aa54(param_1 + 7,0);
    local_58 = FUN_0043da8c(param_1[0xf],param_1[0xb] + -1);
    local_58 = iVar2 * local_58;
    local_54 = 0;
    local_50 = FUN_0055aa54(param_1 + 7,0);
    local_50 = local_50 + local_58;
    local_4c = (**(code **)(*(int *)param_1[4] + 0x20))();
    if (*param_1 == 0) {
      local_34 = (int *)FUN_004ba078(PTR_PTR_004b84d4,1);
      FUN_0043c8ec(local_34,7);
      uVar3 = FUN_0055aa54(param_1 + 7,0);
      (**(code **)(*local_34 + 0x40))(local_34,uVar3);
      uVar3 = FUN_0055aa68(param_1 + 7,0);
      (**(code **)(*local_34 + 0x34))(local_34,uVar3);
      DVar21 = 0xcc0020;
      iVar2 = local_58;
      iVar5 = local_54;
      FUN_0043b8dc(param_1[4]);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar11 = (**(code **)(*(int *)param_1[4] + 0x20))();
      uVar7 = (**(code **)(*local_34 + 0x2c))();
      lVar16 = (ulonglong)uVar7 << 0x20;
      iVar14 = 0;
      FUN_0043b8dc(local_34);
      pHVar8 = (HDC)FUN_00436ed0();
      BitBlt(pHVar8,iVar14,(int)lVar16,(int)((ulonglong)lVar16 >> 0x20),iVar11,pHVar6,iVar2,iVar5,
             DVar21);
      *(undefined1 *)(local_34 + 0x26) = *(undefined1 *)((int)param_1 + 0x41);
      if (((char)param_1[0xc] == '\0') && ((*(byte *)(param_1 + 0x10) & 1) != 0)) {
        local_44[3] = FUN_0043db50(0x32,param_1[0xd]);
      }
      else {
        local_44[3] = param_1[0xd];
      }
      if ((((param_1[0xf] == 0) && (local_44[3] != 0)) &&
          (cVar1 = FUN_0050b4d0(local_34,&local_28,&local_30), cVar1 != '\0')) &&
         (iVar2 = (**(code **)(*local_34 + 0x20))(), -1 < iVar2 + -1)) {
        local_24 = 0;
        do {
          local_2c = local_30 * local_24 + local_28;
          iVar5 = (**(code **)(*local_34 + 0x2c))();
          if (-1 < iVar5 + -1) {
            iVar11 = 0;
            do {
              *(char *)(local_2c + 3 + iVar11 * 4) =
                   (char)((int)((uint)*(byte *)(local_2c + 3 + iVar11 * 4) * local_44[3]) / 100);
              iVar11 = iVar11 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          local_24 = local_24 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      if ((((char)param_1[0xc] == '\0') && ((*(byte *)(param_1 + 0x10) & 2) != 0)) ||
         ((param_1[0xf] == 0 && (*(char *)((int)param_1 + 0x39) != '\0')))) {
        FUN_00510ba4(local_34);
      }
      uVar3 = FUN_0055aa68(param_1 + 7,0);
      uVar4 = FUN_0055aa54(param_1 + 7,0);
      local_8 = (int *)FUN_00515d88(uVar4,uVar3);
      DVar21 = 0xcc0020;
      iVar2 = param_1[8];
      iVar5 = param_1[7];
      pHVar6 = (HDC)FUN_00436ed0(param_1[1]);
      iVar11 = (**(code **)(*local_8 + 0x20))();
      uVar7 = (**(code **)(*local_8 + 0x2c))();
      lVar16 = (ulonglong)uVar7 << 0x20;
      iVar14 = 0;
      FUN_0043b8dc(local_8);
      pHVar8 = (HDC)FUN_00436ed0();
      BitBlt(pHVar8,iVar14,(int)lVar16,(int)((ulonglong)lVar16 >> 0x20),iVar11,pHVar6,iVar5,iVar2,
             DVar21);
      uVar3 = FUN_0043b8dc(local_8);
      FUN_00436824(uVar3,0,0);
      DVar21 = 0xcc0020;
      iVar19 = 0;
      iVar18 = 0;
      FUN_0043b8dc(local_8);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar11 = (**(code **)(*local_8 + 0x20))();
      iVar14 = (**(code **)(*local_8 + 0x2c))();
      iVar2 = param_1[8];
      iVar5 = param_1[7];
      pHVar8 = (HDC)FUN_00436ed0(param_1[1]);
      BitBlt(pHVar8,iVar5,iVar2,iVar14,iVar11,pHVar6,iVar18,iVar19,DVar21);
      FUN_00414340(&local_8);
      FUN_00414340(&local_34);
    }
    else {
      (**(code **)(*(int *)param_1[4] + 100))();
      FUN_0055a910(param_1[0xf] == 0,param_1[0xd],0,local_14);
      FUN_005135c4(param_1 + 7,&local_58,*param_1);
    }
  }
  else if (*param_1 == 0) {
    uVar3 = FUN_0055aa68(param_1 + 7,0);
    uVar4 = FUN_0055aa54(param_1 + 7,0);
    local_8 = (int *)FUN_00515d88(uVar4,uVar3);
    DVar21 = 0xcc0020;
    iVar2 = param_1[8];
    iVar5 = param_1[7];
    pHVar6 = (HDC)FUN_00436ed0(param_1[1]);
    iVar11 = (**(code **)(*local_8 + 0x20))();
    uVar7 = (**(code **)(*local_8 + 0x2c))();
    lVar16 = (ulonglong)uVar7 << 0x20;
    iVar14 = 0;
    FUN_0043b8dc(local_8);
    pHVar8 = (HDC)FUN_00436ed0();
    BitBlt(pHVar8,iVar14,(int)lVar16,(int)((ulonglong)lVar16 >> 0x20),iVar11,pHVar6,iVar5,iVar2,
           DVar21);
    iVar2 = param_1[0xf];
    iVar5 = param_1[0xd];
    uVar9 = (undefined3)((uint)iVar5 >> 8);
    uVar15 = CONCAT44(CONCAT31(uVar9,(char)param_1[0xe]),
                      CONCAT31(uVar9,*(undefined1 *)((int)param_1 + 0x41)));
    uVar3 = (**(code **)(*local_8 + 0x20))();
    puVar13 = local_74;
    uVar4 = (**(code **)(*local_8 + 0x2c))();
    FUN_0042742c(0,0,uVar4,puVar13,uVar3);
    FUN_005105d0(param_1[4],local_8,local_74,uVar15,iVar5,iVar2);
    DVar21 = 0xcc0020;
    iVar19 = 0;
    iVar18 = 0;
    FUN_0043b8dc(local_8);
    pHVar6 = (HDC)FUN_00436ed0();
    iVar11 = (**(code **)(*local_8 + 0x20))();
    iVar14 = (**(code **)(*local_8 + 0x2c))();
    iVar2 = param_1[8];
    iVar5 = param_1[7];
    pHVar8 = (HDC)FUN_00436ed0(param_1[1]);
    BitBlt(pHVar8,iVar5,iVar2,iVar14,iVar11,pHVar6,iVar18,iVar19,DVar21);
    FUN_00414340(&local_8);
  }
  else {
    uVar9 = (undefined3)((uint)param_1[0xd] >> 8);
    FUN_005105d0(param_1[4],*param_1,param_1 + 7,
                 CONCAT31(uVar9,*(undefined1 *)((int)param_1 + 0x41)),
                 CONCAT31(uVar9,(char)param_1[0xe]),param_1[0xd],param_1[0xf]);
  }
  return;
}

