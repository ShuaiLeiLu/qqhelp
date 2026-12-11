// rea decompile_all
// name: FUN_004db7ac
// address: 0x4db7ac
// body: available
// range: 0x4db7ac-0x4db9bd inclusive
// range: 0x4db9c5-0x4dbb39 inclusive
// range: 0x4dbbaf-0x4dc0fc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4db929 (push 0x4db9be followed by fs-segment stack chaining); handler 0x4db9be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


UINT * FUN_004db7ac(int *param_1,UINT *param_2)

{
  char cVar1;
  ushort uVar2;
  UINT *pUVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  UINT UVar7;
  UINT *pUVar8;
  uint uVar9;
  BOOL BVar10;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b4 [128];
  int *local_c;
  UINT *local_8;
  
  pUVar8 = (UINT *)*param_2;
  local_8 = param_2;
  if ((int)pUVar8 < 0x83) {
    pUVar3 = pUVar8;
    if ((pUVar8 == (UINT *)0x82) || (pUVar3 = (UINT *)0x0, pUVar8 == (UINT *)0x2)) {
      if ((char)param_1[0x1a] == '\0') {
        iVar4 = *(int *)(param_1[0x1b] + 0x44);
        if (((iVar4 != 0) && (cVar1 = FUN_00404544(iVar4,PTR_LAB_00455f20), cVar1 != '\0')) &&
           (iVar4 = FUN_0045d814(iVar4), -1 < iVar4 + -1)) {
          iVar5 = 0;
          do {
            uVar6 = FUN_0045d7d8(*(undefined4 *)(param_1[0x1b] + 0x44),iVar5);
            cVar1 = FUN_00404544(uVar6,PTR_PTR_0048344c);
            if (cVar1 != '\0') {
              uVar6 = FUN_0045d7d8(*(undefined4 *)(param_1[0x1b] + 0x44),iVar5);
              FUN_0045b388(uVar6,2,0);
            }
            iVar5 = iVar5 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        if ((param_1[0x14] == 0) && (*(short *)((int)param_1 + 0x4a) == 0)) {
          pUVar8 = (UINT *)SendMessageA((HWND)param_1[0x15],*local_8,local_8[1],local_8[2]);
          local_8[3] = (UINT)pUVar8;
          return pUVar8;
        }
        uVar6 = *in_FS_OFFSET;
        *in_FS_OFFSET = auStackY_b4 + 0x90;
        local_c = param_1;
        if (*(int *)(param_1[0x1b] + 0x44) == 0) {
          UVar7 = FUN_004e5c34(param_1,param_1[0x15],*local_8,local_8 + 2,local_8[1]);
          local_8[3] = UVar7;
          if (UVar7 == 0) {
            FUN_004d753c(param_1[0x15],0,0,&local_c);
          }
        }
        else {
          FUN_004d753c(param_1[0x15],0,0,&local_c);
          UVar7 = SendMessageA((HWND)param_1[0x15],*local_8,local_8[1],local_8[2]);
          local_8[3] = UVar7;
        }
        *in_FS_OFFSET = uVar6;
        local_8[3] = 1;
        return local_8;
      }
    }
    else {
      pUVar3 = (UINT *)((int)pUVar8 - 0x7b);
      if (((pUVar3 == (UINT *)0x0) && (iVar4 = param_1[0x1b], iVar4 != 0)) &&
         ((*(int *)(iVar4 + 0x44) != 0 && (pUVar3 = *(UINT **)(iVar4 + 0x44), pUVar3[0x1f] != 0))))
      {
        iVar4 = FUN_0056d940(iVar4);
        pUVar3 = (UINT *)0x0;
        if (iVar4 != 0) {
          iVar4 = param_1[0x1b];
          iVar5 = FUN_0056d940(iVar4);
          uVar9 = (uint)*(byte *)(iVar5 + 0x3c);
          iVar5 = FUN_0056d940(param_1[0x1b]);
          pUVar3 = (UINT *)FUN_00520fcc(*(undefined4 *)(iVar5 + 0x44),
                                        *(undefined4 *)(*(int *)(iVar4 + 0x44) + 0x7c),uVar9);
        }
      }
    }
  }
  else {
    if (pUVar8 == (UINT *)0x128) {
      return (UINT *)0x0;
    }
    pUVar3 = (UINT *)((int)pUVar8 - 0xb033);
    if (((pUVar3 == (UINT *)0x0) &&
        (pUVar3 = (UINT *)IsWindowVisible((HWND)param_1[0x15]), pUVar3 == (UINT *)0x0)) &&
       (pUVar3 = (UINT *)param_1[0x1b], pUVar3[0x11] != 0)) {
      iVar4 = *(int *)(param_1[0x1b] + 0x44);
      pUVar3 = (UINT *)FUN_00404544(iVar4,PTR_LAB_00445a44);
      if (((char)pUVar3 != '\0') && (*(int *)(iVar4 + 8) == 0)) {
        return pUVar3;
      }
    }
  }
  if ((char)param_1[0x1a] != '\0') {
    return pUVar3;
  }
  if ((param_1[0x1b] == 0) || (cVar1 = FUN_0056e41c(param_1[0x1b],0), cVar1 == '\0')) {
    if ((param_1[0x1b] != 0) &&
       (((*local_8 == 0xa100 && (*(short *)((int)local_8 + 6) == 1)) &&
        (UVar7 = FUN_0056d940(param_1[0x1b]), UVar7 == local_8[2])))) {
      FUN_0056ee18(param_1[0x1b],1);
    }
    pUVar8 = (UINT *)FUN_004e5c34(param_1,param_1[0x15],*local_8);
    local_8[3] = (UINT)pUVar8;
    return pUVar8;
  }
  UVar7 = *local_8;
  if ((int)UVar7 < 0xa4) {
    if (UVar7 == 0xa3) {
      UVar7 = local_8[1];
      if ((UVar7 == 6) || (UVar7 == 7)) {
        pUVar8 = (UINT *)FUN_004daef0(param_1,param_1[0x15],UVar7);
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      }
    }
    else if ((int)UVar7 < 0x85) {
      if (UVar7 == 0x84) {
        pUVar8 = (UINT *)FUN_004daba4(param_1,param_1[0x15],local_8[1]);
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      }
      if (UVar7 == 0x4e) {
        pUVar8 = (UINT *)FUN_004d9c70(param_1,param_1[0x15],local_8[1]);
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      }
      if (UVar7 == 0x7d) {
        if ((char)param_1[0x26] == '\0') {
          pUVar8 = (UINT *)FUN_004dab60(param_1,param_1[0x15],local_8[1]);
          local_8[3] = (UINT)pUVar8;
          return pUVar8;
        }
        local_8[3] = 0;
        return local_8;
      }
      if (UVar7 == 0x83) {
        pUVar8 = (UINT *)FUN_004d9a98(param_1,param_1[0x15],local_8[1]);
        local_8[3] = (UINT)pUVar8;
        *(undefined1 *)(param_1 + 0x1e) = 1;
        return pUVar8;
      }
    }
    else if (UVar7 == 0x85) {
      if ((char)param_1[0x1e] == '\0') {
        SetWindowPos((HWND)param_1[0x15],(HWND)0x0,0,0,0,0,0x37);
      }
      BVar10 = IsWindowVisible((HWND)param_1[0x15]);
      if (((BVar10 != 0) && (cVar1 = FUN_0056b834(param_1[0x1b],0), cVar1 == '\0')) &&
         ((char)param_1[0x17] == '\0')) {
        UVar7 = FUN_004d9580(param_1,param_1[0x15],0xffffffff);
        local_8[3] = UVar7;
      }
    }
    else {
      if (UVar7 == 0xa0) {
        pUVar8 = (UINT *)FUN_004daa30(param_1,param_1[0x15],local_8[1]);
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      }
      if ((UVar7 == 0xa1) && ((UVar7 = local_8[1], UVar7 == 6 || (UVar7 == 7)))) {
        pUVar8 = (UINT *)FUN_004daef0(param_1,param_1[0x15],UVar7);
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      }
    }
  }
  else if ((int)UVar7 < 0x114) {
    if (UVar7 == 0x113) {
      pUVar8 = (UINT *)FUN_004db518(param_1,param_1[0x15],local_8[1]);
      local_8[3] = (UINT)pUVar8;
      if ((char)param_1[0x17] != '\0') {
        return pUVar8;
      }
      if ((char)param_1[0x21] == '\0') {
        pUVar8 = (UINT *)FUN_004d6f10(param_1,1);
        return pUVar8;
      }
      return pUVar8;
    }
    if ((UVar7 - 0xa4 < 2) || (UVar7 - 0xa7 < 2)) {
      if ((local_8[1] == 6) || (local_8[1] == 7)) {
        local_8[3] = 0;
        return local_8;
      }
    }
    else if ((UVar7 == 0x112) && ((short)local_8[1] == -0xf89)) {
      return local_8;
    }
  }
  else {
    if (UVar7 == 0x200) {
      pUVar8 = (UINT *)FUN_004da898(param_1,param_1[0x15],local_8[1]);
      local_8[3] = (UINT)pUVar8;
      return pUVar8;
    }
    if (UVar7 == 0x202) {
      pUVar8 = (UINT *)FUN_004db140(param_1,param_1[0x15],local_8[1]);
      local_8[3] = (UINT)pUVar8;
      return pUVar8;
    }
    if (UVar7 == 0xa100) {
      switch(*(undefined2 *)((int)local_8 + 6)) {
      case 1:
        UVar7 = FUN_0056d940(param_1[0x1b]);
        if (UVar7 == local_8[2]) {
          FUN_0056ee18(param_1[0x1b],1);
          FUN_004d6034(*(undefined4 *)(param_1[0x1b] + 0x44),param_1[0x15],local_8);
        }
        break;
      case 2:
        UVar7 = FUN_0056d940(param_1[0x1b]);
        if ((UVar7 == local_8[2]) && ((char)param_1[0x1a] == '\0')) {
          (**(code **)(*param_1 + 0xc))();
        }
        break;
      case 3:
        UVar7 = FUN_0056d940(param_1[0x1b]);
        if (UVar7 == local_8[2]) {
          FUN_0056ee18(param_1[0x1b],1);
          *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
        }
        break;
      case 6:
        iVar4 = param_1[0x1b];
        if (*(char *)(iVar4 + 0x28) != '\0') {
          if (*(char *)(iVar4 + 0x28) == '\0') {
            uVar2 = *(ushort *)(iVar4 + 0x56) & 1;
            if (uVar2 != 1) {
              return (UINT *)(uint)uVar2;
            }
            if (*(int *)(iVar4 + 0x44) == 0) {
              return (UINT *)0x0;
            }
            pUVar8 = (UINT *)FUN_0051bf58();
            return pUVar8;
          }
          pUVar8 = (UINT *)FUN_0056b834(iVar4,1);
          if ((char)pUVar8 != '\0') {
            return pUVar8;
          }
          RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x501);
          if (*(int *)(param_1[0x1b] + 0x44) == 0) {
            return (UINT *)0x0;
          }
          pUVar8 = (UINT *)FUN_0051bf58();
          return pUVar8;
        }
        break;
      case 7:
        local_8[3] = 1;
        return local_8;
      case 8:
        *(bool *)(param_1[0x1b] + 0x28) = (short)local_8[1] == 1;
        break;
      case 0xf:
        if ((local_8[2] == 0) || (param_1[0x1b] == 0)) {
          local_8[3] = 0;
          return local_8;
        }
        FUN_0056e244(param_1[0x1b],*(undefined4 *)(local_8[2] + 4));
        local_8[3] = 1;
        return local_8;
      case 0x13:
        uVar9 = FUN_0056e4bc(param_1[0x1b]);
        local_8[3] = (UINT)(uVar9 & 0x7f);
        return (UINT *)(uVar9 & 0x7f);
      case 0x15:
        UVar7 = FUN_004e5c34(param_1,param_1[0x15],0xa100);
        local_8[3] = UVar7;
        if (UVar7 == 0) {
          pUVar8 = (UINT *)FUN_0056c41c(param_1[0x1b],0,0);
          local_8[3] = (UINT)pUVar8;
          return pUVar8;
        }
        return local_8;
      case 0x17:
        pUVar8 = (UINT *)FUN_004e5c34(param_1,param_1[0x15],0xa100);
        local_8[3] = (UINT)pUVar8;
        if (*(char *)(param_1[0x1b] + 0x80) == '\0') {
          return pUVar8;
        }
        pUVar8 = (UINT *)FUN_0056b834(param_1[0x1b],0);
        if ((char)pUVar8 == '\0') {
          FUN_004d615c(param_1[0x15],param_1 + 0xf,param_1 + 3);
          FUN_004d6fd8(param_1[0x1b],param_1[0x15],(char)param_1[1]);
          pUVar8 = (UINT *)FUN_004d68c0(param_1[0x1b],0,param_1);
          return pUVar8;
        }
        return pUVar8;
      case 0x22:
        if (param_1[0x1b] != 0) {
          UVar7 = FUN_004e5c34(param_1,param_1[0x15],0xa100);
          local_8[3] = UVar7;
          pUVar8 = (UINT *)local_8[2];
          if ((char)pUVar8[0xc] == '\0') {
            pUVar8 = (UINT *)FUN_0056bc84(param_1[0x1b],pUVar8,0);
            return pUVar8;
          }
          return pUVar8;
        }
        break;
      case 0x25:
        pUVar8 = (UINT *)param_1[0x1b];
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      case 0x3c:
        pUVar8 = *(UINT **)PTR_DAT_007870d0;
        local_8[3] = (UINT)pUVar8;
        return pUVar8;
      }
    }
  }
  UVar7 = FUN_004e5c34(param_1,param_1[0x15],*local_8);
  local_8[3] = UVar7;
  UVar7 = *local_8;
  if (UVar7 != 0x20a) {
    if (UVar7 == 0xb007) {
      pUVar8 = (UINT *)FUN_004d6f10(param_1,1);
      return pUVar8;
    }
    if ((UINT *)(UVar7 - 0xb043) != (UINT *)0x0) {
      return (UINT *)(UVar7 - 0xb043);
    }
  }
  pUVar8 = (UINT *)0x0;
  if ((char)param_1[0x17] == '\0') {
    pUVar8 = (UINT *)FUN_004d6f10(param_1,1);
  }
  return pUVar8;
}

