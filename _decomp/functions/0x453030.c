// rea decompile_all
// name: FUN_00453030
// address: 0x453030
// body: available
// range: 0x453030-0x45359e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45305c (push 0x45359f followed by fs-segment stack chaining); handler 0x45359f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00453030(undefined4 param_1,byte param_2,ushort param_3)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  LPCSTR pCVar7;
  HDC pHVar8;
  HICON pHVar9;
  uint uVar10;
  int *piVar11;
  LONG LVar12;
  undefined **ppuVar13;
  int *in_FS_OFFSET;
  bool bVar14;
  int iVar15;
  tagRECT *ptVar16;
  int iVar17;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  int iStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  tagRECT local_60;
  int *local_50;
  undefined **local_4c;
  int *local_48;
  LPCSTR local_44;
  byte local_3e;
  byte local_3d;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  ushort local_b;
  byte local_9;
  undefined4 local_8;
  
  iStack_80 = (int)register0x00000010 + -4;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  puStack_84 = &LAB_0045359f;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  local_b = param_3;
  local_9 = param_2;
  local_8 = param_1;
  local_10 = (int *)FUN_00452b54(PTR_PTR_004529dc,1,*(undefined4 *)PTR_DAT_007870d0);
  (**(code **)(*local_10 + 0x70))(local_10,*(undefined1 *)(*(int *)PTR_DAT_007870d0 + 0x34));
  FUN_00474648(local_10,3);
  uVar4 = FUN_00474900(local_10);
  FUN_00436dcc(uVar4,local_10[0x1a]);
  *(undefined1 *)((int)local_10 + 0x22d) = 1;
  local_10[0x77] = (int)local_10;
  local_10[0x76] = (int)&LAB_00452be4;
  uVar4 = FUN_00474900(local_10);
  FUN_00452988(uVar4,&local_18);
  iVar15 = local_18;
  local_1c = MulDiv(8,local_18,4);
  iVar17 = local_14;
  local_20 = MulDiv(8,local_14,8);
  iVar5 = MulDiv(10,iVar15,4);
  local_24 = MulDiv(10,iVar17,8);
  local_28 = MulDiv(0x32,iVar15,4);
  uVar10 = 0;
  piVar11 = &DAT_0078ae3c;
  local_4c = &PTR_PTR_00776ce4;
  do {
    bVar14 = (byte)uVar10 < 0xf;
    if ((byte)uVar10 < 0x10) {
      bVar14 = (*(byte *)((int)&local_b + ((int)(uVar10 & 0x7f) >> 3)) >> (uVar10 & 7) & 1) != 0;
    }
    if (bVar14) {
      if (*piVar11 == 0) {
        FUN_0042742c(0,0,0,&local_60,0);
        uVar6 = FUN_0045c4fc(local_10);
        uVar6 = uVar6 | 0x420;
        ptVar16 = &local_60;
        iVar15 = -1;
        FUN_004077e0(*local_4c,&local_64);
        pCVar7 = (LPCSTR)FUN_0040579c(local_64);
        FUN_00474900(local_10);
        pHVar8 = (HDC)FUN_00436ed0();
        DrawTextA(pHVar8,pCVar7,iVar15,ptVar16,uVar6);
        *piVar11 = (local_60.right - local_60.left) + 8;
      }
      if (local_28 < *piVar11) {
        local_28 = *piVar11;
      }
    }
    uVar10 = uVar10 + 1;
    local_4c = local_4c + 1;
    piVar11 = piVar11 + 1;
  } while ((char)uVar10 != '\v');
  local_2c = MulDiv(0xe,local_14,8);
  local_30 = MulDiv(4,local_18,4);
  iVar17 = 0;
  uVar10 = FUN_00478294(*(undefined4 *)PTR_DAT_007876e4);
  iVar15 = (int)uVar10 >> 1;
  if (iVar15 < 0) {
    iVar15 = iVar15 + (uint)((uVar10 & 1) != 0);
  }
  SetRect(&local_60,0,0,iVar15,iVar17);
  uVar10 = FUN_0045c4fc(local_10);
  uVar10 = uVar10 | 0x450;
  ptVar16 = &local_60;
  iVar15 = FUN_0040559c(local_8);
  iVar15 = iVar15 + 1;
  pCVar7 = (LPCSTR)FUN_0040579c(local_8);
  FUN_00474900(local_10);
  pHVar8 = (HDC)FUN_00436ed0();
  DrawTextA(pHVar8,pCVar7,iVar15,ptVar16,uVar10);
  local_44 = *(LPCSTR *)(&DAT_00776ca4 + (uint)local_9 * 4);
  local_34 = local_60.bottom;
  LVar12 = local_60.right;
  if ((local_44 != (LPCSTR)0x0) && (LVar12 = local_60.right + iVar5 + 0x20, local_60.bottom < 0x20))
  {
    local_34 = 0x20;
  }
  iVar15 = 0;
  uVar10 = 0;
  do {
    bVar14 = (byte)uVar10 < 0xf;
    if ((byte)uVar10 < 0x10) {
      bVar14 = (*(byte *)((int)&local_b + ((int)(uVar10 & 0x7f) >> 3)) >> (uVar10 & 7) & 1) != 0;
    }
    if (bVar14) {
      iVar15 = iVar15 + 1;
    }
    uVar10 = uVar10 + 1;
  } while ((char)uVar10 != '\v');
  iVar17 = 0;
  if (iVar15 != 0) {
    iVar17 = local_28 * iVar15 + (iVar15 + -1) * local_30;
  }
  iVar15 = FUN_0043db50(LVar12,iVar17);
  FUN_00473c68(local_10,iVar15 + local_1c * 2);
  FUN_00473c98(local_10,local_34 + local_2c + local_24 + local_20 * 2);
  uVar10 = FUN_00478294(*(undefined4 *)PTR_DAT_007876e4);
  iVar15 = (int)uVar10 >> 1;
  if (iVar15 < 0) {
    iVar15 = iVar15 + (uint)((uVar10 & 1) != 0);
  }
  iVar5 = local_10[0x12] >> 1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + (uint)((local_10[0x12] & 1U) != 0);
  }
  FUN_00459920(local_10,iVar15 - iVar5);
  uVar10 = FUN_00478288(*(undefined4 *)PTR_DAT_007876e4);
  iVar15 = (int)uVar10 >> 1;
  if (iVar15 < 0) {
    iVar15 = iVar15 + (uint)((uVar10 & 1) != 0);
  }
  iVar5 = local_10[0x13] >> 1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + (uint)((local_10[0x13] & 1U) != 0);
  }
  FUN_00459944(local_10,iVar15 - iVar5);
  if (local_9 == 4) {
    FUN_0047a3f8(*(undefined4 *)PTR_DAT_007870d0,&local_6c);
    FUN_0045a1e0(local_10,local_6c);
  }
  else {
    FUN_004077e0((&PTR_PTR_00776c90)[local_9],&local_68);
    FUN_0045a1e0(local_10,local_68);
  }
  if (local_44 != (LPCSTR)0x0) {
    piVar11 = (int *)FUN_00450f60(PTR_LAB_0044fa4c,1,local_10);
    (**(code **)(*piVar11 + 0x18))(piVar11,s_Image_004535b8);
    (**(code **)(*piVar11 + 0x68))(piVar11,local_10);
    pHVar9 = LoadIconA((HINSTANCE)0x0,local_44);
    uVar4 = FUN_00438e68(piVar11[0x5a]);
    FUN_0043d30c(uVar4,pHVar9);
    (**(code **)(*piVar11 + 0x84))(piVar11,local_1c,local_20,0x20,0x20);
  }
  piVar11 = (int *)FUN_004495d8(PTR_PTR_00443954,1,local_10);
  local_10[0xbe] = (int)piVar11;
  (**(code **)(*piVar11 + 0x18))(piVar11,s_Message_004535c8);
  (**(code **)(*piVar11 + 0x68))(piVar11,local_10);
  FUN_00449ab0(piVar11,1);
  FUN_0045a1e0(piVar11,local_8);
  FUN_00459b70(piVar11,&local_60);
  (**(code **)(*piVar11 + 0x70))(piVar11,*(undefined1 *)((int)local_10 + 0x5f));
  local_3c = (LVar12 - local_60.right) + local_1c;
  cVar2 = FUN_004045b4(piVar11);
  if (cVar2 != '\0') {
    iVar15 = FUN_00459bb4(local_10);
    local_3c = (iVar15 - local_3c) - piVar11[0x12];
  }
  (**(code **)(*piVar11 + 0x84))(piVar11,local_3c,local_20,local_60.bottom,local_60.right);
  if ((local_b & 4) == 0) {
    if ((local_b & 1) == 0) {
      local_3d = 5;
    }
    else {
      local_3d = 0;
    }
  }
  else {
    local_3d = 2;
  }
  if ((local_b & 8) == 0) {
    if ((local_b & 2) == 0) {
      local_3e = 2;
    }
    else {
      local_3e = 1;
    }
  }
  else {
    local_3e = 3;
  }
  iVar15 = FUN_00459bb4(local_10);
  local_38 = iVar15 - iVar17 >> 1;
  if (local_38 < 0) {
    local_38 = local_38 + (uint)((iVar15 - iVar17 & 1U) != 0);
  }
  uVar10 = 0;
  local_4c = &PTR_PTR_00776cb8;
  ppuVar13 = &PTR_PTR_00776ce4;
  local_50 = &DAT_00776d10;
  iVar15 = local_60.bottom;
  do {
    bVar3 = (byte)uVar10;
    bVar14 = bVar3 < 0xf;
    if (bVar3 < 0x10) {
      bVar14 = (*(byte *)((int)&local_b + ((int)(uVar10 & 0x7f) >> 3)) >> (uVar10 & 7) & 1) != 0;
    }
    if (bVar14) {
      local_48 = (int *)FUN_0044cef0(PTR_PTR_00446838,1,local_10);
      (**(code **)(*local_48 + 0x18))(local_48,*local_4c);
      (**(code **)(*local_48 + 0x68))(local_48,local_10);
      FUN_004077e0(*ppuVar13,&local_70);
      FUN_0045a1e0(local_48,local_70);
      local_48[0x85] = *local_50;
      if (bVar3 == local_3d) {
        FUN_0044cfd0(local_48,1);
      }
      if (bVar3 == local_3e) {
        *(undefined1 *)((int)local_48 + 0x211) = 1;
      }
      (**(code **)(*local_48 + 0x84))
                (local_48,local_38,local_34 + local_20 + local_24,local_2c,local_28);
      local_38 = local_38 + local_28 + local_30;
      if (bVar3 == 10) {
        local_48[0x49] = (int)local_10;
        local_48[0x48] = (int)&LAB_00452bcc;
      }
    }
    puVar1 = puStack_88;
    uVar10 = uVar10 + 1;
    local_50 = local_50 + 1;
    ppuVar13 = ppuVar13 + 1;
    local_4c = local_4c + 1;
  } while ((char)uVar10 != '\v');
  *in_FS_OFFSET = iVar15;
  puStack_88 = &LAB_004535a6;
  FUN_00405300(&local_70,4,puVar1);
  return;
}

