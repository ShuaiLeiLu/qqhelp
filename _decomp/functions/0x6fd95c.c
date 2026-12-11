// rea decompile_all
// name: FUN_006fd95c
// address: 0x6fd95c
// body: available
// range: 0x6fd95c-0x6fdb17 inclusive
// range: 0x6fdb22-0x6fdb37 inclusive
// range: 0x6fdb42-0x6fdc15 inclusive
// range: 0x6fdc20-0x6fdc7e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fd9a4 (push 0x6fdc7f followed by fs-segment stack chaining); handler 0x6fdc7f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fd9b2 (push 0x6fdc16 followed by fs-segment stack chaining); handler 0x6fdc16 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fd9d6 (push 0x6fdb38 followed by fs-segment stack chaining); handler 0x6fdb38 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fda42 (push 0x6fdb18 followed by fs-segment stack chaining); handler 0x6fdb18 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fd95c(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  HWND hWnd;
  int extraout_EDX;
  int *in_FS_OFFSET;
  bool bVar7;
  undefined1 auStackY_150 [128];
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined *puStack_b8;
  undefined1 *puStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  int *local_78;
  int *local_74;
  undefined4 local_70;
  undefined1 local_6c [80];
  int local_1c;
  int local_18;
  int *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_88 = 0;
  local_80 = 0;
  local_84 = 0;
  local_7c = 0;
  local_78 = (int *)0x0;
  local_74 = (int *)0x0;
  local_70 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_98 = (undefined1 *)0x6fd999;
  local_c = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_9c = &LAB_006fdc7f;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  puStack_a8 = &LAB_006fdc16;
  puStack_ac = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_ac;
  puStack_b0 = (undefined1 *)0x6fd9cb;
  puStack_a4 = local_6c + 0x68;
  puStack_98 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetFriend_006fdce0,
               s_http___nc__s_qq_com_cgi_bin_cgi__006fdc98);
  puStack_b4 = &LAB_006fdb38;
  puStack_b8 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_b8;
  puStack_b0 = local_6c + 0x68;
  FUN_006ebda4(local_c,5,local_6c);
  FUN_00405b74(&local_70,local_10);
  FUN_005e5b04(local_70,&local_14);
  local_8 = FUN_00406858(*(undefined4 *)(local_c + 0x134));
  iVar4 = (**(code **)(*local_14 + 0x90))();
  if (-1 < *(int *)(iVar4 + 8) + -1) {
    local_18 = 0;
    local_1c = *(int *)(iVar4 + 8);
    do {
      iVar4 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)(auStackY_150 + 0x84);
      uVar5 = (**(code **)(*local_14 + 0x90))();
      FUN_005ecadc(uVar5,local_18,&local_74);
      iVar6 = (**(code **)(*local_74 + 0x34))(local_74,&DAT_006fdcf0);
      bVar7 = false;
      if (extraout_EDX == *(int *)(DAT_0078dc08 + 0x24)) {
        bVar7 = iVar6 == *(int *)(DAT_0078dc08 + 0x20);
      }
      if (bVar7) {
LAB_006fdb0e:
        *in_FS_OFFSET = iVar4;
      }
      else {
        uVar5 = (**(code **)(*local_14 + 0x90))();
        FUN_005ecadc(uVar5,local_18,&local_78);
        (**(code **)(*local_78 + 0x34))(local_78,&DAT_006fdcf0);
        iVar6 = FUN_006fdd18(local_c);
        if (iVar6 == 0) {
          FUN_00406a34(local_c + 0x134,PTR_DAT_006eb8e8,1,local_8 + 1);
          uVar5 = (**(code **)(*local_14 + 0x90))();
          FUN_005ecadc(uVar5,local_18,&local_7c);
          uVar5 = FUN_006ed958(PTR_PTR_006eb820,1,local_7c);
          *(undefined4 *)(*(int *)(local_c + 0x134) + local_8 * 4) = uVar5;
          local_8 = local_8 + 1;
          goto LAB_006fdb0e;
        }
        *in_FS_OFFSET = iVar4;
      }
      local_18 = local_18 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  puVar1 = puStack_b8;
  *in_FS_OFFSET = (int)&local_10;
  puStack_b8 = &DAT_006fdd00;
  FUN_0040d0a8(local_8,&local_84,puVar1);
  FUN_0040565c(&local_80,3);
  FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
  FUN_006fd898();
  iVar4 = FUN_00406858(*(undefined4 *)(local_c + 0x134));
  if (-1 < iVar4 + -1) {
    local_18 = 0;
    local_1c = iVar4;
    do {
      FUN_0040d194(&local_88);
      uVar3 = FUN_007014d8(local_c,local_88);
      *(undefined1 *)(*(int *)(*(int *)(local_c + 0x134) + local_18 * 4) + 0x11e) = uVar3;
      local_18 = local_18 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  lParam = 1;
  wParam = *(WPARAM *)(local_c + 0x134);
  Msg = 0x7e9;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,Msg,wParam,lParam);
  puVar1 = puStack_b8;
  *in_FS_OFFSET = (int)&DAT_006fdd14;
  puStack_b8 = (undefined *)0x6fdc28;
  FUN_00407300(&local_14,&DAT_006fdd14,puVar1);
  puVar2 = puStack_ac;
  *in_FS_OFFSET = (int)puStack_b4;
  puStack_ac = &LAB_006fdc86;
  puStack_b0 = (undefined1 *)0x6fdc45;
  FUN_00405300(&local_88,3,puVar2);
  puStack_b0 = (undefined1 *)0x6fdc58;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,3);
  puStack_b0 = (undefined1 *)0x6fdc60;
  FUN_004059e8(&local_70);
  puStack_b0 = (undefined1 *)0x6fdc6e;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_b0 = (undefined1 *)0x6fdc76;
  FUN_00407300(&local_14);
  puStack_b0 = (undefined1 *)0x6fdc7e;
  FUN_004052dc(&local_10);
  return;
}

