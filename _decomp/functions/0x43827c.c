// rea decompile_all
// name: FUN_0043827c
// address: 0x43827c
// body: available
// range: 0x43827c-0x438440 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4382c3 (push 0x438468 followed by fs-segment stack chaining); handler 0x438468 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x438305 (push 0x438441 followed by fs-segment stack chaining); handler 0x438441 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043827c(int *param_1,HICON param_2,char param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 uStack_6c;
  undefined1 local_58;
  undefined1 local_57;
  short local_56;
  int local_50;
  undefined4 local_4c;
  ICONINFO local_48;
  int local_34;
  undefined1 local_2e [2];
  undefined2 local_2c;
  undefined2 local_2a;
  undefined4 local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  char local_5;
  
  local_5 = param_3;
  FUN_00403aac(local_2e,6,0);
  FUN_00403aac(&local_58,0x10,0);
  uStack_6c = 0x4382b3;
  GetIconInfo(param_2,&local_48);
  FUN_00438270();
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_70 = (undefined1 *)0x2;
  puStack_74 = (undefined1 *)0x4382d6;
  FUN_0043813c(local_48.hbmMask,&local_c,&local_14);
  puStack_70 = (undefined1 *)0x10;
  puStack_74 = (undefined1 *)0x4382e6;
  FUN_0043813c(local_48.hbmColor,&local_10,&local_18);
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  local_28 = 0;
  puStack_74 = &LAB_00438441;
  uStack_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_78;
  puStack_70 = local_2e + 0x2a;
  local_1c = FUN_0040c77c(local_c);
  local_20 = FUN_0040c77c(local_14);
  local_24 = FUN_0040c77c(local_10);
  local_28 = FUN_0040c77c(local_18);
  uVar2 = 2;
  FUN_004381a8(local_48.hbmMask,0,local_1c,2,local_20);
  uVar1 = 0x10;
  FUN_004381a8(local_48.hbmColor,0,local_24,0x10,local_28);
  if (local_5 != '\0') {
    local_34 = local_10 + 0x16 + local_18 + local_14;
    (**(code **)(*param_1 + 0x10))(param_1,&local_34,4);
  }
  local_2c = 1;
  local_2a = 1;
  (**(code **)(*param_1 + 0x10))(param_1,local_2e,6);
  local_58 = *(undefined1 *)(local_24 + 4);
  local_57 = *(undefined1 *)(local_24 + 8);
  local_56 = *(short *)(local_24 + 0xc) * *(short *)(local_24 + 0xe);
  local_50 = local_10 + local_18 + local_14;
  local_4c = 0x16;
  (**(code **)(*param_1 + 0x10))(param_1,&local_58,0x10);
  *(int *)(local_24 + 8) = *(int *)(local_24 + 8) + *(int *)(local_24 + 8);
  (**(code **)(*param_1 + 0x10))(param_1,local_24,local_10);
  (**(code **)(*param_1 + 0x10))(param_1,local_28,local_18);
  (**(code **)(*param_1 + 0x10))(param_1,local_20,local_14);
  *in_FS_OFFSET = uVar1;
  FUN_00402f10(local_24,local_10,uVar2,&LAB_00438448);
  FUN_00402f10(local_28,local_18);
  FUN_00402f10(local_1c,local_c);
  FUN_00402f10(local_20,local_14);
  return;
}

