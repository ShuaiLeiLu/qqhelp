// rea decompile_all
// name: FUN_005b06b0
// address: 0x5b06b0
// body: available
// range: 0x5b06b0-0x5b0767 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b06d0 (push 0x5b0768 followed by fs-segment stack chaining); handler 0x5b0768 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005b06b0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  puStack_2c = &LAB_005b0768;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_2;
  iVar2 = FUN_005b05f4(param_1);
  if (iVar2 == 0) {
    FUN_00406b60(param_3,PTR_DAT_005952f4);
    local_9 = '\0';
    if (DAT_0077f814._2_2_ != 0) {
      (*DAT_0077f814)(DAT_0077f818,param_1,local_8,&local_9,param_3);
    }
    if (local_9 == '\0') {
      local_10 = 0xb;
      puVar4 = &local_14;
      uVar3 = 0;
      local_14 = param_1;
      FUN_004077e0(PTR_LAB_00787268,&local_18);
      FUN_0041251c(PTR_PTR_005b04ac,1,local_18,uVar3,puVar4);
      FUN_00404c50();
    }
  }
  else {
    (**(code **)(iVar2 + 4))(iVar2,param_1,local_8,param_3);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005b076f;
  puStack_2c = (undefined1 *)0x5b0767;
  FUN_004052dc(&local_18,uStack_30,puVar1);
  return;
}

