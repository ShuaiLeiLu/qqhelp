// rea decompile_all
// name: FUN_004e3d20
// address: 0x4e3d20
// body: available
// range: 0x4e3d20-0x4e413b inclusive
// range: 0x4e4143-0x4e4152 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e408a (push 0x4e413c followed by fs-segment stack chaining); handler 0x4e413c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e3d20(int *param_1,int *param_2)

{
  char cVar1;
  HWND hWnd;
  BOOL BVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  RECT *lprcUpdate;
  undefined4 uVar7;
  HRGN hrgnUpdate;
  UINT flags;
  undefined4 local_1c;
  int local_18;
  int local_14;
  HDC local_10;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  if ((param_1[0x1b] != 0) && (cVar1 = FUN_0056e41c(param_1[0x1b],0), cVar1 != '\0')) {
    iVar6 = *param_2;
    if (iVar6 < 0x115) {
      if (iVar6 == 0x114) {
        if ((short)param_2[1] == 5) {
          iVar6 = local_8[0x1f];
          *(undefined4 *)(iVar6 + 0x25) = 0x1c;
          *(undefined4 *)(iVar6 + 0x29) = 0x17;
          *(undefined4 *)(iVar6 + 0x39) = *(undefined4 *)(iVar6 + 0x3d);
          SetScrollInfo((HWND)local_8[0x15],0,(LPCSCROLLINFO)(iVar6 + 0x25),0);
        }
        FUN_004dc100(local_8,param_2);
        return;
      }
      if (iVar6 == 0x14) {
        return;
      }
      if ((iVar6 == 0x85) && (BVar2 = IsWindowVisible((HWND)local_8[0x15]), BVar2 != 0)) {
        FUN_004d615c(local_8[0x15],local_8 + 0xf,local_8 + 3);
        cVar1 = FUN_0056b834(local_8[0x1b],0);
        if (cVar1 != '\0') {
          return;
        }
        if (*(char *)(local_8[0x1b] + 0x80) != '\0') {
          if (*(char *)((int)local_8 + 0x5d) == '\0') {
            (**(code **)(*local_8 + 0x10))();
          }
          FUN_004d6fd8(local_8[0x1b],local_8[0x15],(char)local_8[1]);
        }
        FUN_004d68c0(local_8[0x1b],0,local_8);
        local_10 = GetWindowDC((HWND)local_8[0x15]);
        local_c = SaveDC(local_10);
        uVar7 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)register0x00000010 + -0x30;
        uVar3 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
        uVar4 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
        FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
        uVar5 = FUN_00436ed0();
        FUN_00510a34(local_10,0,0,local_8[0x22],0,0,uVar5,uVar4,uVar3);
        local_1c = 0;
        FUN_004e5c34(local_8,local_8[0x15],0x317,&local_1c,local_10);
        iVar6 = FUN_004d9580(local_8,local_8[0x15],0xffffffff,local_10);
        param_2[3] = iVar6;
        *in_FS_OFFSET = uVar7;
        RestoreDC(local_10,local_c);
        ReleaseDC((HWND)local_8[0x15],local_10);
        return;
      }
    }
    else {
      if (iVar6 == 0x115) {
        if ((short)param_2[1] == 5) {
          iVar6 = local_8[0x20];
          *(undefined4 *)(iVar6 + 0x25) = 0x1c;
          *(undefined4 *)(iVar6 + 0x29) = 0x17;
          *(undefined4 *)(iVar6 + 0x39) = *(undefined4 *)(iVar6 + 0x3d);
          SetScrollInfo((HWND)local_8[0x15],1,(LPCSCROLLINFO)(iVar6 + 0x25),0);
        }
        SendMessageA((HWND)local_8[0x15],0xb,0,0);
        FUN_004dc100(local_8,param_2);
        SendMessageA((HWND)local_8[0x15],0xb,1,0);
        flags = 0x585;
        hrgnUpdate = (HRGN)0x0;
        lprcUpdate = (RECT *)0x0;
        hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(local_8[0x1b] + 0x44));
        RedrawWindow(hWnd,lprcUpdate,hrgnUpdate,flags);
        return;
      }
      if (iVar6 == 0x317) {
        iVar6 = local_8[0x1b];
        *(undefined1 *)(iVar6 + 0x28) = 0;
        local_10 = (HDC)param_2[1];
        if (*(char *)(iVar6 + 0x80) != '\0') {
          if (*(char *)((int)local_8 + 0x5d) == '\0') {
            (**(code **)(*local_8 + 0x10))();
          }
          if (local_8[0x1b] == 0) {
            return;
          }
          FUN_004d6fd8(local_8[0x1b],local_8[0x15],0);
        }
        local_c = SaveDC(local_10);
        local_18 = local_8[0x22];
        local_14 = local_18;
        iVar6 = FUN_0055affc(*(undefined4 *)(local_8[0x1b] + 0x44),s_Header_004e415c);
        if (iVar6 == 0) {
          local_14 = local_8[0x22];
        }
        else {
          cVar1 = FUN_0055b034(iVar6,s_Options_004e4180,s_hoVisible_004e416c);
          if (cVar1 != '\0') {
            iVar6 = FUN_0055b28c(iVar6,s_Height_004e4190);
            local_14 = local_14 + iVar6;
          }
        }
        FUN_00458aec(local_10,local_18,local_14);
        local_1c = 0;
        FUN_004e5c34(local_8,local_8[0x15],0x318);
        RestoreDC(local_10,local_c);
        FUN_004e5c34(local_8,local_8[0x15],*param_2);
        FUN_004d68c0(local_8[0x1b],0,local_8);
        (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
        (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
        FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
        FUN_00436ed0();
        FUN_00510a34(local_10,0,0,local_8[0x22],0,0);
        iVar6 = FUN_004d9580(local_8,local_8[0x15],0xffffffff);
        param_2[3] = iVar6;
        return;
      }
    }
  }
  FUN_004dc100(local_8,param_2);
  return;
}

