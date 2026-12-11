// rea decompile_all
// name: FUN_005443f8
// address: 0x5443f8
// body: available
// range: 0x5443f8-0x544aa8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005443f8(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  HWND pHVar7;
  BOOL BVar8;
  UINT UVar9;
  WPARAM WVar10;
  LPARAM LVar11;
  undefined4 local_2c;
  int local_28;
  char local_24 [4];
  undefined1 local_20 [4];
  int local_1c;
  int local_18 [2];
  
  if (*(char *)(param_1 + 0x68) == '\0') {
    if (*(int *)(param_2 + 4) == 3) {
      FUN_0053621c(param_1,0,1);
      PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') {
        if (*(int *)PTR_DAT_007872e8 != 0) {
          FUN_00539800(param_1,&local_2c);
          iVar6 = FUN_00532494(param_1,1);
          FUN_0053990c(param_1,local_2c,iVar6 + local_28 + 4);
        }
      }
      else {
        FUN_00539800(param_1,local_20);
        iVar6 = FUN_005322d8(param_1,1);
        iVar4 = FUN_0055aa68(param_1 + 0x86,0);
        uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        iVar3 = FUN_00530854(uVar2,*(undefined4 *)(param_1 + 0x280),0);
        iVar3 = local_1c + iVar6 + iVar4 + iVar3;
        uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        iVar6 = FUN_00530800(uVar2,*(undefined4 *)(param_1 + 0x280),1);
        FUN_00539800(param_1,local_18);
        FUN_0053990c(param_1,iVar6 + local_18[0],iVar3);
      }
    }
    else {
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    }
  }
  else if ((*(int *)(param_1 + 0x280) == 0) || (*(int *)(param_2 + 4) != 0x13)) {
    if ((*(int *)(param_1 + 0x280) != 0) && (*(int *)(param_2 + 4) == -1)) {
      uVar2 = FUN_0054a2c8(*(int *)(param_1 + 0x280),param_2);
      *(undefined4 *)(param_2 + 4) = uVar2;
    }
    iVar6 = *(int *)(param_2 + 4);
    if (iVar6 < 8) {
      if (iVar6 == 3) {
        *(undefined4 *)(param_2 + 0xc) = 0;
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        if (*(int *)(param_2 + 0xc) != 0) {
          return;
        }
        FUN_0053621c(param_1,0,1);
        PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
        iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        if ((*(char *)(iVar6 + 0x58) == '\0') &&
           (FUN_0055af74(200), *(char *)(*(int *)(param_1 + 0xc0) + 0x28) != '\0')) {
          return;
        }
        if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01') {
          FUN_00539800(param_1,local_20);
          iVar6 = FUN_005322d8(param_1,1);
          iVar4 = FUN_0055aa68(param_1 + 0x86,0);
          uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar3 = FUN_00530854(uVar2,*(undefined4 *)(param_1 + 0x280),0);
          iVar3 = local_1c + iVar6 + iVar4 + iVar3;
          uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          iVar6 = FUN_00530800(uVar2,*(undefined4 *)(param_1 + 0x280),0);
          FUN_00539800(param_1,local_18);
          FUN_0053990c(param_1,iVar6 + local_18[0],iVar3);
          return;
        }
        if (*(int *)PTR_DAT_007872e8 == 0) {
          return;
        }
        FUN_00539800(param_1,&local_2c);
        iVar6 = FUN_00530868(*(undefined4 *)(param_1 + 0x264));
        iVar6 = iVar6 + local_28 + 4;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        BVar8 = IsIconic(pHVar7);
        FUN_0053990c(param_1,local_2c,iVar6 + BVar8 * -0x10);
        return;
      }
      if (iVar6 == 5) {
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        return;
      }
    }
    else if (((iVar6 - 8U < 2) || (iVar6 - 0x14U < 2)) || (iVar6 - 0x65U < 3)) {
      if (DAT_0077aed8 != 0) {
        if ((*(int *)(param_2 + 4) == 0x67) &&
           (cVar1 = (**(code **)(**(int **)(DAT_0077aed8 + 0x26c) + 0x54))(), cVar1 == '\0')) {
          return;
        }
        if ((*(int *)(param_2 + 4) == 0x66) &&
           (cVar1 = (**(code **)(**(int **)(DAT_0077aed8 + 0x26c) + 0x58))(), cVar1 == '\0')) {
          return;
        }
      }
      FUN_005366e0(param_1,*(undefined4 *)(param_2 + 4));
      return;
    }
    iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
    cVar1 = FUN_0055a91c(iVar6,1000,iVar4 + 999);
    if (cVar1 == '\0') {
      cVar1 = FUN_0055a91c(*(undefined4 *)(param_2 + 4),2000,0x8cf);
      if (cVar1 == '\0') {
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        BVar8 = IsIconic(pHVar7);
        if (BVar8 == 0) {
          FUN_0053621c(param_1,0,1);
          if (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02') {
            FUN_00539c5c(param_1,0,(int)*(short *)(param_2 + 10),local_20);
            uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            iVar6 = FUN_00530854(uVar2,*(undefined4 *)(param_1 + 0x280),1);
            iVar4 = FUN_00532494(param_1,1);
            if (local_1c <= iVar6 + iVar4) {
              if (*(char *)((int)*(int **)(param_1 + 0x264) + 0x22e) != '\0') {
                return;
              }
              cVar1 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))();
              if (cVar1 == '\0') {
                return;
              }
              cVar1 = FUN_004045b4(*(undefined4 *)(param_1 + 0x264));
              if (cVar1 == '\0') {
                return;
              }
              (**(code **)(**(int **)(param_1 + 0x264) + 0xc4))();
              return;
            }
          }
          SystemParametersInfoA(0x26,0,local_24,0);
          if (local_24[0] == '\0') {
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          }
          else if (((*(char *)(param_1 + 0x49) == '\x01') &&
                   (cVar1 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))(), cVar1 != '\0')) &&
                  (*(int *)(param_2 + 4) != 5)) {
            if ((*(int *)(param_2 + 4) == 2) || (*(int *)(param_2 + 4) == 5)) {
              (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
            }
            DAT_0078cc44 = 7 < *(int *)(param_2 + 4) - 10U;
            FUN_00407b80((int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),&local_2c);
            if (DAT_0078cc44 == '\0') {
              LVar11 = 0;
              WVar10 = 0xf000;
              UVar9 = 0x112;
              pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              SendMessageA(pHVar7,UVar9,WVar10,LVar11);
            }
            else {
              LVar11 = 0;
              WVar10 = 0xf010;
              UVar9 = 0x112;
              pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              SendMessageA(pHVar7,UVar9,WVar10,LVar11);
            }
            FUN_0053ab30(param_1,local_2c,local_28);
          }
          else {
            if (((*(int *)(param_2 + 4) == 2) &&
                (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01')) &&
               (iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
               *(char *)(*(int *)(*(int *)(iVar6 + 0x6c) + 0x24) + 6) != '\0')) {
              pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              BVar8 = IsIconic(pHVar7);
              if (((BVar8 == 0) &&
                  (iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
                  *(char *)(*(int *)(*(int *)(iVar6 + 0x6c) + 0x24) + 8) != -1)) &&
                 (*(char *)(param_1 + 0x84) != '\0')) {
                if (*(char *)(param_1 + 0x25c) == '\0') {
                  *(undefined1 *)(param_1 + 0x25c) = 1;
                  *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
                }
                cVar1 = FUN_004045b4(*(undefined4 *)(param_1 + 0x264));
                if (cVar1 != '\0') {
                  pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
                  SetFocus(pHVar7);
                }
                FUN_00530184(param_1,1);
                return;
              }
            }
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          }
        }
        else {
          FUN_0045b388(*(undefined4 *)(param_1 + 0x264),0x112,0xf012,0);
        }
      }
      else if (*(int *)(param_1 + 0xc4) != 0) {
        iVar6 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                             *(int *)(param_2 + 4) + -2000);
        if (*(char *)(iVar6 + 0x30) != '\x02') {
          FUN_005366e0(param_1,*(undefined4 *)(param_2 + 4));
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          if (((*(char *)(iVar4 + 0x58) != '\0') && (*(byte *)(iVar6 + 0x30) < 2)) &&
             (*(int *)(iVar6 + 100) != 0)) {
            iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
            FUN_00520fcc(*(undefined4 *)(iVar4 + 0x44),*(undefined4 *)(iVar6 + 100),1);
          }
        }
        FUN_0052ccb0(iVar6,0,DAT_00544aac,(int)*(short *)(param_2 + 10),(int)*(short *)(param_2 + 8)
                    );
      }
    }
    else {
      FUN_005366e0(param_1,*(undefined4 *)(param_2 + 4));
      uVar5 = (uint)DAT_00544aac;
      iVar6 = (int)*(short *)(param_2 + 8);
      iVar4 = (int)*(short *)(param_2 + 10);
      uVar2 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_2 + 4) + -1000);
      FUN_00547d84(uVar2,*(int *)(param_2 + 4) + -1000,0,iVar4,iVar6,uVar5);
    }
  }
  else {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  return;
}

