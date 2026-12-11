// rea decompile_all
// name: FUN_004a61fc
// address: 0x4a61fc
// body: available
// range: 0x4a61fc-0x4a6298 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a622e (push 0x4a6299 followed by fs-segment stack chaining); handler 0x4a6299 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a61fc(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_420;
  undefined1 *puStack_41c;
  undefined1 *puStack_418;
  undefined4 local_408 [256];
  int local_8;
  
  puStack_418 = (undefined1 *)0x4a6223;
  local_8 = param_1;
  FUN_00405e68(local_408,PTR_DAT_00401144,0x100);
  puStack_41c = &LAB_004a6299;
  uStack_420 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_420;
  puStack_418 = (undefined1 *)(local_408 + 0x101);
  FUN_004052dc(param_2);
  FUN_004a5e04(local_408,0xff);
  iVar1 = FUN_0040559c(local_8);
  if (0 < iVar1) {
    iVar2 = 1;
    do {
      FUN_004055a4(param_2,local_408[*(byte *)(local_8 + -1 + iVar2)]);
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_420;
  puStack_418 = &LAB_004a62a0;
  puStack_41c = (undefined1 *)0x4a6298;
  FUN_00405f54(local_408,PTR_DAT_00401144,0x100);
  return;
}

