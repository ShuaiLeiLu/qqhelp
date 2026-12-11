// rea decompile_all
// name: FUN_004e54ec
// address: 0x4e54ec
// body: available
// range: 0x4e54ec-0x4e572c inclusive
// range: 0x4e5734-0x4e58a5 inclusive
// range: 0x4e591f-0x4e5c1c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e550a (push 0x4e5c1d followed by fs-segment stack chaining); handler 0x4e5c1d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e5688 (push 0x4e572d followed by fs-segment stack chaining); handler 0x4e572d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e54ec(int *param_1,UINT *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  BOOL BVar5;
  int iVar6;
  UINT UVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  UINT *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_20 = &LAB_004e5c1d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  UVar7 = *param_2;
  local_c = param_2;
  local_8 = param_1;
  if ((int)UVar7 < 0x83) {
    if ((UVar7 == 0x82) || (UVar7 == 2)) {
      iVar6 = *(int *)(param_1[0x1b] + 0x44);
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      if ((iVar6 != 0) &&
         ((puStack_1c = (undefined1 *)((int)register0x00000010 + -4),
          cVar2 = FUN_00404544(iVar6,PTR_LAB_00455f20), cVar2 != '\0' &&
          (iVar6 = FUN_0045d814(iVar6), -1 < iVar6 + -1)))) {
        iVar3 = 0;
        do {
          uVar4 = FUN_0045d7d8(*(undefined4 *)(local_8[0x1b] + 0x44),iVar3);
          cVar2 = FUN_00404544(uVar4,PTR_PTR_0048344c);
          if (cVar2 != '\0') {
            uVar4 = FUN_0045d7d8(*(undefined4 *)(local_8[0x1b] + 0x44),iVar3);
            FUN_0045b388(uVar4,2,0);
          }
          iVar3 = iVar3 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
      iVar6 = local_8[0x1b];
      if ((iVar6 != 0) && (-1 < *(int *)(iVar6 + 0x24))) {
        FUN_004c1df8(iVar6 + 0x24);
      }
      if ((local_8[0x14] != 0) || (*(short *)((int)local_8 + 0x4a) != 0)) {
        uVar4 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)register0x00000010 + -0x30;
        if (*(int *)(local_8[0x1b] + 0x44) == 0) {
          UVar7 = FUN_004e5c34(local_8,local_8[0x15],*local_c,local_c + 2,local_c[1]);
          local_c[3] = UVar7;
          if (UVar7 == 0) {
            FUN_004d79ac(local_8[0x15],0,0,&local_8);
          }
        }
        else {
          FUN_004d79ac(local_8[0x15],0,0,&local_8);
          UVar7 = SendMessageA((HWND)local_8[0x15],*local_c,local_c[1],local_c[2]);
          local_c[3] = UVar7;
        }
        *in_FS_OFFSET = uVar4;
        local_c[3] = 1;
        return;
      }
      UVar7 = SendMessageA((HWND)local_8[0x15],*local_c,local_c[1],local_c[2]);
      local_c[3] = UVar7;
      puVar1 = puStack_1c;
      goto LAB_004e5c07;
    }
    if (UVar7 == 5) {
      *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
      puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    }
    else if (UVar7 == 0xc) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      UVar7 = FUN_004e5c34(param_1,param_1[0x15],0xc);
      local_c[3] = UVar7;
      FUN_004f9234(local_8[0x15],&local_10);
      FUN_00405564(local_8 + 2,local_10);
      puVar1 = puStack_1c;
    }
    else {
      puVar1 = (undefined1 *)((int)register0x00000010 + -4);
      if ((((UVar7 == 0x7b) &&
           (iVar6 = param_1[0x1b], puVar1 = (undefined1 *)((int)register0x00000010 + -4), iVar6 != 0
           )) && (puVar1 = (undefined1 *)((int)register0x00000010 + -4), *(int *)(iVar6 + 0x44) != 0
                 )) &&
         ((puVar1 = (undefined1 *)((int)register0x00000010 + -4),
          *(int *)(*(int *)(iVar6 + 0x44) + 0x7c) != 0 &&
          (puStack_1c = (undefined1 *)((int)register0x00000010 + -4), iVar6 = FUN_0056d940(iVar6),
          puVar1 = puStack_1c, iVar6 != 0)))) {
        iVar6 = local_8[0x1b];
        iVar3 = FUN_0056d940(iVar6);
        uVar8 = (uint)*(byte *)(iVar3 + 0x3c);
        iVar3 = FUN_0056d940(local_8[0x1b]);
        FUN_00520fcc(*(undefined4 *)(iVar3 + 0x44),*(undefined4 *)(*(int *)(iVar6 + 0x44) + 0x7c),
                     uVar8);
        puVar1 = puStack_1c;
      }
    }
  }
  else {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (UVar7 == 0x128) goto LAB_004e5c07;
    if (UVar7 == 0x200) {
      puVar1 = (undefined1 *)((int)register0x00000010 + -4);
      if ((((*(int *)PTR_DAT_00786e3c != 0) &&
           (puVar1 = (undefined1 *)((int)register0x00000010 + -4),
           (*(byte *)(*(int *)PTR_DAT_00786e3c + 0x1c) & 0x10) == 0)) &&
          (BVar5 = IsWindowEnabled((HWND)param_1[0x15]), puVar1 = puStack_1c, BVar5 != 0)) &&
         (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) != local_8[0x15])) {
        FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,local_8[0x15]);
        puVar1 = puStack_1c;
      }
    }
    else {
      puVar1 = (undefined1 *)((int)register0x00000010 + -4);
      if (UVar7 == 0x317) {
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        UVar7 = SendMessageA((HWND)param_1[0x15],0xf,param_2[1],param_2[2]);
        local_c[3] = UVar7;
        puVar1 = puStack_1c;
        goto LAB_004e5c07;
      }
    }
  }
  puStack_1c = puVar1;
  if (((local_8[0x1b] == 0) || (iVar6 = FUN_0056d940(local_8[0x1b]), iVar6 == 0)) ||
     (iVar6 = FUN_0056d940(local_8[0x1b]), *(char *)(iVar6 + 0x3c) == '\0')) {
    UVar7 = FUN_004e5c34(local_8,local_8[0x15],*local_c);
    local_c[3] = UVar7;
    puVar1 = puStack_1c;
    goto LAB_004e5c07;
  }
  if (*local_c != 0xa100) goto switchD_004e589f_caseD_0;
  puVar1 = puStack_1c;
  switch(*(undefined2 *)((int)local_c + 6)) {
  case 1:
    UVar7 = FUN_0056d940(local_8[0x1b]);
    if (UVar7 == local_c[2]) {
      FUN_0056ee18(local_8[0x1b],1);
      iVar6 = local_8[0x1b];
      *(undefined1 *)(iVar6 + 0x80) = 1;
      FUN_004d6034(*(undefined4 *)(iVar6 + 0x44),local_8[0x15],local_c);
    }
    break;
  case 2:
    UVar7 = FUN_0056d940(local_8[0x1b]);
    if (UVar7 == local_c[2]) {
      (**(code **)(*local_8 + 0xc))();
    }
    break;
  case 3:
    UVar7 = FUN_0056d940(local_8[0x1b]);
    if (UVar7 == local_c[2]) {
      FUN_0056ee18(local_8[0x1b],1);
      iVar6 = local_8[0x1b];
      *(undefined1 *)(iVar6 + 0x80) = 1;
      *(undefined1 *)(iVar6 + 0x28) = 0;
      BVar5 = IsWindowVisible((HWND)local_8[0x15]);
      puVar1 = puStack_1c;
      if (BVar5 != 0) {
        SendMessageA((HWND)local_8[0x15],0xf,0,0);
        FUN_004d6034(*(undefined4 *)(local_8[0x1b] + 0x44),local_8[0x15],local_c);
        puVar1 = puStack_1c;
      }
      goto LAB_004e5c07;
    }
    break;
  case 6:
    if (*(char *)(local_8[0x1b] + 0x28) != '\0') {
      cVar2 = FUN_0056b834(local_8[0x1b],1);
      if (cVar2 == '\0') {
        SendMessageA((HWND)local_8[0x15],0x85,0,0);
        RedrawWindow((HWND)local_8[0x15],(RECT *)0x0,(HRGN)0x0,0x181);
      }
      puVar1 = puStack_1c;
      if (*(int *)(local_8[0x1b] + 0x44) != 0) {
        FUN_0051bf58();
        puVar1 = puStack_1c;
      }
      goto LAB_004e5c07;
    }
    break;
  case 7:
    local_c[3] = 1;
    goto LAB_004e5c07;
  case 10:
    if (local_8[0x1b] != 0) {
      uVar8 = FUN_0056d954(local_8[0x1b]);
      local_c[3] = uVar8 & 0x7f;
      puVar1 = puStack_1c;
      goto LAB_004e5c07;
    }
    break;
  case 0xf:
    if ((local_c[2] == 0) || (local_8[0x1b] == 0)) {
      local_c[3] = 0;
    }
    else {
      FUN_0056e244(local_8[0x1b],*(undefined4 *)(local_c[2] + 4));
      local_c[3] = 1;
      puVar1 = puStack_1c;
    }
    goto LAB_004e5c07;
  case 0x13:
    if (*(int *)(local_8[0x1b] + 0x44) != 0) {
      FUN_0056e4c0(local_c,local_8[0x1b]);
      puVar1 = puStack_1c;
      goto LAB_004e5c07;
    }
    break;
  case 0x15:
    local_c[3] = 0;
    UVar7 = FUN_004e5c34(local_8,local_8[0x15],*local_c);
    local_c[3] = UVar7;
    puVar1 = puStack_1c;
    if (UVar7 == 0) {
      UVar7 = FUN_0056c41c(local_8[0x1b],0,local_8[0x15]);
      local_c[3] = UVar7;
      puVar1 = puStack_1c;
    }
    goto LAB_004e5c07;
  case 0x17:
    if (local_8[0x1b] != 0) {
      FUN_004d6fd8(local_8[0x1b],local_8[0x15],0);
    }
    break;
  case 0x22:
    if (local_8[0x1b] != 0) {
      FUN_0056bc84(local_8[0x1b],local_c[2],0);
      puVar1 = puStack_1c;
      goto LAB_004e5c07;
    }
    break;
  case 0x25:
    local_c[3] = local_8[0x1b];
    goto LAB_004e5c07;
  case 0x26:
    if (local_c[2] == 0) {
      *(ushort *)(local_8[0x1b] + 0x56) = *(ushort *)(local_8[0x1b] + 0x56) & 0xfdff;
    }
    else {
      *(ushort *)(local_8[0x1b] + 0x56) = *(ushort *)(local_8[0x1b] + 0x56) | 0x200;
    }
    *(UINT *)(local_8[0x1b] + 0x5c) = local_c[2];
    break;
  case 0x3c:
    local_c[3] = *(UINT *)PTR_DAT_007870d0;
    goto LAB_004e5c07;
  }
switchD_004e589f_caseD_0:
  UVar7 = FUN_004e5c34(local_8,local_8[0x15],*local_c);
  local_c[3] = UVar7;
  puVar1 = puStack_1c;
LAB_004e5c07:
  puStack_1c = puVar1;
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004e5c24;
  puStack_20 = (undefined1 *)0x4e5c1c;
  FUN_004059e8(&local_10,uStack_24,puVar1);
  return;
}

