// rea decompile_all
// name: FUN_004d4404
// address: 0x4d4404
// body: available
// range: 0x4d4404-0x4d469c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d4404(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  HIMAGELIST p_Var5;
  HICON pHVar6;
  HICON hIcon;
  int iVar7;
  UINT flags;
  int *local_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int local_38;
  int iStack_34;
  int iStack_30;
  char cStack_2c;
  int local_28;
  ICONINFO local_24;
  
  if (*(char *)(param_1 + 0x85) != '\0') {
    return;
  }
  cVar2 = FUN_004673b4(param_1);
  if (cVar2 == '\0') {
    return;
  }
  if ((*(byte *)(param_1 + 0x1c) & 1) != 0) {
    return;
  }
  if (*(char *)(param_1 + 0x84) == '\0') {
    return;
  }
  cVar2 = FUN_004d4304(param_1);
  if (cVar2 != '\0') {
    iVar3 = FUN_00467978(param_1);
    iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80));
    if ((iVar3 <= iVar4) && ((*(byte *)(param_1 + 0x1c) & 0x10) == 0)) goto LAB_004d4470;
  }
  FUN_004682d8(param_1);
LAB_004d4470:
  if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
    cVar2 = FUN_004d4304(param_1);
    if (cVar2 != '\0') {
      iVar3 = FUN_00467978(param_1);
      iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80));
      if (iVar3 <= iVar4) {
        iVar3 = FUN_00467978(param_1);
        iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80));
        if (iVar3 < iVar4) {
          *(undefined1 *)(param_1 + 0x85) = 1;
          FUN_004d3358(param_1);
          *(undefined1 *)(param_1 + 0x85) = 0;
        }
        FUN_004682d8(param_1);
        return;
      }
    }
    p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
    iVar3 = ImageList_GetImageCount(p_Var5);
    if (-1 < iVar3 + -1) {
      local_4c = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
      if (-1 < iVar3 + -1) {
        local_38 = 0;
        local_28 = iVar3;
        do {
          flags = 0;
          iVar3 = local_38;
          p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
          pHVar6 = ImageList_GetIcon(p_Var5,iVar3,flags);
          GetIconInfo(pHVar6,&local_24);
          DestroyIcon(pHVar6);
          FUN_0043c548(local_4c,local_24.hbmColor);
          (**(code **)(*local_4c + 0x6c))(local_4c,0);
          cStack_2c = '\0';
          iStack_34 = (**(code **)(*local_4c + 0x20))();
          iStack_34 = iStack_34 + -1;
          iStack_30 = (**(code **)(*local_4c + 0x2c))();
          iStack_30 = iStack_30 + -1;
          FUN_0043c8ec(local_4c,7);
          cVar2 = FUN_0050b4d0(local_4c,&iStack_44,&iStack_3c);
          if (cVar2 != '\0') {
            if (-1 < iStack_34) {
              iVar3 = iStack_34 + 1;
              iStack_48 = 0;
              do {
                iStack_40 = iStack_3c * iStack_48 + iStack_44;
                if (-1 < iStack_30) {
                  iVar4 = iStack_30 + 1;
                  iVar7 = 0;
                  do {
                    if (*(char *)(iStack_40 + 3 + iVar7 * 4) != '\0') {
                      cStack_2c = '\x01';
                      break;
                    }
                    iVar7 = iVar7 + 1;
                    iVar4 = iVar4 + -1;
                  } while (iVar4 != 0);
                }
                if (cStack_2c != '\0') break;
                iStack_48 = iStack_48 + 1;
                iVar3 = iVar3 + -1;
              } while (iVar3 != 0);
            }
            if (cStack_2c == '\0') {
              if (-1 < iStack_34) {
                iVar3 = iStack_34 + 1;
                iStack_48 = 0;
                do {
                  iStack_40 = iStack_3c * iStack_48 + iStack_44;
                  if (-1 < iStack_30) {
                    iVar4 = iStack_30 + 1;
                    iVar7 = 0;
                    do {
                      piVar1 = (int *)(iStack_40 + iVar7 * 4);
                      if (*piVar1 != *(int *)PTR_DAT_00787244) {
                        *(undefined1 *)((int)piVar1 + 3) = 0xff;
                      }
                      iVar7 = iVar7 + 1;
                      iVar4 = iVar4 + -1;
                    } while (iVar4 != 0);
                  }
                  iStack_48 = iStack_48 + 1;
                  iVar3 = iVar3 + -1;
                } while (iVar3 != 0);
              }
              local_24.hbmColor = (HBITMAP)(**(code **)(*local_4c + 100))();
              hIcon = CreateIconIndirect(&local_24);
              iVar3 = local_38;
              pHVar6 = hIcon;
              p_Var5 = (HIMAGELIST)FUN_00467588(param_1);
              ImageList_ReplaceIcon(p_Var5,iVar3,pHVar6);
              DestroyIcon(hIcon);
            }
          }
          DeleteObject(local_24.hbmColor);
          DeleteObject(local_24.hbmMask);
          local_38 = local_38 + 1;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
      FUN_00414340(&local_4c);
    }
  }
  return;
}

