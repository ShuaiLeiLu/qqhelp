// rea decompile_all
// name: FUN_00743484
// address: 0x743484
// body: available
// range: 0x743484-0x74366d inclusive
// range: 0x743678-0x74371e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7434b4 (push 0x74371f followed by fs-segment stack chaining); handler 0x74371f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7434c2 (push 0x74366e followed by fs-segment stack chaining); handler 0x74366e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00743484(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 *local_70;
  undefined4 local_6c;
  undefined *local_68;
  undefined4 local_64;
  undefined *local_60;
  undefined4 local_5c;
  undefined *puStack_58;
  undefined4 local_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined *local_48;
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined4 *local_3c;
  undefined4 local_38;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  int *local_c;
  undefined4 local_8;
  
  iVar2 = 0x12;
  do {
    local_8 = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  iStack_20 = 0x7434a9;
  FUN_00405e38(&local_5c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0074371f;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar3 = 1;
  puStack_30 = &LAB_0074366e;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_38 = 0x7434db;
  iStack_2c = (int)register0x00000010 + -4;
  iStack_20 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBOrderRefresh_00743774,
               s_http___nc__s_qq_com_cgi_bin_cgi__00743738);
  local_54 = 0;
  local_50 = (undefined1 *)0x0;
  local_4c = (undefined1 *)0x0;
  local_48 = (undefined *)0x0;
  local_38 = 1;
  local_3c = &local_8;
  puStack_40 = (undefined *)0x743514;
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_2 >> 0x1f),0x91),&local_5c);
  puStack_40 = (undefined *)0x74351f;
  FUN_00405b74(&local_60,local_8);
  puStack_40 = (undefined *)0x74352a;
  FUN_005e5b04(local_60,&local_c);
  puStack_40 = (undefined *)0x74353a;
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0074378c,&local_64);
  puStack_40 = (undefined *)0x743547;
  FUN_00405cb0(local_64,&DAT_0074379c);
  if ((bool)uVar3) {
    puStack_40 = &DAT_007437a8;
    uStack_44 = 0x74355c;
    FUN_0040d0a8(param_2,&local_78);
    uStack_44 = local_78;
    local_48 = &DAT_007437bc;
    local_4c = &LAB_007437d0;
    local_50 = (undefined1 *)0x743576;
    FUN_0040565c(&local_74,4);
    local_50 = (undefined1 *)0x743581;
    FUN_00405b74(&local_70,local_74);
    local_50 = local_70;
    local_54 = 0x743594;
    (**(code **)(*local_c + 0x4c))(local_c,u_finishcount_007437ec,&local_7c);
    local_54 = local_7c;
    puStack_58 = &DAT_00743808;
    local_5c = 0x7435ac;
    (**(code **)(*local_c + 0x4c))(local_c,u_specialcount_0074381c,&local_80);
    local_5c = local_80;
    local_60 = &DAT_0074383c;
    local_64 = 0x7435c5;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x234),&local_88);
    local_64 = 0x7435d3;
    FUN_00405b74(&local_84,local_88);
    local_64 = local_84;
    local_68 = &DAT_00743844;
    local_6c = 0x7435ec;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x244),&local_90);
    local_6c = 0x7435fd;
    FUN_00405b74(&local_8c,local_90);
    local_6c = local_8c;
    local_70 = &LAB_00743854;
    local_74 = 0x743619;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x23c),&local_98);
    local_74 = 0x74362a;
    FUN_00405b74(&local_94,local_98);
    local_74 = local_94;
    local_78 = 0x74363d;
    FUN_00405c68(&local_6c,10);
    puStack_40 = (undefined *)0x743648;
    FUN_00405564(&local_68,local_6c);
    puStack_40 = (undefined *)0x74365a;
    FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
    puStack_40 = (undefined *)0x743664;
    FUN_00741d8c(param_1,local_c);
  }
  iVar2 = iStack_34;
  *in_FS_OFFSET = (int)local_3c;
  iStack_34 = 0x743680;
  FUN_00407300(&local_c,local_3c,iVar2);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00743729;
  iStack_2c = 0x743698;
  FUN_004052dc(&local_98,puStack_30,puVar1);
  iStack_2c = 0x7436a3;
  FUN_004059e8(&local_94);
  iStack_2c = 0x7436ae;
  FUN_004052dc(&local_90);
  iStack_2c = 0x7436b9;
  FUN_004059e8(&local_8c);
  iStack_2c = 0x7436c4;
  FUN_004052dc(&local_88);
  iStack_2c = 0x7436d1;
  FUN_00405a00(&local_84,3);
  iStack_2c = 0x7436de;
  FUN_00405300(&local_78,2);
  iStack_2c = 0x7436eb;
  FUN_00405a00(&local_70,2);
  iStack_2c = 0x7436f3;
  FUN_004052dc(&local_68);
  iStack_2c = 0x743700;
  FUN_00405a00(&local_64,2);
  iStack_2c = 0x74370e;
  FUN_00405f08(&local_5c,PTR_DAT_006cc4e0);
  iStack_2c = 0x743716;
  FUN_00407300(&local_c);
  iStack_2c = 0x74371e;
  FUN_004052dc(&local_8);
  return;
}

