// rea decompile_all
// name: FUN_006a06a8
// address: 0x6a06a8
// body: available
// range: 0x6a06a8-0x6a07ef inclusive
// range: 0x6a07fa-0x6a083d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a06de (push 0x6a083e followed by fs-segment stack chaining); handler 0x6a083e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a0702 (push 0x6a07f0 followed by fs-segment stack chaining); handler 0x6a07f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a06a8(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined1 local_68;
  int local_64;
  undefined1 local_60;
  int local_5c;
  undefined1 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  int local_1c;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x6a06d3;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_80 = &LAB_006a083e;
  local_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_84;
  local_5 = 0;
  puStack_7c = local_4c + 0x48;
  if (*(char *)(DAT_0078d9f8 + 0x1bc) == '\0') {
    puStack_8c = &LAB_006a07f0;
    uStack_90 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_90;
    puStack_88 = local_4c + 0x48;
    puStack_7c = local_4c + 0x48;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SaleHigh_006a089c,
                 s_http___mc__s_qq_com_cgi_bin_cgi__006a0858);
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_30 = param_2;
    local_1c = param_3;
    iVar2 = FUN_00699a88(*(undefined4 *)PTR_DAT_007872fc,param_2);
    if (iVar2 == 0) {
      *in_FS_OFFSET = uStack_90;
    }
    else {
      FUN_0069a0c4(param_1,0x19,local_4c,&local_c,1);
      FUN_00405b74(&local_50,local_c);
      FUN_005e5b04(local_50,&local_10);
      iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_code_006a08ac);
      if ((extraout_EDX == 0) && (iVar3 == 1)) {
        local_5 = 1;
        local_6c = *(undefined4 *)(iVar2 + 4);
        local_68 = 0xb;
        local_60 = 0;
        local_5c = *(int *)(iVar2 + 0x24) * param_3;
        local_58 = 0;
        local_64 = param_3;
        FUN_0040e878(&DAT_006a08c0,&local_6c,2,&local_54);
        FUN_006e23a0(PTR_DAT_006cc7a8,local_54,0xff);
      }
      puVar1 = puStack_88;
      *in_FS_OFFSET = uStack_90;
      puStack_88 = (undefined1 *)0x6a0802;
      FUN_00407300(&local_10,uStack_90,puVar1);
    }
  }
  puVar1 = puStack_7c;
  *in_FS_OFFSET = local_84;
  puStack_7c = &LAB_006a0845;
  puStack_80 = (undefined1 *)0x6a0817;
  FUN_004052dc(&local_54,local_84,puVar1);
  puStack_80 = (undefined1 *)0x6a081f;
  FUN_004059e8(&local_50);
  puStack_80 = (undefined1 *)0x6a082d;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_80 = (undefined1 *)0x6a0835;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x6a083d;
  FUN_004052dc(&local_c);
  return;
}

