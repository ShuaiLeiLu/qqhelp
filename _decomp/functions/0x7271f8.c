// rea decompile_all
// name: FUN_007271f8
// address: 0x7271f8
// body: available
// range: 0x7271f8-0x727377 inclusive
// range: 0x727382-0x7273e5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x727244 (push 0x7273e6 followed by fs-segment stack chaining); handler 0x7273e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x727256 (push 0x727378 followed by fs-segment stack chaining); handler 0x727378 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007271f8(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined1 *puVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iStack_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  int local_80;
  undefined1 local_7c;
  undefined4 local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int *local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_70 = 0;
  local_84 = 0;
  local_88 = 0;
  local_8c = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_9c = (undefined1 *)0x727239;
  local_8 = param_3;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_a0 = &LAB_007273e6;
  puStack_a4 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_a4;
  local_9 = 0;
  uVar3 = 1;
  puStack_ac = &LAB_00727378;
  iStack_b0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_b0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_a8 = local_64 + 0x60;
  puStack_9c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPlant_00727444,
               s_http___nc_qzone_qq_com_cgi_bin_m_00727400);
  local_40 = param_2 >> 0x1f;
  local_38 = local_8 >> 0x1f;
  local_3c = local_8;
  puVar5 = &local_10;
  local_44 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(local_8 >> 0x1f),0x73),local_64,puVar5,1);
  FUN_00405b74(&local_68,local_10);
  FUN_005e5b04(local_68,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00727454,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00727464);
  if ((bool)uVar3) {
    local_9 = 1;
    puVar4 = &local_70;
    local_80 = local_8;
    local_7c = 0;
    FUN_0040d0a8(param_2,&local_8c);
    FUN_004055a4(&local_8c,s__name_00727470);
    FUN_00405b74(&local_88,local_8c);
    (**(code **)(**(int **)PTR_DAT_00786550 + 0x4c))
              (*(int **)PTR_DAT_00786550,local_88,&local_84,puVar4);
    local_78 = local_84;
    local_74 = 0xf;
    FUN_0040e878(&DAT_00727480,&local_80,1,puVar4);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
  }
  iVar1 = iStack_b0;
  *in_FS_OFFSET = (int)puVar5;
  iStack_b0 = 0x72738a;
  FUN_00407300(&local_14,puVar5,iVar1);
  puVar2 = puStack_a4;
  *in_FS_OFFSET = (int)puStack_ac;
  puStack_a4 = &LAB_007273ed;
  puStack_a8 = (undefined1 *)0x7273a2;
  FUN_004052dc(&local_8c,puStack_ac,puVar2);
  puStack_a8 = (undefined1 *)0x7273b2;
  FUN_00405a00(&local_88,2);
  puStack_a8 = (undefined1 *)0x7273ba;
  FUN_004052dc(&local_70);
  puStack_a8 = (undefined1 *)0x7273c7;
  FUN_00405a00(&local_6c,2);
  puStack_a8 = (undefined1 *)0x7273d5;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_a8 = (undefined1 *)0x7273dd;
  FUN_00407300(&local_14);
  puStack_a8 = (undefined1 *)0x7273e5;
  FUN_004052dc(&local_10);
  return;
}

