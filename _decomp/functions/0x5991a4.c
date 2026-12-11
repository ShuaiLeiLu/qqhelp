// rea decompile_all
// name: FUN_005991a4
// address: 0x5991a4
// body: available
// range: 0x5991a4-0x599284 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5991c0 (push 0x599285 followed by fs-segment stack chaining); handler 0x599285 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005991a4(char param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined1 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_50;
  undefined4 local_4c;
  undefined1 local_48;
  uint local_44;
  undefined1 local_40;
  undefined1 local_3c;
  undefined1 local_38;
  undefined *local_34;
  undefined1 local_30;
  undefined1 local_2c;
  undefined1 local_28;
  uint local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined *local_14;
  undefined1 local_10;
  ushort local_a;
  ushort local_8;
  undefined2 local_6;
  
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  local_50 = 0;
  puStack_60 = &LAB_00599285;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  FUN_0040ff18(&local_a,&local_8,&local_6,param_4,param_5);
  if (param_1 == '\0') {
    uVar3 = 0x20;
  }
  else {
    uVar3 = 0x2d;
  }
  uVar2 = FUN_0040ff38();
  local_4c = (&DAT_0077f460)[uVar2 & 0xffff];
  local_48 = 0xb;
  local_44 = (uint)local_6;
  local_40 = 0;
  local_38 = 2;
  local_34 = (&PTR_PTR_0077f47c)[local_8];
  local_30 = 0xb;
  local_28 = 2;
  local_24 = (uint)local_a;
  local_20 = 0;
  local_3c = uVar3;
  local_2c = uVar3;
  FUN_00410c68(s_HH___nn___ss_0059929c,&local_50);
  local_1c = local_50;
  local_18 = 0xb;
  local_14 = &DAT_005992b4;
  local_10 = 0xb;
  FUN_00599008(s__s____2d_s_s_s__4d__s__s_005992c0,&local_4c,7);
  puVar1 = puStack_60;
  *in_FS_OFFSET = param_2;
  puStack_60 = &LAB_0059928c;
  uStack_64 = 0x599284;
  FUN_004052dc(&local_50,param_2,puVar1);
  return;
}

