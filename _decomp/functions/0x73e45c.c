// rea decompile_all
// name: FUN_0073e45c
// address: 0x73e45c
// body: available
// range: 0x73e45c-0x73e5d8 inclusive
// range: 0x73e5e3-0x73e62b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73e491 (push 0x73e62c followed by fs-segment stack chaining); handler 0x73e62c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73e4a3 (push 0x73e5d9 followed by fs-segment stack chaining); handler 0x73e5d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073e45c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int local_80;
  undefined1 local_7c;
  int local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_90 = (undefined1 *)0x73e486;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_0073e62c;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  local_9 = 0;
  puStack_a0 = &LAB_0073e5d9;
  uStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a4;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTAutoUnlockQT_0073e644);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_a4;
  }
  else {
    local_8 = FUN_00406858(*(undefined4 *)(param_1 + 0x2ac));
    if (*(int *)(param_1 + 0x2a4) < local_8 * 5) {
      *in_FS_OFFSET = uStack_a4;
    }
    else {
      iVar3 = FUN_0073e398();
      uVar4 = iVar3 == *(int *)(param_1 + 700);
      if (*(int *)(param_1 + 700) < iVar3) {
        *in_FS_OFFSET = uStack_a4;
      }
      else {
        local_5c = 0;
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCQTUnlockQT_0073e6a8,
                     s_http___nc_qzone_qq_com_cgi_bin_e_0073e66c);
        FUN_006ebda4(param_1,CONCAT22(extraout_var,0x6a),local_64,&local_10,1);
        FUN_00405b74(&local_68,local_10);
        FUN_005e5b04(local_68,&local_14);
        (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_0073e6bc,&local_6c);
        FUN_00405cb0(local_6c,&DAT_0073e6cc);
        if ((bool)uVar4) {
          local_9 = 1;
          local_80 = local_8 + 1;
          local_7c = 0;
          local_74 = 0;
          local_78 = iVar3;
          local_8 = local_80;
          FUN_0040e878(&DAT_0073e6d8,&local_80,1,&local_70);
          FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff0000);
        }
        puVar1 = puStack_9c;
        *in_FS_OFFSET = uStack_a4;
        puStack_9c = (undefined1 *)0x73e5eb;
        FUN_00407300(&local_14,uStack_a4,puVar1);
      }
    }
  }
  puVar1 = puStack_90;
  *in_FS_OFFSET = uStack_98;
  puStack_90 = &LAB_0073e633;
  puStack_94 = (undefined1 *)0x73e600;
  FUN_004052dc(&local_70,uStack_98,puVar1);
  puStack_94 = (undefined1 *)0x73e60d;
  FUN_00405a00(&local_6c,2);
  puStack_94 = (undefined1 *)0x73e61b;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x73e623;
  FUN_00407300(&local_14);
  puStack_94 = (undefined1 *)0x73e62b;
  FUN_004052dc(&local_10);
  return;
}

