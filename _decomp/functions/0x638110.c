// rea decompile_all
// name: FUN_00638110
// address: 0x638110
// body: available
// range: 0x638110-0x63819c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63812c (push 0x63819d followed by fs-segment stack chaining); handler 0x63819d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00638110(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,
                 undefined4 param_5,undefined4 param_6,undefined1 param_7,undefined4 param_8,
                 undefined4 param_9,undefined1 param_10)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined1 *local_14;
  undefined1 local_10;
  undefined1 *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_34 = auStack_7 + 3;
  local_28 = 0;
  local_2c = 0;
  puStack_38 = &LAB_0063819d;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_24 = &param_10;
  local_20 = 3;
  FUN_00636704(param_1,&local_28);
  local_1c = local_28;
  local_18 = 0xb;
  local_14 = &param_7;
  local_10 = 3;
  local_c = &param_4;
  local_8 = 3;
  FUN_004077e0(PTR_PTR_007871c4,&local_2c);
  FUN_006341e0(local_2c,&local_24,3);
  puVar1 = puStack_38;
  *in_FS_OFFSET = 0;
  puStack_38 = &LAB_006381a4;
  uStack_3c = 0x63819c;
  FUN_00405300(&local_2c,2,puVar1);
  return;
}

