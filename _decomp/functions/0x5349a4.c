// rea decompile_all
// name: FUN_005349a4
// address: 0x5349a4
// body: available
// range: 0x5349a4-0x534a8f inclusive
// range: 0x534b24-0x535106 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005349a4(int param_1,int *param_2)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined1 auStack_18 [4];
  undefined4 local_14;
  undefined4 local_10 [2];
  
  if ((*param_2 == 0xa100) && (cVar2 = FUN_00541504(param_1,param_2), cVar2 != '\0')) {
    return;
  }
  if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) == 0) {
    cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
    if (cVar2 != '\0') {
      iVar1 = *param_2;
      if (iVar1 < 0xa5) {
        if (iVar1 == 0xa4) {
          FUN_00544fc0(param_1,param_2);
          return;
        }
        if (iVar1 < 0x2d) {
          if (iVar1 == 0x2c) {
            FUN_0054625c(param_1,param_2);
            return;
          }
          switch(iVar1) {
          case 1:
            FUN_005466bc(param_1,param_2);
            return;
          case 3:
            FUN_00543f98(param_1,param_2);
            return;
          case 5:
            FUN_00540bec(param_1,param_2);
            return;
          case 6:
            FUN_0053fc58(param_1,param_2);
            return;
          case 0xb:
            FUN_00543f5c(param_1,param_2);
            return;
          case 0xc:
            FUN_00543ad4(param_1,param_2);
            return;
          case 0xf:
            FUN_00545bf4(param_1,param_2);
            return;
          case 0x10:
            FUN_00542f70(param_1,param_2);
            return;
          case 0x11:
            FUN_005462ec(param_1,param_2);
            return;
          case 0x14:
            FUN_00545878(param_1,param_2);
            return;
          case 0x15:
            FUN_005440a4(param_1,param_2);
            return;
          case 0x18:
            FUN_005429a4(param_1,param_2);
            return;
          case 0x1a:
            FUN_00544f3c(param_1,param_2);
            return;
          case 0x1c:
            FUN_00545dfc(param_1,param_2);
            return;
          case 0x22:
            FUN_00543cb8(param_1,param_2);
            return;
          case 0x24:
            FUN_0053d0bc(param_1,param_2);
            return;
          }
        }
        else if (iVar1 < 0x82) {
          if (iVar1 == 0x81) {
            FUN_0054510c(param_1,param_2);
            return;
          }
          if (iVar1 < 0x4f) {
            if (iVar1 == 0x4e) {
              FUN_0054685c(param_1,param_2);
              return;
            }
            if (iVar1 == 0x46) {
              FUN_0053fd14(param_1,param_2);
              return;
            }
            if (iVar1 == 0x47) {
              FUN_00546334(param_1,param_2);
              return;
            }
            if (iVar1 == 0x4a) {
              FUN_005442cc(param_1,param_2);
              return;
            }
          }
          else {
            if (iVar1 == 0x7b) {
              FUN_005443a8(param_1,param_2);
              return;
            }
            if (iVar1 == 0x7d) {
              FUN_00543e98(param_1,param_2);
              return;
            }
            if (iVar1 == 0x80) {
              FUN_00542c20(param_1,param_2);
              return;
            }
          }
        }
        else if (iVar1 < 0xa1) {
          if (iVar1 == 0xa0) {
            FUN_0053d6d4(param_1,param_2);
            return;
          }
          if (iVar1 == 0x84) {
            FUN_005440f0(param_1,param_2);
            return;
          }
          if (iVar1 == 0x85) {
            FUN_00545694(param_1,param_2);
            return;
          }
          if (iVar1 == 0x86) {
            FUN_0053f4d4(param_1,param_2);
            return;
          }
        }
        else {
          if (iVar1 == 0xa1) {
            FUN_005443f8(param_1,param_2);
            return;
          }
          if (iVar1 == 0xa2) {
LAB_0053506f:
            FUN_005403b8(param_1,param_2);
            return;
          }
          if (iVar1 == 0xa3) {
            FUN_005460b8(param_1,param_2);
            return;
          }
        }
      }
      else if (iVar1 < 0x324) {
        if (iVar1 == 0x323) {
          if (*PTR_PTR_00786938 == '\0') {
            return;
          }
          if (*(short *)((int)param_2 + 10) == 0) {
            return;
          }
          if ((short)param_2[2] == 0) {
            return;
          }
          uVar3 = (uint)*(ushort *)(param_2 + 2);
          uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          uVar3 = FUN_0052f240(uVar4,param_1,*(undefined2 *)((int)param_2 + 10),uVar3);
          param_2[3] = uVar3 & 0x7f;
          return;
        }
        if (iVar1 < 0x213) {
          if (iVar1 == 0x212) {
            FUN_005440bc(param_1,param_2);
            return;
          }
          if (iVar1 < 0x201) {
            if (iVar1 == 0x200) {
              FUN_00544ab0(param_1,param_2);
              return;
            }
            if (iVar1 == 0xa5) {
              FUN_00544fdc(param_1,param_2);
              return;
            }
            if (iVar1 == 0x112) {
              FUN_005430f0(param_1,param_2);
              return;
            }
            if (iVar1 == 0x117) {
              FUN_0053cc94(param_1,param_2);
              return;
            }
            if (iVar1 == 0x121) {
              param_2[3] = 0;
              return;
            }
          }
          else {
            if (iVar1 == 0x202) goto LAB_0053506f;
            if (iVar1 == 0x210) {
              FUN_00546764(param_1,param_2);
              return;
            }
            if (iVar1 == 0x211) {
              FUN_00543d28(param_1,param_2);
              return;
            }
          }
        }
        else if (iVar1 < 0x2a4) {
          if (iVar1 == 0x2a3) {
LAB_00535061:
            FUN_0054507c(param_1,param_2);
            return;
          }
          if (iVar1 == 0x214) {
            FUN_00545058(param_1,param_2);
            return;
          }
          if (iVar1 - 0x221U < 2) {
            FUN_00545f28(param_1,param_2);
            return;
          }
          if (iVar1 == 0x232) {
            FUN_00542bb4(param_1,param_2);
            return;
          }
        }
        else {
          if (iVar1 == 0x313) {
            FUN_0046547c(*(undefined4 *)PTR_DAT_007875e4,auStack_18);
            FUN_0046547c(*(undefined4 *)PTR_DAT_007875e4,local_10);
            FUN_0053990c(param_1,local_10[0],local_14);
            return;
          }
          if (iVar1 == 0x317) {
            FUN_005451e8(param_1,param_2);
            return;
          }
          if (iVar1 == 0x318) {
            return;
          }
        }
      }
      else if (iVar1 < 0xb016) {
        if (iVar1 == 0xb015) {
          FUN_0054517c(param_1,param_2);
          return;
        }
        if (iVar1 < 0xb00c) {
          if (iVar1 == 0xb00b) {
            FUN_00546014(param_1,param_2);
            return;
          }
          if (iVar1 == 0x326) {
            if (*PTR_PTR_00786938 == '\0') {
              return;
            }
            uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            uVar3 = FUN_0052f4b0(uVar4,param_1);
            param_2[3] = uVar3 & 0x7f;
            return;
          }
          if (iVar1 == 0xa100) {
            FUN_00541cbc(param_1,param_2);
            return;
          }
          if (iVar1 == 0xa400) {
            FUN_00544370(param_1,param_2);
            return;
          }
        }
        else {
          if (iVar1 == 0xb00c) {
            FUN_00543c50(param_1,param_2);
            return;
          }
          if (iVar1 == 0xb013) {
            FUN_005450b8(param_1,param_2);
            return;
          }
          if (iVar1 == 0xb014) goto LAB_00535061;
        }
      }
      else if (iVar1 < 0xb03b) {
        if (iVar1 == 0xb03a) {
          FUN_00545134(param_1,param_2);
          return;
        }
        if (iVar1 == 0xb019) {
          FUN_00542364(param_1,param_2);
          return;
        }
        if (iVar1 == 0xb02c) {
          FUN_00546894(param_1,param_2);
          return;
        }
        if (iVar1 == 0xb033) {
          FUN_00545dc0(param_1,param_2);
          return;
        }
      }
      else {
        if (iVar1 == 0xb043) {
          FUN_0053d464(param_1,param_2);
          return;
        }
        if ((iVar1 == 0xb04c) || (iVar1 == 0xbc4d)) {
          param_2[3] = 0;
          return;
        }
      }
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
      return;
    }
  }
  if ((*param_2 != 0xa100) || (cVar2 = FUN_005419f0(param_1,param_2), cVar2 == '\0')) {
    if (*param_2 == 0xb00b) {
      FUN_00542cb4(param_1,param_2);
    }
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    iVar1 = *param_2;
    if (iVar1 == 0x47) {
      FUN_00542e9c(param_1,param_2);
    }
    else if (iVar1 == 0x82) {
      FUN_00543fc0(param_1,param_2);
    }
    else if (iVar1 == 0xb043) {
      FUN_0053d464(param_1,param_2);
    }
  }
  return;
}

