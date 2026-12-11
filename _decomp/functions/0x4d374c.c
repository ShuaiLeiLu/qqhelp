// rea decompile_all
// name: FUN_004d374c
// address: 0x4d374c
// body: available
// range: 0x4d374c-0x4d3d27 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004d374c(int param_1,int param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  HIMAGELIST p_Var4;
  HICON pHVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  BOOL BVar8;
  int extraout_EDX;
  undefined4 uVar9;
  undefined1 auStackY_bc [128];
  UINT UVar10;
  undefined4 uStack_30;
  int *piStack_2c;
  int *piStack_28;
  ICONINFO IStack_24;
  
  uVar9 = 0;
  cVar1 = FUN_004673b4(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  if (param_3 == (int *)0x0) {
    return 0;
  }
  if (param_2 < 0) {
    return 0;
  }
  iVar2 = FUN_00467978(param_1);
  if (iVar2 <= param_2) {
    return 0;
  }
  cVar1 = FUN_004d4304(param_1);
  if ((cVar1 == '\0') || (iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x80)), iVar2 <= param_2))
  {
LAB_004d3c7e:
    UVar10 = 0;
    p_Var4 = (HIMAGELIST)FUN_00467588(param_1);
    pHVar5 = ImageList_GetIcon(p_Var4,param_2,UVar10);
    if (pHVar5 != (HICON)0x0) {
      uVar6 = (**(code **)(*param_3 + 0x20))();
      uVar7 = (**(code **)(*param_3 + 0x2c))();
      uStack_30 = (int *)FUN_00515d88(uVar7,uVar6);
      BVar8 = GetIconInfo(pHVar5,&IStack_24);
      if (BVar8 != 0) {
        FUN_0043c548(uStack_30,IStack_24.hbmColor);
        (**(code **)(*uStack_30 + 0x6c))(uStack_30,0);
        FUN_0043c8ec(uStack_30,7);
        if ((*(int *)PTR_DAT_00786a64 < 6) && (iVar2 = FUN_004d28d4(), iVar2 < 0x20)) {
          FUN_004d3640(uStack_30);
        }
        (**(code **)(*param_3 + 8))(param_3,uStack_30);
        DeleteObject(IStack_24.hbmMask);
        uVar9 = 1;
      }
      FUN_00414340(&uStack_30);
      DestroyIcon(pHVar5);
    }
    return uVar9;
  }
  iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
  iVar2 = (**(code **)**(undefined4 **)(iVar2 + 0x1c))();
  if (extraout_EDX == 0) {
    if (iVar2 == 0) goto LAB_004d3c7e;
  }
  else if (extraout_EDX < 1) goto LAB_004d3c7e;
  iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
  if (*(char *)(iVar2 + 0xc) != '\0') {
    if (*(char *)(iVar2 + 0xc) != '\x02') {
      UVar10 = 0;
      p_Var4 = (HIMAGELIST)FUN_00467588(param_1);
      pHVar5 = ImageList_GetIcon(p_Var4,param_2,UVar10);
      if (pHVar5 == (HICON)0x0) {
        return 0;
      }
      uVar6 = (**(code **)(*param_3 + 0x20))();
      uVar7 = (**(code **)(*param_3 + 0x2c))();
      uStack_30 = (int *)FUN_00515d88(uVar7,uVar6);
      BVar8 = GetIconInfo(pHVar5,&IStack_24);
      if (BVar8 != 0) {
        FUN_0043c548(uStack_30,IStack_24.hbmColor);
        (**(code **)(*uStack_30 + 0x6c))(uStack_30,0);
        FUN_0043c8ec(uStack_30,7);
        if ((*(int *)PTR_DAT_00786a64 < 6) && (iVar2 = FUN_004d28d4(), iVar2 < 0x20)) {
          FUN_004d3640(uStack_30);
        }
        (**(code **)(*param_3 + 8))(param_3,uStack_30);
        DeleteObject(IStack_24.hbmMask);
        uVar9 = 1;
      }
      FUN_00414340(&uStack_30);
      DestroyIcon(pHVar5);
      return uVar9;
    }
    if ((*(char *)(param_1 + 0x8c) != '\0') &&
       (iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2), *(int *)(iVar2 + 0x20) != 0))
    {
      iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
      iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x2c))();
      iVar3 = (**(code **)(*param_3 + 0x2c))();
      if (iVar2 == iVar3) {
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x20))();
        iVar3 = (**(code **)(*param_3 + 0x20))();
        if (iVar2 == iVar3) {
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(*param_3 + 8))(param_3,*(undefined4 *)(iVar2 + 0x20));
          return 1;
        }
      }
      iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
      FUN_00414340(iVar2 + 0x20);
    }
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    (**(code **)(**(int **)(iVar2 + 0x1c) + 0x14))(*(int **)(iVar2 + 0x1c),0,0);
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    iVar2 = *(int *)(iVar2 + 0x14);
    iVar3 = (**(code **)(*param_3 + 0x2c))();
    if (iVar2 == iVar3) {
      iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
      iVar2 = *(int *)(iVar2 + 0x18);
      iVar3 = (**(code **)(*param_3 + 0x20))();
      if (iVar2 == iVar3) {
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        (**(code **)(*param_3 + 0x54))(param_3,*(undefined4 *)(iVar2 + 0x1c));
        goto LAB_004d3b48;
      }
    }
    piStack_28 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    (**(code **)(*piStack_28 + 0x54))(piStack_28,*(undefined4 *)(iVar2 + 0x1c));
    FUN_0043c8ec(param_3,7);
    (**(code **)(*param_3 + 0x20))();
    uVar6 = 0;
    uVar9 = (**(code **)(*param_3 + 0x2c))();
    FUN_00517834(piStack_28,param_3,uVar9,uVar6);
    FUN_00414340(auStackY_bc + 0x88);
