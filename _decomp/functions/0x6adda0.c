// rea decompile_all
// name: FUN_006adda0
// address: 0x6adda0
// body: available
// range: 0x6adda0-0x6adebe inclusive
// range: 0x6adec9-0x6adf04 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6addd3 (push 0x6adf05 followed by fs-segment stack chaining); handler 0x6adf05 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6adde1 (push 0x6adebf followed by fs-segment stack chaining); handler 0x6adebf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006adda0(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined4 *puVar3;
  int iStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_48;
  undefined1 local_44 [28];
  undefined4 local_28;
  int local_20;
  int *local_c;
  undefined4 local_8;
  
  local_48 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_58 = (undefined1 *)0x6addc8;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_5c = &LAB_006adf05;
  puStack_60 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_60;
  puStack_68 = &LAB_006adebf;
  iStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_6c;
  puStack_64 = local_44 + 0x40;
  puStack_58 = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCBooksShare_006adf60,
               s_http___mc_qzone_qq_com_cgi_bin_c_006adf1c);
  puVar3 = &local_8;
  local_28 = param_2;
  local_20 = param_3;
  FUN_0069a0c4(param_1,0x4f,local_44,puVar3,1);
  FUN_00405b74(&local_48,local_8);
  FUN_005e5b04(local_48,&local_c);
  iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_code_006adf74);
  if ((extraout_EDX == 0) && (iVar2 == 1)) {
    if (param_3 == 1) {
      FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006adf88,0xff);
    }
    else if (param_3 == 2) {
      FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_006adfac,0xff);
    }
    else if (param_3 == 3) {
      FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006adfd4,0xff);
    }
    if (param_3 != 2) {
      FUN_0069e4c4(param_1,0x14);
      FUN_0069e650(param_1);
      FUN_00760c78(*(undefined4 *)PTR_DAT_00786710,0x14);
    }
  }
  iVar2 = iStack_6c;
  *in_FS_OFFSET = (int)puVar3;
  iStack_6c = 0x6aded1;
  FUN_00407300(&local_c,puVar3,iVar2);
  puVar1 = puStack_60;
  *in_FS_OFFSET = (int)puStack_68;
  puStack_60 = &LAB_006adf0c;
  puStack_64 = (undefined1 *)0x6adee6;
  FUN_004059e8(&local_48,puStack_68,puVar1);
  puStack_64 = (undefined1 *)0x6adef4;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_64 = (undefined1 *)0x6adefc;
  FUN_00407300(&local_c);
  puStack_64 = (undefined1 *)0x6adf04;
  FUN_004052dc(&local_8);
  return;
}

