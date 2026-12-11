// rea decompile_all
// name: FUN_00520454
// address: 0x520454
// body: available
// range: 0x520454-0x5204ba inclusive
// range: 0x5204c7-0x520bbe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x520495 (push 0x5204bb followed by fs-segment stack chaining); handler 0x5204bb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00520454(int param_1,int param_2,int param_3,ushort param_4,int *param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  HWND pHVar6;
  int *piVar7;
  int iVar8;
  HDC hdcSrc;
  int iVar9;
  HDC hdc;
  uint uVar10;
  undefined4 *in_FS_OFFSET;
  byte bVar11;
  int aiStackY_1860 [17];
  int aiStackY_1819 [491];
  int aiStackY_106c [17];
  int aiStackY_1025 [981];
  int x1;
  undefined1 *puVar12;
  int y1;
  undefined4 uVar13;
  DWORD rop;
  int *piStack_a4;
  undefined1 local_8c [4];
  int local_88;
  int local_84;
  int local_80 [3];
  undefined1 local_74 [39];
  int local_4d;
  int local_49;
  int local_45;
  int local_3d;
  int local_39 [3];
  byte local_2d;
  int *local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int iStack_c;
  undefined4 uStack_8;
  
  bVar11 = 0;
  puVar12 = (undefined1 *)((int)local_39 + 0x35);
  local_14 = *param_5;
  local_10 = param_5[1];
  iStack_c = param_5[2];
  uStack_8 = param_5[3];
  if ((param_1 != 0) && (*(int *)(param_1 + 0x38) != 0)) {
    piStack_a4 = (int *)*in_FS_OFFSET;
    *in_FS_OFFSET = &piStack_a4;
    local_28 = param_2;
    local_1c = param_3;
    local_18 = param_1;
    iVar2 = thunk_FUN_0046cbc8(param_2);
    iVar2 = FUN_0051c9dc(*(undefined4 *)(iVar2 + 0x38),4,0);
    *in_FS_OFFSET = piStack_a4;
    if ((iVar2 == 0) && (DAT_0078cbf8 != 0)) {
      iVar2 = DAT_0078cbf8;
    }
    if ((iVar2 != 0) && (*(int *)(*(int *)(iVar2 + 0xc0) + 0x4c) != 0)) {
      uVar3 = FUN_0055aa68(&local_14,1,puVar12);
      uVar4 = FUN_0055aa54(&local_14,1);
      local_2c = (int *)FUN_00515d88(uVar4,uVar3);
      (**(code **)(*local_2c + 0x20))();
      piStack_a4 = (int *)0x520525;
      uVar3 = (**(code **)(*local_2c + 0x2c))();
      piStack_a4 = (int *)0x520530;
      FUN_00407b64(0,0,uVar3);
      FUN_0055af0c(*(undefined4 *)(iVar2 + 0x260),0,0);
      iVar5 = FUN_0043b8dc(*(undefined4 *)(*(int *)(iVar2 + 0xc0) + 0x4c));
      if (iVar5 == local_1c) {
        if (*(int *)(iVar2 + 0x280) == 0) {
          iVar5 = -0x10;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar2 + 0x264));
          piStack_a4 = (int *)0x520596;
          uVar10 = GetWindowLongA(pHVar6,iVar5);
          if ((uVar10 & 0xc00000) == 0xc00000) {
            uVar3 = FUN_00460b1c(*(undefined4 *)(iVar2 + 0x264));
            iVar5 = FUN_00530800(uVar3,*(undefined4 *)(iVar2 + 0x280),0);
            iVar8 = FUN_00530868(*(undefined4 *)(iVar2 + 0x264));
            local_24 = (local_10 - iVar8) - iVar5;
          }
          else {
            local_24 = 0;
          }
        }
        else {
          iVar5 = FUN_00532494(iVar2,1);
          iVar5 = local_10 - iVar5;
          FUN_0053d1fc(iVar2,&local_84);
          local_24 = iVar5 - local_80[0];
        }
        uVar3 = FUN_00460b1c(*(undefined4 *)(iVar2 + 0x264));
        iVar5 = FUN_00530800(uVar3,*(undefined4 *)(iVar2 + 0x280),1);
        FUN_0053d1fc(iVar2,&local_84);
        local_20 = (local_14 - local_84) - iVar5;
      }
      else {
        if (*(int *)(iVar2 + 0x280) == 0) {
          iVar5 = -0x10;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar2 + 0x264));
          piStack_a4 = (int *)0x520655;
          uVar10 = GetWindowLongA(pHVar6,iVar5);
          if ((uVar10 & 0xc00000) == 0xc00000) {
            uVar3 = FUN_00460b1c(*(undefined4 *)(iVar2 + 0x264));
            iVar5 = FUN_00530800(uVar3,*(undefined4 *)(iVar2 + 0x280),0);
            iVar8 = FUN_00530868(*(undefined4 *)(iVar2 + 0x264));
            iVar8 = local_10 - iVar8;
            iVar9 = FUN_0053092c(*(undefined4 *)(iVar2 + 0x280));
            local_24 = (iVar8 + iVar9) - iVar5;
          }
          else {
            local_24 = 0;
          }
        }
        else {
          iVar5 = FUN_00532494(iVar2,1);
          iVar5 = local_10 - iVar5;
          iVar8 = FUN_0053092c(*(undefined4 *)(iVar2 + 0x280));
          local_24 = iVar5 + iVar8 + (uint)*(byte *)(iVar2 + 0x220) * 4;
        }
        uVar3 = FUN_00460b1c(*(undefined4 *)(iVar2 + 0x264));
        iVar5 = FUN_00530800(uVar3,*(undefined4 *)(iVar2 + 0x280),1);
        iVar5 = local_14 - iVar5;
        local_20 = FUN_00530968(*(undefined4 *)(iVar2 + 0x280));
        local_20 = iVar5 + local_20;
      }
      uVar3 = FUN_00566eac(*(undefined4 *)(local_18 + 0x38),s_MENUITEM_00520bc8);
      if ((*(char *)(local_28 + 0x39) == '\0') ||
         ((((param_4 & 1) == 0 && ((param_4 & 0x40) == 0)) &&
          (cVar1 = FUN_00521f70(local_18,local_28), cVar1 == '\0')))) {
        local_2d = 0;
      }
      else {
        local_2d = 1;
      }
      cVar1 = FUN_005606e4(*(undefined4 *)(local_18 + 0x38),uVar3);
      if (cVar1 != '\0') {
        piStack_a4 = &local_4d;
        FUN_00407b80(local_20,local_24,local_8c);
        FUN_0050e9fc(uVar3,s_MENUITEM_00520bc8,local_74,0xffffffff,0xffffffff,
                     *(undefined4 *)(local_18 + 0x38),local_2c,local_8c);
      }
      local_4d = 0;
      local_45 = 0;
      piVar7 = (int *)FUN_0046ca64(local_28);
      cVar1 = (**(code **)(*piVar7 + 0x1c))();
      if (cVar1 == '\0') {
        FUN_0051da94(local_28,0,local_8c);
        iVar5 = FUN_0055aa68(&local_14,0);
        local_49 = iVar5 - local_88 >> 1;
        if (local_49 < 0) {
          local_49 = local_49 + (uint)((iVar5 - local_88 & 1U) != 0);
        }
        if ((PTR_DAT_00787768[0xd] == '\0') ||
           (iVar5 = thunk_FUN_0046cbc8(local_28), *(char *)(iVar5 + 0x30) != '\x01')) {
          local_4d = 3;
        }
        else {
          iVar5 = (**(code **)(*local_2c + 0x2c))();
          piVar7 = (int *)FUN_0046ca64(local_28);
          local_4d = (**(code **)(*piVar7 + 0x2c))();
          local_4d = (iVar5 + -3) - local_4d;
        }
        piVar7 = (int *)FUN_0046ca64(local_28);
        iVar5 = (**(code **)(*piVar7 + 0x2c))();
        local_45 = iVar5 + local_4d + 3;
        if (*(char *)(local_28 + 0x39) == '\0') {
          FUN_00407c24(&local_4d,3 - local_4d,1 - local_49);
        }
        FUN_0046ca64(local_28);
        uVar3 = FUN_0043b8dc(local_2c);
        FUN_00436824(uVar3,local_4d,local_49);
      }
      else {
        iVar5 = FUN_0046c1e0(local_28);
        if ((iVar5 != 0) && (-1 < *(int *)(local_28 + 0x40))) {
          iVar5 = FUN_0055aa68(&local_14,0);
          iVar8 = FUN_0046c1e0(local_28);
          uVar10 = iVar5 - *(int *)(iVar8 + 0x30);
          local_49 = (int)uVar10 >> 1;
          if (local_49 < 0) {
            local_49 = local_49 + (uint)((uVar10 & 1) != 0);
          }
          if ((PTR_DAT_00787768[0xd] == '\0') ||
             (iVar5 = thunk_FUN_0046cbc8(local_28), *(char *)(iVar5 + 0x30) != '\x01')) {
            local_4d = 3;
          }
          else {
            iVar5 = (**(code **)(*local_2c + 0x2c))();
            iVar8 = FUN_0046c1e0(local_28);
            local_4d = (iVar5 + -3) - *(int *)(iVar8 + 0x34);
          }
          iVar5 = FUN_0046c1e0(local_28);
          local_45 = *(int *)(iVar5 + 0x34) + local_4d + 3;
          piStack_a4 = (int *)0x1;
          uVar3 = FUN_0043b8dc(local_2c);
          uVar4 = FUN_0046c1e0(local_28);
          FUN_00467e90(uVar4,uVar3,local_4d);
        }
      }
      if (DAT_0077ae78 == 0) {
        if (*(int *)(*(int *)PTR_DAT_007876e4 + 0x88) != 0) {
          iVar5 = FUN_0043b8dc(local_2c);
          (**(code **)(**(int **)(iVar5 + 0xc) + 8))
                    (*(int **)(iVar5 + 0xc),*(undefined4 *)(*(int *)PTR_DAT_007876e4 + 0x88));
        }
      }
      else {
        iVar5 = FUN_0043b8dc(local_2c);
        (**(code **)(**(int **)(iVar5 + 0xc) + 8))(*(int **)(iVar5 + 0xc),DAT_0077ae78);
      }
      thunk_FUN_0046cbc8(local_28);
      iVar5 = FUN_0051cb04();
      if (iVar5 != 0) {
        uVar3 = FUN_00436088(*(undefined4 *)(iVar5 + 0x68));
        FUN_00436090(*(undefined4 *)(local_1c + 0xc),uVar3);
      }
      if ((param_4 & 0x20) == 0) {
        iVar5 = FUN_0043b8dc(local_2c);
        FUN_0043602c(*(undefined4 *)(iVar5 + 0xc),DAT_00520bd8);
      }
      else {
        iVar5 = FUN_0043b8dc(local_2c);
        FUN_0043602c(*(undefined4 *)(iVar5 + 0xc),DAT_00520bd4);
      }
      FUN_00520428(&local_84);
      local_3d = local_84;
      local_39[(uint)bVar11 * -2] = local_80[(uint)bVar11 * -2];
      local_39[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           local_80[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      (local_39 + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1] =
           (local_80 + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
      if ((PTR_DAT_00787768[0xd] == '\0') ||
         (iVar5 = thunk_FUN_0046cbc8(local_28), *(char *)(iVar5 + 0x30) != '\x01')) {
        iVar5 = FUN_0055aa54(&local_4d,0);
        local_3d = local_3d + iVar5;
      }
      else {
        iVar5 = FUN_0055aa54(&local_4d,0);
        local_3d = local_3d - iVar5;
      }
      if (local_2c != (int *)0x0) {
        FUN_00520428(&local_84);
        FUN_00407c24(&local_3d,2 - local_84,-local_39[0]);
      }
      piVar7 = (int *)FUN_00566eac(*(undefined4 *)(local_18 + 0x38),s_MENULINE_00520be4);
      FUN_0045a80c(*(undefined4 *)(iVar2 + 0x264));
      piStack_a4 = piVar7;
      if (*(int *)(iVar2 + 0x280) == 0) {
        uVar10 = (uint)local_2d;
        uVar3 = *(undefined4 *)(local_18 + 0x38);
        uVar4 = FUN_0043b8dc(local_2c);
        uVar13 = FUN_0040579c(*(undefined4 *)(local_28 + 0x30));
        FUN_00511cb0(uVar4,uVar13,1,uVar3,uVar10);
      }
      else {
        uVar10 = (uint)local_2d;
        uVar3 = *(undefined4 *)(local_18 + 0x38);
        uVar13 = 0;
        uVar4 = FUN_0040579c(*(undefined4 *)(local_28 + 0x30));
        FUN_005234e0(local_2c,uVar4,1,uVar13,uVar3,uVar10);
      }
      if (*(short *)(local_18 + 0x2a) != 0) {
        piVar7 = &local_4d;
        uVar3 = CONCAT22((short)((uint)piVar7 >> 0x10),param_4);
        uVar13 = 3;
        uVar4 = FUN_0043b8dc(local_2c);
        (**(code **)(local_18 + 0x28))
                  (*(undefined4 *)(local_18 + 0x2c),local_28,uVar4,uVar13,uVar3,piVar7);
      }
      if (local_2c != (int *)0x0) {
        if (*(char *)(local_28 + 0x39) == '\0') {
          iVar5 = (**(code **)(*local_2c + 0x2c))();
          iVar5 = iVar5 + local_24;
          piVar7 = &local_3d;
          iVar8 = (**(code **)(*local_2c + 0x2c))();
          FUN_00407b64(local_20,local_24,iVar8 + local_20,piVar7,iVar5);
          piVar7 = &local_3d;
          FUN_00407b80(0,0,local_8c,piVar7);
          puVar12 = local_8c;
          uVar3 = FUN_004034f4();
          FUN_00512efc(local_2c,*(undefined4 *)(iVar2 + 0x260),uVar3,puVar12,piVar7);
        }
        rop = 0xcc0020;
        y1 = 0;
        x1 = 0;
        FUN_0043b8dc(local_2c);
        hdcSrc = (HDC)FUN_00436ed0();
        iVar8 = (**(code **)(*local_2c + 0x20))();
        iVar9 = (**(code **)(*local_2c + 0x2c))();
        iVar2 = local_14;
        iVar5 = local_10;
        hdc = (HDC)FUN_00436ed0(local_1c);
        BitBlt(hdc,iVar2,iVar5,iVar9,iVar8,hdcSrc,x1,y1,rop);
        FUN_00414340(&local_2c);
      }
    }
  }
  return;
}

