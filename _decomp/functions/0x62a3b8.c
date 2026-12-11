// rea decompile_all
// name: FUN_0062a3b8
// address: 0x62a3b8
// body: available
// range: 0x62a3b8-0x62a440 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62a3d3 (push 0x62a441 followed by fs-segment stack chaining); handler 0x62a441 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062a3b8(int param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  short sVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined2 extraout_var_00;
  undefined4 *puVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  float10 in_ST0;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 uStack_10;
  int local_c;
  undefined4 uStack_8;
  
  bVar5 = 0;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  local_c = 0;
  uStack_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_0062a441;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  sVar2 = FUN_00421980(param_1);
  if (sVar2 == *(short *)(DAT_007857cc + 4)) {
    puVar4 = (undefined4 *)(*(int *)(param_1 + 8) + 4);
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *puVar4;
      puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
      param_2 = param_2 + (uint)bVar5 * -2 + 1;
    }
    *(undefined2 *)param_2 = *(undefined2 *)puVar4;
  }
  else {
    FUN_0041dad4(param_1);
    FUN_0062a2d8(CONCAT22(extraout_var,0x12),CONCAT22(extraout_var_00,4),&local_14,(double)in_ST0);
    puVar4 = (undefined4 *)(local_c + 4);
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *puVar4;
      puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
      param_2 = param_2 + (uint)bVar5 * -2 + 1;
    }
    *(undefined2 *)param_2 = *(undefined2 *)puVar4;
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0062a448;
  puStack_28 = (undefined1 *)0x62a440;
  FUN_0041b448(&local_14,uStack_2c,puVar1);
  return;
}

