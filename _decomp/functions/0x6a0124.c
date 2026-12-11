// rea decompile_all
// name: FUN_006a0124
// address: 0x6a0124
// body: available
// range: 0x6a0124-0x6a02e8 inclusive
// range: 0x6a02f3-0x6a0336 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a015a (push 0x6a0337 followed by fs-segment stack chaining); handler 0x6a0337 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a018f (push 0x6a02e9 followed by fs-segment stack chaining); handler 0x6a02e9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a0124(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  int *piStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_84 [2];
  undefined4 local_7c;
  undefined1 local_78;
  undefined4 local_74;
  undefined1 local_70;
  int local_6c;
  undefined1 local_68;
  int local_64;
  undefined1 local_60;
  undefined4 *local_5c;
  undefined1 local_58;
  int local_54;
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
  puStack_94 = (undefined1 *)0x6a014f;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_98 = &LAB_006a0337;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  puStack_a0 = (undefined1 *)0x6a016e;
  puStack_94 = local_4c + 0x48;
  FUN_006e23a0(PTR_DAT_006cc7a8,s_preHighHarvest_006a0350,0);
  local_5 = 0;
  if (*(char *)(DAT_0078d9f8 + 0x1bc) == '\0') {
    puStack_a4 = &LAB_006a02e9;
    piStack_a8 = (int *)*in_FS_OFFSET;
    *in_FS_OFFSET = &piStack_a8;
    puStack_a0 = local_4c + 0x48;
    FUN_006e23a0(PTR_DAT_006cc7a8,s_doHighHarvest_006a0368,0);
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_HarvestHigh_006a03c4,
                 s_http___mc__s_qq_com_cgi_bin_cgi__006a0380);
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_28 = param_3 + 1;
    local_30 = param_2;
    FUN_0069a0c4(param_1,0x17,local_4c,&local_c,1);
    FUN_00405b74(&local_50,local_c);
    FUN_005e5b04(local_50,&local_10);
    iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_code_006a03d4);
    if ((extraout_EDX == 0) && (iVar2 == 1)) {
      local_5 = 1;
      iVar2 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_006a03e4);
      piStack_a8 = (int *)0x6a0244;
      iVar3 = FUN_00699a88(*(undefined4 *)PTR_DAT_007872fc,param_2);
      if (iVar3 == 0) {
        piStack_a8 = (int *)0x6a025e;
        FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a03f4,0xff);
      }
      else {
        piStack_a8 = &local_54;
        local_7c = *(undefined4 *)(iVar3 + 0x20);
        local_78 = 0xb;
        local_74 = *(undefined4 *)(iVar3 + 4);
        local_70 = 0xb;
        local_68 = 0;
        local_64 = *(int *)(iVar3 + 0x24) * iVar2;
        local_60 = 0;
        local_6c = iVar2;
        local_84[0] = (**(code **)(*local_10 + 0x34))(local_10,&DAT_006a040c);
        local_5c = local_84;
        local_58 = 0x10;
        FUN_0040e878(&DAT_006a041c,&local_7c,4);
        piStack_a8 = (int *)0x6a02cc;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_54,0xff);
      }
      piStack_a8 = local_10;
      FUN_006e2554(PTR_DAT_006cc7a8,0x17,local_4c);
    }
    puVar1 = puStack_a0;
    *in_FS_OFFSET = piStack_a8;
    puStack_a0 = (undefined1 *)0x6a02fb;
    FUN_00407300(&local_10,piStack_a8,puVar1);
  }
  puVar1 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = &LAB_006a033e;
  puStack_98 = (undefined1 *)0x6a0310;
  FUN_004052dc(&local_54,uStack_9c,puVar1);
  puStack_98 = (undefined1 *)0x6a0318;
  FUN_004059e8(&local_50);
  puStack_98 = (undefined1 *)0x6a0326;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_98 = (undefined1 *)0x6a032e;
  FUN_00407300(&local_10);
  puStack_98 = (undefined1 *)0x6a0336;
  FUN_004052dc(&local_c);
  return;
}

