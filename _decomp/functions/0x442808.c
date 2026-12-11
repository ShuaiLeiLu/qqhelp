// rea decompile_all
// name: FUN_00442808
// address: 0x442808
// body: available
// range: 0x442808-0x442824 inclusive
// range: 0x44287d-0x44291c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00442808(undefined4 param_1,uint param_2,undefined1 *param_3)

{
  int iVar1;
  
  *param_3 = 0xf;
  switch(param_2 & 0xff) {
  default:
    *(undefined4 *)(param_3 + 4) = 0;
    iVar1 = 0;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
    *(undefined4 *)(param_3 + 4) = 1;
    iVar1 = 2;
    break;
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
    *(undefined4 *)(param_3 + 4) = 2;
    iVar1 = 7;
    break;
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    *(undefined4 *)(param_3 + 4) = 3;
    iVar1 = 0xc;
    break;
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
    *(undefined4 *)(param_3 + 4) = 4;
    iVar1 = 0x11;
    break;
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
    *(undefined4 *)(param_3 + 4) = 5;
    iVar1 = 0x16;
    break;
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
    *(undefined4 *)(param_3 + 4) = 6;
    iVar1 = 0x1b;
    break;
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
    *(undefined4 *)(param_3 + 4) = 7;
    iVar1 = 0x20;
    break;
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
    *(undefined4 *)(param_3 + 4) = 8;
    iVar1 = 0x25;
    break;
  case 0x2a:
    *(undefined4 *)(param_3 + 4) = 9;
    iVar1 = 0x2a;
    break;
  case 0x2b:
    *(undefined4 *)(param_3 + 4) = 10;
    iVar1 = 0x2b;
  }
  *(uint *)(param_3 + 8) = ((param_2 & 0x7f) - iVar1) + 1;
  return;
}

