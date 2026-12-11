// rea decompile_all
// name: FUN_006b0df4
// address: 0x6b0df4
// body: available
// range: 0x6b0df4-0x6b0f46 inclusive
// range: 0x6b0f51-0x6b0f96 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b0e30 (push 0x6b0f97 followed by fs-segment stack chaining); handler 0x6b0f97 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b0e42 (push 0x6b0f47 followed by fs-segment stack chaining); handler 0x6b0f47 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b0df4(int param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 *puVar3;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined1 local_68;
  undefined4 local_64;
  undefined1 local_60;
  undefined4 local_5c;
  undefined1 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_70 = 0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_80 = (undefined1 *)0x6b0e25;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_84 = &LAB_006b0f97;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  local_5 = 0;
  uVar2 = 1;
  puStack_90 = &LAB_006b0f47;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  puStack_8c = local_4c + 0x48;
  puStack_80 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BirdLevelUp_006b0ff0,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b0fb0);
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  puVar3 = &local_c;
  local_30 = param_2;
  FUN_0069a0c4(param_1,0x24,local_4c,puVar3,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_006b1000,&local_54);
  FUN_00405cb0(local_54,&DAT_006b1010);
  if ((bool)uVar2) {
    local_5 = 1;
    local_6c = *(undefined4 *)(*(int *)(param_1 + 300) + 0x10 + param_3 * 0x28);
    local_68 = 0xb;
    local_64 = *(undefined4 *)(*(int *)(param_1 + 300) + 8 + param_3 * 0x28);
    local_60 = 0xb;
    local_5c = *(undefined4 *)(*(int *)(param_1 + 300) + 4 + param_3 * 0x28);
    local_58 = 0;
    FUN_0040e878(&DAT_006b101c,&local_6c,2,&local_10);
    FUN_0040565c(&local_70,3);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_70,0xff);
  }
  puVar1 = puStack_88;
  *in_FS_OFFSET = (int)puVar3;
  *in_FS_OFFSET = (int)puStack_90;
  puStack_88 = &LAB_006b0f9e;
  puStack_8c = (undefined1 *)0x6b0f66;
  FUN_004052dc(&local_70,puStack_90,puVar1);
  puStack_8c = (undefined1 *)0x6b0f73;
  FUN_00405a00(&local_54,2);
  puStack_8c = (undefined1 *)0x6b0f81;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_8c = (undefined1 *)0x6b0f89;
  FUN_00407300(&local_14);
  puStack_8c = (undefined1 *)0x6b0f96;
  FUN_00405300(&local_10,2);
  return;
}

