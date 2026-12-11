// rea decompile_all
// name: FUN_0069cd64
// address: 0x69cd64
// body: available
// range: 0x69cd64-0x69ce34 inclusive
// range: 0x69ce3f-0x69ce7a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69cd93 (push 0x69ce7b followed by fs-segment stack chaining); handler 0x69ce7b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69cda5 (push 0x69ce35 followed by fs-segment stack chaining); handler 0x69ce35 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069cd64(int param_1)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_60 = (undefined1 *)0x69cd88;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_64 = &LAB_0069ce7b;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  local_5 = 0;
  puStack_70 = &LAB_0069ce35;
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  puStack_6c = local_4c + 0x48;
  puStack_60 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,&DAT_0069cecc,
               s_http___mc__s_qq_com_cgi_bin_cgi__0069ce94);
  local_44 = *(undefined4 *)(param_1 + 0x20);
  local_40 = *(undefined4 *)(param_1 + 0x24);
  FUN_00405374(local_4c,*(undefined4 *)(param_1 + 0x18));
  FUN_0069a0c4(param_1,0x35,local_4c,&local_c);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_code_0069ced8);
  piVar2 = local_10;
  local_5 = extraout_EDX == 0 && iVar3 == 1;
  FUN_006e2554(PTR_DAT_006cc7a8,0x35,local_4c);
  *in_FS_OFFSET = piVar2;
  FUN_00407300(&local_10,piVar2,1);
  puVar1 = puStack_6c;
  *in_FS_OFFSET = uStack_74;
  puStack_6c = &LAB_0069ce82;
  puStack_70 = (undefined1 *)0x69ce5c;
  FUN_004059e8(&local_50,uStack_74,puVar1);
  puStack_70 = (undefined1 *)0x69ce6a;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_70 = (undefined1 *)0x69ce72;
  FUN_00407300(&local_10);
  puStack_70 = (undefined1 *)0x69ce7a;
  FUN_004052dc(&local_c);
  return;
}

