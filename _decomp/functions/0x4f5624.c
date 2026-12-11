// rea decompile_all
// name: FUN_004f5624
// address: 0x4f5624
// body: available
// range: 0x4f5624-0x4f59bb inclusive
// range: 0x4f59c3-0x4f5b9f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f5923 (push 0x4f59bc followed by fs-segment stack chaining); handler 0x4f59bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f5624(int *param_1,int *param_2)

{
  ushort uVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  BOOL BVar8;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  tagRECT local_70;
  undefined1 local_60 [16];
  tagPAINTSTRUCT local_50;
  HDC local_10;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  if (*param_2 == 0xa100) {
    uVar1 = *(ushort *)((int)param_2 + 6);
    if (uVar1 < 8) {
      if (uVar1 == 7) {
        param_2[3] = 1;
        return;
      }
      if (uVar1 != 1) {
        if (uVar1 == 2) {
          iVar7 = param_1[0x1b];
          *(undefined4 *)(iVar7 + 0x34) = 0xffffffff;
          iVar7 = *(int *)(iVar7 + 0x44);
          *(uint *)(iVar7 + 0x50) = ~DAT_004f5ba0 & *(uint *)(iVar7 + 0x50);
          FUN_0056e4c0(param_2,param_1[0x1b]);
          SetWindowPos((HWND)local_8[0x15],(HWND)0x0,0,0,0,0,0x227);
          return;
        }
        if (uVar1 != 3) goto LAB_004f5b73;
      }
      FUN_004db7ac(param_1,param_2);
      FUN_0056e4c0(param_2,local_8[0x1b]);
      FUN_004d6034(*(undefined4 *)(local_8[0x1b] + 0x44),local_8[0x15],param_2);
      if (*(short *)((int)param_2 + 6) == 3) {
        SetWindowPos((HWND)local_8[0x15],(HWND)0x0,0,0,0,0,0x227);
        return;
      }
      return;
    }
    if (uVar1 == 0x17) {
      return;
    }
    if (uVar1 == 0x3c) {
      param_2[3] = *(int *)PTR_DAT_007870d0;
      return;
    }
  }
  else if ((((*(int *)(param_1[0x1b] + 0x44) != 0) &&
            ((*(byte *)(*(int *)(param_1[0x1b] + 0x44) + 0x50) & 1) != 0)) && (param_1[0x1b] != 0))
          && (cVar2 = FUN_0056e41c(param_1[0x1b],0), cVar2 != '\0')) {
    iVar7 = *param_2;
    if (iVar7 < 0x86) {
      if (iVar7 == 0x85) {
        BVar8 = IsWindowVisible((HWND)local_8[0x15]);
        if ((BVar8 != 0) && ((char)local_8[0x26] == '\0')) {
          FUN_004d6f10(local_8,0);
          if (*PTR_PTR_007867a0 != '\0') {
            return;
          }
          FUN_004d615c(local_8[0x15],local_8 + 0xf,local_8 + 3);
          cVar2 = FUN_0056b834(local_8[0x1b],0);
          if (cVar2 != '\0') {
            return;
          }
          local_10 = GetWindowDC((HWND)local_8[0x15]);
          if ((*(HDC *)(local_8[0x1b] + 0x5c) != local_10) &&
             (iVar7 = GetClipBox(local_10,&local_70), iVar7 == 1)) {
            ReleaseDC((HWND)local_8[0x15],local_10);
            return;
          }
          if (*(char *)(local_8[0x1b] + 0x80) != '\0') {
            if (*(char *)((int)local_8 + 0x5d) == '\0') {
              (**(code **)(*local_8 + 0x10))();
            }
            FUN_004f5ba4(local_8);
          }
          local_c = SaveDC(local_10);
          uVar6 = *in_FS_OFFSET;
          *in_FS_OFFSET = local_60 + -0x28;
          iVar7 = FUN_004d9580(local_8,local_8[0x15],0xffffffff,local_10);
          param_2[3] = iVar7;
          if ((local_10 != (HDC)0x0) && (local_8[0x1b] != 0)) {
            uVar3 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
            uVar4 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
            FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
            uVar5 = FUN_00436ed0();
            FUN_00510a34(local_10,0,0,2,0,0,uVar5,uVar4,uVar3);
          }
          *in_FS_OFFSET = uVar6;
          RestoreDC(local_10,local_c);
          ReleaseDC((HWND)local_8[0x15],local_10);
          return;
        }
        goto LAB_004f5b73;
      }
      if (0xf < iVar7) {
        if (iVar7 == 0x14) {
          FUN_004f5430(local_8,param_2[1]);
          param_2[3] = 1;
          return;
        }
        if (iVar7 - 0x46U < 2) {
          iVar7 = FUN_0056d940(local_8[0x1b]);
          if (*(int *)(*(int *)(iVar7 + 0x7894) + 0x40 + *(int *)(local_8[0x1b] + 0x34) * 300) != 0)
          {
            *(undefined1 *)(local_8[0x1b] + 0x80) = 1;
          }
        }
        goto LAB_004f5b73;
      }
      if (iVar7 == 0xf) {
        InvalidateRect((HWND)local_8[0x15],(RECT *)0x0,-1);
        BeginPaint((HWND)local_8[0x15],&local_50);
        EndPaint((HWND)local_8[0x15],&local_50);
        return;
      }
      if (iVar7 != 5) {
        if ((iVar7 == 0xc) && (BVar8 = IsWindowVisible((HWND)local_8[0x15]), BVar8 != 0)) {
          SendMessageA((HWND)local_8[0x15],0xb,0,0);
          FUN_004db7ac(local_8,param_2);
          SendMessageA((HWND)local_8[0x15],0xb,1,0);
          *(undefined1 *)(local_8[0x1b] + 0x80) = 1;
          SendMessageA((HWND)local_8[0x15],0xf,0,0);
          return;
        }
        goto LAB_004f5b73;
      }
    }
    else {
      if (iVar7 < 0x318) {
        if (iVar7 == 0x317) {
          FUN_004f5430(local_8,param_2[1]);
          FUN_004f5308(local_8,param_2[1]);
          return;
        }
        if (iVar7 == 0x128) {
          param_2[3] = 1;
          return;
        }
        if ((iVar7 == 0x210) && ((ushort)((short)param_2[1] - 1U) < 2)) {
          FUN_004db7ac(local_8,param_2);
          if ((short)param_2[1] == 1) {
            FUN_00517da8(*(undefined4 *)(local_8[0x1b] + 0x44));
            return;
          }
          return;
        }
        goto LAB_004f5b73;
      }
      if (iVar7 != 0xb012) {
        if ((iVar7 == 0xb019) && (*(char *)(*(int *)(local_8[0x1b] + 0x44) + 0x57) != '\0')) {
          FUN_00517da8();
          uVar6 = FUN_00408bc8(0,CONCAT22(extraout_var,1));
          uVar3 = FUN_0056d940(local_8[0x1b]);
          FUN_0055a8c8(0xa100,uVar6,uVar3);
          FUN_004d6034(*(undefined4 *)(local_8[0x1b] + 0x44),local_8[0x15],local_60);
          uVar6 = FUN_00408bc8(0,CONCAT22(extraout_var_00,3));
          uVar3 = FUN_0056d940(local_8[0x1b]);
          FUN_0055a8c8(0xa100,uVar6,uVar3);
          FUN_004d6034(*(undefined4 *)(local_8[0x1b] + 0x44),local_8[0x15],local_60);
        }
        goto LAB_004f5b73;
      }
    }
    *(undefined1 *)(local_8[0x1b] + 0x80) = 1;
  }
LAB_004f5b73:
  FUN_004db7ac(local_8,param_2);
  if (*param_2 == 0x46) {
    SendMessageA((HWND)local_8[0x15],0x85,0,0);
  }
  return;
}

