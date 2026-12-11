// rea decompile_all
// name: FUN_00429be4
// address: 0x429be4
// body: available
// range: 0x429be4-0x429c91 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x429c07 (push 0x429c92 followed by fs-segment stack chaining); handler 0x429c92 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00429be4(undefined4 *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  undefined1 local_10c [256];
  int local_c;
  undefined4 local_8;
  
  puStack_11c = local_10c + 0x108;
  local_8 = 0;
  local_c = 0;
  puStack_120 = &LAB_00429c92;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  FUN_004042fc(*param_1,local_10c);
  FUN_00405540(param_2,local_10c);
  iVar2 = FUN_004045b4(param_1);
  if (iVar2 != 0) {
    uVar3 = FUN_004045b4(param_1);
    FUN_004045b4(uVar3,&local_8);
    if (local_8 != 0) {
      FUN_00429cac(param_1,&local_c);
      if (local_c != 0) {
        FUN_0040565c(param_2,3);
      }
    }
  }
  puVar1 = puStack_11c;
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_00429c99;
  puStack_120 = (undefined1 *)0x429c91;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

