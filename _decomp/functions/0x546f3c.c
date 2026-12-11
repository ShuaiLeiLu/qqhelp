// rea decompile_all
// name: FUN_00546f3c
// address: 0x546f3c
// body: available
// range: 0x546f3c-0x547335 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x546f5b (push 0x547336 followed by fs-segment stack chaining); handler 0x547336 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00546f3c(int param_1)

{
  char cVar1;
  HWND hWnd;
  int iVar2;
  UINT UVar3;
  undefined4 uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  int nPos;
  undefined4 *in_FS_OFFSET;
  undefined1 *in_stack_ffffffb4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined1 *in_stack_ffffffbc;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined1 *puVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  undefined4 uVar13;
  undefined4 *puVar14;
  BOOL bRevert;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_1c;
  int local_18;
  undefined4 local_14 [2];
  HMENU local_c;
  int local_8;
  
  puStack_2c = (undefined1 *)(local_14 + 4);
  puVar14 = local_14 + 4;
  puVar11 = local_14 + 4;
  puVar12 = local_14 + 4;
  puVar8 = local_14 + 4;
  puVar9 = local_14 + 4;
  puVar7 = local_14 + 4;
  puVar5 = local_14 + 4;
  puVar6 = local_14 + 4;
  local_14[0] = 0;
  local_18 = 0;
  puStack_30 = &LAB_00547336;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_1;
  FUN_0046cfb4(*(undefined4 *)(param_1 + 0x34));
  *(undefined4 *)(local_8 + 0x78) = 0;
  bRevert = 0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x80));
  puVar10 = (undefined1 *)0x546f87;
  local_c = GetSystemMenu(hWnd,bRevert);
  if (local_c != (HMENU)0x0) {
    FUN_00546db0(0);
    uVar13 = 0;
    cVar1 = FUN_00546c90(0xf120,local_14,&local_18,0,local_14 + 4);
    if (cVar1 == '\0') {
      FUN_00405374(local_14,*(undefined4 *)PTR_DAT_007866fc,uVar13);
      uVar13 = extraout_ECX;
    }
    iVar2 = FUN_00546c44(local_14[0],&DAT_0054734c,uVar13,&LAB_0054762c,local_8);
    *(int *)(local_8 + 0x84) = iVar2;
    *(undefined4 *)(iVar2 + 0xc) = 0xf120;
    FUN_0046c984(*(undefined4 *)(local_8 + 0x34),iVar2,puVar14);
    uVar13 = 0;
    cVar1 = FUN_00546c90(0xf010,local_14,&local_18,0,local_14 + 4);
    if (cVar1 == '\0') {
      FUN_00405374(local_14,*(undefined4 *)PTR_DAT_007864dc,uVar13);
      uVar13 = extraout_ECX_00;
    }
    uVar13 = FUN_00546c44(local_14[0],&DAT_0054735c,uVar13,&LAB_00547608,local_8);
    *(undefined4 *)(local_8 + 0x88) = uVar13;
    FUN_0046c984(*(undefined4 *)(local_8 + 0x34),uVar13,puVar11);
    *(undefined4 *)(*(int *)(local_8 + 0x88) + 0xc) = 0xf010;
    uVar13 = 0;
    cVar1 = FUN_00546c90(0xf000,local_14,&local_18,0,local_14 + 4);
    puVar10 = (undefined1 *)puVar12;
    if (cVar1 == '\0') {
      FUN_00405374(local_14,*(undefined4 *)PTR_DAT_00787094,uVar13);
      uVar13 = extraout_ECX_01;
      puVar10 = (undefined1 *)puVar12;
    }
    uVar13 = FUN_00546c44(local_14[0],&DAT_0054736c,uVar13,FUN_00547658,local_8);
    *(undefined4 *)(local_8 + 0x8c) = uVar13;
    FUN_0046c984(*(undefined4 *)(local_8 + 0x34),uVar13,puVar8);
    *(undefined4 *)(*(int *)(local_8 + 0x8c) + 0xc) = 0xf000;
    uVar13 = 0;
    cVar1 = FUN_00546c90(0xf020,local_14,&local_18);
    in_stack_ffffffbc = (undefined1 *)puVar9;
    if (cVar1 == '\0') {
      FUN_00405374(local_14,*(undefined4 *)PTR_DAT_00786c50,uVar13);
      uVar13 = extraout_ECX_02;
      in_stack_ffffffbc = (undefined1 *)puVar9;
    }
    uVar13 = FUN_00546c44(local_14[0],&DAT_0054737c,uVar13,FUN_005475c0,local_8);
    *(undefined4 *)(local_8 + 0x90) = uVar13;
    FUN_0046c984(*(undefined4 *)(local_8 + 0x34),uVar13,puVar7);
    *(undefined4 *)(*(int *)(local_8 + 0x90) + 0xc) = 0xf020;
    uVar13 = 0;
    cVar1 = FUN_00546c90(0xf030,local_14,&local_18,0,local_14 + 4);
    if (cVar1 == '\0') {
      FUN_00405374(local_14,*(undefined4 *)PTR_DAT_00786b90,uVar13);
      uVar13 = extraout_ECX_03;
    }
    uVar13 = FUN_00546c44(local_14[0],&DAT_0054738c,uVar13,&LAB_00547594,local_8);
    *(undefined4 *)(local_8 + 0x94) = uVar13;
    FUN_0046c984(*(undefined4 *)(local_8 + 0x34),uVar13,puVar5);
    iVar2 = *(int *)(local_8 + 0x94);
    *(undefined4 *)(iVar2 + 0xc) = 0xf030;
    FUN_0046d7fc(*(undefined4 *)(local_8 + 0x34),iVar2);
    iVar2 = 0;
    local_1c = GetMenuItemCount(local_c);
    if (-1 < local_1c + -1) {
      nPos = 0;
      do {
        UVar3 = GetMenuItemID(local_c,nPos);
        if ((UVar3 < 0xf000) || (0xf1ff < UVar3)) {
          cVar1 = FUN_00546c90(nPos,local_14,&local_18,0x400,local_14 + 4);
          if (cVar1 != '\0') {
            iVar2 = FUN_0046a51c(PTR_PTR_00468ff0,1,local_8);
            FUN_0046c470(iVar2,local_14[0]);
            *(UINT *)(iVar2 + 0xc) = UVar3;
            if (local_18 != 0) {
              uVar13 = FUN_00469f10(local_18);
              FUN_0046c63c(iVar2,uVar13);
            }
            *(int *)(iVar2 + 0x8c) = local_8;
            *(undefined1 **)(iVar2 + 0x88) = &LAB_00546b54;
            FUN_0046c984(*(undefined4 *)(local_8 + 0x34),iVar2);
            *(int *)(local_8 + 0x78) = *(int *)(local_8 + 0x78) + 1;
          }
        }
        nPos = nPos + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
    if (0 < *(int *)(local_8 + 0x78)) {
      FUN_0046d7fc(*(undefined4 *)(local_8 + 0x34),iVar2);
    }
    FUN_00546db0(2);
    uVar13 = 0;
    cVar1 = FUN_00546c90(0xf060,local_14,&local_18);
    in_stack_ffffffb4 = (undefined1 *)puVar6;
    if (cVar1 == '\0') {
      FUN_00405374(local_14,*(undefined4 *)PTR_DAT_00786da4,uVar13);
      uVar13 = extraout_ECX_04;
      in_stack_ffffffb4 = (undefined1 *)puVar6;
    }
    uVar13 = FUN_00546c44(local_14[0],&DAT_0054739c,uVar13,FUN_00546938,local_8);
    *(undefined4 *)(local_8 + 0x98) = uVar13;
    if (local_18 != 0) {
      uVar4 = FUN_00469f10(local_18);
      FUN_0046c63c(uVar13,uVar4);
    }
    FUN_0046c984(*(undefined4 *)(local_8 + 0x34),*(undefined4 *)(local_8 + 0x98));
    iVar2 = *(int *)(local_8 + 0x98);
    *(undefined4 *)(iVar2 + 0xc) = 0xf060;
    uVar13 = FUN_00546a30(local_8);
    FUN_0046c534(iVar2,uVar13);
    FUN_00546db0(1);
  }
  *in_FS_OFFSET = in_stack_ffffffb4;
  FUN_00405300(&local_18,2,in_stack_ffffffbc,&LAB_0054733d,puVar10);
  return;
}

