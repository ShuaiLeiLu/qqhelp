// rea decompile_all
// name: FUN_00484568
// address: 0x484568
// body: available
// range: 0x484568-0x484ada inclusive
// range: 0x484b01-0x484b16 inclusive
// range: 0x484b35-0x484b3d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x484636 (push 0x484b17 followed by fs-segment stack chaining); handler 0x484b17 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x484750 (push 0x484adb followed by fs-segment stack chaining); handler 0x484adb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00484568(int param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  HDC pHVar7;
  HDC pHVar8;
  int iVar9;
  byte bVar10;
  undefined4 *in_FS_OFFSET;
  int iVar11;
  int iVar12;
  int x1;
  int iVar13;
  int y1;
  undefined1 *puVar14;
  DWORD DVar15;
  COLORREF CVar16;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 local_3c [16];
  undefined1 local_2c [16];
  int local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  byte local_9;
  undefined4 local_8;
  
  local_9 = param_2;
  if ((param_2 == 2) && (*(byte *)(param_1 + 0x20) < 3)) {
    local_9 = 0;
  }
  iVar2 = *(int *)(param_1 + 0xc + (uint)local_9 * 4);
  if (iVar2 != -1) {
    return iVar2;
  }
  puStack_4c = (undefined1 *)0x4845aa;
  local_8 = param_1;
  iVar2 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
  puStack_4c = (undefined1 *)0x4845b7;
  iVar3 = (**(code **)(**(int **)(local_8 + 4) + 0x20))();
  if (iVar2 == 0 && iVar3 == 0) {
    return -1;
  }
  puStack_4c = (undefined1 *)0x4845ca;
  iVar2 = (**(code **)(**(int **)(local_8 + 4) + 0x2c))();
  iVar2 = iVar2 / (int)(uint)*(byte *)(local_8 + 0x20);
  puStack_4c = (undefined1 *)0x4845e3;
  iVar3 = (**(code **)(**(int **)(local_8 + 4) + 0x20))();
  if (*(int *)(local_8 + 8) == 0) {
    if (DAT_007771b8 == 0) {
      puStack_4c = (undefined1 *)0x484603;
      DAT_007771b8 = FUN_00484260(PTR_DAT_00484080,1);
    }
    puStack_4c = (undefined1 *)0x484616;
    uVar4 = FUN_004842d4(DAT_007771b8,iVar2,iVar3);
    *(undefined4 *)(local_8 + 8) = uVar4;
  }
  puStack_4c = (undefined1 *)0x484628;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_50 = &LAB_00484b17;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_58 = (undefined1 *)0x484643;
  puStack_4c = local_2c + 0x28;
  (**(code **)(*local_10 + 0x40))(local_10,iVar2);
  puStack_58 = (undefined1 *)0x48464d;
  (**(code **)(*local_10 + 0x34))(local_10,iVar3);
  puStack_5c = local_2c;
  uStack_60 = 0x48465d;
  puStack_58 = (undefined1 *)iVar3;
  FUN_0042742c(0,0,iVar2);
  puStack_58 = (undefined1 *)0x484665;
  iVar5 = FUN_0043b8dc(local_10);
  puStack_58 = (undefined1 *)0x484672;
  FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),0xff00000f);
  puStack_58 = (undefined1 *)0x48467d;
  (**(code **)(**(int **)(local_8 + 4) + 0x24))();
  puStack_58 = (undefined1 *)0x484682;
  uVar4 = FUN_0043b09c();
  puStack_58 = (undefined1 *)0x48468c;
  (**(code **)(*local_10 + 0x38))(local_10,uVar4);
  bVar10 = local_9;
  if (*(char *)(local_8 + 0x20) <= (char)local_9) {
    bVar10 = 0;
  }
  puStack_5c = local_3c;
  uStack_60 = 0x4846b3;
  puStack_58 = (undefined1 *)iVar3;
  FUN_0042742c((uint)bVar10 * iVar2,0,(bVar10 + 1) * iVar2);
  if (local_9 != 0) {
    if (local_9 == 1) {
      local_18 = (int *)0x0;
      local_14 = (int *)0x0;
      puStack_5c = &LAB_00484adb;
      uStack_60 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_60;
      puStack_58 = local_2c + 0x28;
      local_18 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
      local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
      (**(code **)(*local_14 + 8))(local_14,*(undefined4 *)(local_8 + 4));
      (**(code **)(*local_14 + 0x6c))(local_14,1);
      if (*(byte *)(local_8 + 0x20) < 2) {
        (**(code **)(*local_18 + 8))(local_18,*(undefined4 *)(local_8 + 4));
        (**(code **)(*local_18 + 0x6c))(local_18,1);
        iVar5 = FUN_0043b8dc(local_18);
        FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),0);
        (**(code **)(*local_18 + 0x40))(local_18,iVar2);
        cVar1 = FUN_0043b998(local_18);
        if (cVar1 != '\0') {
          iVar5 = FUN_0043b8dc(local_18);
          FUN_00435d60(*(undefined4 *)(iVar5 + 0xc),0xffffff);
          FUN_0043c798(local_18,0);
          iVar5 = FUN_0043b8dc(local_18);
          FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),0xffffff);
        }
        FUN_0043c798(local_18,1);
        iVar9 = FUN_0043b8dc(local_10);
        FUN_0043652c(*(undefined4 *)(iVar9 + 0x14),0xff00000f);
        FUN_00436904(iVar9,local_2c);
        FUN_0043652c(*(undefined4 *)(iVar9 + 0x14),0xff000014);
        CVar16 = 0;
        pHVar7 = (HDC)FUN_00436ed0(iVar9);
        SetTextColor(pHVar7,CVar16);
        CVar16 = 0xffffff;
        pHVar7 = (HDC)FUN_00436ed0(iVar9);
        SetBkColor(pHVar7,CVar16);
        DVar15 = 0xe20746;
        y1 = 0;
        x1 = 0;
        FUN_0043b8dc(local_18);
        pHVar7 = (HDC)FUN_00436ed0();
        iVar12 = 1;
        iVar11 = 1;
        iVar5 = iVar2;
        iVar13 = iVar3;
        pHVar8 = (HDC)FUN_00436ed0(iVar9);
        BitBlt(pHVar8,iVar11,iVar12,iVar5,iVar13,pHVar7,x1,y1,DVar15);
        FUN_0043652c(*(undefined4 *)(iVar9 + 0x14),0xff000010);
        CVar16 = 0;
        pHVar7 = (HDC)FUN_00436ed0(iVar9);
        SetTextColor(pHVar7,CVar16);
        CVar16 = 0xffffff;
        pHVar7 = (HDC)FUN_00436ed0(iVar9);
        SetBkColor(pHVar7,CVar16);
        DVar15 = 0xe20746;
        iVar12 = 0;
        iVar11 = 0;
        FUN_0043b8dc(local_18);
        pHVar7 = (HDC)FUN_00436ed0();
        iVar13 = 0;
        iVar5 = 0;
        pHVar8 = (HDC)FUN_00436ed0(iVar9);
        BitBlt(pHVar8,iVar5,iVar13,iVar2,iVar3,pHVar7,iVar11,iVar12,DVar15);
      }
      else {
        local_1c = FUN_0043b8dc(local_10);
        puVar14 = local_3c;
        uVar4 = FUN_0043b8dc(local_14);
        FUN_0043679c(local_1c,local_2c,uVar4,puVar14);
        FUN_0043c798(local_18,1);
        (**(code **)(*local_18 + 0x40))(local_18,iVar2);
        (**(code **)(*local_18 + 0x34))(local_18,iVar3);
        iVar5 = FUN_0043b8dc(local_14);
        FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),0xffffff);
        puVar14 = local_3c;
        uVar4 = FUN_0043b8dc(local_14);
        uVar6 = FUN_0043b8dc(local_18);
        FUN_0043679c(uVar6,local_2c,uVar4,puVar14);
        FUN_0043652c(*(undefined4 *)(local_1c + 0x14),0xff000014);
        pHVar7 = (HDC)FUN_00436ed0(local_1c);
        SetTextColor(pHVar7,0);
        SetBkColor(pHVar7,0xffffff);
        DVar15 = 0xe20746;
        iVar13 = 0;
        iVar5 = 0;
        FUN_0043b8dc(local_18);
        pHVar8 = (HDC)FUN_00436ed0();
        BitBlt(pHVar7,0,0,iVar2,iVar3,pHVar8,iVar5,iVar13,DVar15);
        iVar5 = FUN_0043b8dc(local_14);
        FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),&DAT_00808080);
        puVar14 = local_3c;
        uVar4 = FUN_0043b8dc(local_14);
        uVar6 = FUN_0043b8dc(local_18);
        FUN_0043679c(uVar6,local_2c,uVar4,puVar14);
        FUN_0043652c(*(undefined4 *)(local_1c + 0x14),0xff000010);
        pHVar7 = (HDC)FUN_00436ed0(local_1c);
        SetTextColor(pHVar7,0);
        SetBkColor(pHVar7,0xffffff);
        DVar15 = 0xe20746;
        iVar13 = 0;
        iVar5 = 0;
        FUN_0043b8dc(local_18);
        pHVar8 = (HDC)FUN_00436ed0();
        BitBlt(pHVar7,0,0,iVar2,iVar3,pHVar8,iVar5,iVar13,DVar15);
        uVar4 = FUN_004358a0(*(undefined4 *)(local_8 + 0x1c));
        iVar5 = FUN_0043b8dc(local_14);
        FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),uVar4);
        puVar14 = local_3c;
        uVar4 = FUN_0043b8dc(local_14);
        uVar6 = FUN_0043b8dc(local_18);
        FUN_0043679c(uVar6,local_2c,uVar4,puVar14);
        FUN_0043652c(*(undefined4 *)(local_1c + 0x14),0xff00000f);
        pHVar7 = (HDC)FUN_00436ed0(local_1c);
        SetTextColor(pHVar7,0);
        SetBkColor(pHVar7,0xffffff);
        DVar15 = 0xe20746;
        iVar13 = 0;
        iVar5 = 0;
        FUN_0043b8dc(local_18);
        pHVar8 = (HDC)FUN_00436ed0();
        BitBlt(pHVar7,0,0,iVar2,iVar3,pHVar8,iVar5,iVar13,DVar15);
      }
      puVar14 = puStack_58;
      *in_FS_OFFSET = uStack_60;
      puStack_58 = &DAT_00484ae2;
      puStack_5c = (undefined1 *)0x484ad2;
      FUN_004043ac(local_14,uStack_60,puVar14);
      puStack_5c = (undefined1 *)0x484ada;
      iVar2 = FUN_004043ac(local_18);
      return iVar2;
    }
    if (1 < (byte)(local_9 - 2)) goto LAB_00484b01;
  }
  puStack_58 = local_3c;
  puStack_5c = (undefined1 *)0x4846d4;
  puStack_5c = (undefined1 *)FUN_0043b8dc(*(undefined4 *)(local_8 + 4));
  uStack_60 = 0x4846dd;
  uVar4 = FUN_0043b8dc(local_10);
  puVar14 = puStack_5c;
  puStack_5c = (undefined1 *)0x4846e6;
  FUN_0043679c(uVar4,local_2c,puVar14);
  if (*(char *)(*(int *)(local_8 + 4) + 0x38) == '\x01') {
    puStack_58 = (undefined1 *)0x484706;
    uVar4 = FUN_00484204(*(undefined4 *)(local_8 + 8),local_10,*(undefined4 *)(local_8 + 0x1c));
    *(undefined4 *)(local_8 + 0xc + (uint)local_9 * 4) = uVar4;
  }
  else {
    puStack_58 = (undefined1 *)0x48472a;
    uVar4 = FUN_00484204(*(undefined4 *)(local_8 + 8),local_10,0x20000000);
    *(undefined4 *)(local_8 + 0xc + (uint)local_9 * 4) = uVar4;
  }
LAB_00484b01:
  puVar14 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &DAT_00484b1e;
  puStack_50 = (undefined1 *)0x484b16;
  iVar2 = FUN_004043ac(local_10,uStack_54,puVar14);
  return iVar2;
}

