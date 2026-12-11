// rea decompile_all
// name: FUN_005a42ac
// address: 0x5a42ac
// body: available
// range: 0x5a42ac-0x5a4356 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a42ce (push 0x5a4357 followed by fs-segment stack chaining); handler 0x5a4357 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a42ac(int param_1,uint param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_8 = 0;
  puStack_28 = &LAB_005a4357;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(short *)(param_1 + 0x32) != 0) {
    if (param_4 == -1) {
      local_10 = 0;
      local_c = 0xb;
      puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00599008(*(undefined4 *)(&DAT_0077f7e4 + (param_2 & 0xff) * 4),&local_10,0,&local_8);
      (**(code **)(param_1 + 0x30))(*(undefined4 *)(param_1 + 0x34),param_1,param_2,local_8);
      puVar1 = puStack_24;
    }
    else {
      FUN_00599008(*(undefined4 *)(&DAT_0077f7e4 + (param_2 & 0xff) * 4),param_3,param_4,&local_14);
      (**(code **)(param_1 + 0x30))(*(undefined4 *)(param_1 + 0x34),param_1,param_2,local_14);
      puVar1 = puStack_24;
    }
  }
  puStack_24 = puVar1;
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005a435e;
  puStack_28 = (undefined1 *)0x5a434e;
  FUN_004052dc(&local_14,uStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x5a4356;
  FUN_004052dc(&local_8);
  return;
}

