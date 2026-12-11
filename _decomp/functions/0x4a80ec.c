// rea decompile_all
// name: FUN_004a80ec
// address: 0x4a80ec
// body: available
// range: 0x4a80ec-0x4a826d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a8138 (push 0x4a826e followed by fs-segment stack chaining); handler 0x4a826e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a80ec(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,uint param_5
                 ,uint param_6,undefined1 *param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  char cVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 local_2c [8];
  undefined1 local_24 [8];
  undefined1 local_1c [4];
  uint *local_18;
  undefined1 local_14 [8];
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)0x4a8111;
  local_c = param_3;
  local_8 = param_1;
  FUN_00405e38(local_14,PTR_LAB_004a5d10);
  puStack_3c = (undefined1 *)0x4a811f;
  FUN_00405e38(local_1c,PTR_LAB_004a5d10);
  puStack_3c = (undefined1 *)0x4a812d;
  FUN_00405e38(local_24,PTR_LAB_004a5d10);
  puStack_40 = &LAB_004a826e;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = local_14 + 0x10;
  FUN_004a7e30(local_8,local_1c,param_6,param_4,param_5);
  FUN_004a7eec(local_1c,local_c,local_14,param_4,param_5,param_6);
  FUN_004a6f5c(local_14,param_2,local_24);
  FUN_004a671c(local_1c);
  FUN_004a6800(local_24,local_8,local_1c);
  FUN_004a671c(local_24);
  FUN_00406a60(local_18,PTR_DAT_004a5cf0,param_6 - 1,param_7 + 4,(*local_18 - param_6) + 2);
  *param_7 = 1;
  uVar2 = local_18[1];
  uVar3 = *local_18;
  uVar1 = uVar3 - param_6;
  piVar4 = *(int **)(param_7 + 4);
  *piVar4 = uVar1 + 1;
  piVar4[1] = ((uVar2 - ((int)param_6 >> 0x1f)) - (uint)(uVar3 < param_6)) +
              (uint)(0xfffffffe < uVar1);
  FUN_004a671c(local_1c);
  if ((param_5 >> 0x1e == 0) && (param_4 >> 0x1e == 0 && (param_5 & 0x3fffffff) == 0)) {
    FUN_004a6c6c(param_7,local_2c);
  }
  else {
    FUN_004a6dac(param_7);
  }
  cVar5 = FUN_004a6730(param_7,param_2);
  if (cVar5 != '\x01') {
    FUN_004a6df8(param_7,param_2);
  }
  FUN_004a671c(local_1c);
  FUN_004a671c(local_14);
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004a8275;
  puStack_40 = (undefined1 *)0x4a826d;
  FUN_00405f54(local_24,PTR_LAB_004a5d10,3);
  return;
}

