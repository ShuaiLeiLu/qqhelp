// rea decompile_all
// name: FUN_00479af0
// address: 0x479af0
// body: available
// range: 0x479af0-0x479b93 inclusive
// range: 0x479be8-0x47a1a6 inclusive
// range: 0x47a1bc-0x47a1c2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x479b0a (push 0x47a1a7 followed by fs-segment stack chaining); handler 0x47a1a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Heritage AFTER dead removal. Example location: EAX : 0x00479f21 */
/* WARNING: Removing unreachable block (ram,0x0047a181) */
/* WARNING: Removing unreachable block (ram,0x00479f85) */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* WARNING: Exceeded maximum restarts with more pending */

void FUN_00479af0(int param_1,int *param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  LRESULT LVar3;
  FARPROC pFVar4;
  DWORD DVar5;
  uint uVar6;
  HWND pHVar7;
  BOOL BVar8;
  HWND hWnd;
  int iVar9;
  int iVar10;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar11;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puVar11 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_24 = &LAB_0047a1a7;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  param_2[3] = 0;
  iVar9 = *(int *)(*(int *)(param_1 + 0xa8) + 8);
  if (-1 < iVar9 + -1) {
    iVar10 = 0;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      puVar1 = (undefined4 *)FUN_00428d5c(*(undefined4 *)(param_1 + 0xa8),iVar10);
      (*(code *)*puVar1)(puVar1[1],param_2);
      if ((char)puVar1 != '\0') {
        *in_FS_OFFSET = uStack_28;
        return;
      }
      iVar10 = iVar10 + 1;
      iVar9 = iVar9 + -1;
    } while (iVar9 != 0);
  }
  FUN_004799a4(param_1,param_2);
  iVar9 = *param_2;
  if (iVar9 < 0x54) {
    if (iVar9 == 0x53) {
LAB_0047a0bc:
      FUN_0047acc4(param_1,(short)param_2[1],param_2[2]);
      goto LAB_0047a19d;
    }
    if (iVar9 < 0x17) {
      if (iVar9 == 0x16) {
        if (param_2[1] != 0) {
          FUN_00405160();
        }
        goto LAB_0047a19d;
      }
      iVar10 = iVar9;
      switch(iVar9) {
      case 0:
        FUN_00431bac(0);
        break;
      default:
        goto switchD_00479b8d_caseD_1;
      case 7:
        PostMessageA(*(HWND *)(param_1 + 0x30),0xb01a,0,0);
        FUN_00479a68();
        break;
      case 10:
        if (param_2[1] == 0) {
          FUN_00479a68();
          if (*(int *)(param_1 + 0xac) == 0) {
            uVar2 = FUN_004715f4(*(undefined4 *)(param_1 + 0x30));
            *(undefined4 *)(param_1 + 0xac) = uVar2;
          }
          FUN_004798e8(param_1);
        }
        else {
          FUN_004798f0(param_1);
          if (*(int *)(param_1 + 0xac) != 0) {
            FUN_004716a8();
            *(undefined4 *)(param_1 + 0xac) = 0;
          }
          FUN_00479a68();
        }
        break;
      case 0xf:
        BVar8 = IsIconic(*(HWND *)(param_1 + 0x30));
        if (BVar8 == 0) {
          FUN_00479a68();
        }
        else {
          FUN_00479aa4();
        }
        break;
      case 0x10:
        if (*(int *)(param_1 + 0x44) != 0) {
          FUN_0047703c();
        }
        break;
      case 0x14:
        *param_2 = 0x27;
        FUN_00479a68();
      }
      goto LAB_0047a19d;
    }
    if (iVar9 < 0x1e) {
      if (iVar9 == 0x1d) {
        FUN_00478f04(DAT_0078af30);
        FUN_00479a68();
        goto LAB_0047a19d;
      }
      if (iVar9 == 0x1a) {
        FUN_00465528(*(undefined4 *)PTR_DAT_007875e4,param_2[1]);
        FUN_004799fc(param_1,param_2);
        FUN_00479a68();
        goto LAB_0047a19d;
      }
      iVar10 = iVar9 + -0x1c;
      if (iVar10 == 0) {
        FUN_00479a68();
        *(char *)(param_1 + 0x9d) = '\x01' - (param_2[1] == 0);
        if (param_2[1] == 0) {
          FUN_004798e0(param_1,param_1,puVar11);
          PostMessageA(*(HWND *)(param_1 + 0x30),0xb001,0,0);
        }
        else {
          FUN_004798f0(param_1);
          PostMessageA(*(HWND *)(param_1 + 0x30),0xb000,0,0);
        }
        goto LAB_0047a19d;
      }
    }
    else {
      if (iVar9 == 0x37) {
        iVar9 = FUN_0047a1f0(param_1);
        param_2[3] = iVar9;
        goto LAB_0047a19d;
      }
      iVar10 = iVar9 + -0x4a;
      if (iVar10 == 0) {
        if ((*(int *)param_2[2] == -0x21acbbac) && (*(char *)(param_1 + 0x9e) != '\0')) {
          if (*(int *)(param_1 + 0xa0) == 0) {
            iVar9 = FUN_0041440c(s_vcltest3_dll_0047a1cc,0x8000);
            *(int *)(param_1 + 0xa0) = iVar9;
            if (iVar9 == 0) {
              DVar5 = GetLastError();
              param_2[3] = DVar5;
              *(undefined4 *)(param_1 + 0xa0) = 0;
            }
            else {
              param_2[3] = 0;
              pFVar4 = GetProcAddress(*(HMODULE *)(param_1 + 0xa0),s_RegisterAutomation_0047a1dc);
              if (pFVar4 != (FARPROC)0x0) {
                (*pFVar4)(pFVar4,param_2);
              }
            }
          }
          else {
            param_2[3] = 0;
          }
        }
        goto LAB_0047a19d;
      }
    }
  }
  else if (iVar9 < 0xb018) {
    if (iVar9 == 0xb017) {
      iVar9 = *(int *)(param_1 + 0x44);
      if ((iVar9 != 0) && (iVar10 = FUN_00460b1c(iVar9), iVar10 != 0)) {
        pHVar7 = (HWND)FUN_00460b1c(iVar9);
        BVar8 = IsWindowEnabled(pHVar7);
        if (BVar8 != 0) {
          pHVar7 = (HWND)FUN_00460b1c(iVar9);
          BVar8 = IsWindowVisible(pHVar7);
          if (BVar8 != 0) {
            DAT_00776f8c = 0;
            pHVar7 = GetFocus();
            hWnd = (HWND)FUN_00460b1c(iVar9);
            SetFocus(hWnd);
            FUN_0045b388(iVar9,0x112,param_2[1],param_2[2]);
            SetFocus(pHVar7);
            DAT_00776f8c = 1;
            param_2[3] = 1;
          }
        }
      }
      goto LAB_0047a19d;
    }
    if (iVar9 < 0xb001) {
      if (iVar9 == 0xb000) {
        if (*(short *)(param_1 + 0x112) != 0) {
          (**(code **)(param_1 + 0x110))(*(undefined4 *)(param_1 + 0x114),param_1);
        }
        goto LAB_0047a19d;
      }
      if (iVar9 == 0x112) {
        if ((param_2[1] & 0xfff0U) == 0xf020) {
          FUN_0047a20c(param_1);
        }
        else if ((param_2[1] & 0xfff0U) == 0xf120) {
          FUN_0047a2bc(param_1);
        }
        else {
          FUN_00479a68();
        }
        goto LAB_0047a19d;
      }
      if (iVar9 - 0x132U < 7) {
        LVar3 = SendMessageA((HWND)param_2[2],iVar9 + 0xbc00,param_2[1],(LPARAM)param_2[2]);
        param_2[3] = LVar3;
        goto LAB_0047a19d;
      }
      iVar10 = iVar9 + -0x31a;
      if (iVar10 == 0) {
        FUN_0044238c();
        FUN_00442494();
        goto LAB_0047a19d;
      }
    }
    else {
      if (iVar9 == 0xb001) {
        if (*(short *)(param_1 + 0x10a) != 0) {
          (**(code **)(param_1 + 0x108))(*(undefined4 *)(param_1 + 0x10c),param_1);
        }
        goto LAB_0047a19d;
      }
      iVar10 = iVar9 + -0xb016;
      if (iVar10 == 0) {
        FUN_0047a634(param_1,param_2);
        goto LAB_0047a19d;
      }
    }
  }
  else if (iVar9 < 0xb021) {
    if (iVar9 == 0xb020) {
      if (param_2[1] == 0) {
        FUN_0047a774(param_1);
      }
      else {
        FUN_0047a7d0(param_1);
      }
      goto LAB_0047a19d;
    }
    if (iVar9 == 0xb01a) {
      BVar8 = IsIconic(*(HWND *)(param_1 + 0x30));
      if (((BVar8 == 0) && (pHVar7 = GetFocus(), pHVar7 == *(HWND *)(param_1 + 0x30))) &&
         (pHVar7 = (HWND)FUN_0047175c(0), pHVar7 != (HWND)0x0)) {
        SetFocus(pHVar7);
      }
      goto LAB_0047a19d;
    }
    iVar10 = iVar9 + -0xb01f;
    if (iVar10 == 0) goto LAB_0047a0bc;
  }
  else {
    if (iVar9 == 0xb031) {
      if (param_2[1] == 1) {
        param_2[3] = *(int *)(param_1 + 0xb0);
      }
      else {
        *(int *)(param_1 + 0xb0) = param_2[2];
      }
      goto LAB_0047a19d;
    }
    iVar10 = iVar9 + -0xb041;
    if (iVar9 - 0xb03fU < 2) {
      uVar6 = FUN_0047bcd4(param_1,iVar9,param_2[2]);
      param_2[3] = uVar6 & 0x7f;
      goto LAB_0047a19d;
    }
  }
switchD_00479b8d_caseD_1:
  FUN_00479a68(iVar10);
LAB_0047a19d:
  *in_FS_OFFSET = uStack_28;
  return;
}

