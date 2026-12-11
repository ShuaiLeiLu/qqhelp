// rea decompile_all
// name: FUN_0059932c
// address: 0x59932c
// body: available
// range: 0x59932c-0x59944c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x599350 (push 0x59944d followed by fs-segment stack chaining); handler 0x59944d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0059932c(void)

{
  undefined1 *puVar1;
  DWORD DVar2;
  int iVar3;
  uint unaff_EBX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 local_c0;
  undefined4 local_bc;
  _TIME_ZONE_INFORMATION local_b8;
  undefined8 local_c;
  
  puStack_cc = (undefined1 *)((&local_b8)[1].StandardName + 2);
  local_c0 = 0;
  local_bc = 0;
  puStack_d0 = &LAB_0059944d;
  uStack_d4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d4;
  DVar2 = GetTimeZoneInformation(&local_b8);
  if (DVar2 == 0xffffffff) {
    FUN_004077e0(PTR_PTR_00787654,&local_bc);
    FUN_00594e4c(PTR_PTR_00595534,1,local_bc);
    FUN_00404c50();
  }
  else if (DVar2 == 0) {
    unaff_EBX = local_b8.Bias;
  }
  else if (DVar2 == 1) {
    unaff_EBX = local_b8.Bias;
    if (local_b8.StandardDate.wMonth != 0) {
      unaff_EBX = local_b8.Bias + local_b8.StandardBias;
    }
  }
  else if (DVar2 == 2) {
    unaff_EBX = local_b8.Bias;
    if (local_b8.DaylightDate.wMonth != 0) {
      unaff_EBX = local_b8.Bias + local_b8.DaylightBias;
    }
  }
  else {
    FUN_004077e0(PTR_PTR_00787654,&local_c0);
    FUN_00594e4c(PTR_PTR_00595534,1,local_c0);
    FUN_00404c50();
  }
  iVar3 = (unaff_EBX ^ (int)unaff_EBX >> 0x1f) - ((int)unaff_EBX >> 0x1f);
  FUN_0040fbf0(iVar3 / 0x3c,iVar3 % 0x3c,0,0);
  puVar1 = puStack_cc;
  local_c = (double)in_ST0;
  if (0 < (int)unaff_EBX) {
    local_c = (double)(_DAT_00599460 - (float)in_ST0);
  }
  *in_FS_OFFSET = uStack_d4;
  puStack_cc = &LAB_00599454;
  puStack_d0 = (undefined1 *)0x59944c;
  FUN_00405300(&local_c0,2,puVar1);
  return;
}

