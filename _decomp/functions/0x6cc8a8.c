// rea decompile_all
// name: FUN_006cc8a8
// address: 0x6cc8a8
// body: available
// range: 0x6cc8a8-0x6cc9a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cc8cf (push 0x6cc9a2 followed by fs-segment stack chaining); handler 0x6cc9a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006cc8a8(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  DWORD DVar2;
  DWORD DVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  iStack_24 = 0x6cc8c4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_28 = &LAB_006cc9a2;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  puVar5 = &local_10;
  uVar4 = 1;
  iStack_24 = (int)register0x00000010 + -4;
  FUN_00413aa4(local_8,&DAT_006cc9bc,0,puVar5,DAT_006cc9b0);
  FUN_00405374(&local_8,local_10);
  FUN_00405374(&local_c,&DAT_006cc9c8);
  DVar2 = GetTickCount();
  while( true ) {
    FUN_004056e8(local_c,&DAT_006cc9ec);
    if ((bool)uVar4) break;
    DVar3 = GetTickCount();
    if (499 < DVar3 - DVar2) break;
    FUN_00582b5c(local_8,&DAT_006cc9d4,&DAT_006cc9e0,&local_14,1,&DAT_006cc9d4);
    FUN_0040565c(&local_c,3);
    puVar5 = &local_18;
    uVar4 = 1;
    FUN_00413aa4(local_8,local_c,0,puVar5,DAT_006cc9b0);
    FUN_00405374(&local_8,local_18);
  }
  FUN_00405330(param_3,local_8);
  puVar1 = puStack_2c;
  *in_FS_OFFSET = (int)puVar5;
  puStack_2c = &LAB_006cc9a9;
  FUN_00405300(&local_18,5,puVar1);
  return;
}

