// rea decompile_all
// name: FUN_005403b8
// address: 0x5403b8
// body: available
// range: 0x5403b8-0x540ad9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005403b8(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  HWND pHVar6;
  BOOL BVar7;
  UINT UVar8;
  WPARAM WVar9;
  LPARAM LVar10;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined2 auStack_40 [2];
  undefined2 uStack_3c;
  undefined1 auStack_38 [8];
  undefined2 uStack_30;
  undefined2 uStack_2e;
  int aiStack_28 [2];
  int aiStack_20 [2];
  undefined1 auStack_18 [4];
  undefined4 uStack_14;
  
  if (*(char *)(param_1 + 0x68) != '\0') {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))();
    if (cVar1 != '\0') {
      if ((*(int *)(param_1 + 0x280) != 0) && (*(int *)(param_2 + 4) == -1)) {
        uVar2 = FUN_0054a2c8(*(int *)(param_1 + 0x280),param_2);
        *(undefined4 *)(param_2 + 4) = uVar2;
      }
      iVar5 = *(int *)(param_2 + 4);
      if (iVar5 < 0x16) {
        if (iVar5 == 0x15) {
          if ((char)PTR_LAB_00408cff_1_0077aed0 == '\0') {
            FUN_0053621c(param_1,0,1);
            return;
          }
          LVar10 = 0;
          WVar9 = 0xf180;
          UVar8 = 0x112;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          FUN_0053621c(param_1,0,1);
          FUN_00547738(*(undefined4 *)(param_1 + 0x26c),0);
          PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
          FUN_0045b388(*(undefined4 *)(param_1 + 0x264),0x85,0,0);
          return;
        }
        if (iVar5 == 8) {
          if ((char)PTR_LAB_00408cff_1_0077aed0 == '\0') {
            FUN_0053621c(param_1,0,1);
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
            return;
          }
          if (*(int *)(param_1 + 0x280) == 0) {
            FUN_00539c5c(param_1,(int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),
                         &uStack_48);
          }
          else {
            iVar5 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
            FUN_00407b80((int)*(short *)(param_2 + 8) - *(int *)(iVar5 + 0x40),
                         (int)*(short *)(param_2 + 10) - *(int *)(iVar5 + 0x44),&uStack_48);
          }
          cVar1 = FUN_00407b88(param_1 + 0x100,&uStack_48);
          if (cVar1 == '\0') {
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
            return;
          }
          FUN_0053621c(param_1,0,1);
          if (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == *(int *)(param_1 + 0x264)) {
            *(undefined1 *)(param_1 + 0x23a) = 1;
            LVar10 = 0;
            WVar9 = 0xf020;
            UVar8 = 0x112;
            pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            SendMessageA(pHVar6,UVar8,WVar9,LVar10);
            *(undefined1 *)(param_1 + 0x23a) = 0;
          }
          else {
            pHVar6 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0x264));
            BVar7 = IsIconic(pHVar6);
            if (BVar7 == 0) {
              LVar10 = 0;
              WVar9 = 0xf020;
              UVar8 = 0x112;
              pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              SendMessageA(pHVar6,UVar8,WVar9,LVar10);
            }
            else {
              LVar10 = 0;
              WVar9 = 0xf120;
              UVar8 = 0x112;
              pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              SendMessageA(pHVar6,UVar8,WVar9,LVar10);
            }
          }
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
          return;
        }
        if (iVar5 == 9) {
          cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x50))();
          if (cVar1 == '\0') {
            if (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) != '\x02') {
              return;
            }
            cVar1 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x58))();
            if (cVar1 == '\0') {
              return;
            }
          }
          if ((char)PTR_LAB_00408cff_1_0077aed0 == '\0') {
            FUN_0053621c(param_1,0,1);
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
            return;
          }
          FUN_0053621c(param_1,0,1);
          if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') {
            DAT_0077aed8 = 0;
          }
          iVar5 = *(int *)(param_1 + 0x264);
          if (*(char *)(iVar5 + 0x22b) == '\x02') {
            LVar10 = 0;
            WVar9 = 0xf120;
            UVar8 = 0x112;
            pHVar6 = (HWND)FUN_00460b1c(iVar5);
            SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          }
          else {
            LVar10 = 0;
            WVar9 = 0xf030;
            UVar8 = 0x112;
            pHVar6 = (HWND)FUN_00460b1c(iVar5);
            SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          }
          FUN_00547738(*(undefined4 *)(param_1 + 0x26c),0);
          PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
          return;
        }
        if (iVar5 == 0x14) {
          cVar1 = FUN_00546a30(*(undefined4 *)(param_1 + 0x26c));
          if (cVar1 == '\0') {
            return;
          }
          if ((char)PTR_LAB_00408cff_1_0077aed0 == '\0') {
            return;
          }
          *(undefined4 *)(param_1 + 0x148) = 0;
          LVar10 = 0;
          WVar9 = 0xf060;
          UVar8 = 0x112;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) != 0) {
            return;
          }
          FUN_0053d238(param_1);
          if (*(int *)(param_1 + 0x264) == 0) {
            return;
          }
          if (*(char *)(*(int *)(param_1 + 0x264) + 0x57) == '\0') {
            return;
          }
          if (*(int *)(param_1 + 0xc0) == 0) {
            return;
          }
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
          FUN_0053621c(param_1,0,1);
          return;
        }
      }
      else {
        if (iVar5 == 0x65) {
          if ((char)PTR_LAB_00408cff_1_0077aed0 == '\0') {
            return;
          }
          PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
          LVar10 = 0;
          WVar9 = 0xf060;
          UVar8 = 0x112;
          FUN_00474718(*(undefined4 *)(param_1 + 0x264));
          pHVar6 = (HWND)FUN_00460b1c();
          SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          FUN_0053621c(param_1,0,0);
          return;
        }
        if (iVar5 == 0x66) {
          if ((char)PTR_LAB_00408cff_1_0077aed0 != '\0') {
            LVar10 = 0;
            WVar9 = 0xf120;
            UVar8 = 0x112;
            FUN_00474718(*(undefined4 *)(param_1 + 0x264));
            pHVar6 = (HWND)FUN_00460b1c();
            SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          }
          PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
          FUN_0053621c(param_1,0,0);
          return;
        }
        if (iVar5 == 0x67) {
          if ((char)PTR_LAB_00408cff_1_0077aed0 != '\0') {
            FUN_0056d6bc(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0xc0));
            PTR_LAB_00408cff_1_0077aed0._0_1_ = '\0';
            LVar10 = 0;
            WVar9 = 0xf020;
            UVar8 = 0x112;
            FUN_00474718(*(undefined4 *)(param_1 + 0x264));
            pHVar6 = (HWND)FUN_00460b1c();
            SendMessageA(pHVar6,UVar8,WVar9,LVar10);
          }
          FUN_0053621c(param_1,0,1);
          return;
        }
      }
      iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
      cVar1 = FUN_0055a91c(iVar5,1000,iVar3 + 999);
      if (cVar1 == '\0') {
        cVar1 = FUN_0055a91c(*(undefined4 *)(param_2 + 4),2000,0x8cf);
        if (cVar1 == '\0') {
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          BVar7 = IsIconic(pHVar6);
          if (BVar7 == 0) {
            if (*(char *)(param_1 + 0x49) == '\x01') {
              cVar1 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))();
              if (((cVar1 != '\0') && (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) != '\x02')) &&
                 ((char)PTR_LAB_00408cff_1_0077aebc != '\0')) {
                FUN_00407b80((int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),aiStack_28);
                FUN_00459cc8(*(undefined4 *)(param_1 + 0x264),aiStack_28,&uStack_48);
                FUN_0053ac30(param_1,uStack_48,uStack_44);
                ReleaseCapture();
                PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
                return;
              }
            }
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          }
          else if (*(int *)PTR_DAT_007872e8 == 0) {
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          }
          else {
            FUN_00539800(param_1,aiStack_28);
            FUN_00517da0(aiStack_20);
            iVar5 = aiStack_28[0] + aiStack_20[0];
            FUN_00517da0(auStack_18);
            FUN_0053990c(param_1,iVar5,uStack_14);
          }
        }
        else if (((char)PTR_LAB_00408cff_1_0077aed0 != '\0') && (*(int *)(param_1 + 0xc4) != 0)) {
          iVar5 = FUN_0052d4a8(*(undefined4 *)(*(int *)(param_1 + 0xc4) + 0x38),
                               *(int *)(param_2 + 4) + -2000);
          FUN_0052d1c8(iVar5,0);
          FUN_0052ce40(iVar5,0,DAT_00540adc,(int)*(short *)(param_2 + 10),
                       (int)*(short *)(param_2 + 8));
          if (*(char *)(iVar5 + 0x1c) == '\0') {
            if (*(int *)(iVar5 + 0xd4) != 0) {
              FUN_00414340(iVar5 + 0xd4);
            }
          }
          else if (*(char *)(iVar5 + 0xb0) == '\0') {
            FUN_00517da0(auStack_40);
            uStack_30 = auStack_40[0];
            uStack_2e = uStack_3c;
            if (*(int *)(param_1 + 0x280) == 0) {
              iVar3 = FUN_00533e54(param_1,auStack_38);
            }
            else {
              iVar3 = FUN_0054a2c8(*(int *)(param_1 + 0x280),auStack_38);
            }
            if (iVar3 == *(int *)(param_2 + 4)) {
              FUN_0052d1c8(iVar5,1);
              if (*(int *)(param_1 + 0x280) == 0) {
                FUN_0052bce4(iVar5,1,0,0);
              }
              else {
                FUN_0052bce4(iVar5,1,0,*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              }
              FUN_0052d1c8(iVar5,0);
            }
            else {
              FUN_0052d1c8(iVar5,0);
            }
          }
        }
      }
      else {
        if ((char)PTR_LAB_00408cff_1_0077aed0 != '\0') {
          uVar4 = (uint)DAT_00540adc;
          iVar5 = (int)*(short *)(param_2 + 8);
          iVar3 = (int)*(short *)(param_2 + 10);
          uVar2 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),*(int *)(param_2 + 4) + -1000);
          FUN_00547dac(uVar2,*(int *)(param_2 + 4) + -1000,0,iVar3,iVar5,uVar4);
        }
        PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
        FUN_0053621c(param_1,0,1);
      }
      PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
      return;
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  return;
}

