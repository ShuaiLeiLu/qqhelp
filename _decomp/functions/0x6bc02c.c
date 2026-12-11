// rea decompile_all
// name: FUN_006bc02c
// address: 0x6bc02c
// body: available
// range: 0x6bc02c-0x6bc15e inclusive
// range: 0x6bc169-0x6bc1b1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc063 (push 0x6bc1b2 followed by fs-segment stack chaining); handler 0x6bc1b2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc07a (push 0x6bc15f followed by fs-segment stack chaining); handler 0x6bc15f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bc02c(int param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  int local_68;
  undefined1 local_64;
  int local_60;
  undefined1 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_1c;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_78 = (undefined1 *)0x6bc058;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_7c = &LAB_006bc1b2;
  puStack_80 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_80;
  local_8 = *(undefined4 *)(param_1 + 0x148);
  uVar3 = 1;
  puStack_88 = &LAB_006bc15f;
  iStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_8c;
  puStack_84 = local_4c + 0x48;
  puStack_78 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHBookBuy_006bc204,
               s_http___mc_qzone_qq_com_cgi_bin_c_006bc1cc);
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  puVar4 = &local_c;
  local_1c = param_2;
  FUN_0069a0c4(param_1,0x56,local_4c,puVar4,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006bc214,&local_54);
  FUN_00405cb0(local_54,&DAT_006bc224);
  if ((bool)uVar3) {
    *(int *)(param_1 + 0x148) = *(int *)(param_1 + 0x148) + param_2;
    local_64 = 0;
    local_60 = param_2 * 200;
    local_5c = 0;
    local_68 = param_2;
    FUN_0040e878(&LAB_006bc230,&local_68,1,&local_58);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_58,0xff);
    local_8 = *(undefined4 *)(param_1 + 0x148);
  }
  else {
    FUN_006e23a0(PTR_DAT_006cc7a8,local_c,0);
  }
  iVar1 = iStack_8c;
  *in_FS_OFFSET = (int)puVar4;
  iStack_8c = 0x6bc171;
  FUN_00407300(&local_10,puVar4,iVar1);
  puVar2 = puStack_80;
  *in_FS_OFFSET = (int)puStack_88;
  puStack_80 = &LAB_006bc1b9;
  puStack_84 = (undefined1 *)0x6bc186;
  FUN_004052dc(&local_58,puStack_88,puVar2);
  puStack_84 = (undefined1 *)0x6bc193;
  FUN_00405a00(&local_54,2);
  puStack_84 = (undefined1 *)0x6bc1a1;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_84 = (undefined1 *)0x6bc1a9;
  FUN_00407300(&local_10);
  puStack_84 = (undefined1 *)0x6bc1b1;
  FUN_004052dc(&local_c);
  return;
}

