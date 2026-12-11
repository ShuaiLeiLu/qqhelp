// rea decompile_all
// name: FUN_006f78c8
// address: 0x6f78c8
// body: available
// range: 0x6f78c8-0x6f7a0a inclusive
// range: 0x6f7a15-0x6f7a62 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f7902 (push 0x6f7a63 followed by fs-segment stack chaining); handler 0x6f7a63 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f7910 (push 0x6f7a0b followed by fs-segment stack chaining); handler 0x6f7a0b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f78c8(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *local_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_24;
  int local_20;
  int *local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_6c = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_7c = (undefined1 *)0x6f78f7;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_006f7a63;
  local_84 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_84;
  puStack_8c = &LAB_006f7a0b;
  iStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_90;
  if (param_2 < 1) {
    *in_FS_OFFSET = iStack_90;
    puStack_7c = local_5c + 0x58;
  }
  else {
    puStack_88 = local_5c + 0x58;
    puStack_7c = local_5c + 0x58;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCOpenWishPool_006f7ac4,
                 s_http___nc_qzone_qq_com_cgi_bin_c_006f7a7c);
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_24 = FUN_0043da8c(param_2,99);
    local_20 = local_24 >> 0x1f;
    puVar4 = &local_8;
    FUN_006ebda4(param_1,CONCAT22((short)(local_24 >> 0x1f),0xdd),local_5c,puVar4,1);
    uVar3 = local_8 == 0;
    if ((bool)uVar3) {
      *in_FS_OFFSET = (int)puVar4;
    }
    else {
      FUN_00405b74(&local_60,local_8);
      FUN_005e5b04(local_60,&local_c);
      (**(code **)(*local_c + 0x4c))(local_c,u_ecode_006f7ad8,&local_64);
      FUN_00405cb0(local_64,&DAT_006f7ae8);
      if ((bool)uVar3) {
        FUN_0040d194(&local_6c);
        FUN_004055e8(&local_68,&DAT_006f7af4,local_6c);
        FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
        FUN_006f568c(param_1,10);
      }
      iVar1 = iStack_90;
      *in_FS_OFFSET = (int)puVar4;
      iStack_90 = 0x6f7a1d;
      FUN_00407300(&local_c,puVar4,iVar1);
    }
  }
  puVar2 = local_84;
  *in_FS_OFFSET = (int)puStack_8c;
  local_84 = &LAB_006f7a6a;
  puStack_88 = (undefined1 *)0x6f7a37;
  FUN_00405300(&local_6c,2,puVar2);
  puStack_88 = (undefined1 *)0x6f7a44;
  FUN_00405a00(&local_64,2);
  puStack_88 = (undefined1 *)0x6f7a52;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x6f7a5a;
  FUN_00407300(&local_c);
  puStack_88 = (undefined1 *)0x6f7a62;
  FUN_004052dc(&local_8);
  return;
}

