// rea decompile_all
// name: FUN_0061e44c
// address: 0x61e44c
// body: available
// range: 0x61e44c-0x61e53e inclusive
// range: 0x61e549-0x61e566 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61e475 (push 0x61e567 followed by fs-segment stack chaining); handler 0x61e567 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61e483 (push 0x61e53f followed by fs-segment stack chaining); handler 0x61e53f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061e44c(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  byte bVar1;
  undefined1 *puVar2;
  byte bVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  uint local_1c;
  undefined1 local_18;
  undefined4 local_14;
  byte *local_10;
  byte *local_c;
  undefined4 local_8;
  
  local_14 = 0;
  puStack_2c = (undefined1 *)0x61e467;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_30 = &LAB_0061e567;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  puStack_3c = &LAB_0061e53f;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_14,local_8);
  FUN_00407640(local_14,&local_8);
  iVar4 = FUN_0040559c(local_8);
  FUN_00405928(param_3,iVar4 * 3);
  local_c = (byte *)FUN_0040579c(local_8);
  local_10 = (byte *)FUN_0040579c(*param_3);
  while( true ) {
    bVar1 = *local_c;
    if (bVar1 == 0) break;
    bVar3 = bVar1 - 0x28;
    bVar5 = bVar3 < 0x57;
    if (bVar3 < 0x58) {
      bVar5 = ((byte)(&DAT_0061e578)[(int)(bVar3 & 0x7f) >> 3] >> (bVar3 & 7) & 1) != 0;
    }
    if (bVar5) {
      *local_10 = bVar1;
    }
    else if (bVar1 == 0x20) {
      *local_10 = 0x2b;
    }
    else {
      local_1c = (uint)bVar1;
      local_18 = 0;
      FUN_0040e0ec(local_10,3,s_____2x_0061e58c,0,&local_1c,6);
      local_10 = local_10 + 2;
    }
    local_10 = local_10 + 1;
    local_c = local_c + 1;
  }
  iVar4 = FUN_0040579c(*param_3);
  FUN_00405928(param_3,(int)local_10 - iVar4);
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = local_34;
  puStack_2c = &LAB_0061e56e;
  puStack_30 = (undefined1 *)0x61e55e;
  FUN_004059e8(&local_14,local_34,puVar2);
  puStack_30 = (undefined1 *)0x61e566;
  FUN_004052dc(&local_8);
  return;
}

