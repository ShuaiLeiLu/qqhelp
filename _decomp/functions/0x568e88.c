// rea decompile_all
// name: FUN_00568e88
// address: 0x568e88
// body: available
// range: 0x568e88-0x568f52 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x568e9e (push 0x568f53 followed by fs-segment stack chaining); handler 0x568f53 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00568e88(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_1c = &LAB_00568f53;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (((*(char *)(param_1 + 0x3c) != '\0') &&
      (puVar1 = (undefined1 *)((int)register0x00000010 + -4), (*(byte *)(param_1 + 0x1c) & 1) == 0))
     && (puVar1 = (undefined1 *)((int)register0x00000010 + -4), (*(byte *)(param_1 + 0x1c) & 2) == 0
        )) {
    *PTR_PTR_00787760 = 1;
    FUN_0055b2f4(*(undefined4 *)(param_1 + 0x38),&local_c);
    FUN_0040565c(&local_8,4);
    cVar2 = FUN_0040d7ec(local_8);
    *(char *)(param_1 + 0x7a84) = cVar2;
    if (cVar2 == '\0') {
      FUN_00567d18(param_1);
    }
    else {
      FUN_0056832c(param_1);
    }
    if (*(short *)(param_1 + 0x4a) != 0) {
      (**(code **)(param_1 + 0x48))(*(undefined4 *)(param_1 + 0x4c),param_1);
    }
    *PTR_PTR_00787760 = 0;
    puVar1 = puStack_18;
    if (*(char *)(param_1 + 200) == '\0') {
      FUN_005604a4(param_1,1);
      puVar1 = puStack_18;
    }
  }
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00568f5a;
  puStack_1c = (undefined1 *)0x568f52;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

