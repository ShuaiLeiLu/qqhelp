// rea decompile_all
// name: FUN_0053e674
// address: 0x53e674
// body: available
// range: 0x53e674-0x53eea8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53e6ae (push 0x53eea9 followed by fs-segment stack chaining); handler 0x53eea9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0053e674(int param_1,int param_2,int *param_3,undefined4 param_4,int *param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  int *piVar7;
  undefined1 *puVar8;
  tagRECT *ptVar9;
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined4 uStack_e0;
  undefined1 *puStack_dc;
  undefined1 *puStack_d8;
  undefined1 local_c8 [36];
  undefined1 local_a4 [8];
  undefined1 local_9c [16];
  undefined4 local_8c;
  int local_88 [3];
  undefined4 local_7c;
  tagRECT local_78;
  int local_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int *local_58;
  int local_54;
  undefined4 local_50;
  int local_4c;
  uint local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_34 [2];
  int *local_2c;
  int local_24;
  int local_1c;
  int local_18;
  undefined1 auStack_14 [16];
  
  puStack_d8 = auStack_14 + 0x10;
  puVar11 = auStack_14 + 0x10;
  local_8c = 0;
  local_50 = 0;
  local_34[0] = 0;
  local_78.left = *param_3;
  local_78.top = param_3[1];
  local_78.right = param_3[2];
  local_78.bottom = param_3[3];
  puStack_dc = &LAB_0053eea9;
  uStack_e0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_e0;
  local_54 = *(int *)(param_2 + 0x58);
  local_68 = local_78.left;
  iStack_64 = local_78.top;
  iStack_60 = local_78.right;
  iStack_5c = local_78.bottom;
  local_1c = param_2;
  local_18 = param_1;
  local_4c = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  piVar7 = *(int **)(local_1c + 0xd0);
  if (piVar7 == (int *)0x0) goto LAB_0053ee80;
  local_24 = *(int *)(*piVar7 + 4);
  local_58 = piVar7;
  iVar2 = FUN_00406858(*(undefined4 *)(local_4c + 0x7894));
  if (iVar2 <= local_24) goto LAB_0053ee80;
  FUN_00405374(&local_50,*(undefined4 *)(*local_58 + 8));
  if (*(char *)(local_1c + 0x14) == '\0') {
LAB_0053e73a:
    local_2c = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    (**(code **)(*local_2c + 8))(local_2c,param_5);
    uVar3 = extraout_EDX_00;
  }
  else {
    cVar1 = (**(code **)(**(int **)(local_18 + 0x264) + 0x50))();
    if (cVar1 == '\0') goto LAB_0053e73a;
    local_2c = param_5;
    uVar3 = extraout_EDX;
  }
  if (*(int *)(local_1c + 0x98) == 0) {
    FUN_0052d21c(local_1c,CONCAT31((int3)((uint)uVar3 >> 8),*(undefined1 *)(local_1c + 0x60)) ^ 1);
  }
  iVar2 = FUN_0043b8dc(local_2c);
  (**(code **)(**(int **)(iVar2 + 0xc) + 8))
            (*(int **)(iVar2 + 0xc),*(undefined4 *)(*(int *)(local_1c + 0x70) + 0x1c));
  if (local_24 < 0) {
    local_48 = 0;
  }
  else {
    uVar3 = FUN_0043da8c(*(int *)(*(int *)(local_4c + 0x7894) + 8 + local_24 * 300) + -1,1);
    uVar4 = FUN_0052ceb0(local_1c);
    local_48 = FUN_0043da8c(uVar4,uVar3);
  }
  cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),0);
  if (cVar1 == '\0') {
    iVar2 = FUN_0043b8dc(local_2c);
    FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),
                 *(undefined4 *)(*(int *)(*(int *)(local_1c + 0x70) + 4) + 0x18));
  }
  else {
    cVar1 = FUN_005606e4(local_4c,local_24);
    if (cVar1 != '\0') {
      iVar2 = FUN_0043b8dc(local_2c);
      FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),
                   *(undefined4 *)
                    (*(int *)(local_4c + 0x7894) + local_24 * 300 + 0x10 + local_48 * 0x38));
    }
  }
  cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),1);
  if (cVar1 == '\0') {
    FUN_00435f70(*(undefined4 *)(*(int *)(local_1c + 0x70) + 4),&local_8c);
    uVar3 = local_8c;
    iVar2 = FUN_0043b8dc(local_2c);
    FUN_00435f88(*(undefined4 *)(iVar2 + 0xc),uVar3);
  }
  cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),2);
  if (cVar1 == '\0') {
    local_40 = *(undefined4 *)(*(int *)(local_1c + 0x70) + 0x14);
    local_44 = *(undefined4 *)(*(int *)(local_1c + 0x70) + 0x18);
  }
  else {
    cVar1 = FUN_005606e4(local_4c,local_24);
    if (cVar1 == '\0') {
      local_40 = 0;
      local_44 = 0;
    }
    else {
      local_40 = *(undefined4 *)
                  (*(int *)(local_4c + 0x7894) + local_24 * 300 + 0x3c + local_48 * 0x38);
      local_44 = *(undefined4 *)
                  (*(int *)(local_4c + 0x7894) + local_24 * 300 + 0x38 + local_48 * 0x38);
    }
  }
  cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),3);
  if (cVar1 == '\0') {
    uVar3 = FUN_00435f40(*(undefined4 *)(*(int *)(local_1c + 0x70) + 4));
    iVar2 = FUN_0043b8dc(local_2c);
    FUN_00435f48(*(undefined4 *)(iVar2 + 0xc),uVar3);
  }
  cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),4);
  if (cVar1 == '\0') {
    uVar3 = FUN_00436020(*(undefined4 *)(*(int *)(local_1c + 0x70) + 4));
    iVar2 = FUN_0043b8dc(local_2c);
    FUN_0043602c(*(undefined4 *)(iVar2 + 0xc),uVar3);
  }
  if (*PTR_PTR_00786834 == '\0') {
    uVar3 = FUN_00436088(*(undefined4 *)(*(int *)(local_18 + 0x264) + 0x68));
    iVar2 = FUN_0043b8dc(local_2c);
    FUN_00436090(*(undefined4 *)(iVar2 + 0xc),uVar3);
  }
  else {
    iVar2 = FUN_0043b8dc(local_2c);
    uVar3 = *(undefined4 *)(iVar2 + 0xc);
    uVar4 = FUN_0043d3e0();
    FUN_00436090(uVar3,uVar4);
  }
  if (param_5 != *(int **)(*(int *)(local_18 + 0xc0) + 0x4c)) {
    FUN_005239c8(local_2c,&local_78,0,0);
  }
  cVar1 = *(char *)(local_1c + 0x30);
  if (cVar1 == '\0') {
LAB_0053eca3:
    uVar10 = 1;
    uVar3 = FUN_0052ceb0(local_1c);
    ptVar9 = &local_78;
    FUN_00407b80(local_78.left,local_78.top,local_a4,ptVar9,uVar3,uVar10);
    puVar8 = local_a4;
    uVar4 = 0;
    iVar2 = local_4c;
    piVar7 = local_2c;
    FUN_0055af0c(param_5,0,0,local_c8);
    FUN_0053e558(local_24,*(undefined4 *)(*local_58 + 8),local_c8,iVar2,uVar4,piVar7,puVar8,ptVar9,
                 uVar3,uVar10);
    if (*(int *)(local_1c + 0xa0) == 0) {
      iVar2 = FUN_0052ceb0(local_1c);
      if (iVar2 == 0) {
        local_48 = (uint)*(byte *)(local_18 + 0x25c);
        cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),0);
        if (cVar1 == '\0') {
LAB_0053ed85:
          iVar2 = FUN_0043b8dc(local_2c);
          FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),0);
        }
        else {
          iVar2 = FUN_0053d384(local_18);
          if (iVar2 < 0) goto LAB_0053ed85;
          iVar2 = FUN_0043da8c(local_48,1);
          iVar6 = FUN_0053d384(local_18);
          uVar3 = *(undefined4 *)(*(int *)(local_4c + 0x7894) + iVar6 * 300 + 0x10 + iVar2 * 0x38);
          iVar2 = FUN_0043b8dc(local_2c);
          FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),uVar3);
        }
        cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),2);
        if (cVar1 == '\0') {
LAB_0053ee1c:
          local_40 = 0;
          local_44 = 0;
        }
        else {
          iVar2 = FUN_0053d384(local_18);
          if (iVar2 < 0) goto LAB_0053ee1c;
          iVar2 = FUN_0043da8c(local_48,1);
          iVar6 = FUN_0053d384(local_18);
          local_40 = *(undefined4 *)
                      (*(int *)(local_4c + 0x7894) + iVar6 * 300 + 0x3c + iVar2 * 0x38);
          iVar2 = FUN_0043da8c(local_48,1);
          iVar6 = FUN_0053d384(local_18);
          local_44 = *(undefined4 *)
                      (*(int *)(local_4c + 0x7894) + iVar6 * 300 + 0x38 + iVar2 * 0x38);
        }
        local_24 = FUN_0053d384(local_18);
      }
    }
  }
  else if (cVar1 == '\x01') {
    if (local_24 < 0) {
      iVar2 = FUN_0055aa68(*(int *)(local_18 + 0xc4) + 0x70,0);
      iVar2 = iVar2 + -2;
      if (iVar2 < local_54) {
        local_78.bottom = local_78.top + iVar2;
        local_54 = iVar2;
      }
      piVar7 = *(int **)(*(int *)(local_18 + 0xc4) + 0x84);
      iVar2 = (**(code **)(*piVar7 + 0x2c))();
      iVar6 = iVar2 / 3;
      local_88[0] = FUN_0052ceb0(local_1c,iVar2 % 3,3,iVar6);
      local_88[0] = iVar6 * local_88[0];
      local_88[1] = 0;
      iVar2 = (**(code **)(*piVar7 + 0x2c))();
      local_88[2] = iVar2 / 3 + local_88[0];
      local_7c = (**(code **)(*piVar7 + 0x20))();
      piVar7 = local_88;
      FUN_00407b64(8,2,8,local_9c,4);
      FUN_0052c134(local_2c,*(undefined4 *)(*(int *)(local_18 + 0xc4) + 0x84),&local_78,local_9c,
                   piVar7);
      cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),0);
      if (cVar1 != '\0') {
        iVar2 = FUN_0043b8dc(local_2c);
        FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),0xffffff);
      }
      cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),2);
      if (cVar1 != '\0') {
        local_40 = 2;
        local_44 = 0xe5a8d;
      }
    }
    else {
      uVar10 = 1;
      uVar3 = FUN_0052ceb0(local_1c);
      ptVar9 = &local_78;
      FUN_00407b80(local_78.left,local_78.top,local_a4,ptVar9,uVar3,uVar10);
      puVar8 = local_a4;
      uVar4 = 0;
      iVar2 = local_4c;
      piVar7 = local_2c;
      FUN_0055af0c(*(undefined4 *)(*(int *)(local_18 + 0xc0) + 0x4c),0,0,local_c8);
      FUN_0053e558(local_24,local_50,local_c8,iVar2,uVar4,piVar7,puVar8,ptVar9,uVar3,uVar10);
    }
  }
  else if (cVar1 == '\x02') {
    uVar3 = FUN_0052ceb0(local_1c);
    local_48 = FUN_0043da8c(uVar3,1);
    iVar2 = FUN_0055aa68(*(int *)(local_18 + 0xc4) + 0x70,0);
    iVar2 = iVar2 + -2;
    if (iVar2 < local_54) {
      local_78.top = local_78.bottom - iVar2;
      local_54 = iVar2;
    }
    if (-1 < local_24) {
      if (*(char *)(local_1c + 0xb0) == '\0') {
        InflateRect(&local_78,0,-1);
        FUN_00407c24(&local_78,0,1);
      }
      uVar10 = 1;
      uVar3 = FUN_0052ceb0(local_1c);
      ptVar9 = &local_78;
      FUN_00407b80(local_78.left,local_78.top,local_a4,ptVar9,uVar3,uVar10);
      puVar8 = local_a4;
      uVar4 = 1;
      iVar2 = local_4c;
      piVar7 = local_2c;
      FUN_0055af0c(param_5,0,0,local_c8);
      FUN_0053e558(local_24,*(undefined4 *)(*local_58 + 8),local_c8,iVar2,uVar4,piVar7,puVar8,ptVar9
                   ,uVar3,uVar10);
      cVar1 = FUN_0052d574(*(undefined4 *)(local_1c + 0x70),2);
      if (cVar1 != '\0') {
        iVar2 = FUN_0043da8c(local_48,1);
        local_40 = *(undefined4 *)
                    (*(int *)(local_4c + 0x7894) + local_24 * 300 + 0x3c + iVar2 * 0x38);
        iVar2 = FUN_0043da8c(local_48,1);
        local_44 = *(undefined4 *)
                    (*(int *)(local_4c + 0x7894) + local_24 * 300 + 0x38 + iVar2 * 0x38);
      }
    }
    iVar2 = FUN_0055aa54(&local_78,0);
    uVar5 = (iVar2 - *(int *)(local_1c + 0x98)) - 1;
    iVar2 = (int)uVar5 >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((uVar5 & 1) != 0);
    }
    local_78.left = local_78.left + iVar2;
    local_78.right = *(int *)(local_1c + 0x98) + local_78.left;
  }
  else {
    if (cVar1 == '\x04') goto LAB_0053eca3;
    local_48 = (uint)*(byte *)(local_18 + 0x25c);
  }
  FUN_0053dedc(&local_78);
  if (*(char *)(local_1c + 0x14) != '\0') {
    iVar2 = **(int **)(local_18 + 0x264);
    cVar1 = (**(code **)(iVar2 + 0x50))(*(int **)(local_18 + 0x264),iVar2,puVar11);
    if (cVar1 != '\0') goto LAB_0053ee80;
  }
  FUN_00512efc(param_5,local_2c,0x80,&local_68,&local_68);
  FUN_004043ac(local_2c);
LAB_0053ee80:
  puVar11 = puStack_d8;
  *in_FS_OFFSET = uStack_e0;
  puStack_d8 = &LAB_0053eeb0;
  puStack_dc = (undefined1 *)0x53ee98;
  FUN_004052dc(&local_8c,uStack_e0,puVar11);
  puStack_dc = (undefined1 *)0x53eea0;
  FUN_004052dc(&local_50);
  puStack_dc = (undefined1 *)0x53eea8;
  FUN_004052dc(local_34);
  return;
}

