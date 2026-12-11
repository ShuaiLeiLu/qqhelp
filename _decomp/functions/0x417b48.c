// rea decompile_all
// name: FUN_00417b48
// address: 0x417b48
// body: available
// range: 0x417b48-0x417c72 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00417b48(void)

{
  ushort uVar1;
  uint local_1c [2];
  undefined1 local_14 [4];
  undefined1 local_10 [4];
  byte local_c;
  byte local_b;
  byte local_a;
  byte local_9;
  byte local_8;
  byte local_7;
  
  FUN_00417aa4(1,local_1c);
  DAT_0078ab20 = local_1c[0];
  DAT_0078ab24 = (byte)(local_1c[0] >> 8) & 0xf;
  DAT_0078ab26 = (char)((local_1c[0] & 0xf0) >> 4);
  DAT_0078ab25 = DAT_0078ab26;
  if (DAT_0078ab24 == 0xf) {
    DAT_0078ab24 = (char)((local_1c[0] & 0xff00000) >> 0x14) + 0xf;
    DAT_0078ab25 = DAT_0078ab26 + (char)((local_1c[0] & 0xf0000) >> 0xc);
  }
  FUN_00403188(local_10,&local_c,4);
  FUN_00403188(local_14,&local_8,4);
  if ((local_c & 1) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 1;
  }
  if ((local_c & 0x10) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 2;
  }
  if ((local_b & 1) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 4;
  }
  uVar1 = _DAT_0078ab30;
  if ((local_b & 8) != 0) {
    uVar1 = _DAT_0078ab30 | 8;
    if ((DAT_0078ab1c == '\x04') && ((DAT_0078ab20 & 0xfff3fff) < 0x633)) {
      uVar1 = _DAT_0078ab30 & 0xfff7;
    }
  }
  _DAT_0078ab30 = uVar1;
  if ((local_b & 0x80) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x10;
  }
  if ((local_9 & 1) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x40;
  }
  if ((local_a & 0x80) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x20;
  }
  if ((local_9 & 2) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x80;
  }
  if ((local_9 & 4) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x100;
  }
  if ((local_8 & 1) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x200;
  }
  if ((DAT_0078ab1c == '\x04') && ((local_8 & 8) != 0)) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x400;
  }
  if ((local_7 & 0x20) != 0) {
    _DAT_0078ab30 = _DAT_0078ab30 | 0x800;
  }
  return;
}

