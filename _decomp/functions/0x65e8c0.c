// rea decompile_all
// name: FUN_0065e8c0
// address: 0x65e8c0
// body: available
// range: 0x65e8c0-0x65f2c6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065e8c0(int *param_1,int *param_2)

{
  ushort uVar1;
  char cVar2;
  int iVar3;
  DWORD DVar4;
  uint uVar5;
  HWND pHVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 uVar7;
  undefined4 uVar8;
  UINT Msg;
  undefined4 uVar9;
  LPARAM lParam;
  undefined1 *puVar10;
  undefined1 local_2c [16];
  undefined1 local_1c [16];
  
  if (*param_2 == 0xa100) {
    uVar1 = *(ushort *)((int)param_2 + 6);
    if (uVar1 < 8) {
      if (uVar1 == 7) {
        param_2[3] = 1;
        return;
      }
      if (uVar1 == 1) {
        iVar3 = FUN_0056d940(param_1[0x86]);
        if (iVar3 == param_2[2]) {
          FUN_004ff28c(param_1 + 0x8d);
          FUN_0056ef4c(param_2,param_1[0x86]);
          return;
        }
      }
      else if (uVar1 == 2) {
        iVar3 = FUN_0056d940(param_1[0x86]);
        if (iVar3 == param_2[2]) {
          FUN_004ff28c(param_1 + 0x8d);
          FUN_0056ef4c(param_2,param_1[0x86]);
          cVar2 = FUN_00460e20(param_1);
          if (cVar2 != '\0') {
            lParam = 0;
            uVar5 = (**(code **)(*param_1 + 200))();
            uVar5 = uVar5 & 0x7f;
            Msg = 0xf1;
            pHVar6 = (HWND)FUN_00460b1c(param_1);
            SendMessageA(pHVar6,Msg,uVar5,lParam);
          }
          if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (*(int *)PTR_DAT_007876b8 != 0)) {
            FUN_00460b1c(param_1);
            (**(code **)PTR_DAT_00786bf4)();
          }
          (**(code **)(*param_1 + 0x80))();
          return;
        }
      }
      else if ((uVar1 == 3) && (iVar3 = FUN_0056d940(param_1[0x86]), iVar3 == param_2[2])) {
        iVar3 = -0x1a;
        pHVar6 = (HWND)FUN_00460b1c(param_1);
        DVar4 = GetClassLongA(pHVar6,iVar3);
        uVar5 = DVar4 & 0xfffffffc;
        iVar3 = -0x1a;
        pHVar6 = (HWND)FUN_00460b1c(param_1);
        SetClassLongA(pHVar6,iVar3,uVar5);
        FUN_004ff28c(param_1 + 0x8d);
        FUN_0056ef4c(param_2,param_1[0x86]);
        FUN_004045b4(param_1);
        (**(code **)(*param_1 + 0x80))();
        return;
      }
    }
    else {
      if (uVar1 == 0x10) {
        FUN_004ff28c(param_1 + 0x8d);
        return;
      }
      if (uVar1 == 0x17) {
        FUN_0065e45c(param_1);
      }
      else if (uVar1 == 0x3c) {
        param_2[3] = *(int *)PTR_DAT_007870d0;
        return;
      }
    }
  }
  if ((param_1[0x86] != 0) && (cVar2 = FUN_0056e41c(param_1[0x86],1), cVar2 != '\0')) {
    iVar3 = *param_2;
    if (iVar3 < 0xb015) {
      if (iVar3 == 0xb014) {
        cVar2 = (**(code **)(*param_1 + 0x50))();
        if ((cVar2 != '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
          iVar3 = param_1[0x86];
          *(undefined1 *)(iVar3 + 0x55) = 0;
          *(undefined1 *)((int)param_1 + 0x249) = 0;
          uVar7 = FUN_004ff0fc(CONCAT31((int3)((uint)iVar3 >> 8),1),(char)param_1[0x8e],0);
          FUN_004ff204(param_1 + 0x8d,param_1[0x86],0,1,uVar7);
        }
      }
      else {
        if (iVar3 == 7) goto LAB_0065eb7a;
        if (iVar3 == 8) goto LAB_0065ebcc;
        if ((((iVar3 == 0xb013) && (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
            ((*(byte *)(param_1 + 7) & 0x10) == 0)) && (*(char *)(param_1[0x86] + 0x55) == '\0')) {
          iVar3 = param_1[0x86];
          *(undefined1 *)(iVar3 + 0x55) = 1;
          uVar7 = FUN_004ff0fc(0,(char)param_1[0x8e],0);
          FUN_004ff204(param_1 + 0x8d,iVar3,0,1,uVar7);
        }
      }
    }
    else if (iVar3 == 0xb01a) {
LAB_0065eb7a:
      if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
        cVar2 = (**(code **)(*param_1 + 0x50))();
        if (cVar2 == '\0') {
          return;
        }
        FUN_0044cdc8(param_1,param_2);
        *(undefined1 *)(param_1[0x86] + 0x80) = 1;
        if (param_1[0x8d] == 0) {
          (**(code **)(*param_1 + 0x80))();
          return;
        }
        FUN_004ff2b8();
        return;
      }
    }
    else if (iVar3 == 0xb01b) {
LAB_0065ebcc:
      if (((*(byte *)(param_1 + 7) & 0x10) == 0) &&
         (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) {
        if (param_1[0x8d] != 0) {
          FUN_004ff28c(param_1 + 0x8d);
        }
        FUN_0045b388(param_1,0xb,0,0);
        FUN_0044cdc8(param_1,param_2);
        FUN_0045b388(param_1,0xb,1,0);
        iVar3 = param_1[0x86];
        *(undefined1 *)(iVar3 + 0x54) = 0;
        *(undefined1 *)(iVar3 + 0x55) = 0;
        FUN_0056d9ec(iVar3,0);
        return;
      }
    }
  }
  puVar10 = local_2c;
  cVar2 = FUN_0051cab4(param_1);
  if (cVar2 == '\0') {
    FUN_0044cdc8(param_1,param_2);
    return;
  }
  FUN_0056ef4c(param_2,param_1[0x86]);
  cVar2 = FUN_0056e41c(param_1[0x86],1);
  if (cVar2 != '\0') {
    iVar3 = *param_2;
    if (iVar3 < 0x129) {
      if (iVar3 == 0x128) {
        cVar2 = FUN_0056e41c(param_1[0x86],0);
        if (cVar2 == '\0') {
          return;
        }
        cVar2 = FUN_004420cc();
        if (cVar2 == '\0') {
          return;
        }
        if ((*(byte *)(param_1 + 7) & 0x10) != 0) {
          return;
        }
        if (*(int *)PTR_DAT_007876b8 == 0) {
          return;
        }
        FUN_00460b1c(param_1);
        (**(code **)PTR_DAT_00786bf4)();
        return;
      }
      if (iVar3 < 0xf2) {
        if (iVar3 == 0xf1) {
          FUN_0044cdc8(param_1,param_2);
          *(undefined1 *)(param_1[0x86] + 0x80) = 1;
          iVar3 = param_1[0x8d];
          if ((iVar3 != 0) && (*(int *)(iVar3 + 0x54) < *(int *)(iVar3 + 0x50))) {
            FUN_00451b1c(iVar3,0);
            (**(code **)(*param_1 + 0x80))();
          }
          if (param_2[1] == 1) {
            (**(code **)(*param_1 + 0xcc))(param_1,1);
          }
          else {
            (**(code **)(*param_1 + 0xcc))(param_1,0);
          }
          if ((*(byte *)(param_1 + 7) & 0x10) != 0) {
            FUN_0056d9ec(param_1[0x86],0);
            return;
          }
          cVar2 = (**(code **)(*param_1 + 200))();
          if (cVar2 == '\0') {
            uVar7 = FUN_004ff0fc(3,(char)param_1[0x8e],0);
            FUN_004ff204(param_1 + 0x8d,param_1[0x86],1,1,uVar7);
            return;
          }
          uVar7 = FUN_004ff0fc(3,(char)param_1[0x8e],0);
          FUN_004ff204(param_1 + 0x8d,param_1[0x86],1,1,uVar7);
          return;
        }
        if (iVar3 == 10) {
          return;
        }
        if (iVar3 == 0xf) {
          FUN_0065e3a0(param_1,param_2);
          if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
            return;
          }
        }
        else {
          if (iVar3 == 0x14) {
            if ((((param_2[1] != 0) && (*(int *)(param_1[0x86] + 0x4c) != 0)) &&
                (*(char *)(param_1[0x86] + 0x80) == '\0')) &&
               ((param_1[0x8d] == 0 || (*(char *)(param_1[0x8d] + 0x40) == '\0')))) {
              FUN_00407b64(0,0,param_1[0x12],local_2c,param_1[0x13]);
              iVar3 = param_2[1];
              uVar9 = 0;
              uVar8 = 0;
              uVar7 = 0;
              FUN_00407b64(0,0,0,local_1c,0);
              FUN_0056fc60(param_1,param_1[0x86],local_1c,uVar7,uVar8,uVar9,iVar3,puVar10);
            }
            param_2[3] = 1;
            return;
          }
          if (iVar3 == 0x85) {
            return;
          }
        }
      }
      else {
        if (iVar3 == 0xf3) {
          return;
        }
        if (iVar3 == 0x100) {
          cVar2 = (**(code **)(*param_1 + 0x50))();
          if (((cVar2 != '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) &&
             ((short)param_2[1] == 0x20)) {
            cVar2 = FUN_0065e0a8(param_1);
            if (cVar2 != '\0') {
              return;
            }
            *(undefined1 *)((int)param_1 + 0x249) = 1;
            cVar2 = FUN_004045b4(param_1);
            if (cVar2 == '\0') {
              *(undefined1 *)(param_1 + 0x82) = 1;
              pHVar6 = (HWND)FUN_00460b1c(param_1);
              SetFocus(pHVar6);
              *(undefined1 *)(param_1 + 0x82) = 0;
            }
            (**(code **)(*param_1 + 0x80))();
            if (*(short *)((int)param_1 + 0x1da) == 0) {
              return;
            }
            uVar7 = FUN_004718c4(CONCAT22(extraout_var,(short)param_2[2]));
            (*(code *)param_1[0x76])(param_1[0x77],param_1,param_2 + 1,uVar7);
            return;
          }
        }
        else if (((iVar3 == 0x101) && (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
                (((*(byte *)(param_1 + 7) & 0x10) == 0 && ((short)param_2[1] == 0x20)))) {
          cVar2 = FUN_0065e0a8(param_1);
          if (cVar2 != '\0') {
            return;
          }
          if (*(char *)((int)param_1 + 0x249) != '\0') {
            *(undefined1 *)((int)param_1 + 0x249) = 0;
            (**(code **)(*param_1 + 0xcc))(param_1,1);
          }
          (**(code **)(*param_1 + 0x80))();
          if (*(short *)((int)param_1 + 0x1ea) == 0) {
            return;
          }
          uVar7 = FUN_004718c4(CONCAT22(extraout_var_00,(short)param_2[2]));
          (*(code *)param_1[0x7a])(param_1[0x7b],param_1,param_2 + 1,uVar7);
          return;
        }
      }
    }
    else if (iVar3 < 0xa101) {
      if (iVar3 == 0xa100) {
        if ((*(short *)((int)param_2 + 6) == 6) &&
           ((cVar2 = FUN_0056d954(param_1[0x86]), cVar2 != '\0' ||
            (*(char *)(param_1[0x86] + 0x40) != '\0')))) {
          *(undefined1 *)(param_1[0x86] + 0x28) = 0;
          FUN_0055a8c8(0xf,0,0,local_2c,0);
          FUN_0065e3a0(param_1,local_2c);
        }
      }
      else {
        if (iVar3 != 0x201) {
          if (iVar3 == 0x202) {
            if (((*(byte *)(param_1 + 7) & 0x10) == 0) &&
               (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) {
              cVar2 = FUN_0065e0a8(param_1);
              if ((cVar2 == '\0') &&
                 ((cVar2 = (**(code **)(*param_1 + 0xd0))(), cVar2 != '\0' &&
                  (*(char *)((int)param_1 + 0x249) != '\0')))) {
                (**(code **)(*param_1 + 0xcc))(param_1,1);
              }
              *(undefined1 *)((int)param_1 + 0x249) = 0;
              (**(code **)(*param_1 + 0x80))();
              if (*(short *)((int)param_1 + 0xe2) == 0) {
                return;
              }
              uVar7 = FUN_004718c4(CONCAT22(extraout_var_01,(short)param_2[1]));
              (*(code *)param_1[0x38])
                        (param_1[0x39],param_1,0,(int)*(short *)((int)param_2 + 10),
                         (int)(short)param_2[2],uVar7);
              return;
            }
            goto LAB_0065f2b7;
          }
          if (iVar3 != 0x203) {
            if (iVar3 == 0x317) {
              *(undefined1 *)(param_1[0x86] + 0x28) = 0;
              FUN_0065e3a0(param_1,param_2);
            }
            goto LAB_0065f2b7;
          }
        }
        if ((((*(byte *)(param_1 + 7) & 0x10) == 0) &&
            (cVar2 = (**(code **)(*param_1 + 0x50))(), cVar2 != '\0')) &&
           (*(char *)((int)param_1 + 0x5d) == '\0')) {
          cVar2 = FUN_0065e0a8(param_1);
          if (cVar2 != '\0') {
            return;
          }
          *(undefined1 *)((int)param_1 + 0x249) = 1;
          uVar7 = FUN_004ff0fc(2,(char)param_1[0x8e],0);
          FUN_004ff204(param_1 + 0x8d,param_1[0x86],1,1,uVar7);
          cVar2 = FUN_004045b4(param_1);
          if (cVar2 == '\0') {
            *(undefined1 *)(param_1 + 0x82) = 1;
            pHVar6 = (HWND)FUN_00460b1c(param_1);
            SetFocus(pHVar6);
            *(undefined1 *)(param_1 + 0x82) = 0;
          }
          if (*param_2 == 0x203) {
            if (*(short *)((int)param_1 + 0x12a) == 0) {
              return;
            }
            (*(code *)param_1[0x4a])(param_1[0x4b],param_1);
            return;
          }
          if (*(short *)((int)param_1 + 0xd2) == 0) {
            return;
          }
          uVar7 = FUN_004718c4((short)param_2[1]);
          (*(code *)param_1[0x34])
                    (param_1[0x35],param_1,0,(int)*(short *)((int)param_2 + 10),
                     (int)(short)param_2[2],uVar7);
          return;
        }
      }
    }
    else {
      if (iVar3 == 0xb00c) {
        FUN_0044cdc8(param_1,param_2);
        (**(code **)(*param_1 + 0x80))();
        return;
      }
      if ((iVar3 == 0xb00e) || (iVar3 == 0xb012)) {
        if ((char)param_1[0x17] != '\0') {
          FUN_004045b4(param_1);
        }
        (**(code **)(*param_1 + 0x80))();
        return;
      }
    }
    goto LAB_0065f2b7;
  }
  iVar3 = *param_2;
  if (iVar3 < 0x202) {
    if (iVar3 != 0x201) {
      if ((iVar3 == 0xf1) || (iVar3 == 0xf3)) {
        if (((*(byte *)(param_1 + 0x15) & 0x40) != 0) || (*(char *)((int)param_1 + 0x249) == '\0'))
        goto LAB_0065f2b7;
        cVar2 = FUN_0065e0a8(param_1);
        goto joined_r0x0065f299;
      }
      if (iVar3 != 0x100) {
        if (iVar3 != 0x101) goto LAB_0065f2b7;
        goto LAB_0065f287;
      }
    }
    *(undefined1 *)((int)param_1 + 0x249) = 1;
  }
  else {
    if (iVar3 == 0x202) {
LAB_0065f287:
      *(undefined1 *)((int)param_1 + 0x249) = 0;
      goto LAB_0065f2b7;
    }
    if (iVar3 != 0x203) {
      if (((iVar3 == 0xb00e) || (iVar3 == 0xb012)) && ((char)param_1[0x17] != '\0')) {
        FUN_004045b4(param_1);
      }
      goto LAB_0065f2b7;
    }
    cVar2 = FUN_0065e0a8(param_1);
joined_r0x0065f299:
    if (cVar2 != '\0') {
      return;
    }
  }
LAB_0065f2b7:
  FUN_0044cdc8(param_1,param_2);
  return;
}

