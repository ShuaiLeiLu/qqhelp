// rea decompile_all
// name: FUN_005c4890
// address: 0x5c4890
// body: available
// range: 0x5c4890-0x5c4938 inclusive
// range: 0x5c4940-0x5c4962 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c48b9 (push 0x5c4963 followed by fs-segment stack chaining); handler 0x5c4963 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c48ef (push 0x5c4939 followed by fs-segment stack chaining); handler 0x5c4939 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c4890(int param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  undefined1 *puVar2;
  int *in_FS_OFFSET;
  int iStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  int *piStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  iStack_20 = 0x5c48ae;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_24 = &LAB_005c4963;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uStack_2c = *(undefined4 *)(param_1 + 0x38);
  piStack_30 = &local_10;
  iStack_34 = 0x5c48d6;
  iStack_20 = (int)register0x00000010 + -4;
  FUN_005b56d8(local_8,&DAT_005c4984,&DAT_005c4978);
  puVar2 = puStack_28;
  if (local_10 == 0) {
    *in_FS_OFFSET = (int)piStack_30;
    puStack_28 = &LAB_005c496a;
    uStack_2c = 0x5c495a;
    FUN_00405300(&local_18,3,puVar2);
    uStack_2c = 0x5c4962;
    FUN_004052dc(&local_8);
    return;
  }
  iStack_34 = 0x5c48e4;
  FUN_0042a12c(local_c);
  puStack_38 = &LAB_005c4939;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  iStack_34 = (int)register0x00000010 + -4;
  do {
    FUN_00597884(&local_10,&DAT_005c4990,1,&local_18,1);
    FUN_0040cb5c(local_18,&local_14);
    (**(code **)(*local_c + 0x38))(local_c,local_14);
    iVar1 = iStack_34;
  } while (local_10 != 0);
  *in_FS_OFFSET = iStack_3c;
  iStack_34 = 0x5c4940;
  puStack_38 = (undefined1 *)0x5c4938;
  FUN_0042a1e8(local_c,iStack_3c,iVar1);
  return;
}

