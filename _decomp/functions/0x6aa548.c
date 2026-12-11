// rea decompile_all
// name: FUN_006aa548
// address: 0x6aa548
// body: available
// range: 0x6aa548-0x6aa60a inclusive
// range: 0x6aa615-0x6aa658 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aa57c (push 0x6aa659 followed by fs-segment stack chaining); handler 0x6aa659 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aa58a (push 0x6aa60b followed by fs-segment stack chaining); handler 0x6aa60b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006aa548(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44 [8];
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_2c [32];
  undefined4 local_c;
  undefined4 local_8;
  
  local_4c = 0;
  local_48 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_5c = (undefined1 *)0x6aa571;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_60 = &LAB_006aa659;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puStack_6c = &LAB_006aa60b;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  puStack_68 = local_2c + 0x28;
  puStack_5c = local_2c + 0x28;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCAnimalDonate_006aa6ac,
               s_http___mc_qzone_qq_com_cgi_bin_c_006aa670);
  local_3c = 0;
  local_38 = 0;
  FUN_0040d0a8(param_2,&local_48);
  FUN_00405374(local_2c,local_48);
  FUN_0069a0c4(param_1,0x5c,local_44,&local_8);
  FUN_00405b74(&local_4c,local_8);
  FUN_005e5b04(local_4c,&local_c);
  uVar2 = local_c;
  FUN_006e2554(PTR_DAT_006cc7a8,0x5c,local_44);
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_c,uVar2,1);
  puVar1 = puStack_68;
  *in_FS_OFFSET = uStack_70;
  puStack_68 = &LAB_006aa660;
  puStack_6c = (undefined1 *)0x6aa632;
  FUN_004059e8(&local_4c,uStack_70,puVar1);
  puStack_6c = (undefined1 *)0x6aa63a;
  FUN_004052dc(&local_48);
  puStack_6c = (undefined1 *)0x6aa648;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_6c = (undefined1 *)0x6aa650;
  FUN_00407300(&local_c);
  puStack_6c = (undefined1 *)0x6aa658;
  FUN_004052dc(&local_8);
  return;
}

