// rea decompile_all
// name: FUN_0041e930
// address: 0x41e930
// body: available
// range: 0x41e930-0x41e9cc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41e94f (push 0x41e9ef followed by fs-segment stack chaining); handler 0x41e9ef lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41e966 (push 0x41e9cd followed by fs-segment stack chaining); handler 0x41e9cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041e930(undefined2 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  VARIANTARG *pVVar3;
  undefined2 *puVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iStack_3c;
  undefined1 *puStack_38;
  int iStack_30;
  undefined1 *puStack_2c;
  int iStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  VARIANTARG local_14;
  
  iStack_28 = (int)register0x00000010 + -4;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = &LAB_0041e9ef;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  puStack_38 = (undefined1 *)0x41e95b;
  VariantInit(&local_14);
  puStack_38 = &LAB_0041e9cd;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  uVar7 = 8;
  uVar6 = 0;
  uVar5 = 0x400;
  pVVar3 = &local_14;
  puVar4 = param_1;
  uVar1 = (**(code **)PTR_DAT_007873c0)();
  FUN_0041b090(uVar1,CONCAT22(extraout_var_00,*param_1),CONCAT22(extraout_var,0x100),pVVar3,puVar4,
               uVar5,uVar6,uVar7);
  puVar2 = &local_18;
  FUN_00405b38(&local_1c,local_14.n1._8_4_);
  FUN_00405d34(local_1c,1,0x7fffffff,puVar2);
  FUN_00405564(param_2,local_18);
  *in_FS_OFFSET = (int)pVVar3;
  FUN_0041b434(&local_14,pVVar3,uVar5,&LAB_0041e9d4);
  return;
}

