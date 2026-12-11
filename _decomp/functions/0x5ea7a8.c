// rea decompile_all
// name: FUN_005ea7a8
// address: 0x5ea7a8
// body: available
// range: 0x5ea7a8-0x5ea84a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ea7cd (push 0x5ea84b followed by fs-segment stack chaining); handler 0x5ea84b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ea7a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_c = (int *)0x0;
  local_10 = 0;
  puStack_1c = (undefined1 *)0x5ea7c2;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_20 = &LAB_005ea84b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005ea07c(param_1,local_8,&local_c);
  cVar2 = FUN_005e5b5c(local_c);
  if (cVar2 != '\0') {
    if (cVar2 == '\x01') {
      (**(code **)(*local_c + 0x7c))();
    }
    else if (*(int *)(param_4 + 0xc) != 0) {
      FUN_00405b38(&local_10,param_1);
      (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),0,local_10);
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005ea852;
  puStack_20 = (undefined1 *)0x5ea837;
  FUN_004059e8(&local_10,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x5ea84a;
  FUN_00405f54(&local_c,PTR_DAT_005e53f8,2);
  return;
}

