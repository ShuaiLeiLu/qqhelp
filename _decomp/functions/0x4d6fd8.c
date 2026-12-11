// rea decompile_all
// name: FUN_004d6fd8
// address: 0x4d6fd8
// body: available
// range: 0x4d6fd8-0x4d74fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d700d (push 0x4d74ff followed by fs-segment stack chaining); handler 0x4d74ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d6fd8(int param_1,HWND param_2,char param_3)

{
  char cVar1;
  HWND pHVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  BOOL BVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *in_FS_OFFSET;
  byte bVar11;
  undefined4 auStackY_188c [1509];
  undefined4 uVar12;
  undefined1 *puVar13;
  uint uVar14;
  undefined4 uStack_dc;
  undefined1 *puStack_d8;
  undefined1 *puStack_d4;
  undefined1 local_c4 [8];
  undefined4 local_bc;
  undefined4 local_b8;
  int local_b4;
  undefined4 local_b0;
  undefined4 auStack_ac [3];
  undefined1 local_a0 [8];
  int local_98;
  undefined1 local_90 [32];
  undefined4 local_70;
  undefined4 auStack_6c [3];
  char local_60;
  undefined1 local_5f;
  undefined4 local_58 [9];
  tagRECT local_31;
  char local_21;
  uint local_20;
  int local_1c;
  uint local_18;
  undefined4 local_14;
  undefined1 local_e;
  undefined1 local_d [8];
  char local_5;
  
  bVar11 = 0;
  puStack_d4 = (undefined1 *)(local_58 + 0x15);
  local_bc = 0;
  local_b8 = 0;
  local_b4 = 0;
  local_14 = 0;
  puStack_d8 = &LAB_004d74ff;
  uStack_dc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_dc;
  puVar9 = local_58 + 0x15;
  local_5 = param_3;
  if (((param_1 == 0) || (puVar9 = local_58 + 0x15, *(char *)(param_1 + 0x80) == '\0')) ||
     (puVar9 = local_58 + 0x15, param_2 == (HWND)0x0)) goto LAB_004d74ce;
  GetWindowRect(param_2,&local_31);
  FUN_0056cbe8(param_1);
  pHVar2 = GetParent(param_2);
  if (pHVar2 == (HWND)0x0) {
    puVar9 = (undefined4 *)PTR_DAT_00786d20;
    puVar10 = local_58;
    for (iVar5 = 9; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar10 = *puVar9;
      puVar9 = puVar9 + (uint)bVar11 * -2 + 1;
      puVar10 = puVar10 + (uint)bVar11 * -2 + 1;
    }
  }
  else {
    local_5f = 0;
    FUN_0050c810(local_90,pHVar2,0);
    if (local_60 == '\x03') {
      *(undefined1 *)(param_1 + 0x28) = 1;
      puVar9 = (undefined4 *)puStack_d4;
      goto LAB_004d74ce;
    }
    FUN_00407b64(0,0,0,&local_b0,0);
    local_70 = local_b0;
    auStack_6c[(uint)bVar11 * -2] = auStack_ac[(uint)bVar11 * -2];
    auStack_6c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
         auStack_ac[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
    (auStack_6c + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1] =
         (auStack_ac + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
    FUN_0050c930(local_90,local_58);
  }
  uVar3 = FUN_0055aa54(&local_31,0);
  (**(code **)(**(int **)(param_1 + 0x4c) + 0x40))(*(int **)(param_1 + 0x4c),uVar3);
  uVar3 = FUN_0055aa68(&local_31,0);
  (**(code **)(**(int **)(param_1 + 0x4c) + 0x34))(*(int **)(param_1 + 0x4c),uVar3);
  if ((local_5 == '\0') || (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7b20) == 0xff00ff)) {
    pHVar2 = GetParent(param_2);
    puVar9 = (undefined4 *)puStack_d4;
    if (pHVar2 == (HWND)0x0) goto LAB_004d74ce;
    FUN_00407b80(local_31.left,local_31.top,local_d);
    BVar6 = ScreenToClient(pHVar2,(LPPOINT)local_d);
    puVar9 = (undefined4 *)puStack_d4;
    if (BVar6 == 0) goto LAB_004d74ce;
    iVar5 = FUN_0056d940(param_1);
    if (iVar5 != 0) {
      uVar3 = FUN_0056d940(param_1);
      cVar1 = FUN_005606e4(uVar3,*(undefined4 *)(param_1 + 0x34));
      if (cVar1 != '\0') {
        iVar5 = *(int *)(param_1 + 0x44);
        if (((iVar5 == 0) || (cVar1 = FUN_00404544(iVar5,PTR_LAB_00448124), cVar1 == '\0')) ||
           (*(char *)(iVar5 + 0x224) != '\0')) {
          if ((*(char *)(param_1 + 0x54) == '\0') &&
             ((*(char *)(param_1 + 0x55) == '\0' || (cVar1 = FUN_004d604c(param_1,1), cVar1 == '\0')
              ))) {
            uVar3 = 0;
          }
          else {
            uVar3 = 1;
          }
          uVar4 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))();
          puVar9 = &local_b0;
          uVar8 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x2c))();
          FUN_00407b64(0,0,uVar8,puVar9,uVar4);
          FUN_0050ef70(param_1,local_58,1,0,0,
                       CONCAT31((int3)((uint)*(undefined4 *)(param_1 + 0x4c) >> 8),local_5) ^ 1,
                       *(undefined4 *)(param_1 + 0x4c),local_d,&local_b0,uVar3);
        }
        else {
          uVar3 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))();
          puVar9 = &local_b0;
          uVar4 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x2c))();
          FUN_00407b64(0,0,uVar4,puVar9,uVar3);
          puVar9 = &local_b0;
          puVar13 = local_d;
          uVar3 = *(undefined4 *)(param_1 + 0x4c);
          uVar8 = 0;
          uVar4 = 0;
          if ((*(char *)(param_1 + 0x54) == '\0') &&
             ((*(char *)(param_1 + 0x55) == '\0' || (cVar1 = FUN_004d604c(param_1,1), cVar1 == '\0')
              ))) {
            uVar12 = 0;
          }
          else {
            uVar12 = 1;
          }
          FUN_0050df8c(param_1,local_58,uVar12,uVar4,uVar8,uVar3,puVar13,puVar9);
        }
      }
    }
  }
  else {
    uVar3 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))();
    puVar9 = &local_b0;
    uVar4 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar9,uVar3);
    puVar9 = &local_b0;
    FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
    uVar3 = FUN_00436ed0();
    FUN_00510860(uVar3,puVar9,0xff000005);
    iVar5 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
    FUN_0043652c(*(undefined4 *)(iVar5 + 0x14),*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0x7b20));
    uVar3 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))();
    puVar9 = &local_b0;
    uVar4 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar9,uVar3);
    puVar9 = &local_b0;
    uVar3 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
    FUN_00436940(uVar3,puVar9);
  }
  if ((*(int *)(param_1 + 0x44) != 0) && (BVar6 = IsWindowEnabled(param_2), BVar6 == 0)) {
    iVar5 = *(int *)(param_1 + 0x44);
    cVar1 = FUN_00404544(iVar5,PTR_LAB_00444034);
    if (cVar1 != '\0') {
      iVar7 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
      (**(code **)(**(int **)(iVar7 + 0xc) + 8))
                (*(int **)(iVar7 + 0xc),*(undefined4 *)(iVar5 + 0x68));
      if (*(char *)(iVar5 + 0x20c) == '\0') {
        local_1c = 0;
      }
      else {
        local_1c = *(byte *)(iVar5 + 0x1a5) + 1 +
                   ((uint)(*(char *)(iVar5 + 0x164) != '\0') +
                   (uint)(*(char *)(iVar5 + 0x163) != '\0')) *
                   (uint)(*(char *)(iVar5 + 0x165) != '\0');
      }
      local_20 = 0x820;
      local_18 = (uint)(*(char *)(iVar5 + 0x20c) == '\x01');
      FUN_00407b64(local_1c + local_18,local_1c + local_18,
                   (*(int *)(iVar5 + 0x48) - local_1c) - local_18,local_a0,
                   *(int *)(iVar5 + 0x4c) - local_1c);
      cVar1 = FUN_0045a7f4(iVar5);
      if (cVar1 != '\0') {
        local_20 = local_20 | 0x20002;
        local_98 = local_98 + -1;
      }
      FUN_0045a1b0(iVar5,&local_b4);
      if (local_b4 != 0) {
        if (*(char *)(iVar5 + 0x20d) == '\0') {
          FUN_0045a1b0(iVar5,&local_14);
        }
        else {
          local_21 = *(char *)(iVar5 + 0x20d);
          FUN_0045a1b0(iVar5,&local_b8);
          iVar5 = FUN_0040559c(local_b8);
          if (0 < iVar5) {
            do {
              FUN_004054c4(&local_bc,local_21);
              FUN_004055a4(&local_14,local_bc);
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
        }
        puVar13 = local_a0;
        iVar5 = param_1;
        uVar14 = local_20;
        uVar3 = FUN_0056d5dc(param_1);
        uVar12 = 0;
        uVar4 = FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
        uVar8 = FUN_0040579c(local_14);
        FUN_00511c04(uVar4,uVar8,1,uVar12,uVar3,iVar5,uVar14,puVar13);
      }
    }
  }
  if ((*(int **)(param_1 + 0x44) != (int *)0x0) &&
     (cVar1 = (**(code **)(**(int **)(param_1 + 0x44) + 0x50))(), cVar1 == '\0')) {
    local_e = DAT_004d7510;
    FUN_0051c9dc(param_2,0x23,&local_e);
    FUN_0056cd04(param_1,local_58);
    puVar9 = local_58;
    iVar5 = *(int *)(param_1 + 0x44);
    FUN_00407b80(*(undefined4 *)(iVar5 + 0x40),*(undefined4 *)(iVar5 + 0x44),local_c4,puVar9);
    FUN_00523ca8(*(undefined4 *)(param_1 + 0x4c),local_e,*(undefined4 *)(iVar5 + 0x30),local_c4,
                 puVar9);
  }
  *(undefined1 *)(param_1 + 0x80) = 0;
  puVar9 = (undefined4 *)puStack_d4;
LAB_004d74ce:
  puStack_d4 = (undefined1 *)puVar9;
  puVar13 = puStack_d4;
  *in_FS_OFFSET = uStack_dc;
  puStack_d4 = &LAB_004d7506;
  puStack_d8 = (undefined1 *)0x4d74e6;
  FUN_004052dc(&local_bc,uStack_dc,puVar13);
  puStack_d8 = (undefined1 *)0x4d74f6;
  FUN_00405300(&local_b8,2);
  puStack_d8 = (undefined1 *)0x4d74fe;
  FUN_004052dc(&local_14);
  return;
}

