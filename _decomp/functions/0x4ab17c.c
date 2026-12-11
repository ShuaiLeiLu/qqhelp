// rea decompile_all
// name: FUN_004ab17c
// address: 0x4ab17c
// body: available
// range: 0x4ab17c-0x4ab2ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ab1a5 (push 0x4ab300 followed by fs-segment stack chaining); handler 0x4ab300 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ab17c(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_c;
  undefined1 local_5;
  
  local_c = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_28 = (undefined1 *)0x4ab195;
    param_1 = FUN_00404724();
    local_5 = extraout_DL;
  }
  puStack_2c = &LAB_004ab300;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004818d8(param_1,0);
  *(int *)(param_1 + 0x74) = param_1;
  *(code **)(param_1 + 0x70) = FUN_004ab664;
  *(int *)(param_1 + 0x7c) = param_1;
  *(undefined1 **)(param_1 + 0x78) = &LAB_004ab81c;
  *(int *)(param_1 + 0x84) = param_1;
  *(undefined1 **)(param_1 + 0x80) = &LAB_004ab8a4;
  *(int *)(param_1 + 0x8c) = param_1;
  *(code **)(param_1 + 0x88) = FUN_004ab8ac;
  *(int *)(param_1 + 0xc4) = param_1;
  *(undefined1 **)(param_1 + 0xc0) = &LAB_004aba70;
  *(int *)(param_1 + 0xd4) = param_1;
  *(undefined1 **)(param_1 + 0xd0) = &LAB_004abaac;
  *(int *)(param_1 + 0xcc) = param_1;
  *(undefined **)(param_1 + 200) = &DAT_004abc08;
  *(int *)(param_1 + 0xdc) = param_1;
  *(undefined1 **)(param_1 + 0xd8) = &LAB_004abd10;
  FUN_0040da04(DAT_0078c994);
  uVar2 = FUN_004aafb4(PTR_PTR_004aa108,1);
  *(undefined4 *)(param_1 + 0x174) = uVar2;
  FUN_00405330(param_1 + 0x178,s_http____004ab330);
  FUN_00405330(param_1 + 400,s__afterupgrade_004ab340);
  FUN_0040ff60();
  FUN_004aae84(&local_c);
  FUN_00405330(param_1 + 0x180,local_c);
  *(undefined1 *)(param_1 + 0x184) = 1;
  *(undefined1 *)(param_1 + 0x194) = DAT_004ab350;
  uVar2 = FUN_004ab060(PTR_PTR_004aa2fc,1,param_1);
  *(undefined4 *)(param_1 + 0x198) = uVar2;
  FUN_004ab0ec(uVar2,0);
  uVar2 = FUN_0040437c(PTR_PTR_00426744,1);
  *(undefined4 *)(param_1 + 0x21c) = uVar2;
  uVar2 = FUN_0040437c(PTR_PTR_00426744,1);
  *(undefined4 *)(param_1 + 0x220) = uVar2;
  uVar2 = FUN_00433464();
  puVar1 = puStack_28;
  *(undefined4 *)(param_1 + 0x210) = uVar2;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004ab307;
  puStack_2c = (undefined1 *)0x4ab2ff;
  FUN_004052dc(&local_c,uStack_30,puVar1);
  return;
}

