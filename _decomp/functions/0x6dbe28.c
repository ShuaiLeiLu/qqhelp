// rea decompile_all
// name: FUN_006dbe28
// address: 0x6dbe28
// body: available
// range: 0x6dbe28-0x6dbfd1 inclusive
// range: 0x6dbfdc-0x6dc040 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dbe84 (push 0x6dc041 followed by fs-segment stack chaining); handler 0x6dc041 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dbe96 (push 0x6dbfd2 followed by fs-segment stack chaining); handler 0x6dbfd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dbe28(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined4 uStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined1 local_e4 [5];
  undefined1 local_df;
  undefined1 local_de;
  undefined1 local_d8 [16];
  undefined1 local_c8 [164];
  double local_24;
  double local_1c;
  double local_14;
  undefined1 local_5;
  
  local_f8 = 0;
  local_fc = 0;
  local_100 = 0;
  local_104 = 0;
  local_e8 = 0;
  local_ec = 0;
  local_f0 = 0;
  local_f4 = 0;
  puStack_114 = (undefined1 *)0x6dbe79;
  FUN_00405e38(local_e4,PTR_DAT_0040c508);
  puStack_118 = &LAB_006dc041;
  uStack_11c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_11c;
  local_5 = 0;
  puStack_124 = &LAB_006dbfd2;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  puStack_120 = local_c8 + 0xc4;
  puStack_114 = local_c8 + 0xc4;
  FUN_00405374(local_d8,s_yyyy_m_d_006dc05c);
  local_df = 0x2d;
  FUN_00405374(local_c8,s_HH_MM_SS_006dc070);
  local_de = 0x3a;
  FUN_0040d0a8(param_2,&local_f4);
  FUN_004055a4(&local_f4,s__start_006dc084);
  FUN_00405b74(&local_f0,local_f4);
  (**(code **)(*DAT_0078dbec + 0x4c))(DAT_0078dbec,local_f0,&local_ec);
  FUN_00405564(&local_e8,local_ec);
  FUN_00411b34(local_e8,local_e4);
  local_14 = (double)in_ST0;
  FUN_0040d0a8(param_2,&local_104);
  FUN_004055a4(&local_104,&DAT_006dc094);
  FUN_00405b74(&local_100,local_104);
  (**(code **)(*DAT_0078dbec + 0x4c))(DAT_0078dbec,local_100,&local_fc);
  FUN_00405564(&local_f8,local_fc);
  FUN_00411b34(local_f8,local_e4);
  local_1c = (double)in_ST1;
  FUN_006cee98(PTR_DAT_006cc754);
  puVar1 = puStack_114;
  local_24 = (double)in_ST2;
  if (local_14 < local_24) {
    if (local_24 < local_1c) {
      local_5 = 1;
      goto LAB_006dbfc5;
    }
  }
  local_5 = 0;
LAB_006dbfc5:
  *in_FS_OFFSET = uStack_128;
  *in_FS_OFFSET = uStack_11c;
  puStack_114 = &LAB_006dc048;
  puStack_118 = (undefined1 *)0x6dbff4;
  FUN_004052dc(&local_104,uStack_11c,puVar1);
  puStack_118 = (undefined1 *)0x6dc004;
  FUN_00405a00(&local_100,2);
  puStack_118 = (undefined1 *)0x6dc014;
  FUN_00405300(&local_f8,2);
  puStack_118 = (undefined1 *)0x6dc024;
  FUN_00405a00(&local_f0,2);
  puStack_118 = (undefined1 *)0x6dc02f;
  FUN_004052dc(&local_e8);
  puStack_118 = (undefined1 *)0x6dc040;
  FUN_00405f08(local_e4,PTR_DAT_0040c508);
  return;
}

