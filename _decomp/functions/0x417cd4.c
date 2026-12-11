// rea decompile_all
// name: FUN_00417cd4
// address: 0x417cd4
// body: available
// range: 0x417cd4-0x417d29 inclusive
// range: 0x417e50-0x4180ca inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00417cd4(void)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  byte local_14;
  undefined1 local_13 [15];
  
  FUN_00417aa4(2,&local_14);
  uVar3 = (uint)local_14;
  if (uVar3 != 0) {
    iVar4 = 1;
    do {
      iVar2 = 0xf;
      puVar1 = local_13;
      do {
        switch(*puVar1) {
        case 6:
          DAT_0078ab28 = 8;
          break;
        case 8:
          DAT_0078ab28 = 0x10;
          break;
        case 10:
          DAT_0078ab2a = 8;
          break;
        case 0xc:
          DAT_0078ab2a = 0x10;
          break;
        case 0x22:
          _DAT_0078ab2e = 0x200;
          break;
        case 0x23:
          _DAT_0078ab2e = 0x400;
          break;
        case 0x25:
          _DAT_0078ab2e = 0x800;
          break;
        case 0x29:
          _DAT_0078ab2e = 0x1000;
          break;
        case 0x2c:
          DAT_0078ab2a = 0x20;
          break;
        case 0x30:
          DAT_0078ab28 = 0x20;
          break;
        case 0x39:
          DAT_0078ab2c = 0x80;
          break;
        case 0x3b:
          DAT_0078ab2c = 0x80;
          break;
        case 0x3c:
          DAT_0078ab2c = 0x100;
          break;
        case 0x40:
          if (DAT_0078ab2c != 0) {
            _DAT_0078ab2e = 0;
          }
          break;
        case 0x41:
          DAT_0078ab2c = 0x80;
          break;
        case 0x42:
          DAT_0078ab2c = 0x100;
          break;
        case 0x43:
          DAT_0078ab2c = 0x200;
          break;
        case 0x44:
          DAT_0078ab2c = 0x400;
          break;
        case 0x45:
          DAT_0078ab2c = 0x800;
          break;
        case 0x60:
          DAT_0078ab2a = 0x10;
          break;
        case 0x66:
          DAT_0078ab2a = 8;
          break;
        case 0x67:
          DAT_0078ab2a = 0x10;
          break;
        case 0x68:
          DAT_0078ab2a = 0x20;
          break;
        case 0x70:
          if ((DAT_0078ab1c != '\x03') && (DAT_0078ab1c != '\t')) {
            DAT_0078ab28 = 0xc;
          }
          break;
        case 0x71:
          DAT_0078ab28 = 0x10;
          break;
        case 0x72:
          DAT_0078ab28 = 0x20;
          break;
        case 0x78:
          DAT_0078ab2c = 0x400;
          break;
        case 0x79:
          DAT_0078ab2c = 0x80;
          break;
        case 0x7a:
          DAT_0078ab2c = 0x100;
          break;
        case 0x7b:
          DAT_0078ab2c = 0x200;
          break;
        case 0x7c:
          DAT_0078ab2c = 0x400;
          break;
        case 0x7d:
          DAT_0078ab2c = 0x800;
          break;
        case 0x7f:
          DAT_0078ab2c = 0x200;
          break;
        case 0x80:
          if ((DAT_0078ab1c == '\x03') || (DAT_0078ab1c == '\t')) {
            DAT_0078ab28 = 8;
            DAT_0078ab2a = 8;
          }
          break;
        case 0x82:
          DAT_0078ab2c = 0x100;
          break;
        case 0x83:
          DAT_0078ab2c = 0x200;
          break;
        case 0x84:
          DAT_0078ab2c = 0x400;
          break;
        case 0x85:
          DAT_0078ab2c = 0x800;
          break;
        case 0x86:
          DAT_0078ab2c = 0x200;
          break;
        case 0x87:
          DAT_0078ab2c = 0x400;
        }
        puVar1 = puVar1 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      if (iVar4 < (int)(uint)local_14) {
        FUN_00417aa4(2,&local_14);
      }
      iVar4 = iVar4 + 1;
      uVar3 = uVar3 - 1;
    } while (uVar3 != 0);
  }
  return;
}

