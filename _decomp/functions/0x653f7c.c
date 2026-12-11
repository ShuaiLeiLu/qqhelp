// rea decompile_all
// name: FUN_00653f7c
// address: 0x653f7c
// body: available
// range: 0x653f7c-0x654048 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x653f96 (push 0x654049 followed by fs-segment stack chaining); handler 0x654049 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00653f7c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  short sVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  local_1c = 0;
  puStack_2c = &LAB_00654049;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  (**(code **)(**(int **)(param_1 + 0x18) + 0x238))
            (*(int **)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x14),param_1 + 0x38);
  cVar2 = FUN_00421a34(param_1 + 0x38);
  if (cVar2 == '\0') {
    sVar3 = FUN_00421980(param_1 + 0x38);
    if (sVar3 == 8) {
      FUN_0041eae4(&local_8,param_1 + 0x38);
      FUN_0041fb9c(param_1 + 0x38,local_8);
      FUN_0041eae4(&local_c,param_1 + 0x38);
      FUN_0040559c(local_c);
      FUN_0042bb4c(param_1);
    }
    else {
      FUN_00421df8(param_1 + 0x38,1);
      FUN_0042bb4c(param_1);
    }
    FUN_00423834(&local_1c);
    FUN_0041b874(param_1 + 0x38,&local_1c);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = 1;
  puStack_2c = &LAB_00654050;
  uStack_30 = 0x65403b;
  FUN_0041b448(&local_1c,1,puVar1);
  uStack_30 = 0x654048;
  FUN_00405300(&local_c,2);
  return;
}

