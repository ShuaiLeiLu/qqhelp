// rea decompile_all
// name: FUN_00740f90
// address: 0x740f90
// body: available
// range: 0x740f90-0x7410f4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x740fc6 (push 0x741151 followed by fs-segment stack chaining); handler 0x741151 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x740fd4 (push 0x741106 followed by fs-segment stack chaining); handler 0x741106 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x741023 (push 0x7410f5 followed by fs-segment stack chaining); handler 0x7410f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00740f90(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [56];
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_80 = (undefined1 *)0x740fbb;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_00741151;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_90 = &LAB_00741106;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  puStack_98 = (undefined1 *)0x740fed;
  puStack_8c = local_4c + 0x48;
  puStack_80 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkSendTimes_007411a4,
               s_http___nc__s_qq_com_cgi_bin_cgi__00741168);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_98 = (undefined1 *)0x741015;
  local_14 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_9c = &LAB_007410f5;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  iVar3 = 0;
  puStack_98 = local_4c + 0x48;
  iVar2 = FUN_00406858(*(undefined4 *)(DAT_0078dc08 + 0x134));
  if (-1 < iVar2 + -1) {
    do {
      FUN_0040d194(&local_68);
      (**(code **)(*local_14 + 0x38))(local_14,local_68);
      iVar3 = iVar3 + 1;
      if (iVar3 == 10) {
        FUN_0042a4a4(local_14,&local_6c);
        FUN_00405374(local_4c,local_6c);
        FUN_006ebda4(local_8,CONCAT22(extraout_var,0xeb),local_64,&local_c,1);
        (**(code **)(*local_14 + 0x44))();
        iVar3 = 0;
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = (**(code **)(*local_14 + 0x14))();
  if (0 < iVar2) {
    FUN_0042a4a4(local_14,&local_70);
    FUN_00405374(local_4c,local_70);
    FUN_006ebda4(local_8,CONCAT22(extraout_var_00,0xeb),local_64,&local_c,1);
  }
  puVar1 = puStack_98;
  *in_FS_OFFSET = uStack_a0;
  puStack_98 = &LAB_007410fc;
  puStack_9c = (undefined1 *)0x7410f4;
  FUN_004043ac(local_14,uStack_a0,puVar1);
  return;
}

