// rea decompile_all
// name: FUN_006a3d2c
// address: 0x6a3d2c
// body: available
// range: 0x6a3d2c-0x6a3f0e inclusive
// range: 0x6a3f19-0x6a3fd6 inclusive
// range: 0x6a3fe1-0x6a403c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a3d71 (push 0x6a403d followed by fs-segment stack chaining); handler 0x6a403d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a3da2 (push 0x6a3fd7 followed by fs-segment stack chaining); handler 0x6a3fd7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a3dea (push 0x6a3f0f followed by fs-segment stack chaining); handler 0x6a3f0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a3d2c(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  HWND hWnd;
  int extraout_EDX;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined1 *puStack_a4;
  undefined1 *puVar8;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  undefined4 local_50;
  undefined1 local_4c [56];
  int *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puVar8 = local_4c + 0x48;
  local_6c = 0;
  local_64 = 0;
  local_68 = 0;
  local_60 = 0;
  local_5c = (int *)0x0;
  local_58 = (int *)0x0;
  local_54 = (int *)0x0;
  local_50 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_7c = (undefined1 *)0x6a3d66;
  local_c = param_1;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_80 = &LAB_006a403d;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_7c = local_4c + 0x48;
  if (DAT_0078d9f8 != 0) {
    puStack_88 = (undefined1 *)0x6a3d97;
    puStack_7c = local_4c + 0x48;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetMCFriend_006a409c,
                 s_http___mc__s_qq_com_cgi_bin_cgi__006a4054);
    puStack_8c = &LAB_006a3fd7;
    uStack_90 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_90;
    puStack_88 = local_4c + 0x48;
    FUN_0069a0c4(local_c,0x14,local_4c);
    FUN_00405b74(&local_50,local_10);
    FUN_005e5b04(local_50,&local_14);
    local_8 = FUN_00406858(*(undefined4 *)(local_c + 0xf4));
    puStack_a4 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = &puStack_a4;
    iVar3 = (**(code **)(*local_14 + 0x90))();
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*local_14 + 0x90))();
      iVar3 = *(int *)(iVar3 + 8);
      if (-1 < iVar3 + -1) {
        iVar6 = 0;
        do {
          uVar4 = (**(code **)(*local_14 + 0x90))();
          FUN_005ecadc(uVar4,iVar6,&local_54);
          cVar1 = (**(code **)(*local_54 + 0x2c))(local_54,&DAT_006a40ac);
          if (cVar1 != '\0') {
            uVar4 = (**(code **)(*local_14 + 0x90))();
            FUN_005ecadc(uVar4,iVar6,&local_58);
            iVar5 = (**(code **)(*local_58 + 0x34))(local_58,&DAT_006a40b8);
            bVar7 = false;
            if (extraout_EDX == *(int *)(local_c + 0x24)) {
              bVar7 = iVar5 == *(int *)(local_c + 0x20);
            }
            if (!bVar7) {
              uVar4 = (**(code **)(*local_14 + 0x90))();
              FUN_005ecadc(uVar4,iVar6,&local_5c);
              (**(code **)(*local_5c + 0x34))(local_5c,&DAT_006a40b8);
              iVar5 = FUN_006a5a8c(local_c);
              if (iVar5 == 0) {
                FUN_00406a34(local_c + 0xf4,PTR_DAT_00699fc8,1,local_8 + 1);
                uVar4 = (**(code **)(*local_14 + 0x90))();
                FUN_005ecadc(uVar4,iVar6,&local_60);
                uVar4 = FUN_0069b1e4(PTR_PTR_00699f08,1,local_60);
                *(undefined4 *)(*(int *)(local_c + 0xf4) + local_8 * 4) = uVar4;
                local_8 = local_8 + 1;
              }
            }
          }
          iVar6 = iVar6 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    *in_FS_OFFSET = puStack_a4;
    FUN_0040d0a8(local_8,&local_68,puVar8);
    puStack_a4 = &LAB_006a40dc;
    FUN_0040565c(&local_64,3);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_64,0xff);
    FUN_006a3c54();
    lParam = 2;
    wParam = *(WPARAM *)(local_c + 0xf4);
    Msg = 0x7e9;
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
    puStack_a4 = (undefined1 *)0x6a3f7a;
    PostMessageA(hWnd,Msg,wParam,lParam);
    iVar3 = FUN_00406858(*(undefined4 *)(local_c + 0xf4));
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        FUN_0040d194(&local_6c);
        uVar2 = FUN_006a73b8(local_c,local_6c);
        *(undefined1 *)(*(int *)(*(int *)(local_c + 0xf4) + iVar6 * 4) + 0xad) = uVar2;
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    puVar8 = puStack_88;
    *in_FS_OFFSET = uStack_90;
    puStack_88 = (undefined1 *)0x6a3fe9;
    FUN_00407300(&local_14,uStack_90,puVar8);
  }
  puVar8 = puStack_7c;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_006a4044;
  puStack_80 = (undefined1 *)0x6a4003;
  FUN_00405300(&local_6c,3,puVar8);
  puStack_80 = (undefined1 *)0x6a4016;
  FUN_00405f54(&local_60,PTR_DAT_005e53f8,4);
  puStack_80 = (undefined1 *)0x6a401e;
  FUN_004059e8(&local_50);
  puStack_80 = (undefined1 *)0x6a402c;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_80 = (undefined1 *)0x6a4034;
  FUN_00407300(&local_14);
  puStack_80 = (undefined1 *)0x6a403c;
  FUN_004052dc(&local_10);
  return;
}

