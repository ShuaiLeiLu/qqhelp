// rea decompile_all
// name: FUN_00507c68
// address: 0x507c68
// body: available
// range: 0x507c68-0x507ec2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00507c68(int param_1,HDC param_2,int *param_3,undefined4 param_4)

{
  HDC hdc;
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  HPEN h;
  HDC pHVar5;
  int x;
  int y;
  undefined4 uVar6;
  int *piVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  int y1;
  DWORD DVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  LPPOINT ptVar13;
  undefined1 local_54 [16];
  undefined1 local_44 [8];
  undefined1 local_3c [36];
  int local_18;
  int local_14;
  int iStack_10;
  int iStack_c;
  int *local_8;
  
  local_18 = *param_3;
  local_14 = param_3[1];
  iStack_10 = param_3[2];
  iStack_c = param_3[3];
  if (-1 < *(int *)(param_1 + 0x2ec)) {
    local_8 = (int *)FUN_00515d88(*(undefined4 *)(param_1 + 0x2f0),*(undefined4 *)(param_1 + 0x2f4))
    ;
    DVar10 = 0xcc0020;
    iVar1 = *(int *)(param_1 + 0x2f4);
    iVar3 = *(int *)(param_1 + 0x2f0);
    y = 0;
    x = 0;
    pHVar5 = param_2;
    iVar2 = local_18;
    y1 = local_14;
    FUN_0043b8dc(local_8);
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,x,y,iVar3,iVar1,pHVar5,iVar2,y1,DVar10);
    if (*(int *)(param_1 + 0x298) == 0) {
      uVar11 = 1;
      iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      iVar1 = *(int *)(iVar1 + 0x788c) + *(int *)(param_1 + 0x2ec) * 0x38;
      FUN_0055af0c(local_8,0,0,local_3c);
      puVar8 = local_3c;
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      iVar3 = *(int *)(param_1 + 0x2ec);
      iVar3 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + iVar3 * 0x38,iVar3 * 7,iVar3,puVar8,iVar1,
                           uVar11);
      FUN_00407b80(*(int *)(param_1 + 0x2f0) - iVar3,0,local_44);
      FUN_00525ecc(local_8,local_44,param_4,puVar8,iVar1,uVar11);
    }
    else {
      uVar12 = 1;
      uVar11 = (**(code **)(*local_8 + 0x20))();
      puVar8 = local_54;
      uVar4 = (**(code **)(*local_8 + 0x2c))();
      FUN_00407b64(0,0,uVar4,puVar8,uVar11);
      puVar8 = local_54;
      FUN_00407b80(0,0,local_44,puVar8,param_4,uVar12);
      puVar9 = local_44;
      piVar7 = local_8;
      uVar11 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      uVar6 = 0xffffffff;
      uVar4 = 0xffffffff;
      FUN_0055af0c(local_8,0,0,local_3c);
      FUN_0050e9fc(*(undefined4 *)(param_1 + 0x2ec),*(undefined4 *)(param_1 + 0x298),local_3c,uVar4,
                   uVar6,uVar11,piVar7,puVar9,puVar8,param_4,uVar12);
      h = CreatePen(0,2,0xff);
      FUN_0043b8dc(local_8);
      pHVar5 = (HDC)FUN_00436ed0();
      SelectObject(pHVar5,h);
      ptVar13 = (LPPOINT)0x0;
      iVar3 = 4;
      iVar1 = 4;
      FUN_0043b8dc(local_8);
      pHVar5 = (HDC)FUN_00436ed0();
      MoveToEx(pHVar5,iVar1,iVar3,ptVar13);
      iVar1 = (**(code **)(*local_8 + 0x20))();
      iVar1 = iVar1 + -5;
      iVar3 = (**(code **)(*local_8 + 0x2c))();
      iVar3 = iVar3 + -5;
      FUN_0043b8dc(local_8);
      pHVar5 = (HDC)FUN_00436ed0();
      LineTo(pHVar5,iVar3,iVar1);
      ptVar13 = (LPPOINT)0x0;
      iVar1 = (**(code **)(*local_8 + 0x20))();
      iVar1 = iVar1 + -5;
      iVar3 = 4;
      FUN_0043b8dc(local_8);
      pHVar5 = (HDC)FUN_00436ed0();
      MoveToEx(pHVar5,iVar3,iVar1,ptVar13);
      iVar3 = 4;
      iVar1 = (**(code **)(*local_8 + 0x2c))();
      iVar1 = iVar1 + -5;
      FUN_0043b8dc(local_8);
      pHVar5 = (HDC)FUN_00436ed0();
      LineTo(pHVar5,iVar1,iVar3);
    }
    DVar10 = 0xcc0020;
    iVar3 = 0;
    iVar1 = 0;
    FUN_0043b8dc(local_8);
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(param_2,local_18,local_14,*(int *)(param_1 + 0x2f0),*(int *)(param_1 + 0x2f4),pHVar5,
           iVar1,iVar3,DVar10);
    FUN_00414340(&local_8);
  }
  return;
}

