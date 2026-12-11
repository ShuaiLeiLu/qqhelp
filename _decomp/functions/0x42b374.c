// rea decompile_all
// name: FUN_0042b374
// address: 0x42b374
// body: available
// range: 0x42b374-0x42b40d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42b391 (push 0x42b40e followed by fs-segment stack chaining); handler 0x42b40e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042b374(int *param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_0042b40e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (param_3 == 0) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (-1 < param_2) {
      (**(code **)(*param_1 + 0x48))(param_1,param_2);
      puVar1 = puStack_20;
    }
  }
  else {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    if (param_2 < 0) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      param_2 = (**(code **)(*param_1 + 0x38))(param_1,0);
    }
    FUN_0042a698(param_1,param_2,&local_c);
    uVar3 = local_c;
    uVar2 = FUN_0042b2b0(param_1);
    FUN_004054c4(&local_10,uVar2);
    uVar2 = local_10;
    FUN_0040565c(&local_8,3);
    (**(code **)(*param_1 + 0x20))(param_1,param_2,local_8,param_3,uVar2,uVar3);
    puVar1 = puStack_20;
  }
  puStack_20 = puVar1;
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0042b415;
  puStack_24 = (undefined1 *)0x42b40d;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

