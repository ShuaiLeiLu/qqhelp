// rea decompile_all
// name: FUN_006a6d04
// address: 0x6a6d04
// body: available
// range: 0x6a6d04-0x6a6e8c inclusive
// range: 0x6a6e97-0x6a6efa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a6d46 (push 0x6a6efb followed by fs-segment stack chaining); handler 0x6a6efb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a6d64 (push 0x6a6e8d followed by fs-segment stack chaining); handler 0x6a6e8d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a6d04(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int extraout_EDX;
  int *in_FS_OFFSET;
  bool bVar3;
  undefined4 *puVar4;
  int iStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  int *local_64;
  int *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [28];
  undefined4 local_30;
  undefined4 local_1c;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_64 = (int *)0x0;
  local_5c = 0;
  local_60 = (int *)0x0;
  local_54 = 0;
  local_58 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_74 = (undefined1 *)0x6a6d3b;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_78 = &LAB_006a6efb;
  puStack_7c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_7c;
  local_8 = *(undefined4 *)(*(int *)PTR_DAT_00786710 + 0x830);
  puStack_84 = &LAB_006a6e8d;
  iStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_88;
  puStack_80 = local_4c + 0x48;
  puStack_74 = local_4c + 0x48;
  local_30 = param_2;
  local_1c = param_3;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_RaiseCub_006a6f48,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a6f14);
  puVar4 = &local_c;
  FUN_0069a0c4(param_1,0x45,local_4c,puVar4,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  iVar1 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_006a6f58);
  if ((extraout_EDX == -1) && (iVar1 == -0x2b07)) {
    (**(code **)(*local_10 + 0x4c))(local_10,u_direction_006a6f68,&local_58);
    FUN_00405564(&local_54,local_58);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_54,0xff);
    FUN_006a5c54(param_1);
    *in_FS_OFFSET = (int)puVar4;
  }
  else {
    FUN_006e2554(PTR_DAT_006cc7a8,0x45,local_4c,local_10);
    iVar1 = (**(code **)(*local_10 + 0x5c))(local_10,u_animal_006a6f80);
    if (iVar1 != 0) {
      uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_animal_006a6f80);
      FUN_005ecadc(uVar2,0,&local_60);
      (**(code **)(*local_60 + 0x4c))(local_60,u_serial_006a6f94,&local_5c);
      bVar3 = true;
      FUN_00405cb0(local_5c);
      if (!bVar3) {
        uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_animal_006a6f80);
        FUN_005ecadc(uVar2,0,&local_64);
        local_8 = (**(code **)(*local_64 + 0x34))(local_64,u_serial_006a6f94);
      }
    }
    iVar1 = iStack_88;
    *in_FS_OFFSET = (int)puVar4;
    iStack_88 = 0x6a6e9f;
    FUN_00407300(&local_10,puVar4,iVar1);
  }
  *in_FS_OFFSET = (int)puStack_84;
  puStack_7c = &LAB_006a6f02;
  puStack_80 = (undefined1 *)0x6a6ebf;
  FUN_00405f54(&local_64,PTR_DAT_005e53f8,2);
  puStack_80 = (undefined1 *)0x6a6ecc;
  FUN_00405a00(&local_5c,2);
  puStack_80 = (undefined1 *)0x6a6ed4;
  FUN_004052dc(&local_54);
  puStack_80 = (undefined1 *)0x6a6edc;
  FUN_004059e8(&local_50);
  puStack_80 = (undefined1 *)0x6a6eea;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_80 = (undefined1 *)0x6a6ef2;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x6a6efa;
  FUN_004052dc(&local_c);
  return;
}

