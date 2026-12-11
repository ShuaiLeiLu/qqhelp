// rea decompile_all
// name: FUN_00709bf0
// address: 0x709bf0
// body: available
// range: 0x709bf0-0x709cd6 inclusive
// range: 0x709ce1-0x709d1c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709c21 (push 0x709d1d followed by fs-segment stack chaining); handler 0x709d1d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709c2f (push 0x709cd7 followed by fs-segment stack chaining); handler 0x709cd7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00709bf0(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_3c;
  int local_38;
  int *local_c;
  undefined4 local_8;
  
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_70 = (undefined1 *)0x709c16;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_74 = &LAB_00709d1d;
  local_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_78;
  puStack_80 = &LAB_00709cd7;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  if (param_2 == 0) {
    *in_FS_OFFSET = uStack_84;
    puStack_7c = local_5c + 0x58;
    puStack_70 = local_5c + 0x58;
  }
  else {
    puStack_7c = local_5c + 0x58;
    puStack_70 = local_5c + 0x58;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SignDraw_00709d78,
                 s_http___nc_qzone_qq_com_cgi_bin_c_00709d34);
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_38 = param_2 >> 0x1f;
    local_3c = param_2;
    FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0xfe),local_5c,&local_8,1);
    FUN_00405b74(&local_60,local_8);
    FUN_005e5b04(local_60,&local_c);
    cVar2 = (**(code **)(*local_c + 0x2c))(local_c,u_code_00709d88);
    if (cVar2 != '\0') {
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_00709d9c,0xff);
    }
    puVar1 = puStack_7c;
    *in_FS_OFFSET = uStack_84;
    puStack_7c = (undefined1 *)0x709ce9;
    FUN_00407300(&local_c,uStack_84,puVar1);
  }
  puVar1 = puStack_70;
  *in_FS_OFFSET = local_78;
  puStack_70 = &LAB_00709d24;
  puStack_74 = (undefined1 *)0x709cfe;
  FUN_004059e8(&local_60,local_78,puVar1);
  puStack_74 = (undefined1 *)0x709d0c;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_74 = (undefined1 *)0x709d14;
  FUN_00407300(&local_c);
  puStack_74 = (undefined1 *)0x709d1c;
  FUN_004052dc(&local_8);
  return;
}

