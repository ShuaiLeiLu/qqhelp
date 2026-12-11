// rea decompile_all
// name: FUN_0045c804
// address: 0x45c804
// body: available
// range: 0x45c804-0x45c8fb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45c82d (push 0x45c8fc followed by fs-segment stack chaining); handler 0x45c8fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045c804(int param_1,char param_2)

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
    puStack_28 = (undefined1 *)0x45c81d;
    param_1 = FUN_00404724();
    local_5 = extraout_DL;
  }
  puStack_2c = &LAB_0045c8fc;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004592b0(param_1,0);
  uVar2 = FUN_00433370();
  *(undefined4 *)(param_1 + 0x18c) = uVar2;
  uVar2 = FUN_00436384(PTR_PTR_00434560,1);
  *(undefined4 *)(param_1 + 0x170) = uVar2;
  FUN_0043652c(uVar2,*(undefined4 *)(param_1 + 0x70));
  *(undefined1 *)(param_1 + 0x1a9) = 1;
  *(undefined4 *)(param_1 + 0x1a0) = 0xffffffff;
  *(undefined1 *)(param_1 + 0x184) = 3;
  if (*(int *)(PTR_DAT_00787768 + 4) == 0x11) {
    FUN_004052dc(param_1 + 0x188);
  }
  else {
    FUN_00478768(*(undefined4 *)PTR_DAT_007876e4,&local_c);
    FUN_00405330(param_1 + 0x188,local_c);
  }
  puVar1 = puStack_28;
  *(undefined1 *)(param_1 + 0x1a7) = 0;
  *(undefined1 *)(param_1 + 0x162) = DAT_0045c924;
  *(undefined1 *)(param_1 + 0x163) = 2;
  *(undefined1 *)(param_1 + 0x164) = 1;
  *(undefined4 *)(param_1 + 0x168) = 1;
  *(undefined1 *)(param_1 + 0x150) = 1;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0045c903;
  puStack_2c = (undefined1 *)0x45c8fb;
  FUN_004052dc(&local_c,uStack_30,puVar1);
  return;
}

