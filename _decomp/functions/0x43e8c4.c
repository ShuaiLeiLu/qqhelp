// rea decompile_all
// name: FUN_0043e8c4
// address: 0x43e8c4
// body: available
// range: 0x43e8c4-0x43e98d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43e8e6 (push 0x43e98e followed by fs-segment stack chaining); handler 0x43e98e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043e8c4(byte param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  LPCSTR lpProcName;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  FARPROC local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x43e8db;
  local_8 = param_3;
  FUN_0040578c(param_3);
  puStack_1c = &LAB_0043e98e;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if ((&DAT_0078ace4)[param_1] == '\0') {
    if (DAT_0078ace0 == (HMODULE)0x0) {
      local_c = (FARPROC)0x0;
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    }
    else {
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      if (((param_1 == 0) &&
          (puStack_18 = (undefined1 *)((int)register0x00000010 + -4), DAT_0078acec == '\0')) &&
         (puStack_18 = (undefined1 *)((int)register0x00000010 + -4),
         DAT_0078accc = FUN_0043e8c4(4,DAT_0078accc,s_GetMonitorInfoA_0043e9a8),
         DAT_0078acec == '\0')) {
        FUN_004052dc(&local_8);
      }
      lpProcName = (LPCSTR)FUN_0040579c(local_8);
      local_c = GetProcAddress(DAT_0078ace0,lpProcName);
    }
    if ((local_c != (FARPROC)0x0) && (param_1 != 0)) {
      DAT_0078acec = '\x01';
    }
    (&DAT_0078ace4)[param_1] = 1;
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0043e995;
  puStack_1c = (undefined1 *)0x43e98d;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

