// rea decompile_all
// name: FUN_0073a5d4
// address: 0x73a5d4
// body: available
// range: 0x73a5d4-0x73a5e3 inclusive
// range: 0x73a700-0x73a8af inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0073a5d4(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return 100;
  case 1:
    return 400;
  case 2:
    return 900;
  case 3:
    return 0x640;
  case 4:
    return 0x9c4;
  case 5:
    return 0xe10;
  case 6:
    return 0x1324;
  case 7:
    return 0x1900;
  case 8:
    return 0x1fa4;
  case 9:
    return 10000;
  case 10:
    return 0x2f44;
  case 0xb:
    return 0x3840;
  case 0xc:
    return 0x4204;
  case 0xd:
    return 0x4c90;
  case 0xe:
    return 0x57e4;
  case 0xf:
    return 0x6400;
  case 0x10:
    return 0x70e4;
  case 0x11:
    return 0x7e90;
  case 0x12:
    return 0x8d04;
  case 0x13:
    return 40000;
  case 0x14:
    return 0xac44;
  case 0x15:
    return 0xbd10;
  case 0x16:
    return 0xcea4;
  case 0x17:
    return 0xe100;
  case 0x18:
    return 0xf424;
  case 0x19:
    return 0x10810;
  case 0x1a:
    return 0x11cc4;
  case 0x1b:
    return 0x13240;
  case 0x1c:
    return 0x14884;
  case 0x1d:
    return 90000;
  case 0x1e:
    return 0x17764;
  case 0x1f:
    return 0x19000;
  case 0x20:
    return 0x1a964;
  case 0x21:
    return 0x1c390;
  case 0x22:
    return 0x1de84;
  case 0x23:
    return 0x1fa40;
  case 0x24:
    return 0x216c4;
  case 0x25:
    return 0x23410;
  case 0x26:
    return 0x25224;
  case 0x27:
    return 160000;
  case 0x28:
    return 0x290a4;
  case 0x29:
    return 0x2b110;
  case 0x2a:
    return 0x2d244;
  case 0x2b:
    return 0x2f440;
  case 0x2c:
    return 0x31704;
  case 0x2d:
    return 0x33a90;
  case 0x2e:
    return 0x35ee4;
  case 0x2f:
    return 0x38400;
  case 0x30:
    return 0x3a9e4;
  case 0x31:
    return 250000;
  case 0x32:
    return 0x3f804;
  case 0x33:
    return 0x42040;
  case 0x34:
    return 0x44944;
  case 0x35:
    return 0x47310;
  case 0x36:
    return 0x49da4;
  case 0x37:
    return 0x4c900;
  case 0x38:
    return 0x4f524;
  case 0x39:
    return 0x52210;
  case 0x3a:
    return 0x54fc4;
  case 0x3b:
    return 360000;
  case 0x3c:
    return 0x5ad84;
  case 0x3d:
    return 0x5dd90;
  case 0x3e:
    return 0x60e64;
  case 0x3f:
    return 0x64000;
  case 0x40:
    return 0x67264;
  case 0x41:
    return 0x6a590;
  case 0x42:
    return 0x6d984;
  case 0x43:
    return 0x70e40;
  case 0x44:
    return 0x743c4;
  case 0x45:
    return 490000;
  case 0x46:
    return 0x7b124;
  default:
    return 999999;
  }
}

