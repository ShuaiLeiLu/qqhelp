// rea decompile_all
// name: FUN_00417ac0
// address: 0x417ac0
// body: available
// range: 0x417ac0-0x417b44 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00417ac0(void)

{
  byte bVar1;
  bool bVar2;
  byte local_28;
  undefined1 local_27 [4];
  undefined1 local_23 [4];
  undefined1 local_1f [7];
  undefined1 local_18 [4];
  undefined1 local_14 [4];
  undefined1 local_10 [4];
  undefined1 local_c [4];
  
  FUN_00417aa4(0,local_18);
  FUN_00403438(&local_28,0xc);
  FUN_00403188(local_14,local_27,4);
  FUN_00403188(local_c,local_23,4);
  FUN_00403188(local_10,local_1f,4);
  DAT_0078ab1c = 10;
  while( true ) {
    bVar1 = DAT_0078ab1c;
    bVar2 = local_28 == 0xffffffff;
    FUN_00403a3c(&local_28,&DAT_00775f28 + (uint)DAT_0078ab1c * 0xd);
    if ((bVar2) || (bVar1 == 0)) break;
    DAT_0078ab1c = DAT_0078ab1c - 1;
  }
  return;
}

