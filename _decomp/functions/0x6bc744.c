// rea decompile_all
// name: FUN_006bc744
// address: 0x6bc744
// body: available
// range: 0x6bc744-0x6bc8f4 inclusive
// range: 0x6bc907-0x6bc932 inclusive
// range: 0x6bc93d-0x6bc9a2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc772 (push 0x6bc9a3 followed by fs-segment stack chaining); handler 0x6bc9a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc780 (push 0x6bc933 followed by fs-segment stack chaining); handler 0x6bc933 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc833 (push 0x6bc8f5 followed by fs-segment stack chaining); handler 0x6bc8f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bc744(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_70;
  int *local_6c;
  undefined4 local_68;
  int *local_64;
  undefined4 local_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined *local_54;
  int local_50;
  undefined1 *local_4c;
  int iStack_48;
  undefined4 *local_44;
  undefined4 local_40;
  undefined4 *local_3c;
  int local_38;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  int iStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0xd;
  do {
    local_8 = 0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  iStack_20 = 0x6bc767;
  FUN_00405e38(&local_4c,PTR_DAT_006cc510);
  puStack_24 = &LAB_006bc9a3;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  uVar6 = 1;
  puStack_30 = &LAB_006bc933;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_44 = (undefined4 *)0x0;
  local_40 = 0;
  local_3c = (undefined4 *)0x0;
  local_38 = 0x6bc7b5;
  iStack_2c = (int)register0x00000010 + -4;
  iStack_20 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHitCanHome_006bc9f8,
               s_https___nc_qzone_qq_com_cgi_bin__006bc9bc);
  local_38 = 1;
  local_3c = &local_8;
  local_40 = 0x6bc7c7;
  FUN_0069a0c4(param_1,0x11,&local_4c);
  local_40 = 0x6bc7dd;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHitCan_006bca50,
               s_https___nc_qzone_qq_com_cgi_bin__006bca10);
  local_40 = 1;
  local_44 = &local_8;
  iStack_48 = 0x6bc7ef;
  FUN_0069a0c4(param_1,0x10,&local_4c);
  iStack_48 = 0x6bc7fa;
  FUN_00405b74(&local_50,local_8);
  iStack_48 = 0x6bc805;
  FUN_005e5b04(local_50,&local_10);
  iStack_48 = 0x6bc815;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006bca60,&local_54);
  iStack_48 = 0x6bc822;
  FUN_00405cb0(local_54,&DAT_006bca70);
  if ((bool)uVar6) {
    local_4c = &LAB_006bc8f5;
    local_50 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_50;
    local_54 = (undefined *)0x6bc843;
    iStack_48 = (int)register0x00000010 + -4;
    FUN_00405374(&local_c,&DAT_006bca7c);
    local_54 = (undefined *)0x6bc850;
    iVar3 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006bca84);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      do {
        local_54 = (undefined *)0x6bc86a;
        FUN_00405b74(&local_5c,local_c);
        local_54 = local_5c;
        local_58 = 0x6bc87a;
        uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006bca84);
        local_58 = 0x6bc884;
        FUN_005ecadc(uVar4,iVar5,&local_64);
        local_58 = 0x6bc894;
        (**(code **)(*local_64 + 0x4c))(local_64,u_name_006bca90,&local_60);
        local_58 = local_60;
        local_5c = &DAT_006bcaa0;
        local_60 = 0x6bc8a9;
        uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006bca84);
        local_60 = 0x6bc8b3;
        FUN_005ecadc(uVar4,iVar5,&local_6c);
        local_60 = 0x6bc8c3;
        (**(code **)(*local_6c + 0x4c))(local_6c,&DAT_006bcaa8,&local_68);
        local_60 = local_68;
        local_64 = (int *)&DAT_006bcab4;
        local_68 = 0x6bc8d8;
        FUN_00405c68(&local_58,5);
        local_54 = (undefined *)0x6bc8e3;
        FUN_00405564(&local_c,local_58);
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    *in_FS_OFFSET = local_50;
    iStack_48 = 0x6bc917;
    FUN_004055e8(&local_70,&DAT_006bcac0,local_c);
    iStack_48 = 0x6bc929;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_70,0xff);
  }
  puVar1 = local_3c;
  *in_FS_OFFSET = (int)local_44;
  local_3c = (undefined4 *)0x6bc945;
  FUN_00407300(&local_10,local_44,puVar1);
  puVar2 = puStack_30;
  *in_FS_OFFSET = local_38;
  puStack_30 = &LAB_006bc9aa;
  iStack_34 = 0x6bc95a;
  FUN_004052dc(&local_70,local_38,puVar2);
  iStack_34 = 0x6bc962;
  FUN_00407300(&local_6c);
  iStack_34 = 0x6bc96a;
  FUN_004059e8(&local_68);
  iStack_34 = 0x6bc972;
  FUN_00407300(&local_64);
  iStack_34 = 0x6bc97f;
  FUN_00405a00(&local_60,5);
  iStack_34 = 0x6bc98d;
  FUN_00405f08(&local_4c,PTR_DAT_006cc510);
  iStack_34 = 0x6bc995;
  FUN_00407300(&local_10);
  iStack_34 = 0x6bc9a2;
  FUN_00405300(&local_c,2);
  return;
}

