// rea decompile_all
// name: FUN_006bad6c
// address: 0x6bad6c
// body: available
// range: 0x6bad6c-0x6baeff inclusive
// range: 0x6baf0a-0x6baf67 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6badba (push 0x6baf68 followed by fs-segment stack chaining); handler 0x6baf68 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6badcc (push 0x6baf00 followed by fs-segment stack chaining); handler 0x6baf00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bad6c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,int param_6,undefined4 param_7,undefined4 param_8)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined1 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_24;
  int *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = (int *)0x0;
  puStack_80 = (undefined1 *)0x6bad99;
  local_c = param_3;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_80 = (undefined1 *)0x6bada1;
  FUN_0040578c(local_c);
  puStack_80 = (undefined1 *)0x6badaf;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  puStack_84 = &LAB_006baf68;
  local_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_88;
  local_d = 0;
  puStack_90 = &LAB_006baf00;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  puStack_8c = local_54 + 0x50;
  puStack_80 = local_54 + 0x50;
  cVar2 = FUN_006baba4();
  uVar3 = cVar2 == '\0';
  if ((bool)uVar3) {
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHBookOpenBox_006bafbc,
                 s_http___mc_qzone_qq_com_cgi_bin_c_006baf84);
    local_4c = 0;
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    local_38 = param_4;
    local_34 = param_6;
    local_30 = param_8;
    local_2c = param_7;
    local_24 = param_5;
    FUN_0069a0c4(param_1,0x55,local_54,&local_14,1);
    FUN_00405b74(&local_58,local_14);
    FUN_005e5b04(local_58,&local_1c);
    (**(code **)(*local_1c + 0x4c))(local_1c,u_ecode_006bafd0,&local_5c);
    FUN_00405cb0(local_5c,&DAT_006bafe0);
    if ((bool)uVar3) {
      local_d = 1;
      if (param_6 == 1) {
        FUN_00405374(&local_18,&DAT_006bafec);
      }
      else if (param_6 == 2) {
        FUN_00405374(&local_18,&DAT_006baffc);
      }
      local_70 = local_18;
      local_6c = 0xb;
      local_68 = local_c;
      local_64 = 0xb;
      FUN_0040e878(&DAT_006bb00c,&local_70,1,&local_60);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_60,0xff);
    }
    else {
      FUN_006e23a0(PTR_DAT_006cc7a8,local_14,0);
    }
    puVar1 = puStack_8c;
    *in_FS_OFFSET = uStack_94;
    puStack_8c = (undefined1 *)0x6baf12;
    FUN_00407300(&local_1c,uStack_94,puVar1);
  }
  else {
    *in_FS_OFFSET = uStack_94;
  }
  puVar1 = puStack_80;
  *in_FS_OFFSET = local_88;
  puStack_80 = &LAB_006baf6f;
  puStack_84 = (undefined1 *)0x6baf27;
  FUN_004052dc(&local_60,local_88,puVar1);
  puStack_84 = (undefined1 *)0x6baf34;
  FUN_00405a00(&local_5c,2);
  puStack_84 = (undefined1 *)0x6baf42;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  puStack_84 = (undefined1 *)0x6baf4a;
  FUN_00407300(&local_1c);
  puStack_84 = (undefined1 *)0x6baf57;
  FUN_00405300(&local_18,2);
  puStack_84 = (undefined1 *)0x6baf5f;
  FUN_004052dc(&local_c);
  puStack_84 = (undefined1 *)0x6baf67;
  FUN_00407300(&local_8);
  return;
}

