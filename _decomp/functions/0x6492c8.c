// rea decompile_all
// name: FUN_006492c8
// address: 0x6492c8
// body: available
// range: 0x6492c8-0x649362 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6492e0 (push 0x649363 followed by fs-segment stack chaining); handler 0x649363 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006492c8(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  uStack_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  local_18 = 0;
  puStack_24 = &LAB_00649363;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(param_1 + 0x68) == 0) {
    FUN_00647508(PTR_LAB_00786b64,&local_8);
    FUN_00407344(param_1 + 0x68,local_8,&LAB_00649370);
    puVar2 = puStack_20;
  }
  puStack_20 = puVar2;
  (**(code **)(**(int **)(param_1 + 0x68) + 0x24))();
  FUN_00407410();
  uVar3 = FUN_0041b448(&local_18);
  uVar4 = *(undefined4 *)(param_1 + 0x6c);
  piVar1 = *(int **)(param_1 + 0x68);
  (**(code **)(*piVar1 + 0x1c))();
  FUN_00407410();
  FUN_0041b874(param_1 + 0x78,&local_18);
  *in_FS_OFFSET = piVar1;
  FUN_0041b448(&local_18,piVar1,uVar4,&LAB_0064936a,uVar3);
  FUN_00407300(&local_8);
  return;
}

