// rea decompile_all
// name: FUN_005021ac
// address: 0x5021ac
// body: available
// range: 0x5021ac-0x502261 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5021c9 (push 0x502262 followed by fs-segment stack chaining); handler 0x502262 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005021ac(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined1 local_14 [16];
  
  puStack_28 = local_14 + 0x10;
  local_18 = 0;
  puStack_2c = &LAB_00502262;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uVar4 = 0;
  puVar3 = local_14;
  uVar1 = FUN_005003cc(param_1,param_2,0,puVar3,0);
  FUN_00407b64(0,0,uVar1,puVar3,uVar4);
  if (*(char *)(param_1 + 0x1e3) == '\0') {
    uVar2 = 0x20;
  }
  else {
    uVar2 = 0x10;
  }
  uVar2 = uVar2 | 0x8440;
  FUN_0045a1b0(param_1,&local_18);
  uVar1 = local_18;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x198) + 0x4c));
  uVar4 = FUN_00436ed0();
  FUN_00510dcc(uVar4,uVar1,local_14,uVar2);
  uVar1 = FUN_0055aa68(local_14,0);
  param_2[1] = uVar1;
  uVar1 = FUN_0055aa54(local_14,0);
  puVar3 = puStack_28;
  *param_2 = uVar1;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00502269;
  puStack_2c = (undefined1 *)0x502261;
  FUN_004052dc(&local_18,uStack_30,puVar3);
  return;
}

