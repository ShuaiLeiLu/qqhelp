// rea decompile_all
// name: FUN_004d3d40
// address: 0x4d3d40
// body: available
// range: 0x4d3d40-0x4d4300 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_004d3d40(int param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  HIMAGELIST p_Var4;
  HICON pHVar5;
  BOOL BVar6;
  int extraout_EDX;
  UINT UVar7;
  ICONINFO local_28;
  int *local_14;
  int *local_10;
  int *local_c;
  int local_8;
  
  local_c = (int *)0x0;
  local_8 = param_3;
  cVar1 = FUN_004673b4(param_1);
  if (cVar1 == '\0') {
    return local_c;
  }
  if (param_2 < 0) {
    return local_c;
  }
  iVar2 = FUN_00467978(param_1);
  if (iVar2 <= param_2) {
    return local_c;
  }
  cVar1 = FUN_004d4304(param_1);
  if ((cVar1 != '\0') && (iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80)), param_2 < iVar2)) {
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    iVar2 = (**(code **)**(undefined4 **)(iVar2 + 0x1c))();
    if (extraout_EDX == 0) {
      if (iVar2 != 0) {
LAB_004d3dc7:
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        if (*(char *)(iVar2 + 0xc) != '\0') {
          if (*(char *)(iVar2 + 0xc) != '\x02') {
            UVar7 = 0;
            p_Var4 = (HIMAGELIST)FUN_00467588(param_1);
            pHVar5 = ImageList_GetIcon(p_Var4,param_2,UVar7);
            if (pHVar5 == (HICON)0x0) {
              return local_c;
            }
            local_c = (int *)FUN_00515d88(local_8,param_4);
            BVar6 = GetIconInfo(pHVar5,&local_28);
            if (BVar6 != 0) {
              FUN_0043c548(local_c,local_28.hbmColor);
              (**(code **)(*local_c + 0x6c))(local_c,0);
              FUN_0043c8ec(local_c,7);
              if ((*(int *)PTR_DAT_00786a64 < 6) &&
                 (((iVar2 = FUN_004d28d4(), iVar2 < 0x20 || (*(int *)PTR_DAT_00786e3c == 0)) ||
                  (cVar1 = FUN_00569920(*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0xc4),0),
                  cVar1 != '\0')))) {
                FUN_004d3640(local_c);
              }
              DeleteObject(local_28.hbmMask);
            }
            DestroyIcon(pHVar5);
            return local_c;
          }
          if ((*(char *)(param_1 + 0x8c) != '\0') &&
             (iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2),
             *(int *)(iVar2 + 0x20) != 0)) {
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x2c))();
            if (iVar2 == local_8) {
              iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
              iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x20))();
              if (iVar2 == param_4) {
                local_c = (int *)FUN_00515d88(local_8,param_4);
                iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
                (**(code **)(*local_c + 8))(local_c,*(undefined4 *)(iVar2 + 0x20));
                return local_c;
              }
            }
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            FUN_00414340(iVar2 + 0x20);
          }
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          if ((*(int *)(iVar2 + 0x14) == local_8) &&
             (iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2),
             *(int *)(iVar2 + 0x18) == param_4)) {
            local_c = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            (**(code **)(**(int **)(iVar2 + 0x1c) + 0x14))(*(int **)(iVar2 + 0x1c),0,0);
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            (**(code **)(*local_c + 0x54))(local_c,*(undefined4 *)(iVar2 + 0x1c));
            cVar1 = FUN_0043b9c8(local_c);
            if (cVar1 != '\a') {
              FUN_0043c8ec(local_c,7);
              FUN_004d3640(local_c);
            }
          }
          else {
            local_c = (int *)FUN_00515d88(local_8,param_4);
            local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            (**(code **)(**(int **)(iVar2 + 0x1c) + 0x14))(*(int **)(iVar2 + 0x1c),0,0);
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            (**(code **)(*local_14 + 0x54))(local_14,*(undefined4 *)(iVar2 + 0x1c));
            cVar1 = FUN_0043b9c8(local_c);
            if (cVar1 != '\a') {
              FUN_0043c8ec(local_c,7);
              FUN_004d3640(local_c);
            }
            FUN_00517834(local_14,local_c,local_8,0,6,param_4);
            FUN_00414340(&local_14);
          }
          if (*(char *)(param_1 + 0x8c) == '\0') {
            return local_c;
          }
          uVar3 = FUN_00515d88(local_8,param_4);
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          *(undefined4 *)(iVar2 + 0x20) = uVar3;
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(**(int **)(iVar2 + 0x20) + 8))(*(int **)(iVar2 + 0x20),local_c);
          return local_c;
        }
        if ((*(char *)(param_1 + 0x8c) != '\0') &&
           (iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2),
           *(int *)(iVar2 + 0x20) != 0)) {
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x2c))();
          if (iVar2 == local_8) {
            iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
            iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x20))();
            if (iVar2 == param_4) {
              local_c = (int *)FUN_00515d88(local_8,param_4);
              iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
              (**(code **)(*local_c + 8))(local_c,*(undefined4 *)(iVar2 + 0x20));
              return local_c;
            }
          }
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          FUN_00414340(iVar2 + 0x20);
        }
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        if ((*(int *)(iVar2 + 0x14) == local_8) &&
           (iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2),
           *(int *)(iVar2 + 0x18) == param_4)) {
          local_c = (int *)FUN_004ba078(PTR_PTR_004b84d4,1);
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(**(int **)(iVar2 + 0x1c) + 0x14))(*(int **)(iVar2 + 0x1c),0,0);
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(*local_c + 0x54))(local_c,*(undefined4 *)(iVar2 + 0x1c));
          cVar1 = FUN_0043b9c8(local_c);
          if (cVar1 != '\a') {
            FUN_0043c8ec(local_c,7);
            FUN_004d3640(local_c);
          }
        }
        else {
          local_c = (int *)FUN_00515d88(local_8,param_4);
          local_10 = (int *)FUN_004ba078(PTR_PTR_004b84d4,1);
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(**(int **)(iVar2 + 0x1c) + 0x14))(*(int **)(iVar2 + 0x1c),0,0);
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(*local_10 + 0x54))(local_10,*(undefined4 *)(iVar2 + 0x1c));
          FUN_00517834(local_10,local_c,local_8,0,6,param_4);
          FUN_00414340(&local_10);
        }
        if (*(char *)(param_1 + 0x8c) == '\0') {
          return local_c;
        }
        uVar3 = FUN_00515d88(local_8,param_4);
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        *(undefined4 *)(iVar2 + 0x20) = uVar3;
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        (**(code **)(**(int **)(iVar2 + 0x20) + 8))(*(int **)(iVar2 + 0x20),local_c);
        return local_c;
      }
    }
    else if (0 < extraout_EDX) goto LAB_004d3dc7;
  }
  UVar7 = 0;
  p_Var4 = (HIMAGELIST)FUN_00467588(param_1);
  pHVar5 = ImageList_GetIcon(p_Var4,param_2,UVar7);
  if (pHVar5 != (HICON)0x0) {
    local_c = (int *)FUN_00515d88(local_8,param_4);
    BVar6 = GetIconInfo(pHVar5,&local_28);
    if (BVar6 != 0) {
      FUN_0043c548(local_c,local_28.hbmColor);
      (**(code **)(*local_c + 0x6c))(local_c,0);
      FUN_0043c8ec(local_c,7);
      if ((*(int *)PTR_DAT_00786a64 < 6) &&
         (((iVar2 = FUN_004d28d4(), iVar2 < 0x20 || (*(int *)PTR_DAT_00786e3c == 0)) ||
          (cVar1 = FUN_00569920(*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0xc4),0), cVar1 != '\0'))
         )) {
        FUN_004d3640(local_c);
      }
      DeleteObject(local_28.hbmMask);
    }
    DestroyIcon(pHVar5);
  }
  return local_c;
}

