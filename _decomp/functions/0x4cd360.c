// rea decompile_all
// name: FUN_004cd360
// address: 0x4cd360
// body: available
// range: 0x4cd360-0x4cd39f inclusive
// range: 0x4cd526-0x4cd5f5 inclusive
// range: 0x4cd616-0x4cd8b5 inclusive
// range: 0x4cd8d0-0x4cda2d inclusive
// range: 0x4cdac7-0x4cddc4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cd360(int *param_1,int *param_2)

{
  char cVar1;
  HWND pHVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HRGN pHVar7;
  BOOL BVar8;
  undefined1 *puVar9;
  undefined1 local_2c [16];
  undefined1 local_1c [16];
  
  if ((*param_2 == 8) && ((*(byte *)(param_1 + 7) & 8) != 0)) {
    return;
  }
  if (*param_2 == 0xa100) {
    switch(*(undefined2 *)((int)param_2 + 6)) {
    case 1:
      iVar3 = FUN_0056d940(param_1[0x86]);
      if (iVar3 == param_2[2]) {
        *(undefined1 *)((int)param_1 + 0x21e) = 1;
        if (((*(byte *)(param_1 + 7) & 0x10) == 0) || (iVar3 = FUN_0051cb3c(param_1), iVar3 == 0)) {
          FUN_004ff28c(param_1 + 0x8e);
        }
        FUN_0056e4c0(param_2,param_1[0x86]);
        return;
      }
      break;
    case 2:
      iVar3 = FUN_0056d940(param_1[0x86]);
      if ((iVar3 == param_2[2]) && ((*(byte *)(param_1 + 7) & 8) == 0)) {
        FUN_004ff28c(param_1 + 0x8e);
        FUN_0056e4c0(param_2,param_1[0x86]);
        param_1[0xa1] = 0;
        BVar8 = 0;
        pHVar7 = (HRGN)0x0;
        pHVar2 = (HWND)FUN_00460b1c(param_1);
        SetWindowRgn(pHVar2,pHVar7,BVar8);
        (**(code **)(*param_1 + 0x80))();
        return;
      }
      break;
    case 3:
      iVar3 = FUN_0056d940(param_1[0x86]);
      if (iVar3 == param_2[2]) {
        FUN_004ff28c(param_1 + 0x8e);
        BVar8 = 0;
        pHVar7 = (HRGN)0x0;
        pHVar2 = (HWND)FUN_00460b1c(param_1);
        SetWindowRgn(pHVar2,pHVar7,BVar8);
        FUN_0056e4c0(param_2,param_1[0x86]);
        *(undefined1 *)((int)param_1 + 0x21e) = 1;
        if (*(int *)(param_1[0x86] + 0x5c) == 0) {
          (**(code **)(*param_1 + 0x80))();
          return;
        }
        return;
      }
      break;
    case 7:
      param_2[3] = 1;
      return;
    case 0x10:
      FUN_004ff28c(param_1 + 0x8e);
      return;
    case 0x17:
      FUN_004cce64(param_1);
      return;
    case 0x18:
      if ((HGDIOBJ)0x1 < (HGDIOBJ)param_1[0xa1]) {
        DeleteObject((HGDIOBJ)param_1[0xa1]);
        param_1[0xa1] = 0;
      }
    }
  }
  cVar1 = FUN_0051cab4(param_1);
  if ((cVar1 == '\0') || (cVar1 = FUN_0056e41c(param_1[0x86],1), cVar1 == '\0')) {
    if ((*param_2 - 0xb013U < 2) &&
       ((((*(byte *)(param_1 + 7) & 8) == 0 && ((*(byte *)(param_1 + 7) & 0x10) == 0)) &&
        (cVar1 = (**(code **)(*param_1 + 0x50))(), cVar1 != '\0')))) {
      iVar3 = *param_2;
      *(bool *)(param_1[0x86] + 0x55) = iVar3 == 0xb013;
      if (iVar3 == 0xb013) {
        if (*(short *)((int)param_1 + 0x22a) != 0) {
          (*(code *)param_1[0x8a])(param_1[0x8b],param_1);
        }
      }
      else if (*(short *)((int)param_1 + 0x232) != 0) {
        (*(code *)param_1[0x8c])(param_1[0x8d],param_1);
      }
      (**(code **)(*param_1 + 0x80))();
    }
    FUN_0044cdc8(param_1,param_2);
    return;
  }
  iVar3 = *param_2;
  if (iVar3 < 0x318) {
    if (iVar3 == 0x317) {
      *(undefined1 *)((int)param_1 + 0x21e) = 1;
      *(undefined1 *)(param_1[0x86] + 0x28) = 0;
      FUN_004cc74c(param_1,param_2[1]);
      return;
    }
    if (iVar3 < 0x10) {
      if (iVar3 == 0xf) {
        if ((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
          if (param_1[0xc] == 0) {
            return;
          }
          FUN_004cc74c(param_1,param_2[1]);
          if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
            return;
          }
        }
      }
      else {
        switch(iVar3) {
        case 3:
          iVar3 = FUN_0056d940(param_1[0x86]);
          if (*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_1[0x86] + 0x34) * 300) < 1)
          {
            iVar3 = FUN_0056d940(param_1[0x86]);
            if (((*(int *)(*(int *)(iVar3 + 0x7894) + 8 + *(int *)(param_1[0x86] + 0x34) * 300) < 1)
                || (iVar3 = FUN_0056d940(param_1[0x86]),
                   *(int *)(*(int *)(iVar3 + 0x7894) + 0x78 + *(int *)(param_1[0x86] + 0x34) * 300)
                   < 1)) || (cVar1 = FUN_0056d5dc(param_1[0x86]), cVar1 == '\0')) break;
          }
          *(undefined1 *)(param_1[0x86] + 0x80) = 1;
          (**(code **)(*param_1 + 0x80))();
          break;
        case 5:
          *(undefined1 *)((int)param_1 + 0x21e) = 1;
          FUN_004c1df8(param_1[0x86] + 0x24);
          break;
        case 7:
          goto LAB_004cdac7;
        case 8:
LAB_004cdb63:
          if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (*(char *)((int)param_1 + 0x57) != '\0')) {
            cVar1 = (**(code **)(*param_1 + 0x50))();
            if ((cVar1 == '\0') || ((*(byte *)(param_1 + 7) & 8) != 0)) {
              FUN_0044cdc8(param_1,param_2);
              return;
            }
            if (param_1[0x8e] != 0) {
              FUN_004ff28c(param_1 + 0x8e);
            }
            FUN_0045b388(param_1,0xb,0,0);
            FUN_0044cdc8(param_1,param_2);
            FUN_0045b388(param_1,0xb,1,0);
            cVar1 = FUN_0056e41c(param_1[0x86],0);
            if (cVar1 == '\0') {
              return;
            }
            *(undefined1 *)(param_1[0x86] + 0x54) = 0;
            *(undefined1 *)((int)param_1 + 0x21e) = 1;
            FUN_0056d9ec(param_1[0x86],0);
            if (*(int *)(param_1[0x86] + 0x24) == -1) {
              return;
            }
            FUN_004c1df8(param_1[0x86] + 0x24);
            *(undefined4 *)(param_1[0x86] + 0x24) = 0xffffffff;
            return;
          }
          break;
        case 10:
          goto LAB_004cddbe;
        }
      }
    }
    else if (iVar3 == 0x14) {
      if ((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
        if ((param_2[1] != 0) &&
           ((*(int *)(param_1[0x86] + 0x4c) != 0 &&
            (cVar1 = FUN_0056b834(param_1[0x86],0), cVar1 == '\0')))) {
          if (*(char *)(param_1[0x86] + 0x80) != '\0') {
            FUN_004cce64(param_1);
          }
          if ((*(char *)(param_1[0x86] + 0x80) == '\0') &&
             ((param_1[0x8e] == 0 || (*(char *)(param_1[0x8e] + 0x40) == '\0')))) {
            FUN_00407b64(0,0,param_1[0x12],local_2c,param_1[0x13]);
            puVar9 = local_2c;
            iVar3 = param_2[1];
            uVar6 = 0;
            uVar5 = 0;
            uVar4 = 0;
            FUN_00407b64(0,0,0,local_1c,0);
            FUN_0056fc60(param_1,param_1[0x86],local_1c,uVar4,uVar5,uVar6,iVar3,puVar9);
          }
        }
        param_2[3] = 0;
        return;
      }
    }
    else if (iVar3 == 0x46) {
      *(undefined1 *)((int)param_1 + 0x21e) = 1;
    }
    else if (iVar3 == 0x47) {
      *(undefined1 *)((int)param_1 + 0x21e) = 1;
      *(undefined1 *)(param_1[0x86] + 0x80) = 1;
    }
    else if ((iVar3 == 0x128) &&
            ((*(char *)((int)param_1 + 0x57) != '\0' || ((*(byte *)(param_1 + 7) & 0x10) != 0)))) {
      param_2[3] = 1;
      return;
    }
  }
  else if (iVar3 < 0xb015) {
    if (iVar3 == 0xb014) {
      cVar1 = (**(code **)(*param_1 + 0x50))();
      if ((cVar1 != '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
        if (*(short *)((int)param_1 + 0x232) != 0) {
          (*(code *)param_1[0x8c])(param_1[0x8d],param_1);
        }
        iVar3 = param_1[0x86];
        *(undefined1 *)(iVar3 + 0x55) = 0;
        *(undefined1 *)(iVar3 + 0x80) = 0;
        uVar4 = FUN_004ff0fc(1,(char)param_1[0x8f],0);
        FUN_004ff204(param_1 + 0x8e,iVar3,0,1,uVar4);
      }
    }
    else if (iVar3 < 0xb008) {
      if (iVar3 == 0xb007) {
        if (*(char *)((int)param_1 + 0x57) != '\0') {
          if ((char)PTR_LAB_00408cff_1_0077ada4 == '\0') {
            FUN_0045b388(param_1,0xb,0,0);
          }
          FUN_0044cdc8(param_1,param_2);
          if ((char)PTR_LAB_00408cff_1_0077ada4 == '\0') {
            FUN_0045b388(param_1,0xb,1,0);
          }
        }
      }
      else if (iVar3 == 0xa100) {
        if (*(short *)((int)param_2 + 6) == 6) {
          cVar1 = FUN_0056d954(param_1[0x86]);
          if (cVar1 != '\0') {
            cVar1 = FUN_0056b834(param_1[0x86],1);
            if (cVar1 == '\0') {
              (**(code **)(*param_1 + 0x80))();
              return;
            }
            return;
          }
          cVar1 = FUN_0056e4c0(param_2,param_1[0x86]);
          if (cVar1 != '\0') {
            return;
          }
        }
      }
      else if ((((iVar3 == 0xb006) && (cVar1 = (**(code **)(*param_1 + 0x50))(), cVar1 != '\0')) &&
               (cVar1 = FUN_004045b4(param_1), cVar1 != '\0')) && ((short)param_2[1] == 0x20)) {
        FUN_004ff28c(param_1 + 0x8e);
        *(undefined1 *)((int)param_1 + 0x21e) = 1;
        iVar3 = param_1[0x86];
        *(undefined1 *)(iVar3 + 0x80) = 1;
        if (*(int *)(iVar3 + 0x24) != -1) {
          FUN_004c1df8(iVar3 + 0x24);
          *(undefined4 *)(param_1[0x86] + 0x24) = 0xffffffff;
        }
        (**(code **)(*param_1 + 0x80))();
      }
    }
    else if (iVar3 == 0xb012) {
      if ((*(byte *)(param_1 + 7) & 8) == 0) {
        FUN_0056d9ec(param_1[0x86],0);
        return;
      }
    }
    else if (((iVar3 == 0xb013) && (cVar1 = (**(code **)(*param_1 + 0x50))(), cVar1 != '\0')) &&
            (((*(byte *)(param_1 + 7) & 0x10) == 0 && (*(char *)(param_1[0x86] + 0x55) == '\0')))) {
      iVar3 = FUN_0056d940(param_1[0x86]);
      cVar1 = FUN_00569920(*(undefined4 *)(iVar3 + 0xc4),1);
      if (cVar1 == '\0') {
        if (*(short *)((int)param_1 + 0x22a) != 0) {
          (*(code *)param_1[0x8a])(param_1[0x8b],param_1);
        }
        iVar3 = param_1[0x86];
        *(undefined1 *)(iVar3 + 0x55) = 1;
        *(undefined1 *)(iVar3 + 0x80) = 0;
        uVar4 = FUN_004ff0fc(0,(char)param_1[0x8f],0);
        FUN_004ff204(param_1 + 0x8e,iVar3,0,1,uVar4);
      }
    }
  }
  else if (iVar3 == 0xb01a) {
LAB_004cdac7:
    if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (*(char *)((int)param_1 + 0x57) != '\0')) {
      cVar1 = (**(code **)(*param_1 + 0x50))();
      if ((cVar1 == '\0') ||
         (((*(byte *)(param_1 + 7) & 8) != 0 || ((char)PTR_LAB_00408cff_1_0077ada4 != '\0')))) {
        FUN_0044cdc8(param_1,param_2);
        return;
      }
      FUN_0045b388(param_1,0xb,0,0);
      PTR_LAB_00408cff_1_0077ada4._0_1_ = 1;
      FUN_0044cdc8(param_1,param_2);
      FUN_0045b388(param_1,0xb,1,0);
      PTR_LAB_00408cff_1_0077ada4._0_1_ = 0;
      if (param_1[0x8e] == 0) {
        FUN_0056d9ec(param_1[0x86],0);
        return;
      }
      FUN_004ff2b8();
      return;
    }
  }
  else {
    if (iVar3 == 0xb01b) goto LAB_004cdb63;
    if (iVar3 == 0xb029) {
      *(undefined1 *)(param_1[0x86] + 0x28) = 0;
    }
    else if (iVar3 == 0xbc2b) {
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 1;
      return;
    }
  }
  FUN_0056ef4c(param_2,param_1[0x86]);
  FUN_0044cdc8(param_1,param_2);
  if ((*(byte *)(param_1 + 7) & 8) == 0) {
    iVar3 = *param_2;
    if (iVar3 < 0xb00c) {
      if (iVar3 == 0xb00b) {
        iVar3 = param_1[0x86];
        *(undefined1 *)(iVar3 + 0x80) = 1;
        *(undefined1 *)(iVar3 + 0x28) = 0;
        if ((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
          (**(code **)(*param_1 + 0x80))();
        }
      }
      else if (iVar3 == 0x30) {
        if ((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
          iVar3 = param_1[0x86];
          *(undefined1 *)(iVar3 + 0x28) = 0;
          FUN_0056d9ec(iVar3,0);
        }
      }
      else if ((iVar3 == 0xb004) && (*(int *)(param_1[0x86] + 0x24) != -1)) {
        FUN_004c1df8(param_1[0x86] + 0x24);
        *(undefined4 *)(param_1[0x86] + 0x24) = 0xffffffff;
      }
    }
    else if (iVar3 == 0xb00c) {
      if (((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) &&
         ((*(byte *)(param_1 + 7) & 8) == 0)) {
        cVar1 = (**(code **)(*param_1 + 0x50))();
        if (cVar1 == '\0') {
          FUN_004ff28c(param_1 + 0x8e);
        }
        iVar3 = param_1[0x86];
        *(undefined1 *)(iVar3 + 0x28) = 0;
        FUN_0056d9ec(iVar3,0);
      }
    }
    else if ((iVar3 == 0xb03f) && (iVar3 = (**(code **)(*param_1 + 0x3c))(), iVar3 != 0)) {
      iVar3 = (**(code **)(*param_1 + 0x3c))();
      (**(code **)(*param_1 + 100))(param_1,*(undefined1 *)(iVar3 + 0x6a));
    }
  }
LAB_004cddbe:
  return;
}

