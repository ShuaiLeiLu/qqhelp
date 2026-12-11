// rea decompile_all
// name: FUN_004a5940
// address: 0x4a5940
// body: available
// range: 0x4a5940-0x4a5a08 inclusive
// range: 0x4a5a2d-0x4a5a42 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a5965 (push 0x4a5a43 followed by fs-segment stack chaining); handler 0x4a5a43 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a5992 (push 0x4a5a26 followed by fs-segment stack chaining); handler 0x4a5a26 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a59bd (push 0x4a5a09 followed by fs-segment stack chaining); handler 0x4a5a09 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a5940(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1038;
  undefined1 *puStack_1034;
  undefined1 *puStack_1030;
  undefined4 uStack_102c;
  undefined1 *puStack_1028;
  undefined1 *puStack_1024;
  undefined4 uStack_1020;
  undefined1 *puStack_101c;
  undefined1 *puStack_1018;
  undefined1 local_100c [8];
  undefined4 uStack_1004;
  undefined4 local_c;
  undefined4 local_8;
  
  uVar1 = param_5;
  puStack_1018 = (undefined1 *)0x4a595a;
  uStack_1004 = param_1;
  FUN_0040578c(param_4);
  puStack_101c = &LAB_004a5a43;
  uStack_1020 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1020;
  puStack_1024 = (undefined1 *)0x4a5970;
  puStack_1018 = (undefined1 *)((int)register0x00000010 + -4);
  cVar3 = FUN_0040d7ec(param_4);
  puVar2 = puStack_1018;
  if (cVar3 == '\0') {
    *in_FS_OFFSET = uStack_1020;
    puStack_1018 = &LAB_004a5a4a;
    puStack_101c = (undefined1 *)0x4a5a42;
    FUN_004052dc(&param_4,uStack_1020,puVar2);
    return;
  }
  puStack_1024 = (undefined1 *)0x4a5984;
  local_c = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_1028 = &LAB_004a5a26;
  uStack_102c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_102c;
  puStack_1030 = (undefined1 *)0x4a59a0;
  puStack_1024 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042c2fc(local_c,param_4);
  puStack_1030 = (undefined1 *)0x4a59af;
  local_8 = (int *)FUN_0049cda8(PTR_PTR_0049c834,1,local_c);
  puStack_1034 = &LAB_004a5a09;
  uStack_1038 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1038;
  puStack_1030 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    iVar4 = (**(code **)(*local_8 + 0xc))(local_8,local_100c,0xfff);
    FUN_0042bd2c(uVar1,local_100c,iVar4);
  } while (iVar4 != 0);
  FUN_0042bae8(uVar1);
  puVar2 = puStack_1030;
  *in_FS_OFFSET = uStack_1038;
  puStack_1030 = &LAB_004a5a10;
  puStack_1034 = (undefined1 *)0x4a5a08;
  FUN_004043ac(local_8,uStack_1038,puVar2);
  return;
}

