// rea decompile_all
// name: FUN_0041f020
// address: 0x41f020
// body: available
// range: 0x41f020-0x41f0ac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41f03c (push 0x41f0ca followed by fs-segment stack chaining); handler 0x41f0ca lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41f053 (push 0x41f0ad followed by fs-segment stack chaining); handler 0x41f0ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f020(undefined2 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int *in_FS_OFFSET;
  VARIANTARG *pVVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iStack_38;
  undefined1 *puStack_34;
  int iStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined4 local_18;
  VARIANTARG local_14;
  
  iStack_24 = (int)register0x00000010 + -4;
  local_18 = 0;
  puStack_28 = &LAB_0041f0ca;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  puStack_34 = (undefined1 *)0x41f048;
  VariantInit(&local_14);
  puStack_34 = &LAB_0041f0ad;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  uVar6 = 8;
  uVar5 = 0;
  uVar4 = 0x400;
  pVVar2 = &local_14;
  puVar3 = param_1;
  uVar1 = (**(code **)PTR_DAT_007873c0)();
  FUN_0041b090(uVar1,CONCAT22(extraout_var_00,*param_1),CONCAT22(extraout_var,8),pVVar2,puVar3,uVar4
               ,uVar5,uVar6);
  FUN_00405b38(&local_18,local_14.n1._8_4_);
  FUN_00405d34(local_18,1,0x7fffffff,param_2);
  *in_FS_OFFSET = (int)pVVar2;
  FUN_0041b434(&local_14,pVVar2,uVar4,&LAB_0041f0b4);
  return;
}

