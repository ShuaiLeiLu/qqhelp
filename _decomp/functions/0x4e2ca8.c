// rea decompile_all
// name: FUN_004e2ca8
// address: 0x4e2ca8
// body: available
// range: 0x4e2ca8-0x4e2d78 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e2cdc (push 0x4e2d79 followed by fs-segment stack chaining); handler 0x4e2d79 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e2ca8(int *param_1,char param_2,undefined4 param_3,undefined1 param_4,undefined1 param_5
                 ,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_24;
  undefined1 local_20 [4];
  undefined1 local_1c;
  undefined1 local_1b;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_40 = (undefined1 *)0x4e2cbc;
    param_1 = (int *)FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_40 = (undefined1 *)0x4e2cd1;
  FUN_00405e38(&local_24,PTR_DAT_004d4a90);
  puStack_44 = &LAB_004e2d79;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  *(undefined1 *)((int)param_1 + 0xc9) = param_4;
  puStack_40 = local_20 + 0x1c;
  FUN_00405374(local_20,param_6);
  local_c = 0xffffffff;
  local_14 = 0xffffffff;
  local_10 = 0xffffffff;
  local_18 = 0xffffffff;
  local_1b = 1;
  local_1c = 1;
  local_24 = 0;
  uVar1 = CONCAT31((int3)((uint)&local_24 >> 8),param_5);
  (**(code **)(*param_1 + 4))(param_1,0,param_3,uVar1,&local_24,param_7,param_8);
  if (*(char *)((int)param_1 + 0xc9) == '\0') {
    SetWindowPos((HWND)param_1[0x15],(HWND)0x0,0,0,param_1[7] + 1,param_1[8],0x726);
  }
  *in_FS_OFFSET = uVar1;
  FUN_00405f08(&local_24,PTR_DAT_004d4a90,param_7,&LAB_004e2d80);
  return;
}

