// rea decompile_all
// name: FUN_00437220
// address: 0x437220
// body: available
// range: 0x437220-0x4372bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43723d (push 0x4372bc followed by fs-segment stack chaining); handler 0x4372bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00437220(void)

{
  undefined1 *puVar1;
  DWORD DVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_118;
  undefined1 *puStack_114;
  undefined1 *puStack_110;
  undefined4 local_108;
  CHAR local_104 [256];
  
  puStack_110 = local_104 + 0x100;
  local_108 = 0;
  puStack_114 = &LAB_004372bc;
  uStack_118 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_118;
  DVar2 = GetLastError();
  if (DVar2 != 0) {
    DVar2 = FormatMessageA(0x1000,(LPCVOID)0x0,DVar2,0x400,local_104,0x100,(va_list *)0x0);
    if (DVar2 != 0) {
      FUN_0040554c(&local_108,local_104,0x100);
      FUN_004124e0(PTR_DAT_00426024,1,local_108);
      FUN_00404c50();
      goto LAB_004372a3;
    }
  }
  FUN_004371cc();
LAB_004372a3:
  puVar1 = puStack_110;
  *in_FS_OFFSET = uStack_118;
  puStack_110 = &LAB_004372c3;
  puStack_114 = (undefined1 *)0x4372bb;
  FUN_004052dc(&local_108,uStack_118,puVar1);
  return;
}

