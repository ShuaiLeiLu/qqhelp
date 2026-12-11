// rea decompile_all
// name: FUN_0042368c
// address: 0x42368c
// body: available
// range: 0x42368c-0x423733 inclusive
// range: 0x42373b-0x423743 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4236d2 (push 0x423734 followed by fs-segment stack chaining); handler 0x423734 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0042368c(uint param_1,undefined4 *param_2)

{
  bool bVar1;
  uint3 uVar3;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_20;
  
  if (((DAT_0078abd4 == 0) || ((ushort)param_1 < 0x100)) || (0x7ff < (ushort)param_1)) {
    bVar1 = false;
    uVar3 = 0;
  }
  else {
    uVar3 = (uint3)(param_1 >> 8);
    bVar1 = true;
  }
  if (bVar1) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078abd8);
    uStackY_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_20;
    iVar2 = FUN_00406858(DAT_0078abd4);
    if ((int)((param_1 & 0xffff) - 0x100) < iVar2) {
      *param_2 = *(undefined4 *)(DAT_0078abd4 + -0x400 + (param_1 & 0xffff) * 4);
    }
    iVar2 = 0;
    *in_FS_OFFSET = uStackY_20;
    uStackY_20 = 0x423733;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0078abd8);
    return iVar2;
  }
  return (uint)uVar3 << 8;
}

