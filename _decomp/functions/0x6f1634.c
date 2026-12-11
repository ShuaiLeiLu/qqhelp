// rea decompile_all
// name: FUN_006f1634
// address: 0x6f1634
// body: available
// range: 0x6f1634-0x6f1746 inclusive
// range: 0x6f1751-0x6f17ac inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f166f (push 0x6f17ad followed by fs-segment stack chaining); handler 0x6f17ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f167d (push 0x6f1747 followed by fs-segment stack chaining); handler 0x6f1747 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f1634(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined *puVar3;
  undefined4 uVar4;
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
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [80];
  int *local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_80 = (undefined1 *)0x6f1664;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_006f17ad;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  puStack_90 = &LAB_006f1747;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  puStack_8c = local_5c + 0x58;
  puStack_80 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCGetSXMoney_006f1804,
               s_http___nc_qzone_qq_com_cgi_bin_c_006f17c4);
  puVar5 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x11),local_5c,puVar5,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_money_006f1818);
  if (extraout_EDX == 0) {
    if (iVar2 == 0) goto LAB_006f173d;
  }
  else if (extraout_EDX < 1) goto LAB_006f173d;
  uVar4 = *(undefined4 *)(param_1 + 0x124);
  puVar3 = &DAT_006f183c;
  FUN_0040565c(&local_6c,3);
  FUN_00405b74(&local_68,local_6c);
  (**(code **)(*local_c + 0x4c))(local_c,u_money_006f1818,&local_70,&local_68,puVar3,uVar4);
  FUN_00405ba0(&DAT_006f182c,local_70);
  FUN_00405564(&local_64,local_68);
  FUN_006d28f8(PTR_DAT_006cc754,local_64,0xff);
LAB_006f173d:
  iVar2 = iStack_94;
  *in_FS_OFFSET = (int)puVar5;
  iStack_94 = 0x6f1759;
  FUN_00407300(&local_c,puVar5,iVar2);
  puVar1 = puStack_88;
  *in_FS_OFFSET = (int)puStack_90;
  puStack_88 = &LAB_006f17b4;
  puStack_8c = (undefined1 *)0x6f176e;
  FUN_004059e8(&local_70,puStack_90,puVar1);
  puStack_8c = (undefined1 *)0x6f1776;
  FUN_004052dc(&local_6c);
  puStack_8c = (undefined1 *)0x6f177e;
  FUN_004059e8(&local_68);
  puStack_8c = (undefined1 *)0x6f1786;
  FUN_004052dc(&local_64);
  puStack_8c = (undefined1 *)0x6f178e;
  FUN_004059e8(&local_60);
  puStack_8c = (undefined1 *)0x6f179c;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x6f17a4;
  FUN_00407300(&local_c);
  puStack_8c = (undefined1 *)0x6f17ac;
  FUN_004052dc(&local_8);
  return;
}

