// rea decompile_all
// name: FUN_006e5bd0
// address: 0x6e5bd0
// body: available
// range: 0x6e5bd0-0x6e5c5e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e5bf1 (push 0x6e5c5f followed by fs-segment stack chaining); handler 0x6e5c5f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e5bd0(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  _SHFILEOPSTRUCTA local_26;
  undefined4 local_8;
  
  local_2c = 0;
  puStack_30 = (undefined1 *)0x6e5be6;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_34 = &LAB_006e5c5f;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00403aac(&local_26,0x1e,0);
  local_26.hwnd = (HWND)0x0;
  local_26.wFunc = 3;
  FUN_004055e8(&local_2c,local_8,&DAT_006e5c74);
  local_26.pFrom = (LPCSTR)FUN_0040579c(local_2c);
  local_26.pTo = &DAT_006e5c78;
  local_26.fFlags = 0x14;
  SHFileOperationA(&local_26);
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_006e5c66;
  puStack_34 = (undefined1 *)0x6e5c56;
  FUN_004052dc(&local_2c,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x6e5c5e;
  FUN_004052dc(&local_8);
  return;
}

