// rea decompile_all
// name: FUN_006ed958
// address: 0x6ed958
// body: available
// range: 0x6ed958-0x6ed9bf inclusive
// range: 0x6ed9ca-0x6ed9f2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ed989 (push 0x6ed9f3 followed by fs-segment stack chaining); handler 0x6ed9f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ed997 (push 0x6ed9c0 followed by fs-segment stack chaining); handler 0x6ed9c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ed958(int param_1,char param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_9 = 0;
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x6ed96d;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
    local_9 = extraout_DL;
  }
  puStack_30 = (undefined1 *)0x6ed97e;
  local_10 = param_3;
  local_8 = param_1;
  FUN_00407374(param_3);
  puStack_34 = &LAB_006ed9f3;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_40 = &LAB_006ed9c0;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  *(undefined4 *)(local_8 + 0xb8) = 0;
  *(undefined4 *)(local_8 + 0xbc) = 0;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_006f0ecc(local_8,local_10);
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = (undefined1 *)0x6ed9d2;
  FUN_00407300(&local_10,uStack_44,puVar1);
  puVar1 = puStack_30;
  *(undefined4 *)(local_8 + 0xe0) = 0;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_006ed9fa;
  puStack_34 = (undefined1 *)0x6ed9f2;
  FUN_00407300(&local_10,uStack_38,puVar1);
  return;
}

