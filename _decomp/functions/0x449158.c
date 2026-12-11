// rea decompile_all
// name: FUN_00449158
// address: 0x449158
// body: available
// range: 0x449158-0x4494f9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x449178 (push 0x4494fa followed by fs-segment stack chaining); handler 0x4494fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00449158(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  LPCSTR pCVar4;
  HDC pHVar5;
  uint uVar6;
  undefined4 uVar7;
  uint format;
  undefined3 unaff_ESI;
  undefined4 unaff_EDI;
  int iVar8;
  uint *in_FS_OFFSET;
  byte bVar9;
  int aiStackY_1858 [22];
  int aiStackY_17fd [486];
  int aiStackY_1064 [22];
  int aiStackY_1009 [990];
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80 [2];
  int aiStackY_78 [4];
  int local_68;
  undefined1 local_64 [4];
  int local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_54;
  undefined1 local_50 [15];
  undefined1 local_41;
  undefined4 uStackY_40;
  int top;
  int right;
  LPRECT ptVar10;
  tagSIZE *psizl;
  undefined4 uVar11;
  int bottom;
  HRGN hrgn;
  undefined4 uStack_28;
  undefined1 auStack_24 [4];
  undefined4 uStack_20;
  undefined1 uVar12;
  tagSIZE local_10;
  undefined4 local_8;
  
  bVar9 = 0;
  uStack_20 = auStack_24 + 0x20;
  local_10.cx = 0x11;
  do {
    local_8 = 0;
    local_10.cx = local_10.cx + -1;
  } while (local_10.cx != 0);
  auStack_24 = (undefined1  [4])&LAB_004494fa;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_28;
  iVar8 = param_1[0x82];
  FUN_00436dcc(iVar8,param_1[0x1a]);
  FUN_0044238c();
  cVar2 = FUN_00442494();
  if (cVar2 == '\0') {
    local_8 = FUN_00436d28(iVar8,&LAB_00449510);
    iVar3 = (int)local_8 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_8 & 1) != 0);
    }
    FUN_0042742c(0,iVar3 + -1,param_1[0x12]);
    puVar1 = uStack_20;
    if (*(char *)((int)param_1 + 0x1a5) == '\0') {
      FUN_0043652c(*(undefined4 *)(iVar8 + 0x14),0xff000006);
    }
    else {
      iVar3 = CONCAT31((undefined3)uStack_20,auStack_24[3]) + 1;
      auStack_24[3] = (undefined1)iVar3;
      uStack_20._0_3_ = (undefined3)((uint)iVar3 >> 8);
      uStack_20._3_1_ = (char)((uint)puVar1 >> 0x18) + '\x01';
      FUN_0043652c(*(undefined4 *)(iVar8 + 0x14),0xff000014);
      FUN_00436940(iVar8,auStack_24 + 3);
      OffsetRect((LPRECT)(auStack_24 + 3),-1,-1);
      FUN_0043652c(*(undefined4 *)(iVar8 + 0x14),0xff000010);
    }
    FUN_00436940(iVar8,auStack_24 + 3);
    FUN_0045a1b0(param_1,aiStackY_78 + 3);
    if (aiStackY_78[3] != 0) {
      cVar2 = FUN_004045b4(param_1);
      if (cVar2 == '\0') {
        FUN_0042742c(8,0,0);
      }
      else {
        FUN_0045a1b0(param_1,local_80);
        iVar3 = FUN_00436d0c(param_1[0x82],local_80[0]);
        FUN_0042742c((CONCAT31(unaff_ESI,(char)((uint)unaff_EDI >> 0x18)) - iVar3) + -8,0,0);
        auStack_24[3] = (undefined1)local_80[1];
        uStack_20._0_3_ = (undefined3)((uint)local_80[1] >> 8);
        *(int *)(auStack_24 + (uint)bVar9 * -8 + 7) = aiStackY_78[(uint)bVar9 * -2];
        *(int *)(auStack_24 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 0xb) =
             aiStackY_78[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
        *(int *)((int)(auStack_24 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 0xb) +
                ((uint)bVar9 * -2 + 1) * 4) =
             (aiStackY_78 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
      }
      uVar6 = FUN_0045c4bc(param_1,0x20);
      format = uVar6 | 0x400;
      ptVar10 = (LPRECT)(auStack_24 + 3);
      FUN_0045a1b0(param_1,&local_84);
      iVar3 = FUN_0040559c(local_84);
      FUN_0045a1b0(param_1,&local_88);
      pCVar4 = (LPCSTR)FUN_0040579c(local_88);
      pHVar5 = (HDC)FUN_00436ed0(iVar8);
      uStackY_40 = 0x44946b;
      DrawTextA(pHVar5,pCVar4,iVar3,ptVar10,format);
      FUN_0043652c(*(undefined4 *)(iVar8 + 0x14),param_1[0x1c]);
      ptVar10 = (LPRECT)(auStack_24 + 3);
      FUN_0045a1b0(param_1,&local_8c);
      iVar3 = FUN_0040559c(local_8c);
      FUN_0045a1b0(param_1,&local_90);
      pCVar4 = (LPCSTR)FUN_0040579c(local_90);
      pHVar5 = (HDC)FUN_00436ed0(iVar8);
      uStackY_40 = 0x4494ba;
      DrawTextA(pHVar5,pCVar4,iVar3,ptVar10,uVar6);
    }
  }
  else {
    FUN_0045a1b0(param_1,&local_54);
    if (local_54 == 0) {
      uVar12 = (undefined1)((uint)(auStack_24 + -0xd) >> 0x18);
      FUN_0042742c(0,0,0);
    }
    else {
      psizl = &local_10;
      FUN_0045a1b0(param_1,&local_58);
      iVar3 = FUN_0040559c(local_58);
      FUN_0045a1b0(param_1,&local_5c);
      pCVar4 = (LPCSTR)FUN_0040579c(local_5c);
      pHVar5 = (HDC)FUN_00436ed0(iVar8);
      GetTextExtentPoint32A(pHVar5,pCVar4,iVar3,psizl);
      FUN_0042742c(0,0,local_10.cx);
      cVar2 = FUN_004045b4(param_1);
      if (cVar2 == '\0') {
        uVar12 = 0;
        OffsetRect((LPRECT)(auStack_24 + -0xd),8,0);
      }
      else {
        iVar3 = param_1[0x12] + -8 + (uStack_28 & 0xffffff) * -0x100;
        OffsetRect((LPRECT)(auStack_24 + -0xd),iVar3,0);
        uVar12 = (undefined1)((uint)iVar3 >> 0x18);
      }
    }
    uVar11 = 0x44924c;
    (**(code **)(*param_1 + 0x44))(param_1,&local_41);
    uVar6 = CONCAT31(auStack_24._0_3_,uStack_28._3_1_) - CONCAT31((int3)uVar11,uVar12);
    iVar3 = (int)uVar6 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar6 & 1) != 0);
    }
    uStackY_40._3_1_ = (undefined1)iVar3;
    bottom = CONCAT31(auStack_24._0_3_,uStack_28._3_1_);
    right = CONCAT31((undefined3)uStack_28,auStack_24[2]);
    top = CONCAT31((int3)bottom,(char)(uStack_28 >> 0x10));
    iVar3 = CONCAT31((int3)right,auStack_24[1]);
    pHVar5 = (HDC)FUN_00436ed0(iVar8);
    uStackY_40 = 0x449279;
    ExcludeClipRect(pHVar5,iVar3,top,right,bottom);
    cVar2 = (**(code **)(*param_1 + 0x50))();
    if (cVar2 == '\0') {
      uVar12 = 0x1c;
    }
    else {
      uVar12 = 0x1b;
    }
    uVar11 = FUN_0044238c();
    FUN_004426f8(uVar11,uVar12,local_50);
    uVar11 = FUN_00436ed0(iVar8);
    uVar7 = FUN_0044238c();
    FUN_004425a0(uVar7,uVar11,local_50);
    hrgn = (HRGN)0x0;
    pHVar5 = (HDC)FUN_00436ed0(iVar8);
    SelectClipRgn(pHVar5,hrgn);
    FUN_0045a1b0(param_1,&local_60);
    if (local_60 != 0) {
      FUN_0045a1b0(param_1,aiStackY_78 + 4);
      FUN_00405b74(local_64,local_68);
      uVar11 = FUN_00436ed0(iVar8);
      uStackY_40 = 0x44930b;
      uVar7 = FUN_0044238c();
      FUN_00442694(uVar7,uVar11,local_50);
    }
  }
  puVar1 = uStack_20;
  *in_FS_OFFSET = uStack_28;
  uStack_20 = &LAB_00449501;
  auStack_24 = (undefined1  [4])0x4494d7;
  FUN_00405300(&local_90,5,puVar1);
  auStack_24 = (undefined1  [4])0x4494e4;
  FUN_00405300(aiStackY_78 + 3,2);
  auStack_24 = (undefined1  [4])0x4494ec;
  FUN_004059e8(local_64);
  auStack_24 = (undefined1  [4])0x4494f9;
  FUN_00405300(&local_60,4);
  return;
}

