// rea decompile_all
// name: FUN_005a5d6c
// address: 0x5a5d6c
// body: available
// range: 0x5a5d6c-0x5a5e36 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a5d9f (push 0x5a5e37 followed by fs-segment stack chaining); handler 0x5a5e37 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a5d6c(int param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  puStack_1c = (undefined1 *)0x5a5d8c;
  local_8 = param_3;
  FUN_00407374(param_3);
  puStack_1c = (undefined1 *)0x5a5d94;
  FUN_00407374(param_5);
  puStack_20 = &LAB_005a5e37;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (param_2 < 0) {
    param_2 = *(int *)(param_1 + 0x20);
  }
  if (param_2 < 1) {
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_4);
  }
  else {
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    if (local_8 == 0) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00407318(&local_8,*(undefined4 *)(param_1 + 8));
      FUN_0059577c(&local_8,0);
    }
    if (param_5 == 0) {
      FUN_00407318(&param_5,*(undefined4 *)(param_1 + 0xc));
      FUN_0059577c(&param_5,1);
    }
    FUN_005a5e48(param_1,&local_c,param_2,0xffffffff,1);
    FUN_00599b04(local_c,local_8,param_5,param_4);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005a5e3e;
  puStack_20 = (undefined1 *)0x5a5e26;
  FUN_00406b60(&local_c,PTR_DAT_005952f4,puVar1);
  puStack_20 = (undefined1 *)0x5a5e2e;
  FUN_00407300(&local_8);
  puStack_20 = (undefined1 *)0x5a5e36;
  FUN_00407300(&param_5);
  return;
}

