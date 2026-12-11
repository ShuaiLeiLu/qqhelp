// rea decompile_all
// name: FUN_0073f510
// address: 0x73f510
// body: available
// range: 0x73f510-0x73f6eb inclusive
// range: 0x73f6f6-0x73f73b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73f54f (push 0x73f73c followed by fs-segment stack chaining); handler 0x73f73c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73f55d (push 0x73f6ec followed by fs-segment stack chaining); handler 0x73f6ec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073f510(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 extraout_var;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int *local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_7c = 0;
  local_78 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = (int *)0x0;
  puStack_8c = (undefined1 *)0x73f544;
  local_8 = param_1;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_0073f73c;
  local_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_94;
  puStack_9c = &LAB_0073f6ec;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  if ((*(char *)(local_8 + 0x140) != '\0') ||
     (uVar5 = *(char *)(local_8 + 0x196) == '\0', (bool)uVar5)) {
    *in_FS_OFFSET = uStack_a0;
    puStack_98 = local_74 + 0x70;
    puStack_8c = local_74 + 0x70;
  }
  else {
    local_6c = 0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    puStack_98 = local_74 + 0x70;
    puStack_8c = local_74 + 0x70;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCQTShopHome_0073f790,
                 s_http___nc_qzone_qq_com_cgi_bin_q_0073f754);
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0x6c),local_74,&local_c,1);
    FUN_00405b74(&local_78,local_c);
    FUN_005e5b04(local_78,&local_20);
    (**(code **)(*local_20 + 0x4c))(local_20,u_ecode_0073f7a4,&local_7c);
    FUN_00405cb0(local_7c,&DAT_0073f7b4);
    if ((bool)uVar5) {
      uVar2 = (**(code **)(*local_20 + 0x34))(local_20,u_exShop_0073f7bc);
      FUN_006eabac(PTR_DAT_006cc700,uVar2,&local_10);
      uVar2 = (**(code **)(*local_20 + 0x34))(local_20,u_exShop2_0073f7d0);
      FUN_006eabac(PTR_DAT_006cc700,uVar2,&local_14);
      uVar2 = (**(code **)(*local_20 + 0x34))(local_20,u_exShopLimit_0073f7e4);
      FUN_006eabac(PTR_DAT_006cc700,uVar2,&local_18);
      uVar2 = (**(code **)(*local_20 + 0x34))(local_20,u_exShopLimit2_0073f800);
      FUN_006eabac(PTR_DAT_006cc700,uVar2,&local_1c);
      iVar4 = 0;
      iVar3 = FUN_0040559c(local_10);
      if (0 < iVar3) {
        do {
          iVar4 = iVar4 + 1;
          if ((*(char *)(local_10 + -1 + iVar3) == '1') && (*(char *)(local_18 + -1 + iVar3) == '0')
             ) {
            FUN_0073ea30(local_8,iVar4);
          }
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      iVar4 = 0x1f;
      iVar3 = FUN_0040559c(local_14);
      if (0 < iVar3) {
        do {
          iVar4 = iVar4 + 1;
          if ((*(char *)(local_14 + -1 + iVar3) == '1') && (*(char *)(local_1c + -1 + iVar3) == '0')
             ) {
            FUN_0073ea30(local_8,iVar4);
          }
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    puVar1 = puStack_98;
    *in_FS_OFFSET = uStack_a0;
    puStack_98 = (undefined1 *)0x73f6fe;
    FUN_00407300(&local_20,uStack_a0,puVar1);
  }
  puVar1 = puStack_8c;
  *in_FS_OFFSET = local_94;
  puStack_8c = &LAB_0073f743;
  puStack_90 = (undefined1 *)0x73f718;
  FUN_00405a00(&local_7c,2,puVar1);
  puStack_90 = (undefined1 *)0x73f726;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x73f72e;
  FUN_00407300(&local_20);
  puStack_90 = (undefined1 *)0x73f73b;
  FUN_00405300(&local_1c,5);
  return;
}

