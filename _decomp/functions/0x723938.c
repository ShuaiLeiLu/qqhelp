// rea decompile_all
// name: FUN_00723938
// address: 0x723938
// body: available
// range: 0x723938-0x723a85 inclusive
// range: 0x723a90-0x723ad8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x723972 (push 0x723ad9 followed by fs-segment stack chaining); handler 0x723ad9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x723980 (push 0x723a86 followed by fs-segment stack chaining); handler 0x723a86 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00723938(int param_1,int param_2,undefined4 param_3,char param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [32];
  int local_44;
  int local_40;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_80 = (undefined1 *)0x723967;
  local_8 = param_3;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_00723ad9;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  uVar4 = 1;
  puStack_90 = &LAB_00723a86;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  puStack_8c = local_64 + 0x60;
  puStack_80 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMussleGift_00723b38,
               s_http___nc_qzone_qq_com_cgi_bin_c_00723af4);
  local_40 = param_2 >> 0x1f;
  puVar5 = &local_c;
  local_44 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0x14),local_64,puVar5,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00723b4c,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00723b5c);
  if ((bool)uVar4) {
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_pearl_00723b64);
    *(undefined4 *)(param_1 + 0x9c) = uVar3;
    if (param_4 == '\0') {
      if (param_2 == 0x113) {
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_00723bac,0xff);
      }
      else if (param_2 == 0x114) {
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_00723bdc,0xff);
      }
    }
    else {
      FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,local_8);
      FUN_0040565c(&local_70,3);
      FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
    }
  }
  iVar1 = iStack_94;
  *in_FS_OFFSET = (int)puVar5;
  iStack_94 = 0x723a98;
  FUN_00407300(&local_10,puVar5,iVar1);
  puVar2 = puStack_88;
  *in_FS_OFFSET = (int)puStack_90;
  puStack_88 = &LAB_00723ae0;
  puStack_8c = (undefined1 *)0x723aad;
  FUN_004052dc(&local_70,puStack_90,puVar2);
  puStack_8c = (undefined1 *)0x723aba;
  FUN_00405a00(&local_6c,2);
  puStack_8c = (undefined1 *)0x723ac8;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x723ad0;
  FUN_00407300(&local_10);
  puStack_8c = (undefined1 *)0x723ad8;
  FUN_004052dc(&local_c);
  return;
}

