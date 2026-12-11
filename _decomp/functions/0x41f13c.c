// rea decompile_all
// name: FUN_0041f13c
// address: 0x41f13c
// body: available
// range: 0x41f13c-0x41f1d6 inclusive
// range: 0x41f1de-0x41f1f3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41f163 (push 0x41f1f4 followed by fs-segment stack chaining); handler 0x41f1f4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41f18e (push 0x41f1d7 followed by fs-segment stack chaining); handler 0x41f1d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f13c(undefined2 *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar2;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_24;
  VARIANTARG local_20;
  int *local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = 0;
  }
  puStack_30 = &LAB_0041f1f4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_2;
  local_9 = FUN_0042368c(*param_1,&local_10);
  puVar1 = puStack_2c;
  if (local_9 == '\0') {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = &LAB_0041f1fb;
    puStack_30 = (undefined1 *)0x41f1f3;
    FUN_004059e8(&local_24,uStack_34,puVar1);
    return;
  }
  puStack_3c = (undefined1 *)0x41f183;
  VariantInit(&local_20);
  puStack_3c = &LAB_0041f1d7;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  (**(code **)(*local_10 + 0x1c))(local_10,&local_20,param_1);
  puVar2 = local_8;
  FUN_00405b38(&local_24,local_20.n1._8_4_);
  FUN_00405d34(local_24,1,0x7fffffff,puVar2);
  puVar1 = puStack_3c;
  *in_FS_OFFSET = 8;
  puStack_3c = (undefined1 *)0x41f1de;
  uStack_40 = 0x41f1d6;
  FUN_0041b434(&local_20,8,puVar1);
  return;
}

