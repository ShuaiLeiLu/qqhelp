// rea decompile_all
// name: FUN_004d0544
// address: 0x4d0544
// body: available
// range: 0x4d0544-0x4d0583 inclusive
// range: 0x4d070b-0x4d07db inclusive
// range: 0x4d07fc-0x4d0aa2 inclusive
// range: 0x4d0aaf-0x4d0c3d inclusive
// range: 0x4d0cb1-0x4d0f8e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d0544(int *param_1,int *param_2)

{
  byte bVar1;
  char cVar2;
  HWND pHVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  HRGN pHVar8;
  BOOL BVar9;
  undefined1 *puVar10;
  undefined1 local_2c [16];
  undefined1 local_1c [16];
  
  if ((*param_2 == 8) && ((*(byte *)(param_1 + 7) & 8) != 0)) {
    return;
  }
  if (*param_2 == 0xa100) {
    switch(*(undefined2 *)((int)param_2 + 6)) {
    case 1:
      iVar4 = FUN_0056d940(param_1[0x8d]);
      if (iVar4 == param_2[2]) {
        *(undefined1 *)((int)param_1 + 0x23a) = 1;
        FUN_004ff28c(param_1 + 0x96);
        FUN_0056ef4c(param_2,param_1[0x8d]);
        return;
      }
      break;
    case 2:
      iVar4 = FUN_0056d940(param_1[0x8d]);
      if ((iVar4 == param_2[2]) && ((*(byte *)(param_1 + 7) & 8) == 0)) {
        FUN_004ff28c(param_1 + 0x96);
        FUN_0056ef4c(param_2,param_1[0x8d]);
        param_1[0xa7] = 0;
        BVar9 = 0;
        pHVar8 = (HRGN)0x0;
        pHVar3 = (HWND)FUN_00460b1c(param_1);
        SetWindowRgn(pHVar3,pHVar8,BVar9);
        (**(code **)(*param_1 + 0x80))();
        return;
      }
      break;
    case 3:
      iVar4 = FUN_0056d940(param_1[0x8d]);
      if (iVar4 == param_2[2]) {
        FUN_004ff28c(param_1 + 0x96);
        BVar9 = 0;
        pHVar8 = (HRGN)0x0;
        pHVar3 = (HWND)FUN_00460b1c(param_1);
        SetWindowRgn(pHVar3,pHVar8,BVar9);
        FUN_0056ef4c(param_2,param_1[0x8d]);
        *(undefined1 *)((int)param_1 + 0x23a) = 1;
        if (*(int *)(param_1[0x8d] + 0x5c) == 0) {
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
      FUN_004ff28c(param_1 + 0x96);
      (**(code **)(*param_1 + 0x80))();
      return;
    case 0x17:
      bVar1 = FUN_004cfd10(param_1);
      param_2[3] = (bVar1 ^ 1) & 0x7f;
      return;
    case 0x18:
      if ((HGDIOBJ)0x1 < (HGDIOBJ)param_1[0xa7]) {
        DeleteObject((HGDIOBJ)param_1[0xa7]);
        param_1[0xa7] = 0;
      }
    }
  }
  cVar2 = FUN_0051cab4(param_1);
  if (cVar2 == '\0') {
LAB_004d072b:
    if (*param_2 == 0xb013) {
      *(undefined1 *)(param_1[0x8d] + 0x55) = 1;
      if (((*(short *)((int)param_1 + 0x24a) != 0) &&
          (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
         ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
        (*(code *)param_1[0x92])(param_1[0x93],param_1);
      }
    }
    else if (((*param_2 == 0xb014) &&
             (*(undefined1 *)(param_1[0x8d] + 0x55) = 0, *(short *)((int)param_1 + 0x252) != 0)) &&
            ((cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0' &&
             ((*(byte *)(param_1 + 7) & 0x10) == 0)))) {
      (*(code *)param_1[0x94])(param_1[0x95],param_1);
    }
    FUN_0044cdc8(param_1,param_2);
    return;
  }
  cVar2 = FUN_0056e41c(param_1[0x8d],1);
  if (cVar2 == '\0') goto LAB_004d072b;
  iVar4 = *param_2;
  if (iVar4 < 0x318) {
    if (iVar4 == 0x317) {
      *(undefined1 *)((int)param_1 + 0x23a) = 1;
      *(undefined1 *)(param_1[0x8d] + 0x28) = 0;
      FUN_004cf5a4(param_1,param_2[1]);
      return;
    }
    if (0xc < iVar4) {
      if (iVar4 < 0x47) {
        if (iVar4 == 0x46) {
          *(undefined1 *)((int)param_1 + 0x23a) = 1;
        }
        else if (iVar4 == 0xf) {
          if ((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
            if (param_1[0xc] == 0) {
              return;
            }
            FUN_004cf5a4(param_1,param_2[1]);
            if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
              return;
            }
          }
        }
        else if ((iVar4 == 0x14) &&
                ((*(char *)((int)param_1 + 0x57) != '\0' || ((*(byte *)(param_1 + 7) & 0x10) != 0)))
                ) {
          if ((param_2[1] != 0) &&
             (((*(int *)(param_1[0x8d] + 0x4c) != 0 && (*(char *)(param_1[0x8d] + 0x80) == '\0')) &&
              ((param_1[0x96] == 0 || (*(char *)(param_1[0x96] + 0x40) == '\0')))))) {
            FUN_00407b64(0,0,param_1[0x12],local_2c,param_1[0x13]);
            puVar10 = local_2c;
            iVar4 = param_2[1];
            uVar7 = 0;
            uVar6 = 0;
            uVar5 = 0;
            FUN_00407b64(0,0,0,local_1c,0);
            FUN_0056fc60(param_1,param_1[0x8d],local_1c,uVar5,uVar6,uVar7,iVar4,puVar10);
          }
          param_2[3] = 0;
          return;
        }
      }
      else if (iVar4 == 0x47) {
        *(undefined1 *)((int)param_1 + 0x23a) = 1;
        *(undefined1 *)(param_1[0x8d] + 0x80) = 1;
      }
      else if ((iVar4 == 0x128) &&
              ((*(char *)((int)param_1 + 0x57) != '\0' || ((*(byte *)(param_1 + 7) & 0x10) != 0))))
      {
        param_2[3] = 0;
        return;
      }
      goto LAB_004d0e5c;
    }
    if (iVar4 == 0xc) {
      if (*(char *)((int)param_1 + 0x1a6) != '\0') {
        if (param_1[0x96] != 0) {
          FUN_004ff28c(param_1 + 0x96);
        }
        FUN_0045b388(param_1,0xb,0,0);
        FUN_0044cdc8(param_1,param_2);
        FUN_0045b388(param_1,0xb,1,0);
        return;
      }
      goto LAB_004d0e5c;
    }
    switch(iVar4) {
    case 3:
      iVar4 = FUN_0056d940(param_1[0x8d]);
      if (*(int *)(*(int *)(iVar4 + 0x7894) + 0x40 + *(int *)(param_1[0x8d] + 0x34) * 300) < 1) {
        iVar4 = FUN_0056d940(param_1[0x8d]);
        if ((*(int *)(*(int *)(iVar4 + 0x7894) + 0x78 + *(int *)(param_1[0x8d] + 0x34) * 300) < 1)
           || (cVar2 = FUN_0056d5dc(param_1[0x8d]), cVar2 == '\0')) break;
      }
      *(undefined1 *)(param_1[0x8d] + 0x80) = 1;
      (**(code **)(*param_1 + 0x80))();
      break;
    case 5:
      *(undefined1 *)((int)param_1 + 0x23a) = 1;
      break;
    case 7:
      goto LAB_004d0cb1;
    case 8:
      goto LAB_004d0d4d;
    case 10:
      return;
    }
  }
  else {
    if (iVar4 < 0xb015) {
      if (iVar4 == 0xb014) {
        cVar2 = (**(code **)(*param_1 + 0x50))();
        if ((cVar2 != '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
          if (*(short *)((int)param_1 + 0x252) != 0) {
            (*(code *)param_1[0x94])(param_1[0x95],param_1);
          }
          iVar4 = param_1[0x8d];
          *(undefined1 *)(iVar4 + 0x55) = 0;
          *(undefined1 *)(iVar4 + 0x80) = 0;
          uVar5 = FUN_004ff0fc(1,*(undefined1 *)((int)param_1 + 0x281),0);
          FUN_004ff204(param_1 + 0x96,iVar4,0,1,uVar5);
        }
      }
      else if (iVar4 < 0xb008) {
        if (iVar4 == 0xb007) {
          if (*(char *)((int)param_1 + 0x57) != '\0') {
            if ((char)PTR_LAB_00408cff_1_0077ada8 == '\0') {
              FUN_0045b388(param_1,0xb,0,0);
            }
            FUN_0044cdc8(param_1,param_2);
            if ((char)PTR_LAB_00408cff_1_0077ada8 == '\0') {
              FUN_0045b388(param_1,0xb,1,0);
            }
          }
        }
        else if (iVar4 == 0xa100) {
          if (*(short *)((int)param_2 + 6) == 6) {
            cVar2 = FUN_0056d954(param_1[0x8d]);
            if (cVar2 != '\0') {
              *(undefined1 *)(param_1[0x8d] + 0x28) = 0;
              (**(code **)(*param_1 + 0x80))();
              return;
            }
            cVar2 = FUN_0056e4c0(param_2,param_1[0x8d]);
            if (cVar2 != '\0') {
              return;
            }
          }
        }
        else if (((iVar4 == 0xb006) && (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
                ((cVar2 = FUN_004045b4(param_1), cVar2 != '\0' && ((short)param_2[1] == 0x20)))) {
          FUN_004ff28c(param_1 + 0x96);
          *(undefined1 *)((int)param_1 + 0x23a) = 1;
          iVar4 = param_1[0x8d];
          *(undefined1 *)(iVar4 + 0x80) = 1;
          if (*(int *)(iVar4 + 0x24) != -1) {
            FUN_004c1df8(iVar4 + 0x24);
            *(undefined4 *)(param_1[0x8d] + 0x24) = 0xffffffff;
          }
          (**(code **)(*param_1 + 0x80))();
        }
      }
      else if (iVar4 == 0xb012) {
        if (((*(byte *)(param_1 + 7) & 8) == 0) &&
           ((*(char *)((int)param_1 + 0x57) != '\0' || ((*(byte *)(param_1 + 7) & 0x10) != 0)))) {
          FUN_0056d9ec(param_1[0x8d],0);
          return;
        }
      }
      else if ((((iVar4 == 0xb013) && (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
               ((*(byte *)(param_1 + 7) & 0x10) == 0)) && (*(char *)(param_1[0x8d] + 0x55) == '\0'))
      {
        iVar4 = FUN_0056d940(param_1[0x8d]);
        cVar2 = FUN_00569920(*(undefined4 *)(iVar4 + 0xc4),1);
        if (cVar2 == '\0') {
          if (*(short *)((int)param_1 + 0x24a) != 0) {
            (*(code *)param_1[0x92])(param_1[0x93],param_1);
          }
          iVar4 = param_1[0x8d];
          *(undefined1 *)(iVar4 + 0x55) = 1;
          *(undefined1 *)(iVar4 + 0x80) = 0;
          uVar5 = FUN_004ff0fc(0,*(undefined1 *)((int)param_1 + 0x281),0);
          FUN_004ff204(param_1 + 0x96,iVar4,0,1,uVar5);
        }
      }
      goto LAB_004d0e5c;
    }
    if (iVar4 != 0xb01a) {
      if (iVar4 != 0xb01b) {
        if (iVar4 == 0xb029) {
          *(undefined1 *)(param_1[0x8d] + 0x28) = 0;
        }
        else if (iVar4 == 0xbc2b) {
          param_2[1] = 0;
          param_2[2] = 0;
          param_2[3] = 1;
          return;
        }
        goto LAB_004d0e5c;
      }
LAB_004d0d4d:
      if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (*(char *)((int)param_1 + 0x57) != '\0')) {
        cVar2 = (**(code **)(*param_1 + 0x50))();
        if ((cVar2 == '\0') || ((*(byte *)(param_1 + 7) & 8) != 0)) {
          FUN_0044cdc8(param_1,param_2);
          return;
        }
        if (param_1[0x96] != 0) {
          FUN_004ff28c(param_1 + 0x96);
        }
        FUN_0045b388(param_1,0xb,0,0);
        FUN_0044cdc8(param_1,param_2);
        FUN_0045b388(param_1,0xb,1,0);
        cVar2 = FUN_0056e41c(param_1[0x8d],0);
        if (cVar2 == '\0') {
          return;
        }
        iVar4 = param_1[0x8d];
        *(undefined1 *)(iVar4 + 0x54) = 0;
        FUN_0056d9ec(iVar4,0);
        if (*(int *)(param_1[0x8d] + 0x24) == -1) {
          return;
        }
        FUN_004c1df8(param_1[0x8d] + 0x24);
        *(undefined4 *)(param_1[0x8d] + 0x24) = 0xffffffff;
        return;
      }
      goto LAB_004d0e5c;
    }
LAB_004d0cb1:
    if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (*(char *)((int)param_1 + 0x57) != '\0')) {
      cVar2 = (**(code **)(*param_1 + 0x50))();
      if ((cVar2 == '\0') ||
         (((*(byte *)(param_1 + 7) & 8) != 0 || ((char)PTR_LAB_00408cff_1_0077ada8 != '\0')))) {
        FUN_0044cdc8(param_1,param_2);
        return;
      }
      FUN_0045b388(param_1,0xb,0,0);
      PTR_LAB_00408cff_1_0077ada8._0_1_ = 1;
      FUN_0044cdc8(param_1,param_2);
      FUN_0045b388(param_1,0xb,1,0);
      PTR_LAB_00408cff_1_0077ada8._0_1_ = 0;
      if (param_1[0x96] == 0) {
        FUN_0056d9ec(param_1[0x8d],0);
        return;
      }
      FUN_004ff2b8();
      return;
    }
  }
LAB_004d0e5c:
  FUN_0056ef4c(param_2,param_1[0x8d]);
  FUN_0044cdc8(param_1,param_2);
  iVar4 = *param_2;
  if (0xb00b < iVar4) {
    if (iVar4 == 0xb00c) {
      if ((*(char *)((int)param_1 + 0x57) == '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
        return;
      }
      if ((*(byte *)(param_1 + 7) & 8) != 0) {
        return;
      }
      cVar2 = (**(code **)(*param_1 + 0x50))();
      if (cVar2 == '\0') {
        FUN_004ff28c(param_1 + 0x96);
      }
      iVar4 = param_1[0x8d];
      *(undefined1 *)(iVar4 + 0x28) = 0;
      FUN_0056d9ec(iVar4,0);
      return;
    }
    if (iVar4 != 0xb03f) {
      return;
    }
    iVar4 = (**(code **)(*param_1 + 0x3c))();
    if (iVar4 == 0) {
      return;
    }
    iVar4 = (**(code **)(*param_1 + 0x3c))();
    (**(code **)(*param_1 + 100))(param_1,*(undefined1 *)(iVar4 + 0x6a));
    return;
  }
  if (iVar4 == 0xb00b) {
    if ((*(byte *)(param_1 + 7) & 8) != 0) {
      return;
    }
    if (*(char *)((int)param_1 + 0x57) == '\0') {
      return;
    }
    iVar4 = param_1[0x8d];
    *(undefined1 *)(iVar4 + 0x80) = 1;
    *(undefined1 *)(iVar4 + 0x28) = 0;
    if ((*(char *)((int)param_1 + 0x57) == '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
      return;
    }
    (**(code **)(*param_1 + 0x80))();
    return;
  }
  if (iVar4 == 0x30) {
    if ((*(char *)((int)param_1 + 0x57) == '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
      return;
    }
    iVar4 = param_1[0x8d];
    *(undefined1 *)(iVar4 + 0x28) = 0;
    FUN_0056d9ec(iVar4,0);
    return;
  }
  if (iVar4 != 0xb004) {
    return;
  }
  if (*(int *)(param_1[0x8d] + 0x24) == -1) {
    return;
  }
  FUN_004c1df8(param_1[0x8d] + 0x24);
  *(undefined4 *)(param_1[0x8d] + 0x24) = 0xffffffff;
  return;
}

