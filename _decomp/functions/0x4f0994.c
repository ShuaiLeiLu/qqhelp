// rea decompile_all
// name: FUN_004f0994
// address: 0x4f0994
// body: available
// range: 0x4f0994-0x4f0e5f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f09b7 (push 0x4f0e60 followed by fs-segment stack chaining); handler 0x4f0e60 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f0994(int param_1,int param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  undefined4 uVar9;
  int *in_FS_OFFSET;
  byte bVar10;
  int aiStackY_1804 [1494];
  int iVar11;
  int iVar12;
  int *piVar13;
  undefined1 *puVar14;
  undefined4 *puVar15;
  undefined4 uVar16;
  int *in_stack_ffffff74;
  undefined4 uVar17;
  DWORD DVar18;
  undefined4 uVar19;
  char *pcVar20;
  char *pcVar21;
  int iStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  int local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [16];
  undefined1 local_4c [36];
  tagRECT local_28;
  undefined4 local_18;
  int *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  bVar10 = 0;
  puStack_78 = local_4c + 0x48;
  local_68 = 0;
  local_10 = 0;
  puStack_7c = &LAB_004f0e60;
  iStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_80;
  pcVar21 = (char *)0x4f09c2;
  local_8 = param_3;
  iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  if (iVar2 != 0) {
    piVar13 = local_8 + (uint)bVar10 * -2 + 1;
    local_28.left = *local_8;
    *(int *)(local_4c + (uint)bVar10 * -8 + 0x28) = *piVar13;
    *(int *)(local_4c + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 0x2c) =
         piVar13[(uint)bVar10 * -2 + 1];
    *(int *)((int)(local_4c + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 0x2c) +
            ((uint)bVar10 * -2 + 1) * 4) = (piVar13 + (uint)bVar10 * -2 + 1)[(uint)bVar10 * -2 + 1];
    pcVar20 = (char *)0xffffffff;
    InflateRect(&local_28,-1,-1);
    uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    pcVar21 = (char *)0x4f09f8;
    cVar1 = FUN_005606e4(uVar3,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x34));
    if (cVar1 != '\0') {
      pcVar21 = s_STATUSPANELMASK_004f0e78;
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar2 = FUN_00566f04(uVar3,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x34),
                           *(undefined4 *)(*(int *)(param_1 + 0x6c) + 8));
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      cVar1 = FUN_005606c0(uVar3,iVar2);
      if (cVar1 == '\0') {
        pcVar20 = (char *)0x4f0ac6;
        cVar1 = FUN_004f11b0(param_1);
        if (cVar1 == '\0') {
          pcVar20 = (char *)0x4f0ad5;
          iVar2 = FUN_004f104c(param_1);
          if (param_2 != iVar2 + -1) {
            uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
            uVar3 = FUN_00566eac(uVar3,s_DIVIDER_004f0e90);
            pcVar20 = (char *)0x4f0afa;
            iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
            if (iVar2 != 0) {
              uVar17 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
              pcVar20 = (char *)0x4f0b11;
              cVar1 = FUN_005606e4(uVar17,uVar3);
              if (cVar1 != '\0') {
                pcVar20 = s_BORDERSMASK_004f0ea0;
                uVar17 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
                local_c = FUN_00566f04(uVar17,uVar3,s_DIVIDER_004f0e90,pcVar20);
                uVar17 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
                cVar1 = FUN_005606c0(uVar17,local_c);
                if (cVar1 != '\0') {
                  iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
                  iVar2 = (int)*(short *)(*(int *)(iVar2 + 0x788c) + 0x2c + local_c * 0x38);
                  iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
                  uVar17 = FUN_0043db50(2,iVar2 + *(short *)(*(int *)(iVar4 + 0x788c) + 0x30 +
                                                            local_c * 0x38));
                  local_14 = (int *)FUN_00515d88(uVar17,*(int *)(param_1 + 0x20) + -2);
                  DVar18 = 0xcc0020;
                  iVar2 = local_8[1];
                  iVar4 = (**(code **)(*local_14 + 0x2c))();
                  iVar4 = local_8[2] - iVar4;
                  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
                  pHVar5 = (HDC)FUN_00436ed0();
                  iVar6 = (**(code **)(*local_14 + 0x20))();
                  iVar7 = (**(code **)(*local_14 + 0x2c))();
                  iVar12 = 0;
                  iVar11 = 0;
                  FUN_0043b8dc(local_14);
                  pHVar8 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar8,iVar11,iVar12,iVar7,iVar6,pHVar5,iVar4,iVar2,DVar18);
                  FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,local_4c);
                  uVar19 = 1;
                  uVar16 = 0;
                  uVar17 = (**(code **)(*local_14 + 0x20))();
                  puVar14 = local_5c;
                  uVar9 = (**(code **)(*local_14 + 0x2c))();
                  FUN_0042742c(0,0,uVar9,puVar14,uVar17);
                  puVar14 = local_5c;
                  iVar2 = (**(code **)(*local_14 + 0x2c))();
                  FUN_00407b80(local_8[2] - iVar2,1,&local_64,puVar14,uVar16,uVar19);
                  puVar15 = &local_64;
                  piVar13 = local_14;
                  uVar17 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
                  FUN_0050e9fc(uVar3,s_DIVIDER_004f0e90,local_4c,0xffffffff,0xffffffff,uVar17,
                               piVar13,puVar15,puVar14,uVar16,uVar19);
                  DVar18 = 0xcc0020;
                  iVar12 = 0;
                  iVar11 = 0;
                  FUN_0043b8dc(local_14);
                  pHVar5 = (HDC)FUN_00436ed0();
                  iVar2 = (**(code **)(*local_14 + 0x20))();
                  iVar4 = (**(code **)(*local_14 + 0x2c))();
                  iVar7 = 1;
                  iVar6 = (**(code **)(*local_14 + 0x2c))();
                  iVar6 = local_8[2] - iVar6;
                  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
                  pHVar8 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar8,iVar6,iVar7,iVar4,iVar2,pHVar5,iVar11,iVar12,DVar18);
                  FUN_00414340(&local_14);
                }
              }
            }
          }
        }
      }
      else {
        cVar1 = FUN_004f11b0(param_1);
        if (cVar1 == '\0') {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
          pcVar20 = (char *)(*(int *)(iVar4 + 0x788c) + iVar2 * 0x38);
          FUN_00523da0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),local_8,PTR_DAT_00786d20,1,0
                       ,pcVar20);
        }
        else {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
          pcVar20 = (char *)(*(int *)(iVar4 + 0x788c) + iVar2 * 0x38);
          uVar17 = 0;
          uVar3 = 1;
          FUN_0042742c(0,0,*(undefined4 *)(param_1 + 0x1c),local_5c,*(undefined4 *)(param_1 + 0x20))
          ;
          FUN_00523da0(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),local_5c,PTR_DAT_00786d20,
                       uVar3,uVar17,pcVar20);
        }
      }
    }
    if ((*(int *)(param_1 + 0x78) != 0) && (-1 < param_2)) {
      iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x208));
      if (param_2 < iVar2) {
        iVar2 = FUN_004919f8(*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x208),param_2);
        if (*(char *)(iVar2 + 0x18) == '\x01') {
          FUN_0049bef8(*(undefined4 *)(param_1 + 0x78),&local_64);
          if (local_64._2_2_ != 0) {
            local_18 = FUN_00436ed0(*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x20c));
            FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
            uVar3 = FUN_00436ed0();
            FUN_00436f50(*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x20c),uVar3);
            iVar2 = *(int *)(param_1 + 0x78);
            in_stack_ffffff74 = local_8;
            uVar3 = FUN_004919f8(*(undefined4 *)(iVar2 + 0x208),param_2);
            FUN_0049bef8(*(undefined4 *)(param_1 + 0x78),&local_64);
            (*local_64)(local_60,iVar2,uVar3);
            FUN_00436f50(*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x20c),local_18);
            goto LAB_004f0e42;
          }
        }
      }
    }
    local_28.bottom = local_28.bottom + -1;
    local_28.left = local_28.left + 2;
    local_28.right = local_28.right + -4;
    FUN_004f1060(param_1,param_2,&local_10,pcVar20);
    in_stack_ffffff74 = &local_68;
    uVar3 = FUN_0055aa54(&local_28,0);
    uVar17 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_00510d00(uVar17,local_10,uVar3);
    FUN_00405374(&local_10,local_68);
    iVar2 = *(int *)(param_1 + 0x78);
    if (iVar2 != 0) {
      if ((*(char *)(iVar2 + 0x214) == '\0') && (-1 < param_2)) {
        iVar4 = FUN_00429bc8(*(undefined4 *)(iVar2 + 0x208));
        if (param_2 < iVar4) {
          iVar2 = FUN_004919f8(*(undefined4 *)(iVar2 + 0x208),param_2);
          uVar3 = FUN_0051cb74(*(undefined4 *)(param_1 + 0x78),*(undefined1 *)(iVar2 + 0x14));
          FUN_004f08f8(param_1,local_10,&local_28,uVar3);
          goto LAB_004f0e42;
        }
      }
      uVar3 = FUN_0051cb74(*(undefined4 *)(param_1 + 0x78),0);
      FUN_004f08f8(param_1,local_10,&local_28,uVar3);
    }
  }
LAB_004f0e42:
  *in_FS_OFFSET = (int)in_stack_ffffff74;
  FUN_004052dc(&local_68,in_stack_ffffff74,pcVar21,&LAB_004f0e67);
  FUN_004052dc(&local_10);
  return;
}

