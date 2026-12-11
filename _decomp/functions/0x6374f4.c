// rea decompile_all
// name: FUN_006374f4
// address: 0x6374f4
// body: available
// range: 0x6374f4-0x6375ae inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x637513 (push 0x6375af followed by fs-segment stack chaining); handler 0x6375af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006374f4(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_20 = auStack_7 + 3;
  local_10 = 0;
  local_14 = 0;
  puStack_24 = &LAB_006375af;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (((param_2 != '\0') &&
      (((*(int *)(param_1 + 100) == 0 || (*(int *)(param_1 + 0x6c) == 0)) ||
       (*(int *)(param_1 + 0x70) == 0)))) || (puVar1 = auStack_7 + 3, *(int *)(param_1 + 0x68) == 0)
     ) {
    uStack_2c = 0;
    FUN_00636704(param_1,&local_10);
    local_c = local_10;
    local_8 = 0xb;
    FUN_004077e0(PTR_PTR_007873fc,&local_14);
    FUN_006341e0(local_14,&local_c,0);
    puVar1 = puStack_20;
  }
  puStack_20 = puVar1;
  FUN_00635c18(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x68));
  if (param_2 != '\0') {
    FUN_0063f524(*(undefined4 *)(param_1 + 100));
    FUN_00635c18(*(undefined4 *)(*(int *)(param_1 + 100) + 0x30),*(undefined4 *)(param_1 + 0x6c));
    FUN_00640668(*(undefined4 *)(param_1 + 100),*(undefined4 *)(param_1 + 0x70));
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_006375b6;
  uStack_28 = 0x6375ae;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

