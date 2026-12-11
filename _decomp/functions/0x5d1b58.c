// rea decompile_all
// name: FUN_005d1b58
// address: 0x5d1b58
// body: available
// range: 0x5d1b58-0x5d1c89 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d1b81 (push 0x5d1c8a followed by fs-segment stack chaining); handler 0x5d1c8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005d1b58(undefined4 param_1,undefined4 param_2,char param_3)

{
  undefined1 *puVar1;
  DWORD DVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  DWORD local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_2c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_40 = &LAB_005d1c8a;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_8 = param_2;
  local_c = FUN_00597548(DAT_0078269c,param_1);
  if (local_c == 0) {
    if (param_3 != '\0') {
      DVar2 = GetLastError();
      if (DVar2 != 0x7f) {
        puVar3 = &local_10;
        FUN_004077e0(PTR_PTR_00786d54,&local_14);
        local_20 = 0xb;
        local_18 = 0;
        local_24 = param_1;
        local_1c = DVar2;
        FUN_00599008(local_14,&local_24,1,puVar3);
        (**(code **)(*DAT_0078d2a8 + 0x38))(DAT_0078d2a8,local_10);
        goto LAB_005d1c62;
      }
    }
    local_c = FUN_00597548(DAT_0078269c,local_8);
    if ((local_c == 0) && (param_3 != '\0')) {
      DVar2 = GetLastError();
      if (DVar2 == 0x7f) {
        (**(code **)(*DAT_0078d2a8 + 0x38))(DAT_0078d2a8,param_1);
      }
      else {
        puVar3 = &local_28;
        FUN_004077e0(PTR_PTR_00786d54,&local_2c);
        local_24 = local_8;
        local_20 = 0xb;
        local_18 = 0;
        local_1c = DVar2;
        FUN_00599008(local_2c,&local_24,1,puVar3);
        (**(code **)(*DAT_0078d2a8 + 0x38))(DAT_0078d2a8,local_28);
      }
    }
  }
LAB_005d1c62:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_005d1c91;
  puStack_40 = (undefined1 *)0x5d1c7c;
  FUN_00405300(&local_2c,2,puVar1);
  puStack_40 = (undefined1 *)0x5d1c89;
  FUN_00405300(&local_14,2);
  return;
}