LAB_004d3b48:
    cVar1 = FUN_0043b9c8(param_3);
    if (cVar1 != '\a') {
      FUN_0043c8ec(param_3,7);
      FUN_004d3640(param_3);
    }
    if (*(char *)(param_1 + 0x8c) != '\0') {
      iVar2 = (**(code **)(*param_3 + 0x2c))();
      iVar3 = FUN_004d473c(param_1);
      if (iVar2 == iVar3) {
        iVar2 = (**(code **)(*param_3 + 0x20))();
        iVar3 = FUN_004d4710(param_1);
        if (iVar2 == iVar3) {
          uVar9 = (**(code **)(*param_3 + 0x20))();
          uVar6 = (**(code **)(*param_3 + 0x2c))();
          uVar9 = FUN_00515d88(uVar6,uVar9);
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          *(undefined4 *)(iVar2 + 0x20) = uVar9;
          iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
          (**(code **)(**(int **)(iVar2 + 0x20) + 8))(*(int **)(iVar2 + 0x20),param_3);
        }
      }
    }
    return 1;
  }
  if ((*(char *)(param_1 + 0x8c) != '\0') &&
     (iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2), *(int *)(iVar2 + 0x20) != 0)) {
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x2c))();
    iVar3 = (**(code **)(*param_3 + 0x2c))();
    if (iVar2 == iVar3) {
      iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
      iVar2 = (**(code **)(**(int **)(iVar2 + 0x20) + 0x20))();
      iVar3 = (**(code **)(*param_3 + 0x20))();
      if (iVar2 == iVar3) {
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        (**(code **)(*param_3 + 8))(param_3,*(undefined4 *)(iVar2 + 0x20));
        return 1;
      }
    }
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    FUN_00414340(iVar2 + 0x20);
  }
  piStack_2c = (int *)FUN_004ba078(PTR_PTR_004b84d4,1);
  iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
  (**(code **)(**(int **)(iVar2 + 0x1c) + 0x14))(*(int **)(iVar2 + 0x1c),0,0);
  iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
  iVar2 = *(int *)(iVar2 + 0x14);
  iVar3 = (**(code **)(*param_3 + 0x2c))();
  if (iVar2 == iVar3) {
    iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
    iVar2 = *(int *)(iVar2 + 0x18);
    iVar3 = (**(code **)(*param_3 + 0x20))();
    if (iVar2 == iVar3) {
      iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
      (**(code **)(*piStack_2c + 0x54))(piStack_2c,*(undefined4 *)(iVar2 + 0x1c));
      (**(code **)(*param_3 + 8))(param_3,piStack_2c);
      goto LAB_004d3954;
    }
  }
  iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
  (**(code **)(*piStack_2c + 0x54))(piStack_2c,*(undefined4 *)(iVar2 + 0x1c));
  FUN_0043c8ec(param_3,7);
  (**(code **)(*param_3 + 0x20))();
  uVar6 = 0;
  uVar9 = (**(code **)(*param_3 + 0x2c))();
  FUN_00517834(piStack_2c,param_3,uVar9,uVar6);
LAB_004d3954:
  FUN_00414340(auStackY_bc + 0x84);
  cVar1 = FUN_0043b9c8(param_3);
  if (cVar1 != '\a') {
    FUN_0043c8ec(param_3,7);
    FUN_004d3640(param_3);
  }
  if (*(char *)(param_1 + 0x8c) != '\0') {
    iVar2 = (**(code **)(*param_3 + 0x2c))();
    iVar3 = FUN_004d473c(param_1);
    if (iVar2 == iVar3) {
      iVar2 = (**(code **)(*param_3 + 0x20))();
      iVar3 = FUN_004d4710(param_1);
      if (iVar2 == iVar3) {
        uVar9 = (**(code **)(*param_3 + 0x20))();
        uVar6 = (**(code **)(*param_3 + 0x2c))();
        uVar9 = FUN_00515d88(uVar6,uVar9);
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        *(undefined4 *)(iVar2 + 0x20) = uVar9;
        iVar2 = FUN_004d47d8(*(undefined4 *)(param_1 + 0x80),param_2);
        (**(code **)(**(int **)(iVar2 + 0x20) + 8))(*(int **)(iVar2 + 0x20),param_3);
      }
    }
  }
  return 1;
}

