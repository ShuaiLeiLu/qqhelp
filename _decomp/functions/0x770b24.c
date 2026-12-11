// rea decompile_all
// name: FUN_00770b24
// address: 0x770b24
// body: available
// range: 0x770b24-0x770d8a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x770b4a (push 0x770d8b followed by fs-segment stack chaining); handler 0x770d8b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00770b24(int param_1,int param_2)

{
  undefined *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar1 = PTR_DAT_0078692c;
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 5;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_00770d8b;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == *(int *)(param_1 + 0x5c4)) {
    local_2c = 0x770b62;
    iVar3 = FUN_00505448(param_2);
    if (iVar3 == *(int *)(param_1 + 0x7bc)) {
      local_2c = 0x770b7e;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3c8),&DAT_00770da4);
      local_2c = *(undefined4 *)(*(int *)puVar1 + 0x3c);
      local_30 = *(undefined **)(*(int *)puVar1 + 0x38);
      FUN_0040d194(&local_8);
      local_2c = 0x770b9c;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3cc),local_8);
      local_2c = 0x770bac;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x490),&DAT_00770db4);
      local_2c = 0x770bbc;
      FUN_0040d0a8(*(undefined4 *)(*(int *)puVar1 + 0x98),&local_c);
      local_2c = 0x770bca;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x494),local_c);
      local_2c = 0x770bda;
      FUN_0040d0a8(*(undefined4 *)(*(int *)puVar1 + 0x84),&local_10);
      local_2c = 0x770be8;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3c4),local_10);
      local_2c = 0x770bf8;
      FUN_00492b14(*(undefined4 *)(param_1 + 0x4cc),*(undefined4 *)(*(int *)puVar1 + 0x70));
      local_2c = 0x770c08;
      FUN_00492b24(*(undefined4 *)(param_1 + 0x4cc),*(undefined4 *)(*(int *)puVar1 + 0x78));
      local_2c = *(undefined4 *)(*(int *)puVar1 + 0x7c);
      local_30 = *(undefined **)(*(int *)puVar1 + 0x78);
      FUN_0040d194((int)register0x00000010 + -0x14);
      local_30 = &DAT_00770dc4;
      FUN_0040d194((int)register0x00000010 + -0x18);
      FUN_0040565c(*(int *)(param_1 + 0x4cc) + 0x80,3);
      local_2c = 0x770c5f;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3d0),
                   *(undefined4 *)(*(int *)(param_1 + 0x4cc) + 0x80));
      puVar2 = local_20;
    }
    else {
      local_2c = 0x770c74;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3c8),&DAT_00770dd0);
      local_2c = *(undefined4 *)(*(int *)puVar1 + 0x34);
      local_30 = *(undefined **)(*(int *)puVar1 + 0x30);
      FUN_0040d194((int)register0x00000010 + -0x1c);
      local_2c = 0x770c92;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3cc),unaff_EDI);
      local_2c = 0x770ca2;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x490),&DAT_00770de0);
      local_2c = *(undefined4 *)(*(int *)puVar1 + 0x44);
      local_30 = *(undefined **)(*(int *)puVar1 + 0x40);
      FUN_0040d194(&local_20);
      local_2c = 0x770cc0;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x494),local_20);
      local_2c = 0x770ccd;
      FUN_0040d0a8(*(undefined4 *)(*(int *)puVar1 + 100),&local_24);
      local_2c = 0x770cdb;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3c4),local_24);
      local_2c = *(undefined4 *)(*(int *)puVar1 + 0x34);
      local_30 = *(undefined **)(*(int *)puVar1 + 0x30);
      FUN_0040d194(&local_28);
      local_2c = 0x770cf9;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3cc),local_28);
      local_2c = 0x770d09;
      FUN_00492b14(*(undefined4 *)(param_1 + 0x4cc),*(undefined4 *)(*(int *)puVar1 + 0x50));
      local_2c = 0x770d19;
      FUN_00492b24(*(undefined4 *)(param_1 + 0x4cc),*(undefined4 *)(*(int *)puVar1 + 0x58));
      local_2c = *(undefined4 *)(*(int *)puVar1 + 0x5c);
      local_30 = *(undefined **)(*(int *)puVar1 + 0x58);
      FUN_0040d194(&local_2c);
      local_30 = &DAT_00770dc4;
      FUN_0040d194(&local_30);
      FUN_0040565c(*(int *)(param_1 + 0x4cc) + 0x80,3);
      local_2c = 0x770d70;
      FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3d0),
                   *(undefined4 *)(*(int *)(param_1 + 0x4cc) + 0x80));
      puVar2 = local_20;
    }
  }
  local_20 = puVar2;
  puVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_00770d92;
  local_24 = (undefined1 *)0x770d8a;
  FUN_00405300(&local_30,0xb,puVar2);
  return;
}

