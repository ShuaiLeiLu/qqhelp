// rea decompile_all
// name: FUN_00744430
// address: 0x744430
// body: available
// range: 0x744430-0x7445fb inclusive
// range: 0x744606-0x74467b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74446e (push 0x74467c followed by fs-segment stack chaining); handler 0x74467c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74447c (push 0x7445fc followed by fs-segment stack chaining); handler 0x7445fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00744430(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 unaff_EBX;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined *local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined1 *puStack_60;
  undefined4 local_5c;
  undefined *local_58;
  undefined4 local_54;
  undefined *local_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  undefined4 local_44;
  undefined *local_40;
  int *piStack_3c;
  undefined4 uStack_38;
  int local_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  iVar3 = 0x11;
  do {
    local_c = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  iStack_20 = 0x744455;
  FUN_0040578c(0);
  iStack_20 = 0x744463;
  FUN_00405e38(&local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0074467c;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar4 = 1;
  puStack_30 = &LAB_007445fc;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  uStack_38 = 0x744495;
  iStack_2c = (int)register0x00000010 + -4;
  iStack_20 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBShopBuy_007446d0,
               s_http___nc__s_qq_com_cgi_bin_cgi__00744694);
  local_5c = 0;
  local_58 = (undefined *)0x0;
  local_54 = 0;
  local_50 = (undefined *)0x0;
  local_34 = 2;
  uStack_38 = 1;
  piStack_3c = &local_c;
  local_40 = (undefined *)0x7444d5;
  local_44 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_2 >> 0x1f),0x93),&local_64);
  local_40 = (undefined *)0x7444e0;
  FUN_00405b74(&local_68,local_c);
  local_40 = (undefined *)0x7444eb;
  FUN_005e5b04(local_68,&local_10);
  local_40 = (undefined *)0x7444fb;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007446e0,&local_6c);
  local_40 = (undefined *)0x744508;
  FUN_00405cb0(local_6c,&DAT_007446f0);
  if ((bool)uVar4) {
    local_40 = (undefined *)0x74451b;
    uVar2 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_007446f8);
    *(undefined4 *)(param_1 + 0x23c) = uVar2;
    local_40 = &DAT_00744708;
    local_44 = local_8;
    puStack_48 = &DAT_00744724;
    uStack_4c = 0x744539;
    FUN_0040d0a8(param_6,&local_7c);
    uStack_4c = local_7c;
    local_50 = &DAT_00744730;
    local_54 = 0x74454c;
    FUN_0040d0a8(param_5,&local_80);
    local_54 = local_80;
    local_58 = &DAT_00744740;
    local_5c = 0x744562;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x23c),&local_84);
    local_5c = local_84;
    puStack_60 = &LAB_00744754;
    local_64 = 0x744577;
    FUN_0040565c(&local_78,9);
    local_64 = 0x744582;
    FUN_00405b74(&local_74,local_78);
    local_64 = local_74;
    local_68 = 0x744598;
    (**(code **)(*local_10 + 0x4c))(local_10,u_buyTimes_00744764,&local_88);
    local_68 = local_88;
    local_6c = &DAT_0074477c;
    local_70 = 0x7445b1;
    FUN_0040d0a8(param_4,&local_90);
    local_70 = 0x7445c2;
    FUN_00405b74(&local_8c,local_90);
    local_70 = local_8c;
    local_74 = 0x7445d5;
    FUN_00405c68(&local_70,4);
    local_40 = (undefined *)0x7445e0;
    FUN_00405564((int)register0x00000010 + -0x14,local_70);
    local_40 = (undefined *)0x7445f2;
    FUN_006d28f8(PTR_DAT_006cc754,unaff_EBX,0xff);
  }
  iVar3 = local_34;
  *in_FS_OFFSET = (int)piStack_3c;
  local_34 = 0x74460e;
  FUN_00407300(&local_10,piStack_3c,iVar3);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00744683;
  iStack_2c = 0x744626;
  FUN_004052dc(&local_90,puStack_30,puVar1);
  iStack_2c = 0x744636;
  FUN_00405a00(&local_8c,2);
  iStack_2c = 0x744643;
  FUN_00405300(&local_84,4);
  iStack_2c = 0x744650;
  FUN_00405a00(&local_74,4);
  iStack_2c = 0x74465e;
  FUN_00405f08(&local_64,PTR_DAT_006cc4e0);
  iStack_2c = 0x744666;
  FUN_004052dc((int)register0x00000010 + -0x14);
  iStack_2c = 0x74466e;
  FUN_00407300(&local_10);
  iStack_2c = 0x74467b;
  FUN_00405300(&local_c,2);
  return;
}

