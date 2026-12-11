// rea decompile_all
// name: FUN_005d1d90
// address: 0x5d1d90
// body: available
// range: 0x5d1d90-0x5d1e7d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d1dad (push 0x5d1e7e followed by fs-segment stack chaining); handler 0x5d1e7e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005d1d90(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 unaff_EBX;
  int *in_FS_OFFSET;
  undefined4 *local_28;
  undefined4 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 - 4);
  local_10 = 4;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_005d1e7e;
  local_24 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = (undefined4 *)0x5d1dc3;
  FUN_004055e8(&local_8,DAT_007826c0,s_xml_ssleay32_dll_005d1e98);
  local_28 = (undefined4 *)0x5d1dd0;
  iVar1 = FUN_0041440c(local_8,0x8000);
  if (iVar1 == 0) {
    local_28 = (undefined4 *)0x5d1ded;
    FUN_004055e8(&local_c,DAT_007826c0,s_xml_libssl32_dll_005d1eb4);
    local_28 = (undefined4 *)0x5d1dfa;
    iVar1 = FUN_0041440c(local_c,0x8000);
    if (iVar1 == 0) {
      local_28 = (undefined4 *)0x5d1e05;
      puVar2 = (undefined1 *)GetLastError();
      local_28 = &local_10;
      FUN_004077e0(PTR_PTR_00786908,(int)register0x00000010 + -0x14);
      FUN_004055e8(&local_28,DAT_007826c0,s_xml_ssleay32_dll_005d1e98);
      local_24 = local_28;
      local_20 = (undefined1 *)CONCAT31(local_20._1_3_,0xb);
      local_1c = puVar2;
      FUN_00599008(unaff_EBX,&local_24,1);
      (**(code **)(*DAT_0078d2a8 + 0x38))(DAT_0078d2a8,local_10);
    }
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = (int)local_24;
  local_1c = &LAB_005d1e85;
  local_20 = (undefined1 *)0x5d1e70;
  FUN_004052dc(&local_28,local_24,puVar2);
  local_20 = (undefined1 *)0x5d1e7d;
  FUN_00405300((int)register0x00000010 + -0x14,4);
  return;
}

