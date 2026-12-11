// rea decompile_all
// name: FUN_004a9b34
// address: 0x4a9b34
// body: available
// range: 0x4a9b34-0x4a9cb8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a9b64 (push 0x4a9cb9 followed by fs-segment stack chaining); handler 0x4a9cb9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a9b34(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  int local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_28 = 0;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  puStack_30 = (undefined1 *)0x4a9b54;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_34 = &LAB_004a9cb9;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0047a3f8(*(undefined4 *)PTR_DAT_007870d0,&local_c);
  FUN_0040d5f8(0xa026,&local_10);
  iVar2 = FUN_004058e0(local_10,local_c);
  if (iVar2 != 0) {
    FUN_0040d5f8(0xa025,&local_c);
  }
  if (DAT_00777a60 == (int *)0x0) {
    DAT_00777a60 = (int *)FUN_00472e74(PTR_PTR_004a98d0,1,*(undefined4 *)PTR_DAT_007870d0);
  }
  if (local_8 != 0) {
    FUN_0040565c(&local_8,3);
  }
  FUN_0045996c(DAT_00777a60[0xc1],(DAT_00777a60[0x12] - *(int *)(DAT_00777a60[0xc1] + 0x40)) + -0xb)
  ;
  local_24 = local_c;
  local_20 = 0xb;
  local_1c = local_8;
  local_18 = 0xb;
  FUN_004aaed8(0x17,&local_24,1,&local_14);
  FUN_0045a1e0(DAT_00777a60[0xc1],local_14);
  FUN_004aaebc(0,&local_28);
  FUN_0045a1e0(DAT_00777a60,local_28);
  FUN_0045a1e0(DAT_00777a60[0xbf],&DAT_004a9cdc);
  FUN_0045a1e0(DAT_00777a60[0xc0],&DAT_004a9cf0);
  FUN_00473c98(DAT_00777a60,
               *(int *)(DAT_00777a60[0xc1] + 0x44) + *(int *)(DAT_00777a60[0xc1] + 0x4c) +
               *(int *)(DAT_00777a60[0xbe] + 0x4c));
  (**(code **)(*DAT_00777a60 + 0xec))();
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_004a9cc0;
  puStack_34 = (undefined1 *)0x4a9cab;
  FUN_004052dc(&local_28,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x4a9cb8;
  FUN_00405300(&local_14,4);
  return;
}

