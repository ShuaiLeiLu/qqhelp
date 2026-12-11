// rea decompile_all
// name: FUN_00739ffc
// address: 0x739ffc
// body: available
// range: 0x739ffc-0x73a157 inclusive
// range: 0x73a162-0x73a1a2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73a02e (push 0x73a1a3 followed by fs-segment stack chaining); handler 0x73a1a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73a03c (push 0x73a158 followed by fs-segment stack chaining); handler 0x73a158 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00739ffc(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int *local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_74 = (undefined1 *)0x73a023;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = &LAB_0073a1a3;
  local_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_7c;
  puStack_84 = &LAB_0073a158;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_80 = local_5c + 0x58;
  puStack_74 = local_5c + 0x58;
  FUN_0040ff8c();
  uVar3 = FUN_004ad46c();
  uVar6 = uVar3 == 0xb;
  if (uVar3 < 0xb) {
    *in_FS_OFFSET = uStack_88;
    goto LAB_0073a16a;
  }
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZTreeHome_0073a214,
               s_http___nc_qzone_qq_com_cgi_bin_c_0073a1bc);
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xa5),local_5c,&local_8);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0073a228,&local_64);
  FUN_00405cb0(local_64,&DAT_0073a238);
  if ((bool)uVar6) {
    uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_shake_num_0073a240);
    uVar5 = (**(code **)(*local_c + 0x34))(local_c,u_max_hongbaoNum_0073a258);
    if (extraout_EDX_00 == extraout_EDX) {
      if (uVar4 < uVar5) {
LAB_0073a10d:
        (**(code **)(*local_c + 0x34))(local_c,u_shake_ts_0073a27c);
        FUN_006cdb5c(PTR_DAT_006cc700);
        FUN_006cee98(PTR_DAT_006cc754);
        cVar2 = FUN_004ad3b4();
        if (cVar2 == '\0') {
          FUN_0073a290(param_1);
        }
      }
    }
    else if (extraout_EDX < extraout_EDX_00) goto LAB_0073a10d;
  }
  puVar1 = puStack_80;
  *in_FS_OFFSET = uStack_88;
  puStack_80 = (undefined1 *)0x73a16a;
  FUN_00407300(&local_c,uStack_88,puVar1);
LAB_0073a16a:
  puVar1 = puStack_74;
  *in_FS_OFFSET = local_7c;
  puStack_74 = &LAB_0073a1aa;
  puStack_78 = (undefined1 *)0x73a184;
  FUN_00405a00(&local_64,2,puVar1);
  puStack_78 = (undefined1 *)0x73a192;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = (undefined1 *)0x73a19a;
  FUN_00407300(&local_c);
  puStack_78 = (undefined1 *)0x73a1a2;
  FUN_004052dc(&local_8);
  return;
}

