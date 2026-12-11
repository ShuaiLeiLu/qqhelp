// rea decompile_all
// name: FUN_00424a88
// address: 0x424a88
// body: available
// range: 0x424a88-0x424b52 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x424aa5 (push 0x424b53 followed by fs-segment stack chaining); handler 0x424b53 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00424a88(undefined4 *param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18;
  undefined1 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_2c = &LAB_00424b53;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != 0) {
    for (local_8 = (char *)FUN_0040579c(param_2); (*local_8 == ' ' || (*local_8 == '['));
        local_8 = local_8 + 1) {
    }
    iVar2 = FUN_004244f4(*(undefined4 *)*param_1);
    local_10 = **(undefined4 **)(iVar2 + 1);
    FUN_00424a44(&local_8,&local_c);
    while (puVar1 = puStack_28, local_c != 0) {
      iVar2 = FUN_00424640(local_10,local_c);
      if (iVar2 < 0) {
        local_18 = local_c;
        local_14 = 0xb;
        FUN_004125d8(PTR_DAT_00423cbc,1,PTR_PTR_00786990,0,&local_18);
        FUN_00404c50();
      }
      FUN_00424a44(&local_8,&local_c);
    }
  }
  puStack_28 = puVar1;
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00424b5a;
  puStack_2c = (undefined1 *)0x424b52;
  FUN_004052dc(&local_c,uStack_30,puVar1);
  return;
}

