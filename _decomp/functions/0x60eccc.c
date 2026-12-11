// rea decompile_all
// name: FUN_0060eccc
// address: 0x60eccc
// body: available
// range: 0x60eccc-0x60ed5b inclusive
// range: 0x60ed5e-0x60edaa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60ecef (push 0x60edab followed by fs-segment stack chaining); handler 0x60edab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x60ed57 to 0x404c50 FUN_00404c50 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x60ed86 to 0x404c50 FUN_00404c50 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060eccc(int param_1)

{
  DWORD DVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  undefined4 local_10c;
  undefined4 local_108;
  CHAR local_104 [256];
  
  puStack_114 = local_104 + 0x100;
  local_10c = 0;
  local_108 = 0;
  puStack_118 = &LAB_0060edab;
  uStack_11c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_11c;
  if (param_1 != 0) {
    *in_FS_OFFSET = uStack_11c;
    puStack_114 = &LAB_0060edb2;
    puStack_118 = (undefined1 *)0x60edaa;
    FUN_00405300(&local_10c,2,local_104 + 0x100);
    return;
  }
  DVar1 = GetLastError();
  if (DVar1 != 0) {
    DVar1 = FormatMessageA(0x1000,(LPCVOID)0x0,DVar1,0x400,local_104,0x100,(va_list *)0x0);
    if (DVar1 != 0) {
      uVar2 = FUN_0060ecc8();
      FUN_0040554c(&local_108,local_104,0x100,uVar2);
      FUN_004124e0(PTR_DAT_00426024,1,local_108);
      FUN_00404c50();
      return;
    }
  }
  uVar2 = FUN_0060ecc8();
  FUN_004077e0(PTR_PTR_007866e0,&local_10c);
  FUN_004124e0(PTR_DAT_00426024,1,local_10c,uVar2);
  FUN_00404c50();
  return;
}

