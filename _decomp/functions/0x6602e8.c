// rea decompile_all
// name: FUN_006602e8
// address: 0x6602e8
// body: available
// range: 0x6602e8-0x6606fb inclusive
// range: 0x66071a-0x6608dd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6606c5 (push 0x6606fc followed by fs-segment stack chaining); handler 0x6606fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

int * FUN_006602e8(int *param_1,int *param_2)

{
  short sVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined1 uVar4;
  uint uVar5;
  int *piVar6;
  HWND pHVar7;
  HDC pHVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  undefined4 *in_FS_OFFSET;
  byte bVar11;
  undefined4 auStackY_1844 [1515];
  RECT *lprcUpdate;
  int iVar12;
  HRGN hrgnUpdate;
  int y1;
  WPARAM wParam;
  UINT UVar13;
  tagPAINTSTRUCT *lpPaint;
  LONG *pLVar14;
  DWORD rop;
  LPARAM lParam;
  undefined4 local_68;
  undefined4 local_58;
  undefined4 local_54;
  tagPAINTSTRUCT local_50;
  HDC local_10;
  int *local_c;
  int *local_8;
  
  bVar11 = 0;
  pLVar14 = &(&local_50)[1].rcPaint.top;
  local_c = param_2;
  local_8 = param_1;
  if (*param_2 == 0xa100) {
    uVar5 = (uint)*(ushort *)((int)param_2 + 6);
    if (uVar5 < 0x18) {
      if (uVar5 == 0x17) {
        piVar6 = (int *)FUN_0056b834(param_1[0x86],0);
        if ((char)piVar6 != '\0') {
          return piVar6;
        }
        piVar6 = (int *)FUN_0065ff58(local_8);
        if ((char)piVar6 == '\0') {
          piVar6 = (int *)local_8[0x86];
          *(undefined1 *)(piVar6 + 10) = 1;
          return piVar6;
        }
        return piVar6;
      }
      if (uVar5 == 1) {
        FUN_0051cb88(param_1,param_2);
        piVar6 = (int *)FUN_0056d940(local_8[0x86]);
        if (piVar6 == (int *)local_c[2]) {
          piVar6 = (int *)FUN_0056ef4c(local_c,local_8[0x86]);
          return piVar6;
        }
        return piVar6;
      }
      if (uVar5 - 2 < 2) {
        iVar12 = FUN_0056d940(param_1[0x86]);
        if (iVar12 == local_c[2]) {
          FUN_0056ef4c(local_c,local_8[0x86]);
          FUN_0051cb88(local_8,local_c);
          piVar6 = (int *)(**(code **)(*local_8 + 0x80))();
          return piVar6;
        }
        piVar6 = (int *)FUN_0051cb88(local_8,local_c);
        return piVar6;
      }
      if (uVar5 == 7) {
        param_2[3] = 1;
        return param_2;
      }
    }
    else if (uVar5 == 0x22) {
      if (param_1[0x87] != 0) {
        *(undefined4 *)param_2[2] = *(undefined4 *)(param_1[0x86] + 0x4c);
        FUN_00407b80(0,0,&stack0xffffffa8);
        iVar12 = local_c[2];
        *(undefined4 *)(iVar12 + 8) = local_58;
        *(undefined4 *)(iVar12 + 0xc) = local_54;
        *(undefined1 *)(iVar12 + 0x30) = 2;
        return local_c;
      }
    }
    else if (uVar5 == 0x46) {
      FUN_00407b64(0,0,param_1[0x12]);
      puVar2 = (undefined4 *)local_c[2];
      puVar10 = puVar2 + (uint)bVar11 * -2 + 1;
      *puVar2 = local_68;
      *puVar10 = *(undefined4 *)((int)&stack0xffffff9c + (uint)bVar11 * 0xfffffffe * 4);
      puVar10[(uint)bVar11 * -2 + 1] =
           *(undefined4 *)((int)&stack0xffffff9c + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4);
      (puVar10 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1] =
           ((undefined4 *)((int)&stack0xffffff9c + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4))
           [(uint)bVar11 * -2 + 1];
      if (local_8[0x85] < 0) {
        puVar2[1] = 0;
      }
      else {
        FUN_0065fa50(local_8,&stack0xffffff98);
        uVar5 = FUN_0055aa68(&stack0xffffff98,0);
        iVar12 = (int)uVar5 >> 1;
        if (iVar12 < 0) {
          iVar12 = iVar12 + (uint)((uVar5 & 1) != 0);
        }
        *(int *)(local_c[2] + 4) = iVar12;
      }
      piVar6 = (int *)FUN_00407c24(local_c[2],local_8[0x10],local_8[0x11]);
      return piVar6;
    }
  }
  cVar3 = FUN_0051cab4(param_1);
  if ((cVar3 == '\0') || (cVar3 = FUN_0056e41c(local_8[0x86],0), cVar3 == '\0')) {
    piVar6 = (int *)FUN_0045e4f8(local_8,local_c);
    return piVar6;
  }
  iVar12 = *local_c;
  if (iVar12 == 0xa100) {
    sVar1 = *(short *)((int)local_c + 6);
    if (sVar1 == 6) {
      iVar12 = local_8[0x86];
      if (*(char *)(iVar12 + 0x28) == '\0') {
        piVar6 = (int *)(CONCAT22((short)((uint)iVar12 >> 0x10),*(undefined2 *)(iVar12 + 0x56)) &
                        0xffff0001);
        if ((short)piVar6 == 1) {
          piVar6 = (int *)FUN_0051bf58(local_8);
          return piVar6;
        }
        return piVar6;
      }
      if (*(char *)((int)local_8 + 0x1a6) == '\0') {
        return local_8;
      }
      piVar6 = (int *)FUN_0056b834(local_8[0x86],1);
      if ((char)piVar6 == '\0') {
        UVar13 = 0x505;
        hrgnUpdate = (HRGN)0x0;
        lprcUpdate = (RECT *)0x0;
        pHVar7 = (HWND)FUN_00460b1c(local_8);
        RedrawWindow(pHVar7,lprcUpdate,hrgnUpdate,UVar13);
        piVar6 = (int *)FUN_0051bf58(local_8);
        return piVar6;
      }
      return piVar6;
    }
    if (sVar1 == 10) {
      if ((*(char *)(local_8[0x86] + 0x80) == '\0') &&
         (cVar3 = FUN_0056d954(local_8[0x86]), cVar3 == '\0')) {
        piVar6 = (int *)0x0;
      }
      else {
        piVar6 = (int *)0x1;
      }
      local_c[3] = (int)piVar6;
      return piVar6;
    }
    if (sVar1 != 0x17) {
      piVar6 = (int *)FUN_0056e4c0(local_c,local_8[0x86]);
      return piVar6;
    }
    piVar6 = (int *)FUN_0065ff58(local_8);
    if ((char)piVar6 == '\0') {
      piVar6 = (int *)local_8[0x86];
      *(undefined1 *)(piVar6 + 10) = 1;
      return piVar6;
    }
    return piVar6;
  }
  if (iVar12 < 0x48) {
    if (iVar12 != 0x47) {
      if (iVar12 == 3) {
        if ((*(char *)(local_8[0x86] + 0x80) == '\0') &&
           (cVar3 = FUN_0056e030(local_8[0x86]), cVar3 == '\0')) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        *(undefined1 *)(local_8[0x86] + 0x80) = uVar4;
      }
      else {
        if (iVar12 - 7U < 2) {
          piVar6 = (int *)FUN_0045e4f8(local_8,local_c);
          return piVar6;
        }
        if (iVar12 == 0xf) {
          lpPaint = &local_50;
          pHVar7 = (HWND)FUN_00460b1c(local_8);
          BeginPaint(pHVar7,lpPaint);
          local_10 = (HDC)local_c[1];
          if (local_10 == (HDC)0x0) {
            pHVar7 = (HWND)FUN_00460b1c(local_8);
            local_10 = GetDC(pHVar7);
          }
          uVar9 = *in_FS_OFFSET;
          *in_FS_OFFSET = auStackY_1844 + 0x5f1;
          FUN_0065fdd8(local_8,local_10);
          *in_FS_OFFSET = uVar9;
          if (local_c[1] == 0) {
            pHVar8 = local_10;
            pHVar7 = (HWND)FUN_00460b1c(local_8,uVar9,pLVar14);
            local_c = (int *)ReleaseDC(pHVar7,pHVar8);
          }
          return local_c;
        }
        if (iVar12 == 0x14) {
          if (((*(byte *)(local_8 + 0x15) & 0x80) == 0) && (local_c[1] != local_c[2])) {
            local_c[3] = 1;
            if ((*(byte *)(local_8 + 7) & 0x10) == 0) {
              return local_8;
            }
            piVar6 = (int *)FUN_0045e4f8(local_8,local_c);
            return piVar6;
          }
          if (local_c[1] == 0) {
            return local_c;
          }
          if (*(char *)(local_8[0x86] + 0x80) != '\0') {
            return local_8;
          }
          cVar3 = FUN_0056b7b0(local_8[0x86]);
          if (cVar3 == '\0') {
            uVar9 = FUN_0056c41c(local_8[0x86],0,0);
            FUN_00407b64(0,0,local_8[0x12]);
            piVar6 = (int *)FUN_00510860(local_c[1],&stack0xffffff98,uVar9);
            return piVar6;
          }
          rop = 0xcc0020;
          y1 = 0;
          iVar12 = 0;
          FUN_0043b8dc(*(undefined4 *)(local_8[0x86] + 0x4c));
          pHVar8 = (HDC)FUN_00436ed0();
          piVar6 = (int *)BitBlt((HDC)local_c[1],0,0,local_8[0x12],local_8[0x13],pHVar8,iVar12,y1,
                                 rop);
          return piVar6;
        }
      }
      goto LAB_00660890;
    }
  }
  else {
    if (iVar12 == 0x317) {
      *(undefined1 *)(local_8[0x86] + 0x28) = 0;
      piVar6 = (int *)FUN_0065fdd8(local_8,local_c[1]);
      return piVar6;
    }
    if (iVar12 != 0xb00b) {
      if (iVar12 == 0xb012) {
        piVar6 = (int *)FUN_0056d9ec(local_8[0x86],0);
        return piVar6;
      }
      goto LAB_00660890;
    }
  }
  *(undefined1 *)(local_8[0x86] + 0x80) = 1;
LAB_00660890:
  piVar6 = (int *)FUN_0056ef4c(local_c,local_8[0x86]);
  if ((char)piVar6 == '\0') {
    FUN_0045e4f8(local_8,local_c);
    piVar6 = (int *)(*local_c + -5);
    if (((int *)(*local_c + -5) == (int *)0x0) &&
       (piVar6 = local_8, (*(byte *)(local_8 + 7) & 0x10) != 0)) {
      lParam = 0;
      wParam = 0;
      UVar13 = 0xf;
      pHVar7 = (HWND)FUN_00460b1c(local_8);
      piVar6 = (int *)SendMessageA(pHVar7,UVar13,wParam,lParam);
    }
  }
  return piVar6;
}

