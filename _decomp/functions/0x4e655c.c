// rea decompile_all
// name: FUN_004e655c
// address: 0x4e655c
// body: available
// range: 0x4e655c-0x4e6587 inclusive
// range: 0x4e65d0-0x4e6737 inclusive
// range: 0x4e67c3-0x4e6862 inclusive
// range: 0x4e686f-0x4e687c inclusive
// range: 0x4e6a00-0x4e6ac5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e655c(int *param_1,int *param_2)

{
  short sVar1;
  char cVar2;
  BOOL BVar3;
  int iVar4;
  tagRECT tStack_24;
  undefined1 local_14 [8];
  
  iVar4 = *param_2;
  if (iVar4 < 0x86) {
    if (iVar4 == 0x85) {
LAB_004e6859:
      param_2[3] = 0;
      return;
    }
    switch(iVar4) {
    case 3:
      iVar4 = FUN_0056d940(param_1[0x1b]);
      if (*(int *)(*(int *)(iVar4 + 0x7894) + 0x40 + *(int *)(param_1[0x1b] + 0x34) * 300) < 1) {
        iVar4 = FUN_0056d940(param_1[0x1b]);
        if ((*(int *)(*(int *)(iVar4 + 0x7894) + 0x78 + *(int *)(param_1[0x1b] + 0x34) * 300) < 1)
           || (cVar2 = FUN_0056d5dc(param_1[0x1b]), cVar2 == '\0')) break;
      }
      *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
      FUN_004e704c(param_1);
      break;
    case 7:
      BVar3 = IsWindowEnabled((HWND)param_1[0x15]);
      if (BVar3 != 0) {
        SendMessageA((HWND)param_1[0x15],0xb,0,0);
        FUN_004e54ec(param_1,param_2);
        SendMessageA((HWND)param_1[0x15],0xb,1,0);
        iVar4 = param_1[0x1b];
        *(undefined1 *)(iVar4 + 0x54) = 1;
        *(undefined1 *)(iVar4 + 0x80) = 1;
        RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x401);
        return;
      }
      break;
    case 8:
      BVar3 = IsWindowEnabled((HWND)param_1[0x15]);
      if (BVar3 != 0) {
        if ((*(int *)(param_1[0x1b] + 0x44) == 0) ||
           ((*(byte *)(*(int *)(param_1[0x1b] + 0x44) + 0x1c) & 8) == 0)) {
          SendMessageA((HWND)param_1[0x15],0xb,0,0);
          FUN_004e54ec(param_1,param_2);
          SendMessageA((HWND)param_1[0x15],0xb,1,0);
          iVar4 = param_1[0x1b];
          *(undefined1 *)(iVar4 + 0x54) = 0;
          *(undefined1 *)(iVar4 + 0x80) = 1;
          RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x401);
          return;
        }
        FUN_004e54ec(param_1,param_2);
        return;
      }
      break;
    case 10:
      BVar3 = IsWindowVisible((HWND)param_1[0x15]);
      if (BVar3 != 0) {
        SendMessageA((HWND)param_1[0x15],0xb,0,0);
        FUN_004e54ec(param_1,param_2);
        SendMessageA((HWND)param_1[0x15],0xb,1,0);
        *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
        FUN_004e704c(param_1);
        return;
      }
      break;
    case 0xc:
      BVar3 = IsWindowVisible((HWND)param_1[0x15]);
      if (BVar3 != 0) {
        SendMessageA((HWND)param_1[0x15],0xb,0,0);
        FUN_004e54ec(param_1,param_2);
        SendMessageA((HWND)param_1[0x15],0xb,1,0);
        *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
        FUN_004e704c(param_1);
        return;
      }
      break;
    case 0xf:
      BVar3 = IsWindowVisible((HWND)param_1[0x15]);
      if ((BVar3 != 0) || ((*(ushort *)(param_1[0x1b] + 0x56) & 0x200) == 0x200)) {
        if (*(char *)((int)param_1 + 0x5d) == '\0') {
          (**(code **)(*param_1 + 0x10))();
        }
        FUN_004e646c(param_1,param_2);
        return;
      }
      break;
    case 0x14:
      param_2[3] = 1;
      return;
    }
  }
  else if (iVar4 < 0x2a4) {
    if (iVar4 == 0x2a3) {
      if (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) == param_1[0x15]) {
        FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,0);
      }
    }
    else if (iVar4 == 0xf3) {
      BVar3 = IsWindowVisible((HWND)param_1[0x15]);
      if (BVar3 != 0) {
        SendMessageA((HWND)param_1[0x15],0xb,0,0);
        iVar4 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
        param_2[3] = iVar4;
        SendMessageA((HWND)param_1[0x15],0xb,1,0);
        *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
        FUN_004e704c(param_1);
        return;
      }
    }
    else {
      if (iVar4 == 0x128) goto LAB_004e6859;
      if (iVar4 == 0x2a1) {
        FUN_0051c9dc(param_1[0x15],0x1d,0);
      }
    }
  }
  else {
    if (iVar4 == 0x317) {
      FUN_004e646c(param_1,param_2);
      return;
    }
    if (iVar4 == 0xa100) {
      sVar1 = *(short *)((int)param_2 + 6);
      if (sVar1 == 6) {
        if (*(char *)(param_1[0x1b] + 0x28) != '\0') {
          cVar2 = FUN_0056b834(param_1[0x1b],1);
          if (cVar2 == '\0') {
            RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x581);
            return;
          }
          return;
        }
      }
      else if (sVar1 == 0x1d) {
        if ((*(char *)(param_1[0x1b] + 0x55) == '\0') &&
           (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) == param_1[0x15])) {
          iVar4 = FUN_0056d940(param_1[0x1b]);
          cVar2 = FUN_00569920(*(undefined4 *)(iVar4 + 0xc4),1);
          if (cVar2 == '\0') {
            GetWindowRect((HWND)param_1[0x15],&tStack_24);
            FUN_00517da0(local_14);
            cVar2 = FUN_00407b88(&tStack_24,local_14);
            if (cVar2 == '\0') {
              return;
            }
            iVar4 = param_1[0x1b];
            *(undefined1 *)(iVar4 + 0x55) = 1;
            *(undefined1 *)(iVar4 + 0x80) = 1;
            *(undefined1 *)(iVar4 + 0x28) = 0;
            FUN_004e704c(param_1);
            FUN_0056c7dc(param_1[0x1b],0,param_1[0x15]);
          }
        }
      }
      else if ((sVar1 == 0x1e) && (*(char *)(param_1[0x1b] + 0x55) != '\0')) {
        FUN_004c1df8(param_1[0x1b] + 0x24);
        FUN_004c1ec0(0);
        iVar4 = param_1[0x1b];
        *(undefined1 *)(iVar4 + 0x55) = 0;
        *(undefined1 *)(iVar4 + 0x28) = 0;
        *(undefined1 *)(iVar4 + 0x80) = 1;
        FUN_004e704c(param_1);
      }
    }
  }
  FUN_004e54ec(param_1,param_2);
  if ((((*param_2 == 0x200) && (*(int *)PTR_DAT_00786e3c != 0)) &&
      ((*(byte *)(*(int *)PTR_DAT_00786e3c + 0x1c) & 0x10) == 0)) &&
     (BVar3 = IsWindowEnabled((HWND)param_1[0x15]), BVar3 != 0)) {
    iVar4 = FUN_0056d940(param_1[0x1b]);
    cVar2 = FUN_00569920(*(undefined4 *)(iVar4 + 0xc4),1);
    if (cVar2 == '\0') {
      GetWindowRect((HWND)param_1[0x15],&tStack_24);
      FUN_00517da0(local_14);
      cVar2 = FUN_00407b88(&tStack_24,local_14);
      if (cVar2 == '\0') {
        if (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) == param_1[0x15]) {
          FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,0);
        }
      }
      else if (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) != param_1[0x15]) {
        FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,param_1[0x15]);
      }
    }
  }
  return;
}

