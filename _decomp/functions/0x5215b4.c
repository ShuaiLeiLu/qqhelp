// rea decompile_all
// name: FUN_005215b4
// address: 0x5215b4
// body: available
// range: 0x5215b4-0x521d8b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5215de (push 0x521d8c followed by fs-segment stack chaining); handler 0x521d8c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005215b4(int param_1,int param_2,undefined4 param_3,int param_4,undefined4 param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  HDC pHVar9;
  HDC pHVar10;
  int *in_FS_OFFSET;
  undefined1 uVar11;
  byte bVar12;
  undefined4 auStackY_188c [1489];
  undefined1 *puVar13;
  undefined4 uVar14;
  int iVar15;
  undefined4 uVar16;
  int xSrc;
  char *pcVar17;
  int *piVar18;
  int ySrc;
  undefined4 *puVar19;
  HDC__ *hdcSrc;
  undefined4 *puVar20;
  int iVar21;
  int iVar22;
  DWORD DVar23;
  char *y1;
  undefined1 *rop;
  undefined1 auStack_fe [2];
  undefined1 local_f0 [36];
  undefined1 local_cc [16];
  int local_bc [2];
  undefined4 local_b4;
  undefined4 local_b0;
  int *local_ac;
  int local_a8;
  char local_a4 [4];
  undefined1 local_a0 [36];
  HDC__ local_7c [4];
  int local_6c [4];
  undefined4 local_5c;
  int local_58;
  int local_50;
  int local_4c;
  int *local_48 [17];
  
  bVar12 = 0;
  local_b4 = 0;
  rop = &LAB_00521d8c;
  y1 = (char *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)(auStack_fe + -10);
  local_5c = 0;
  local_50 = param_2;
  local_4c = param_1;
  if ((*(byte *)(*(int *)(param_1 + 0x38) + 0x1c) & 0x10) == 0) {
    uVar11 = 1;
    iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 100));
    FUN_004056e8(*(undefined4 *)(iVar2 + 8),s_SkinSelectItem_00521da8);
    if ((bool)uVar11) {
      local_a4[0] = '\0';
    }
    else {
      FUN_00405330(&DAT_0078cc08,s_EXTRALINE_00521dc0);
      if (DAT_0078cc0c != (int *)0x0) {
        FUN_00414340(&DAT_0078cc0c);
      }
      FUN_00405330(&DAT_0078cc04,s_Use_OnGetExtraLineData_event_00521dd4);
      local_a4[0] = '\x01';
      iVar2 = *(int *)(local_4c + 0x38);
      if (*(short *)(iVar2 + 0x62) != 0) {
        puVar20 = &DAT_0078cc04;
        puVar19 = &DAT_0078cc0c;
        pcVar17 = local_a4;
        uVar3 = FUN_0046c618(*(undefined4 *)(local_50 + 100),0);
        (**(code **)(iVar2 + 0x60))
                  (*(undefined4 *)(iVar2 + 100),uVar3,&DAT_0078cc08,pcVar17,puVar19,puVar20);
      }
      FUN_0055add8(DAT_0078cc04,0x26,&local_b4);
      FUN_00405330(&DAT_0078cc04,local_b4);
      if ((local_a4[0] == '\0') && (DAT_0078cc0c != (int *)0x0)) {
        FUN_00414340(&DAT_0078cc0c);
      }
    }
  }
  local_b0 = FUN_0046c618(*(undefined4 *)(local_50 + 100),0);
  local_a8 = param_4;
  local_ac = (int *)FUN_00515d88(param_3,param_5);
  FUN_0043b8dc(local_ac);
  FUN_004369bc();
  FUN_00407b64(0,0,param_3,local_7c,param_5);
  uVar3 = FUN_00566eac(*(undefined4 *)(local_4c + 0x38),s_MAINMENU_00521dfc);
  FUN_0051da94(local_50,0,local_bc);
  _DAT_0077ae90 = local_bc[0];
  DAT_0077ae8c = *(int *)(local_4c + 8) + local_bc[0] + *(int *)(local_4c + 0x20);
  cVar1 = FUN_005606e4(*(undefined4 *)(local_4c + 0x38),uVar3);
  if (cVar1 != '\0') {
    iVar21 = 0;
    hdcSrc = local_7c;
    FUN_00407b80(0,0,local_bc);
    piVar18 = local_bc;
    FUN_0050d55c(uVar3,s_MAINMENU_00521dfc,PTR_DAT_00786d20,0xff00ff,0xffffffff,0xffffffff,
                 *(undefined4 *)(local_4c + 0x38),local_ac);
    FUN_0055af0c(local_ac,0,0,local_a0);
    iVar15 = -0x14;
    iVar2 = thunk_FUN_0046cbc8(local_50);
    uVar4 = GetWindowLongA(*(HWND *)(iVar2 + 0x38),iVar15);
    if ((uVar4 & 0x1000) != 0x1000) {
      local_58 = FUN_00566eac(*(int *)(local_4c + 0x38),
                              *(undefined4 *)(*(int *)(*(int *)(local_4c + 0x38) + 0x68) + 4));
      if (-1 < local_58) {
        iVar2 = (**(code **)(*local_ac + 0x20))();
        iVar15 = FUN_005212a4(local_4c);
        local_48[0] = (int *)FUN_00515d88(DAT_0077ae8c,iVar2 + iVar15 * -2);
        uVar16 = 1;
        uVar14 = 0;
        uVar5 = (**(code **)(*local_48[0] + 0x20))();
        puVar13 = local_cc;
        uVar6 = (**(code **)(*local_48[0] + 0x2c))();
        FUN_00407b64(0,0,uVar6,puVar13,uVar5);
        puVar13 = local_cc;
        iVar2 = FUN_0052131c(local_4c,&local_b0);
        iVar15 = FUN_005212a4(local_4c);
        iVar2 = iVar2 + iVar15;
        uVar5 = FUN_005212a4(local_4c);
        FUN_00407b80(iVar2,uVar5,local_bc,puVar13);
        FUN_0050e9fc(local_58,*(undefined4 *)(*(int *)(*(int *)(local_4c + 0x38) + 0x68) + 4),
                     local_a0,0xffffffff,0xffffffff,*(undefined4 *)(local_4c + 0x38),local_48[0],
                     local_bc,puVar13,uVar14,uVar16);
        FUN_0043b8dc(local_48[0]);
        FUN_00436ed0();
        (**(code **)(*local_48[0] + 0x20))();
        iVar2 = (**(code **)(*local_48[0] + 0x2c))();
        iVar15 = FUN_005212a4(local_4c);
        iVar7 = FUN_0052131c(local_4c,&local_b0);
        iVar8 = FUN_005212a4(local_4c);
        iVar7 = iVar7 + iVar8;
        FUN_0043b8dc(local_ac);
        pHVar9 = (HDC)FUN_00436ed0();
        BitBlt(pHVar9,iVar7,iVar15,iVar2,(int)piVar18,hdcSrc,iVar21,(int)y1,(DWORD)rop);
        FUN_00414340(local_48);
      }
    }
    local_58 = FUN_00566f04(*(undefined4 *)(local_4c + 0x38),uVar3,s_MAINMENU_00521dfc);
    cVar1 = FUN_005606c0(*(undefined4 *)(local_4c + 0x38),local_58);
    piVar18 = local_ac;
    if (cVar1 != '\0') {
      uVar6 = 0;
      uVar5 = 0;
      FUN_0055af0c(local_ac,0,0,local_f0);
      FUN_00523da0(piVar18,local_7c,local_f0,uVar5,uVar6);
    }
    if ((*(char *)(*(int *)(*(int *)(local_4c + 0x38) + 0x68) + 8) != '\0') && (local_a4[0] != '\0')
       ) {
      local_58 = FUN_00566eac(*(int *)(local_4c + 0x38),DAT_0078cc08);
      if (-1 < local_58) {
        iVar2 = (**(code **)(*local_ac + 0x20))();
        iVar15 = FUN_005212a4(local_4c);
        local_48[0] = (int *)FUN_00515d88(*(undefined4 *)
                                           (*(int *)(*(int *)(local_4c + 0x38) + 0x68) + 0xc),
                                          iVar2 + iVar15 * -2);
        (**(code **)(*local_48[0] + 0x20))();
        piVar18 = local_6c;
        uVar5 = (**(code **)(*local_48[0] + 0x2c))();
        FUN_00407b64(0,0,uVar5,piVar18);
        uVar14 = 0;
        piVar18 = local_6c;
        uVar5 = FUN_005212a4(local_4c);
        uVar6 = FUN_005212a4(local_4c);
        FUN_00407b80(uVar6,uVar5,local_bc,piVar18,uVar14);
        FUN_0050e9fc(local_58,DAT_0078cc08,local_a0,0xffffffff,0xffffffff,
                     *(undefined4 *)(local_4c + 0x38),local_48[0],local_bc,piVar18,uVar14);
        if (DAT_0078cc0c != (int *)0x0) {
          (**(code **)(*DAT_0078cc0c + 0x20))();
          iVar2 = (**(code **)(*local_48[0] + 0x20))();
          iVar15 = (**(code **)(*DAT_0078cc0c + 0x20))();
          iVar15 = (iVar2 + -0xc) - iVar15;
          iVar2 = (**(code **)(*local_48[0] + 0x2c))();
          iVar21 = (**(code **)(*DAT_0078cc0c + 0x2c))();
          iVar7 = iVar2 - iVar21 >> 1;
          if (iVar7 < 0) {
            iVar7 = iVar7 + (uint)((iVar2 - iVar21 & 1U) != 0);
          }
          uVar5 = FUN_0043b8dc(local_48[0]);
          FUN_00436824(uVar5,iVar7,iVar15);
        }
        if (DAT_0078cc04 != 0) {
          FUN_005213d4(0xfffff574);
          uVar5 = FUN_0043b8dc(local_48[0]);
          iVar15 = FUN_00436d28(uVar5,DAT_0078cc04);
          iVar2 = FUN_0043b8dc(local_48[0]);
          FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
          (**(code **)(*local_48[0] + 0x20))();
          iVar2 = DAT_0078cc04;
          iVar21 = FUN_0055aa54(local_6c,0);
          iVar7 = iVar21 - iVar15 >> 1;
          if (iVar7 < 0) {
            iVar7 = iVar7 + (uint)((iVar21 - iVar15 & 1U) != 0);
          }
          iVar7 = iVar7 + local_6c[0];
          uVar5 = FUN_0043b8dc(local_48[0]);
          FUN_00436c28(uVar5,local_6c,iVar7,iVar2);
        }
        DVar23 = 0xcc0020;
        iVar22 = 0;
        iVar8 = 0;
        FUN_0043b8dc(local_48[0]);
        pHVar9 = (HDC)FUN_00436ed0();
        iVar2 = (**(code **)(*local_48[0] + 0x20))();
        iVar15 = (**(code **)(*local_48[0] + 0x2c))();
        iVar21 = FUN_005212a4(local_4c);
        iVar7 = FUN_005212a4(local_4c);
        FUN_0043b8dc(local_ac);
        pHVar10 = (HDC)FUN_00436ed0();
        BitBlt(pHVar10,iVar7,iVar21,iVar15,iVar2,pHVar9,iVar8,iVar22,DVar23);
        FUN_00414340(local_48);
      }
      if (DAT_0078cc0c != (int *)0x0) {
        FUN_00414340(&DAT_0078cc0c);
      }
    }
    if (PTR_DAT_00787768[0xd] != '\0') {
      iVar2 = thunk_FUN_0046cbc8(local_50);
      if (*(char *)(iVar2 + 0x30) != '\0') {
        DVar23 = 0xcc0020;
        iVar2 = (**(code **)(*local_ac + 0x20))();
        iVar15 = (**(code **)(*local_ac + 0x2c))();
        ySrc = 0;
        xSrc = 0;
        FUN_0043b8dc(local_ac);
        pHVar9 = (HDC)FUN_00436ed0();
        iVar21 = (**(code **)(*local_ac + 0x20))();
        iVar7 = (**(code **)(*local_ac + 0x2c))();
        iVar7 = -iVar7;
        iVar22 = 0;
        iVar8 = (**(code **)(*local_ac + 0x2c))();
        FUN_0043b8dc(local_ac);
        pHVar10 = (HDC)FUN_00436ed0();
        StretchBlt(pHVar10,iVar8,iVar22,iVar7,iVar21,pHVar9,xSrc,ySrc,iVar15,iVar2,DVar23);
      }
    }
    FUN_00406a34(local_4c + 0x30,PTR_DAT_004ae350,1);
    y1 = s_BORDERSMASK_00521e10;
    iVar2 = FUN_00566f04(*(undefined4 *)(local_4c + 0x38),uVar3,s_MAINMENU_00521dfc);
    cVar1 = FUN_005606c0(*(undefined4 *)(local_4c + 0x38),iVar2);
    if (cVar1 != '\0') {
      uVar6 = 0;
      uVar5 = 0;
      uVar3 = (**(code **)(*local_ac + 0x2c))();
      FUN_0050cc4c(local_4c + 0x30,uVar3,*(int *)(*(int *)(local_4c + 0x38) + 0x788c) + iVar2 * 0x38
                   ,uVar5,uVar6);
      iVar15 = (**(code **)(*local_ac + 0x20))();
      iVar15 = iVar15 - *(short *)(*(int *)(*(int *)(local_4c + 0x38) + 0x788c) + 0x32 +
                                  iVar2 * 0x38);
      uVar5 = 1;
      uVar3 = (**(code **)(*local_ac + 0x2c))();
      FUN_0050cc4c(local_4c + 0x30,uVar3,*(int *)(*(int *)(local_4c + 0x38) + 0x788c) + iVar2 * 0x38
                   ,uVar5,iVar15);
    }
    if (param_4 != 0) {
      FUN_0052112c(local_4c,param_4,local_ac);
    }
  }
  FUN_0043b8dc(local_ac);
  FUN_00436da4();
  iVar2 = FUN_00406858(DAT_0078cc00);
  FUN_00406a34(&DAT_0078cc00,PTR_DAT_0051d96c,1,iVar2 + 1);
  iVar2 = FUN_00406858(DAT_0078cc00);
  puVar19 = (undefined4 *)(DAT_0078cc00 + -0x10 + iVar2 * 0x10);
  puVar20 = puVar19 + (uint)bVar12 * -2 + 1;
  *puVar19 = local_b0;
  *puVar20 = *(undefined4 *)(local_a4 + (uint)bVar12 * -8 + -8);
  puVar20[(uint)bVar12 * -2 + 1] =
       *(undefined4 *)(local_a4 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + -4);
  (puVar20 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
       *(undefined4 *)
        (local_a4 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + -4 + ((uint)bVar12 * -2 + 1) * 4);
  *in_FS_OFFSET = (int)y1;
  FUN_004052dc(&local_b4,y1,local_48 + 0x11);
  return;
}

