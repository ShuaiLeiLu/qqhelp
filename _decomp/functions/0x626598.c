// rea decompile_all
// name: FUN_00626598
// address: 0x626598
// body: available
// range: 0x626598-0x62663f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6265b2 (push 0x626640 followed by fs-segment stack chaining); handler 0x626640 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00626598(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  int local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_2c = auStack_7 + 3;
  local_20 = 0;
  puStack_30 = &LAB_00626640;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = auStack_7 + 3;
  if ((param_1 != 0) && (iVar2 = WSAGetLastError(), puVar1 = puStack_2c, iVar2 != 0x2733)) {
    iVar3 = FUN_00407a64();
    if (*(int *)(iVar3 + 0x10) == 0) {
      FUN_00411c98(iVar2,&local_20);
      local_1c = local_20;
      local_18 = 0xb;
      local_10 = 0;
      local_8 = 0xb;
      local_14 = iVar2;
      local_c = param_2;
      FUN_004125d8(PTR_DAT_00625e54,1,PTR_PTR_00787344,2,&local_1c);
      FUN_00404c50();
      puVar1 = puStack_2c;
    }
    else {
      iVar3 = FUN_00407a64();
      (**(code **)(iVar3 + 0x10))(iVar2);
      puVar1 = puStack_2c;
    }
  }
  puStack_2c = puVar1;
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00626647;
  puStack_30 = (undefined1 *)0x62663f;
  FUN_004052dc(&local_20,uStack_34,puVar1);
  return;
}

