// rea decompile_all
// name: FUN_005e05b4
// address: 0x5e05b4
// body: available
// range: 0x5e05b4-0x5e0654 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e05d6 (push 0x5e0672 followed by fs-segment stack chaining); handler 0x5e0672 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e05f0 (push 0x5e0655 followed by fs-segment stack chaining); handler 0x5e0655 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e05b4(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined1 local_10 [3];
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x5e05cb;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_1c = &LAB_005e0672;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_d = (undefined1)local_8[0x4b];
  puStack_28 = &LAB_005e0655;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = local_10 + 0xc;
  puStack_18 = local_10 + 0xc;
  if ((*(byte *)((int)local_8 + 0x139) & 2) == 0) {
    puStack_24 = local_10 + 0xc;
    puStack_18 = local_10 + 0xc;
    cVar1 = (**(code **)(*local_8 + 100))();
    if (cVar1 != '\0') {
      FUN_005afdf8(local_8);
    }
    *(undefined1 *)(local_8 + 0x4b) = 0;
  }
  uVar2 = 0xffffffff;
  (**(code **)(*local_8 + 0xa4))(local_8,&DAT_005e0688,local_c,0xffffffff,local_10,param_4,param_3);
  *in_FS_OFFSET = uVar2;
  *(undefined1 *)(local_8 + 0x4b) = local_d;
  return;
}

