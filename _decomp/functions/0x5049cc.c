// rea decompile_all
// name: FUN_005049cc
// address: 0x5049cc
// body: available
// range: 0x5049cc-0x505296 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5049f9 (push 0x505297 followed by fs-segment stack chaining); handler 0x505297 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005049cc(int *param_1,int param_2,int param_3,HDC param_4)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  uint uVar9;
  HDC pHVar10;
  uint uVar11;
  undefined4 uVar12;
  undefined4 *in_FS_OFFSET;
  int aiStackY_18d8 [1503];
  HGDIOBJ h;
  undefined4 *cy;
  HDC__ *hdcSrc;
  tagRECT *ptVar13;
  int iVar14;
  int iVar15;
  DWORD rop;
  undefined4 uStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined4 local_108;
  undefined1 local_104 [8];
  undefined4 local_fc;
  undefined4 auStack_f8 [3];
  HDC__ local_e9;
  undefined4 local_e5;
  undefined4 local_d9 [4];
  undefined1 local_c9 [16];
  int local_b9 [2];
  int local_b1;
  undefined1 local_a9 [24];
  undefined4 local_91;
  undefined4 local_8d;
  byte local_89;
  undefined1 local_88 [4];
  int local_84;
  int local_80;
  undefined4 local_78;
  undefined4 auStack_74 [4];
  tagRECT local_64;
  tagRECT local_54;
  int local_44;
  int local_40 [3];
  HGDIOBJ local_34;
  char local_2d;
  uint local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int *local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  bVar3 = 0;
  puStack_118 = (undefined1 *)(local_40 + 0xf);
  local_108 = 0;
  local_18 = 0;
  local_28 = 0;
  puStack_11c = &LAB_00505297;
  uStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_120;
  piVar8 = local_40 + 0xf;
  local_c = param_3;
  local_8 = param_2;
  if ((param_2 == -1) || (piVar8 = local_40 + 0xf, *(char *)(param_1[0xa2] + 0x28) != '\0'))
  goto LAB_0050526e;
  local_2d = FUN_005081c4(param_1,param_2,0);
  piVar4 = (int *)FUN_00490fa4(param_1,local_8);
  piVar8 = (int *)puStack_118;
  if (((*(byte *)(piVar4 + 7) & 8) != 0) || ((char)piVar4[0x84] == '\0')) goto LAB_0050526e;
  ptVar13 = &local_54;
  uVar5 = FUN_00490638(piVar4);
  if ((local_c == 2) && (local_2d == '\0')) {
    uVar12 = 1;
  }
  else {
    uVar12 = 0;
  }
  FUN_00505984(param_1,uVar5,uVar12,ptVar13);
  if ((local_c != 0) && (piVar8 = (int *)puStack_118, local_54.left < 0)) goto LAB_0050526e;
  cVar2 = FUN_00407c0c(&local_54);
  piVar8 = (int *)puStack_118;
  if (cVar2 != '\0') goto LAB_0050526e;
  iVar6 = FUN_0056d940(param_1[0xa2]);
  piVar8 = (int *)puStack_118;
  if (*(int *)(iVar6 + 0x78bc) < 0) goto LAB_0050526e;
  local_14 = local_c;
  if (local_2d == '\0') {
    if (*(char *)((int)param_1 + 0x225) == '\0') {
      if (piVar4[0x8b] == 0) {
        local_10 = *(int *)(iVar6 + 0x78a4 +
                           (uint)(byte)PTR_DAT_00787788[*(byte *)((int)param_1 + 0x226)] * 0x18);
        FUN_00405374(&local_18,
                     *(undefined4 *)
                      (iVar6 + 0x78b8 +
                      (uint)(byte)PTR_DAT_00787788[*(byte *)((int)param_1 + 0x226)] * 0x18));
      }
      else {
        FUN_00405374(&local_18,piVar4[0x8b]);
        local_10 = FUN_00566eac(iVar6,local_18);
      }
    }
    else if (*(char *)((int)param_1 + 0x225) == '\x01') {
      if (piVar4[0x8b] == 0) {
        FUN_00405374(&local_18,s_BUTTON_005052e8);
      }
      else {
        FUN_00405374(&local_18,piVar4[0x8b]);
      }
      local_10 = FUN_00566eac(iVar6,local_18);
    }
    else {
      if (piVar4[0x8b] == 0) {
        FUN_00405374(&local_18,s_TOOLBUTTON_005052f8);
      }
      else {
        FUN_00405374(&local_18,piVar4[0x8b]);
      }
      local_10 = FUN_00566eac(iVar6,local_18);
    }
  }
  else {
    if (piVar4[0x8b] == 0) {
      FUN_00405374(&local_18,s_MENUBTN_005052b0);
      local_10 = FUN_00566eac(iVar6,local_18);
    }
    else {
      FUN_00405374(&local_18,piVar4[0x8b]);
      local_10 = FUN_00566eac(iVar6,local_18);
    }
    if (local_10 < 0) {
      if ((char)piVar4[0x8c] == '\x01') {
        FUN_00405374(&local_18,s_MENUITEM_005052c0);
      }
      else {
        FUN_00405374(&local_18,s_SPEEDBUTTON_005052d4);
      }
      local_10 = FUN_00566eac(iVar6,local_18);
    }
    if (*(byte *)((int)param_1 + 0x226) < 2) {
      InflateRect(&local_54,-3,-1);
    }
    else {
      InflateRect(&local_54,-1,-3);
    }
  }
  local_44 = local_54.left;
  local_40[(uint)bVar3 * -2] = local_40[(uint)bVar3 * -2 + -4];
  local_40[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 1] =
       local_40[(uint)bVar3 * -2 + (uint)bVar3 * -2 + -3];
  (local_40 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 1)[(uint)bVar3 * -2 + 1] =
       (local_40 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + -3)[(uint)bVar3 * -2 + 1];
  FUN_0045a1b0(piVar4,&local_28);
  if (*(int *)(*(int *)(iVar6 + 0x7888) + 0x9c) == 0) {
    FUN_0056cd04(param_1[0xa2],local_88);
  }
  else {
    FUN_0055af0c(*(undefined4 *)(param_1[0xa2] + 0x4c),0,0,local_88);
  }
  FUN_00407b64(0,0,0,&local_fc,0);
  local_78 = local_fc;
  auStack_74[(uint)bVar3 * -2] = auStack_f8[(uint)bVar3 * -2];
  auStack_74[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 1] =
       auStack_f8[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 1];
  (auStack_74 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 1)[(uint)bVar3 * -2 + 1] =
       (auStack_f8 + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 1)[(uint)bVar3 * -2 + 1];
  uVar5 = FUN_0055aa68(&local_54,0);
  uVar12 = FUN_0055aa54(&local_54,0);
  local_1c = (int *)FUN_00515d88(uVar12,uVar5);
  uVar5 = (**(code **)(*local_1c + 0x20))();
  ptVar13 = &local_64;
  uVar12 = (**(code **)(*local_1c + 0x2c))();
  FUN_00407b64(0,0,uVar12,ptVar13,uVar5);
  iVar7 = FUN_0043b8dc(local_1c);
  (**(code **)(**(int **)(iVar7 + 0xc) + 8))(*(int **)(iVar7 + 0xc),param_1[0x1a]);
  if (*(char *)((int)param_1 + 0x2ad) != '\0') {
    piVar8 = (int *)FUN_00505448(param_1);
    if (piVar4 == piVar8) {
      iVar7 = FUN_0043b8dc(local_1c);
      bVar3 = FUN_00436020(*(undefined4 *)(iVar7 + 0xc));
      uVar9 = (uint)(bVar3 | DAT_00505304);
      iVar7 = FUN_0043b8dc(local_1c);
      FUN_0043602c(*(undefined4 *)(iVar7 + 0xc),uVar9);
    }
  }
  iVar7 = FUN_0043b8dc(local_1c);
  FUN_00436648(*(undefined4 *)(iVar7 + 0x14),1);
  if (local_10 != -1) {
    iVar7 = *(int *)(*(int *)(iVar6 + 0x7894) + 8 + local_10 * 300);
    if (iVar7 <= local_14) {
      local_14 = iVar7 + -1;
    }
    iVar7 = FUN_0043b8dc(local_1c);
    FUN_00435d60(*(undefined4 *)(iVar7 + 0xc),
                 *(undefined4 *)
                  (*(int *)(iVar6 + 0x7894) + local_10 * 300 + 0x10 + (uint)(0 < local_c) * 0x38));
  }
  if (*(int *)(*(int *)(iVar6 + 0x7888) + 0x9c) == 0) {
    local_84 = local_84 + param_1[0x10];
    local_80 = local_80 + param_1[0x11];
  }
  uVar5 = 1;
  ptVar13 = &local_64;
  iVar7 = local_14;
  FUN_00407b80(local_54.left,local_54.top,local_104,ptVar13,local_14,1);
  FUN_0050e9fc(local_10,local_18,local_88,0xffffffff,0xffffffff,iVar6,local_1c,local_104,ptVar13,
               iVar7,uVar5);
  iVar7 = *(int *)(*(int *)(iVar6 + 0x7888) + 0x9c);
  if (0 < iVar7) {
    InflateRect(&local_64,iVar7 * -2,0);
  }
  if (*(char *)((int)param_1 + 0x21a) == '\0') {
    local_2c = 0x24;
    cVar2 = FUN_0045a80c(param_1);
    if (cVar2 != '\0') {
      local_2c = local_2c | 0x20100;
    }
    local_34 = (HGDIOBJ)0x0;
    if ((((byte)(*(char *)((int)param_1 + 0x226) - 2U) < 2) && ((char)param_1[0xab] == '\0')) ||
       ((*(byte *)((int)param_1 + 0x226) < 2 && ((char)param_1[0xab] != '\0')))) {
      iVar7 = FUN_0043b8dc(local_1c);
      uVar5 = *(undefined4 *)(iVar7 + 0xc);
      FUN_0043b8dc(local_1c);
      uVar12 = FUN_00436ed0();
      local_34 = (HGDIOBJ)FUN_0050b7c4(uVar12,uVar5,0xfffff574);
    }
    ptVar13 = &local_64;
    iVar14 = CONCAT31((int3)((uint)local_c >> 8),local_2d);
    hdcSrc = &local_e9;
    iVar7 = local_c;
    uVar5 = FUN_0043b8dc(local_1c);
    FUN_005093a4(param_1,uVar5,piVar4);
    cVar2 = FUN_00407c0c(&local_e9);
    if (cVar2 == '\0') {
      cVar2 = FUN_00404544(param_1[0x85],PTR_PTR_004d274c);
      if ((cVar2 == '\0') || (*(char *)(*(int *)(iVar6 + 0x80) + 6) == '\0')) {
        iVar15 = piVar4[0x82];
        uVar12 = 1;
        uVar5 = FUN_0043b8dc(local_1c);
        FUN_00467e90(param_1[0x85],uVar5,local_e9.unused,uVar12,iVar15,local_e5);
      }
      else {
        if (local_c == 0) {
          if (local_10 == -1) {
            uVar5 = 0xff00000f;
          }
          else {
            uVar5 = *(undefined4 *)(*(int *)(iVar6 + 0x7894) + 0xc + local_10 * 300);
          }
        }
        else {
          uVar5 = 0x1fffffff;
        }
        FUN_004d2928(param_1[0x85],local_1c,local_e9.unused,local_104,
                     CONCAT31((int3)((uint)uVar5 >> 8),(char)param_1[0xb6]),1,0,uVar5,0,piVar4[0x82]
                     ,local_e5);
      }
    }
    if (local_b9[0] == local_b1) {
      local_2c = local_2c | 0x8000;
    }
    if (local_34 == (HGDIOBJ)0x0) {
      cy = local_d9;
      uVar11 = (uint)(0 < local_c);
      uVar12 = 0;
      iVar15 = local_10;
      uVar9 = local_2c;
      uVar5 = FUN_0040579c(local_28);
      FUN_005234e0(local_1c,uVar5,1,uVar12,iVar6,uVar11,iVar15,uVar9);
    }
    else {
      cy = &local_108;
      uVar5 = FUN_0055aa68(local_d9,0);
      uVar12 = FUN_0043b8dc(local_1c);
      FUN_00510d00(uVar12,local_28,uVar5);
      FUN_00405374(&local_28,local_108);
      uVar5 = local_28;
      uVar12 = FUN_0043b8dc(local_1c);
      FUN_00510e30(uVar12,local_d9,local_91,uVar5,local_8d);
      h = local_34;
      FUN_0043b8dc(local_1c);
      pHVar10 = (HDC)FUN_00436ed0();
      SelectObject(pHVar10,h);
    }
    cVar2 = FUN_00407c0c(local_a9);
    if (cVar2 == '\0') {
      iVar6 = FUN_0043b8dc(local_1c);
      FUN_0043624c(*(undefined4 *)(iVar6 + 0x10),0xff000006);
      iVar6 = FUN_0043b8dc(local_1c);
      FUN_0043652c(*(undefined4 *)(iVar6 + 0x14),0xff00000f);
      iVar6 = FUN_0043b8dc(local_1c);
      FUN_00436648(*(undefined4 *)(iVar6 + 0x14),1);
      uVar5 = FUN_0043b8dc(local_1c);
      FUN_004368d0(uVar5,local_a9);
    }
    cVar2 = FUN_00407c0c(local_c9);
    if (cVar2 == '\0') {
      iVar6 = (uint)(param_1[0xa9] == local_8) + (uint)(param_1[0xaa] == local_8);
      FUN_0043b8dc(local_1c);
      uVar5 = FUN_00436ed0();
      FUN_00507c68(param_1,uVar5,local_c9,iVar6);
    }
    cVar2 = FUN_00407c0c(local_b9);
    if (cVar2 == '\0') {
      uVar9 = (uint)local_89;
      iVar6 = FUN_0043b8dc(local_1c);
      uVar5 = *(undefined4 *)(*(int *)(iVar6 + 0xc) + 0x18);
      uVar12 = FUN_0043b8dc(local_1c);
      FUN_0050b554(uVar12,uVar5,local_b9,uVar9);
    }
    cVar2 = (**(code **)(*piVar4 + 0x50))();
    if (cVar2 == '\0') {
LAB_00505140:
      FUN_005128fc(local_1c,0,0,0xff00ff,*(undefined4 *)PTR_DAT_007874e8,
                   *(undefined4 *)(PTR_DAT_007874e8 + 4),&local_54,
                   *(undefined4 *)(param_1[0xa2] + 0x4c));
    }
    else {
      cVar2 = (**(code **)(*param_1 + 0x50))();
      if (cVar2 == '\0') goto LAB_00505140;
    }
    FUN_0043b8dc(local_1c);
    FUN_00436ed0();
    (**(code **)(*local_1c + 0x20))();
    iVar6 = (**(code **)(*local_1c + 0x2c))();
    BitBlt(param_4,local_44,local_40[0],iVar6,(int)cy,hdcSrc,iVar14,iVar7,(DWORD)ptVar13);
  }
  else if (*(short *)((int)param_1 + 0x25a) != 0) {
    rop = 0xcc0020;
    iVar15 = 0;
    iVar14 = 0;
    FUN_0043b8dc(local_1c);
    pHVar10 = (HDC)FUN_00436ed0();
    iVar6 = (**(code **)(*local_1c + 0x20))();
    iVar7 = (**(code **)(*local_1c + 0x2c))();
    BitBlt(param_4,local_44,local_40[0],iVar7,iVar6,pHVar10,iVar14,iVar15,rop);
    local_24 = FUN_00436ed0(param_1[0x82]);
    FUN_00436f50(param_1[0x82],param_4);
    pHVar10 = (HDC)FUN_00436ed0(param_1[0x82]);
    local_20 = SaveDC(pHVar10);
    piVar8 = &local_44;
    uVar5 = CONCAT31((int3)((uint)piVar8 >> 8),local_c != 0);
    uVar12 = FUN_00490638(piVar4);
    (*(code *)param_1[0x96])(param_1[0x97],param_1,uVar12,uVar5,piVar8);
    iVar6 = local_20;
    pHVar10 = (HDC)FUN_00436ed0(param_1[0x82]);
    RestoreDC(pHVar10,iVar6);
    FUN_00436f50(param_1[0x82],local_24);
  }
  FUN_00414340(&local_1c);
  piVar8 = (int *)puStack_118;
LAB_0050526e:
  puStack_118 = (undefined1 *)piVar8;
  puVar1 = puStack_118;
  *in_FS_OFFSET = uStack_120;
  puStack_118 = &LAB_0050529e;
  puStack_11c = (undefined1 *)0x505286;
  FUN_004052dc(&local_108,uStack_120,puVar1);
  puStack_11c = (undefined1 *)0x50528e;
  FUN_004052dc(&local_28);
  puStack_11c = (undefined1 *)0x505296;
  FUN_004052dc(&local_18);
  return;
}

