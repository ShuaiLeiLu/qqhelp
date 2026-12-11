// rea decompile_all
// name: FUN_005c0d64
// address: 0x5c0d64
// body: available
// range: 0x5c0d64-0x5c0e00 inclusive
// range: 0x5c0e08-0x5c0e2c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c0d92 (push 0x5c0e2d followed by fs-segment stack chaining); handler 0x5c0e2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c0db3 (push 0x5c0e01 followed by fs-segment stack chaining); handler 0x5c0e01 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c0d64(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x5c0d7f;
  local_8 = param_3;
  FUN_00407374(param_3);
  puStack_1c = (undefined1 *)0x5c0d87;
  FUN_00407374(param_5);
  puStack_20 = &LAB_005c0e2d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (param_2 == 0) {
    puStack_28 = (undefined1 *)0x5c0e0f;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_4);
    puVar2 = puStack_1c;
    *in_FS_OFFSET = uStack_24;
    puStack_1c = &LAB_005c0e34;
    puStack_20 = (undefined1 *)0x5c0e24;
    FUN_00407300(&local_8,uStack_24,puVar2);
    puStack_20 = (undefined1 *)0x5c0e2c;
    FUN_00407300(&param_5);
    return;
  }
  puStack_28 = (undefined1 *)0x5c0da5;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_2c = &LAB_005c0e01;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0059577c(&local_8,2);
  FUN_00599dc4(local_c,param_2,local_8,param_5);
  FUN_0042bae8(local_c);
  FUN_005c0e40(param_1,local_c,0xffffffff);
  uVar1 = uStack_30;
  *in_FS_OFFSET = param_4;
  uStack_30 = 0x5c0e0f;
  FUN_00414340(&local_c,param_4,uVar1);
  return;
}

