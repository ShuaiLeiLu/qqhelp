// rea decompile_all
// name: FUN_006c8d28
// address: 0x6c8d28
// body: available
// range: 0x6c8d28-0x6c8e4a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8d6a (push 0x6c8ef6 followed by fs-segment stack chaining); handler 0x6c8ef6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8d87 (push 0x6c8ea9 followed by fs-segment stack chaining); handler 0x6c8ea9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8d95 (push 0x6c8e5c followed by fs-segment stack chaining); handler 0x6c8e5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8db4 (push 0x6c8e4b followed by fs-segment stack chaining); handler 0x6c8e4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c8d28(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  char *pcVar6;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined1 *puVar7;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  puVar7 = local_8 + 4;
  iVar2 = 5;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  LOCK();
  UNLOCK();
  local_c = 0;
  uStack_20 = (undefined1 *)0x6c8d4f;
  FUN_0040578c(param_2);
  uStack_20 = (undefined1 *)0x6c8d57;
  FUN_0040578c(0);
  uStack_20 = (undefined1 *)0x6c8d5f;
  FUN_0040578c(param_5);
  puStack_24 = &LAB_006c8ef6;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  uStack_20 = local_8 + 4;
  FUN_004052dc(param_4);
  local_30 = (undefined1 *)0x6c8d7c;
  CoInitialize((LPVOID)0x0);
  local_30 = &LAB_006c8ea9;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_006c8e5c;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x6c8da6;
  puStack_38 = local_8 + 4;
  uVar1 = FUN_006219d8(PTR_PTR_0062812c,1,0);
  puStack_48 = &LAB_006c8e4b;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = local_8 + 4;
  FUN_006232b0(uVar1,0x5dc,u_JScript_006c8f0c);
  FUN_00405b74(local_8 + -0x10,*(undefined4 *)(*(int *)PTR_DAT_00786df8 + 4));
  FUN_006284d0(uVar1,unaff_ESI);
  pcVar6 = s_getEncryption___006c8f24;
  puVar5 = &DAT_006c8f3c;
  puVar4 = &DAT_006c8f3c;
  puVar3 = &LAB_006c8f48;
  FUN_0040565c(&local_30,7);
  FUN_00405b74(local_8 + -0x24,local_30);
  FUN_00628524(uVar1,puVar7,&local_28,puVar3,param_5,puVar4,local_c,puVar5,param_2,pcVar6);
  FUN_0041eae4(param_4,&local_28);
  *in_FS_OFFSET = puVar3;
  FUN_004043ac(uVar1,puVar3,puVar4,&LAB_006c8e52);
  return;
}

