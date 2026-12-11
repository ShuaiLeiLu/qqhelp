// rea decompile_all
// name: FUN_00657a3c
// address: 0x657a3c
// body: available
// range: 0x657a3c-0x657e65 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00657a3c(int param_1,int param_2,undefined4 param_3,int *param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int x;
  HDC hdc;
  HDC pHVar6;
  uint uVar7;
  int y;
  int *piVar8;
  undefined1 *puVar9;
  undefined4 *puVar10;
  int x1;
  undefined4 uVar11;
  int y1;
  undefined4 uVar12;
  undefined4 uVar13;
  DWORD rop;
  char *pcVar14;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [16];
  undefined1 local_5c [36];
  tagRECT local_38;
  int local_28;
  int iStack_24;
  int local_20;
  int iStack_1c;
  int *local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_38.left = *param_4;
  local_38.top = param_4[1];
  local_38.right = param_4[2];
  local_38.bottom = param_4[3];
  local_28 = local_38.left;
  iStack_24 = local_38.top;
  local_20 = local_38.right;
  iStack_1c = local_38.bottom;
  local_8 = param_3;
  InflateRect(&local_38,-1,-1);
  pcVar14 = s_STATUSPANELMASK_00657e70;
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
  iVar3 = FUN_00566f04(uVar2,*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x34),
                       *(undefined4 *)(*(int *)(param_1 + 0x238) + 8),pcVar14);
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
  cVar1 = FUN_005606e4(uVar2,*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x34));
  if (cVar1 != '\0') {
    uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
    cVar1 = FUN_005606c0(uVar2,iVar3);
    if (cVar1 == '\0') {
      if ((*(char *)(param_1 + 0x214) == '\0') &&
         (iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x208)), iVar3 != 0)) {
        iVar3 = FUN_00429868(param_2);
        iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x208));
        if (iVar3 != iVar4 + -1) {
          uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
          uVar2 = FUN_00566eac(uVar2,s_DIVIDER_00657e88);
          uVar12 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
          cVar1 = FUN_005606e4(uVar12,uVar2);
          if (cVar1 != '\0') {
            pcVar14 = s_BORDERSMASK_00657e98;
            uVar12 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
            local_10 = FUN_00566f04(uVar12,uVar2,s_DIVIDER_00657e88,pcVar14);
            uVar12 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
            cVar1 = FUN_005606c0(uVar12,local_10);
            if (cVar1 != '\0') {
              iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
              iVar3 = (int)*(short *)(*(int *)(iVar3 + 0x788c) + 0x2c + local_10 * 0x38);
              iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
              uVar12 = FUN_0043db50(2,iVar3 + *(short *)(*(int *)(iVar4 + 0x788c) + 0x30 +
                                                        local_10 * 0x38));
              local_18 = (int *)FUN_00515d88(uVar12,*(int *)(param_1 + 0x4c) + -2);
              uVar7 = (**(code **)(*local_18 + 0x2c))();
              local_14 = (int)uVar7 >> 1;
              if (local_14 < 0) {
                local_14 = local_14 + (uint)((uVar7 & 1) != 0);
              }
              FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c),0,0,local_5c);
              uVar13 = 1;
              uVar11 = 0;
              uVar12 = (**(code **)(*local_18 + 0x20))();
              puVar9 = local_6c;
              uVar5 = (**(code **)(*local_18 + 0x2c))();
              FUN_0042742c(0,0,uVar5,puVar9,uVar12);
              puVar9 = local_6c;
              FUN_00407b80((local_20 - local_14) + -1,1,&local_74,puVar9,uVar11,uVar13);
              puVar10 = &local_74;
              piVar8 = local_18;
              uVar12 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
              FUN_0050e9fc(uVar2,s_DIVIDER_00657e88,local_5c,0xffffffff,0xffffffff,uVar12,piVar8,
                           puVar10,puVar9,uVar11,uVar13);
              rop = 0xcc0020;
              y1 = 0;
              x1 = 0;
              FUN_0043b8dc(local_18);
              pHVar6 = (HDC)FUN_00436ed0();
              iVar3 = (**(code **)(*local_18 + 0x20))();
              iVar4 = (**(code **)(*local_18 + 0x2c))();
              y = 1;
              x = (local_20 - local_14) + -1;
              FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
              hdc = (HDC)FUN_00436ed0();
              BitBlt(hdc,x,y,iVar4,iVar3,pHVar6,x1,y1,rop);
              FUN_00414340(&local_18);
            }
          }
        }
      }
    }
    else if ((*(char *)(param_1 + 0x214) == '\0') &&
            (iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x208)), iVar4 != 0)) {
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
      FUN_00523da0(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c),&local_28,PTR_DAT_00786d20,1,0,
                   *(int *)(iVar4 + 0x788c) + iVar3 * 0x38);
    }
    else {
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x238));
      iVar3 = *(int *)(iVar4 + 0x788c) + iVar3 * 0x38;
      uVar12 = 0;
      uVar2 = 1;
      FUN_0042742c(0,0,*(undefined4 *)(param_1 + 0x48),local_6c,*(undefined4 *)(param_1 + 0x4c));
      FUN_00523da0(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c),local_6c,PTR_DAT_00786d20,uVar2
                   ,uVar12,iVar3);
    }
  }
  if ((param_2 != 0) && (*(char *)(param_2 + 0x18) == '\x01')) {
    FUN_0049bef8(param_1,&local_74);
    if (local_74._2_2_ != 0) {
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
      pHVar6 = (HDC)FUN_00436ed0();
      local_c = SaveDC(pHVar6);
      FUN_004369bc(*(undefined4 *)(param_1 + 0x20c));
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
      uVar2 = FUN_00436ed0();
      FUN_00436f50(*(undefined4 *)(param_1 + 0x20c),uVar2);
      piVar8 = &local_28;
      FUN_0049bef8(param_1,&local_74);
      (*local_74)(local_70,param_1,param_2,piVar8);
      FUN_00436f50(*(undefined4 *)(param_1 + 0x20c),0);
      FUN_00436da4(*(undefined4 *)(param_1 + 0x20c));
      iVar3 = local_c;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c));
      pHVar6 = (HDC)FUN_00436ed0();
      RestoreDC(pHVar6,iVar3);
      return;
    }
  }
  local_38.bottom = local_38.bottom + -1;
  local_38.left = local_38.left + 2;
  local_38.right = local_38.right + -4;
  if (param_2 == 0) {
    uVar7 = FUN_0051cb74(param_1,0);
    FUN_00657940(param_1,local_8,&local_38,uVar7 | 0x8000);
  }
  else {
    uVar7 = FUN_0051cb74(param_1,*(undefined1 *)(param_2 + 0x14));
    FUN_00657940(param_1,*(undefined4 *)(param_2 + 0xc),&local_38,uVar7 | 0x8000);
  }
  return;
}

