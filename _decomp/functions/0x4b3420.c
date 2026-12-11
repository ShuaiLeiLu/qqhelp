// rea decompile_all
// name: FUN_004b3420
// address: 0x4b3420
// body: available
// range: 0x4b3420-0x4b347a inclusive
// range: 0x4b34e2-0x4b34ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b3441 (push 0x4b3500 followed by fs-segment stack chaining); handler 0x4b3500 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b344f (push 0x4b347b followed by fs-segment stack chaining); handler 0x4b347b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b3420(IID *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  LPVOID *ppv;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20 [5];
  undefined4 local_c;
  IID *local_8;
  
  puStack_30 = (undefined1 *)(local_20 + 7);
  puStack_3c = (undefined1 *)(local_20 + 7);
  local_c = 0;
  local_20[0] = 0;
  puStack_34 = &LAB_004b3500;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  puStack_40 = &LAB_004b347b;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_8 = param_1;
  ppv = (LPVOID *)FUN_00407300(param_2);
  CoCreateInstance(local_8,(LPUNKNOWN)0x0,5,(IID *)&DAT_004b3510,ppv);
  FUN_004b3354();
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_44;
  *in_FS_OFFSET = local_38;
  puStack_30 = &LAB_004b3507;
  puStack_34 = (undefined1 *)0x4b34f7;
  FUN_004052dc(local_20,local_38,puVar1);
  puStack_34 = (undefined1 *)0x4b34ff;
  FUN_004052dc(&local_c);
  return;
}

