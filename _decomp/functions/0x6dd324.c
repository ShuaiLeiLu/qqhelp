// rea decompile_all
// name: FUN_006dd324
// address: 0x6dd324
// body: available
// range: 0x6dd324-0x6dd3ee inclusive
// range: 0x6dd3f9-0x6dd41b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd33b (push 0x6dd41c followed by fs-segment stack chaining); handler 0x6dd41c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd349 (push 0x6dd3ef followed by fs-segment stack chaining); handler 0x6dd3ef lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dd324(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 *puVar3;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_20 = (int)register0x00000010 + -4;
  iStack_2c = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_006dd41c;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  puStack_30 = &LAB_006dd3ef;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  uVar2 = FUN_00589780(uVar2,s_loading_006dd434);
  uVar2 = FUN_00589434(uVar2,&PTR_DAT_006dd444);
  FUN_00589674(uVar2,&local_8);
  FUN_00405564(&DAT_0078dae8,local_8);
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  uVar2 = FUN_00589780(uVar2,s_moduleList_006dd450);
  uVar2 = FUN_00589780(uVar2,s_module_006dd464);
  uVar2 = FUN_00589434(uVar2,&PTR_DAT_006dd444);
  FUN_00589674(uVar2,&local_c);
  FUN_00405564(&DAT_0078dab4,local_c);
  puVar3 = &local_10;
  FUN_00582b5c(DAT_0078dab4,&DAT_006dd484,&DAT_006dd474,puVar3,1);
  FUN_00405330(&DAT_0078dae4,local_10);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puVar3;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_006dd423;
  iStack_2c = 0x6dd40e;
  FUN_004052dc(&local_10,puStack_30,puVar1);
  iStack_2c = 0x6dd41b;
  FUN_00405a00(&local_c,2);
  return;
}

