// rea decompile_all
// name: FUN_00754eb0
// address: 0x754eb0
// body: available
// range: 0x754eb0-0x755050 inclusive
// range: 0x75505b-0x7550d0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x754ede (push 0x7550d1 followed by fs-segment stack chaining); handler 0x7550d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x754eec (push 0x755051 followed by fs-segment stack chaining); handler 0x755051 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00754eb0(undefined4 param_1)

{
  undefined *puVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined2 extraout_var;
  int *unaff_EBX;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 *local_50;
  undefined *local_4c;
  int iStack_48;
  undefined *puStack_44;
  undefined4 *puStack_40;
  undefined4 uStack_3c;
  int *piStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int iStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_10 = 0x10;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  puStack_20 = (undefined1 *)0x754ed3;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_007550d1;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  puStack_30 = &LAB_00755051;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  if (*PTR_DAT_0078757c == '\0') {
    piStack_38 = (int *)0x754f29;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    FUN_00433a84(*(undefined4 *)PTR_DAT_007872cc,&local_6c);
    piStack_38 = (int *)0x754f39;
    FUN_004055e8(&local_10,s_http____007550e8,local_6c);
  }
  else {
    piStack_38 = (int *)0x754f08;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    FUN_00433a84(*(undefined4 *)PTR_DAT_007870c0,&local_68);
    piStack_38 = (int *)0x754f18;
    FUN_004055e8(&local_10,s_http____007550e8,local_68);
  }
  piStack_38 = &local_c;
  uStack_3c = 0x754f4d;
  FUN_004055e8(&local_70,local_10,s__xml_weekkey_txt_007550f8);
  uVar4 = 1;
  uStack_3c = 0x754f5c;
  FUN_006cccb0(PTR_DAT_006cc700,local_70);
  uStack_3c = 0x754f72;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWeeklyGift_00755150,
               s_https___nc_qzone_qq_com_cgi_bin__00755114);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = (undefined4 *)0x0;
  uStack_3c = 0x754f99;
  FUN_00405374(&local_4c,local_c);
  uStack_3c = 1;
  puStack_40 = &local_8;
  puStack_44 = (undefined *)0x754fad;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x4b),local_64);
  puStack_44 = (undefined *)0x754fb8;
  FUN_00405b74(&local_74,local_8);
  puStack_44 = (undefined *)0x754fc3;
  FUN_005e5b04(local_74,local_64 + 0x50);
  puStack_44 = (undefined *)0x754fd3;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00755164,&local_78);
  puStack_44 = (undefined *)0x754fe0;
  FUN_00405cb0(local_78,&DAT_00755174);
  if ((bool)uVar4) {
    puStack_44 = &DAT_00755180;
    iStack_48 = local_c;
    local_4c = &DAT_00755198;
    local_50 = (undefined4 *)0x754ffc;
    FUN_0040565c(&local_84,3);
    local_50 = (undefined4 *)0x755007;
    FUN_00405b74(&local_80,local_84);
    local_50 = &local_80;
    local_54 = 0x75501e;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_itemTip_007551a8,&local_88);
    puVar1 = puStack_44;
    puStack_44 = (undefined *)0x75502a;
    FUN_00405ba0(puVar1,local_88);
    puStack_44 = (undefined *)0x755035;
    FUN_00405564(&local_7c,local_80);
    puStack_44 = (undefined *)0x755047;
    FUN_006d28f8(PTR_DAT_006cc754,local_7c,0xff);
  }
  piVar2 = piStack_38;
  *in_FS_OFFSET = (int)puStack_40;
  piStack_38 = (int *)0x755063;
  FUN_00407300(local_64 + 0x50,puStack_40,piVar2);
  puVar3 = puStack_2c;
  *in_FS_OFFSET = iStack_34;
  puStack_2c = &LAB_007550d8;
  puStack_30 = (undefined1 *)0x75507b;
  FUN_004059e8(&local_88,iStack_34,puVar3);
  puStack_30 = (undefined1 *)0x755083;
  FUN_004052dc(&local_84);
  puStack_30 = (undefined1 *)0x75508b;
  FUN_004059e8(&local_80);
  puStack_30 = (undefined1 *)0x755093;
  FUN_004052dc(&local_7c);
  puStack_30 = (undefined1 *)0x7550a0;
  FUN_00405a00(&local_78,2);
  puStack_30 = (undefined1 *)0x7550ad;
  FUN_00405300(&local_70,3);
  puStack_30 = (undefined1 *)0x7550bb;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_30 = (undefined1 *)0x7550c3;
  FUN_00407300(local_64 + 0x50);
  puStack_30 = (undefined1 *)0x7550d0;
  FUN_00405300(&local_10,3);
  return;
}

