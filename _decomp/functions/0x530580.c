// rea decompile_all
// name: FUN_00530580
// address: 0x530580
// body: available
// range: 0x530580-0x53064f inclusive
// range: 0x530670-0x53067c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5305db (push 0x530650 followed by fs-segment stack chaining); handler 0x530650 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00530580(int param_1,undefined1 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar4;
  undefined4 uVar5;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 local_20 [16];
  int *local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  piVar1 = *(int **)(*(int *)(param_1 + 0xc0) + 0x4c);
  if (piVar1 == (int *)0x0) {
    return 0;
  }
  puStack_28 = (undefined1 *)0x5305b2;
  local_9 = param_2;
  local_8 = param_1;
  puStack_28 = (undefined1 *)(**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
  puStack_2c = (undefined1 *)0x5305ba;
  uVar2 = (**(code **)(*piVar1 + 0x2c))();
  puVar4 = puStack_28;
  puStack_28 = (undefined1 *)0x5305c0;
  local_10 = (int *)FUN_00515d88(uVar2,puVar4);
  puStack_28 = (undefined1 *)0x5305cb;
  FUN_0043b8dc(local_10);
  puStack_28 = (undefined1 *)0x5305d0;
  FUN_004369bc();
  puStack_2c = &LAB_00530650;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = local_20 + 0x1c;
  FUN_00517f10(local_10,*(undefined4 *)(local_8 + 0x264),0,local_8,0);
  if (*(int *)(local_8 + 0x280) == 0) {
    uVar5 = 0x1fffffff;
    uVar2 = (**(code **)(*local_10 + 0x20))();
    puVar4 = local_20;
    uVar3 = (**(code **)(*local_10 + 0x2c))();
    FUN_00407b64(0,0,uVar3,puVar4,uVar2);
    FUN_00523bc4(local_10,local_20,0xff,uVar5);
  }
  puVar4 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &DAT_00530657;
  puStack_2c = (undefined1 *)0x53064a;
  FUN_0043b8dc(local_10,uStack_30,puVar4);
  puStack_2c = (undefined1 *)0x53064f;
  uVar2 = FUN_00436da4();
  return uVar2;
}

