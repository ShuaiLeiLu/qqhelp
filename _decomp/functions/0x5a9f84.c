// rea decompile_all
// name: FUN_005a9f84
// address: 0x5a9f84
// body: available
// range: 0x5a9f84-0x5aa056 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a9fa0 (push 0x5aa092 followed by fs-segment stack chaining); handler 0x5aa092 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a9fc6 (push 0x5aa075 followed by fs-segment stack chaining); handler 0x5aa075 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5aa01e (push 0x5aa057 followed by fs-segment stack chaining); handler 0x5aa057 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a9f84(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  UINT local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  puStack_30 = &LAB_005aa092;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_c = 0xffffffff;
  local_8 = 0xffffffff;
  puStack_3c = (undefined1 *)0x5a9fb8;
  local_14 = SetErrorMode(1);
  puStack_3c = &LAB_005aa075;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined4 *)0x5a9fd0;
  cVar2 = FUN_0040d7ec(param_2);
  if (cVar2 == '\0') {
    local_18 = 0xb;
    puStack_44 = &local_1c;
    puStack_48 = (undefined1 *)0x0;
    puStack_4c = (undefined1 *)0x5a9fee;
    local_1c = param_2;
    FUN_004077e0(PTR_PTR_00786b60,&local_20);
    puStack_4c = (undefined1 *)0x5a9ffd;
    FUN_0041251c(PTR_PTR_005a6dac,1,local_20);
    puStack_4c = (undefined1 *)0x5aa002;
    FUN_00404c50();
  }
  puStack_44 = (undefined4 *)0x5aa010;
  local_10 = (undefined4 *)FUN_00597618(PTR_PTR_00595380,1,param_2);
  puStack_48 = &LAB_005aa057;
  puStack_4c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_4c;
  uVar3 = 0;
  puStack_44 = (undefined4 *)((int)register0x00000010 + -4);
  (**(code **)(*param_1 + 0xa0))(param_1,local_10,0,0,0);
  local_c = (**(code **)*local_10)();
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uVar3;
  puStack_4c = &LAB_005aa05e;
  FUN_00414340(&local_10,uVar3,puVar1);
  return;
}

