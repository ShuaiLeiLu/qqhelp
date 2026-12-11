// rea decompile_all
// name: FUN_006a08dc
// address: 0x6a08dc
// body: available
// range: 0x6a08dc-0x6a0a48 inclusive
// range: 0x6a0a53-0x6a0a96 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a0912 (push 0x6a0a97 followed by fs-segment stack chaining); handler 0x6a0a97 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a0936 (push 0x6a0a49 followed by fs-segment stack chaining); handler 0x6a0a49 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a08dc(int param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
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
  int local_28;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_74 = (undefined1 *)0x6a0907;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_78 = &LAB_006a0a97;
  local_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_7c;
  local_5 = 0;
  puStack_74 = local_4c + 0x48;
  if (*(char *)(DAT_0078d9f8 + 0x1bc) == '\0') {
    puStack_84 = &LAB_006a0a49;
    uStack_88 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_88;
    puStack_80 = local_4c + 0x48;
    puStack_74 = local_4c + 0x48;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_HelpHigh_006a0af4,
                 s_http___mc__s_qq_com_cgi_bin_cgi__006a0ab0);
    local_44 = *(undefined4 *)(param_1 + 0x20);
    local_40 = *(undefined4 *)(param_1 + 0x24);
    local_3c = *(undefined4 *)(param_1 + 0x28);
    local_38 = *(undefined4 *)(param_1 + 0x2c);
    local_28 = param_3 + 1;
    local_30 = param_2;
    iVar2 = FUN_00699a88(*(undefined4 *)PTR_DAT_007872fc,param_2);
    if (iVar2 == 0) {
      *in_FS_OFFSET = uStack_88;
    }
    else {
      FUN_0069a0c4(param_1,0x1a,local_4c,&local_c,1);
      *(int *)(DAT_0078d9f8 + 0x10c) = *(int *)(DAT_0078d9f8 + 0x10c) + -1;
      FUN_00405b74(&local_50,local_c);
      FUN_005e5b04(local_50,&local_10);
      iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_code_006a0b04);
      if ((extraout_EDX == 0) && (iVar3 == 1)) {
        local_5 = 1;
        local_64 = *(undefined4 *)(param_1 + 0x18);
        local_60 = 0xb;
        local_5c = *(undefined4 *)(iVar2 + 0x20);
        local_58 = 0xb;
        FUN_0040e878(&DAT_006a0b18,&local_64,1,&local_54);
        FUN_006e23a0(PTR_DAT_006cc7a8,local_54,0xff);
      }
      else {
        iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_006a0b4c);
        if ((extraout_EDX_00 == -1) && (iVar2 == -0x65)) {
          *(undefined4 *)(DAT_0078d9f8 + 0x10c) = 0;
        }
      }
      puVar1 = puStack_80;
      *in_FS_OFFSET = uStack_88;
      puStack_80 = (undefined1 *)0x6a0a5b;
      FUN_00407300(&local_10,uStack_88,puVar1);
    }
  }
  puVar1 = puStack_74;
  *in_FS_OFFSET = local_7c;
  puStack_74 = &LAB_006a0a9e;
  puStack_78 = (undefined1 *)0x6a0a70;
  FUN_004052dc(&local_54,local_7c,puVar1);
  puStack_78 = (undefined1 *)0x6a0a78;
  FUN_004059e8(&local_50);
  puStack_78 = (undefined1 *)0x6a0a86;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_78 = (undefined1 *)0x6a0a8e;
  FUN_00407300(&local_10);
  puStack_78 = (undefined1 *)0x6a0a96;
  FUN_004052dc(&local_c);
  return;
}

