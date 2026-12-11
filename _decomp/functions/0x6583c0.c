// rea decompile_all
// name: FUN_006583c0
// address: 0x6583c0
// body: available
// range: 0x6583c0-0x6588d2 inclusive
// range: 0x6588da-0x65896a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x658864 (push 0x6588d3 followed by fs-segment stack chaining); handler 0x6588d3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_006583c0(int *param_1,int *param_2)

{
  short sVar1;
  char cVar2;
  HDC pHVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  HWND pHVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar8;
  undefined4 uVar9;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  UINT flags;
  undefined1 local_48 [2];
  undefined1 auStack_46 [6];
  undefined1 local_40 [32];
  tagRECT local_20;
  HDC local_10;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  if (*param_2 == 0xa100) {
    sVar1 = *(short *)((int)param_2 + 6);
    if (sVar1 == 1) {
      FUN_0051cb88(param_1,param_2);
      piVar4 = (int *)FUN_0056d940(local_8[0x8e]);
      if (piVar4 == (int *)param_2[2]) {
        piVar4 = (int *)FUN_0056e4c0(param_2,local_8[0x8e]);
        return piVar4;
      }
      return piVar4;
    }
    if (sVar1 == 2) {
      iVar5 = FUN_0056d940(param_1[0x8e]);
      if (iVar5 == param_2[2]) {
        iVar5 = 2;
        pHVar3 = (HDC)FUN_00436ed0(local_8[0x83]);
        SetBkMode(pHVar3,iVar5);
        FUN_0056e4c0(param_2,local_8[0x8e]);
        FUN_0045e084(local_8);
        piVar4 = (int *)FUN_0051cb88(local_8,param_2);
        return piVar4;
      }
    }
    else {
      if (sVar1 == 3) {
        iVar5 = FUN_0056d940(param_1[0x8e]);
        if (iVar5 != param_2[2]) {
          piVar4 = (int *)FUN_0051cb88(local_8,param_2);
          return piVar4;
        }
        FUN_0056e4c0(param_2,local_8[0x8e]);
        piVar4 = (int *)FUN_00460e20(local_8);
        if ((char)piVar4 == '\0') {
          return piVar4;
        }
        if ((*(byte *)(local_8 + 7) & 1) != 0) {
          return local_8;
        }
        if (*(char *)((int)local_8 + 0x57) == '\0') {
          return local_8;
        }
        flags = 0x505;
        hrgnUpdate = (HRGN)0x0;
        lprcUpdate = (RECT *)0x0;
        pHVar7 = (HWND)FUN_00460b1c(local_8);
        RedrawWindow(pHVar7,lprcUpdate,hrgnUpdate,flags);
        piVar4 = (int *)FUN_0051cb88(local_8,param_2);
        return piVar4;
      }
      if (sVar1 == 7) {
        param_2[3] = 1;
        return (int *)0x0;
      }
    }
  }
  cVar2 = FUN_0051cab4(local_8);
  if ((cVar2 == '\0') || (cVar2 = FUN_0056e41c(local_8[0x8e],0), cVar2 == '\0')) {
    piVar4 = (int *)FUN_0045e4f8(local_8,param_2);
    return piVar4;
  }
  iVar5 = *param_2;
  if (iVar5 < 0x15) {
    if (iVar5 == 0x14) {
      piVar4 = (int *)FUN_0056b834(local_8[0x8e],0);
      if ((char)piVar4 != '\0') {
        return piVar4;
      }
      iVar5 = local_8[0x8e];
      if (*(char *)(iVar5 + 0x80) == '\0') {
        FUN_00407b64(0,0,local_8[0x12]);
        uVar9 = 0;
        uVar8 = 0;
        FUN_00407b64(local_8[0x5b],local_8[0x5b],0,local_40,0);
        FUN_0056fc60(local_8,iVar5,local_40,uVar8,uVar9);
        FUN_00407b80(0,0,local_48);
        piVar4 = (int *)FUN_0051c1a0(param_2[1],local_8,*(undefined1 *)(local_8[0x8e] + 0x80),1,0,
                                     local_48);
        return piVar4;
      }
      return local_8;
    }
    if (iVar5 == 3) {
      iVar5 = FUN_0056d940(local_8[0x8e]);
      if (((0 < *(int *)(*(int *)(iVar5 + 0x7894) + 0x40 + *(int *)(local_8[0x8e] + 0x34) * 300)) ||
          (iVar5 = FUN_0056d940(local_8[0x8e]),
          0 < *(int *)(*(int *)(iVar5 + 0x7894) + 0x78 + *(int *)(local_8[0x8e] + 0x34) * 300))) &&
         (*(undefined1 *)(local_8[0x8e] + 0x80) = 1, (*(byte *)(local_8 + 7) & 0x10) != 0)) {
        (**(code **)(*local_8 + 0x80))();
        FUN_0045b388(local_8,0x85,0);
      }
    }
    else if (iVar5 == 0xf) {
      if (*PTR_PTR_007867a0 == '\0') {
        *(ushort *)(local_8 + 0x15) = *(ushort *)(local_8 + 0x15) | DAT_0065896c;
        piVar4 = (int *)FUN_00657ebc(local_8,param_2[1]);
        return piVar4;
      }
      return (int *)PTR_PTR_007867a0;
    }
  }
  else {
    if (iVar5 == 0x85) {
      if ((*(char *)((int)local_8 + 0x57) == '\0') && ((*(byte *)(local_8 + 7) & 0x10) == 0)) {
        return local_8;
      }
      if (*PTR_PTR_007867a0 != '\0') {
        return (int *)PTR_PTR_007867a0;
      }
      piVar4 = (int *)FUN_0056b834(local_8[0x8e],0);
      if ((char)piVar4 != '\0') {
        return piVar4;
      }
      FUN_00658278(local_8);
      if (local_8[0x5b] == 0) {
        return local_8;
      }
      pHVar7 = (HWND)FUN_00460b1c(local_8);
      local_10 = GetWindowDC(pHVar7);
      local_c = SaveDC(local_10);
      uVar8 = *in_FS_OFFSET;
      *in_FS_OFFSET = local_48 + -0x18;
      iVar5 = local_8[0x12];
      iVar6 = local_8[0x13];
      FUN_0043b8dc(*(undefined4 *)(local_8[0x8e] + 0x4c));
      uVar9 = FUN_00436ed0();
      FUN_00510a34(local_10,0,0,local_8[0x5b],0,0,uVar9,iVar6,iVar5);
      *in_FS_OFFSET = uVar8;
      RestoreDC(local_10,local_c);
      pHVar3 = local_10;
      pHVar7 = (HWND)FUN_00460b1c(local_8);
      piVar4 = (int *)ReleaseDC(pHVar7,pHVar3);
      return piVar4;
    }
    if (iVar5 == 0x317) {
      if ((*(char *)((int)local_8 + 0x57) == '\0') && ((*(byte *)(local_8 + 7) & 0x10) == 0)) {
        return local_8;
      }
      local_10 = (HDC)param_2[1];
      FUN_00407b64(1,1,1);
      GetClipBox(local_10,&local_20);
      piVar4 = (int *)FUN_0056b834(local_8[0x8e],0);
      if ((char)piVar4 != '\0') {
        return piVar4;
      }
      FUN_00658278(local_8);
      if (local_8[0x5b] != 0) {
        FUN_0043b8dc(*(undefined4 *)(local_8[0x8e] + 0x4c));
        FUN_00436ed0();
        FUN_00510a34(local_10,0,0,local_8[0x5b],0,0);
      }
      FUN_00458aec(local_10,local_8[0x5b],local_8[0x5b]);
      (**(code **)(*local_8 + 0x44))(local_8,&local_20);
      iVar5 = FUN_0055aa68(&local_20,0);
      iVar6 = FUN_0055aa54(&local_20,0);
      IntersectClipRect(local_10,0,0,iVar6,iVar5);
      piVar4 = (int *)FUN_00657ebc(local_8,local_10);
      return piVar4;
    }
  }
  piVar4 = (int *)FUN_0056ef4c(param_2,local_8[0x8e]);
  if ((char)piVar4 == '\0') {
    FUN_0045e4f8(local_8,param_2);
    iVar5 = *param_2;
    piVar4 = local_8;
    if (iVar5 == 5) {
      if ((*(char *)((int)local_8 + 0x57) != '\0') && (local_8[0x5b] != 0)) {
        piVar4 = (int *)FUN_0045b388(local_8,0x85,0);
      }
    }
    else if (iVar5 == 0xf) {
      *(ushort *)(local_8 + 0x15) = ~DAT_0065896c & *(ushort *)(local_8 + 0x15);
    }
    else if ((iVar5 == 0x401) || (piVar4 = (int *)(iVar5 + -0x40c), iVar5 - 0x409U < 3)) {
      piVar4 = (int *)local_8[0x8e];
      *(undefined1 *)(piVar4 + 0x20) = 1;
    }
  }
  return piVar4;
}

