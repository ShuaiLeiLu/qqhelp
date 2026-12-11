// rea decompile_all
// name: FUN_00442920
// address: 0x442920
// body: available
// range: 0x442920-0x4429b8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00442920(undefined4 param_1,uint param_2,undefined1 *param_3)

{
  uint uVar1;
  int iVar2;
  
  *param_3 = 0x12;
  uVar1 = param_2 & 0xff;
  if (uVar1 < 0x14) {
    if (uVar1 - 2 < 6) {
      *(undefined4 *)(param_3 + 4) = 1;
      iVar2 = 2;
      goto LAB_004429af;
    }
    if (uVar1 - 8 < 6) {
      *(undefined4 *)(param_3 + 4) = 2;
      iVar2 = 8;
      goto LAB_004429af;
    }
    if (uVar1 - 0xe < 6) {
      *(undefined4 *)(param_3 + 4) = 3;
      iVar2 = 0xe;
      goto LAB_004429af;
    }
  }
  else {
    if (uVar1 - 0x14 < 6) {
      *(undefined4 *)(param_3 + 4) = 4;
      iVar2 = 0x14;
      goto LAB_004429af;
    }
    if (uVar1 - 0x1a < 6) {
      *(undefined4 *)(param_3 + 4) = 5;
      iVar2 = 0x1a;
      goto LAB_004429af;
    }
    if (uVar1 - 0x20 < 6) {
      *(undefined4 *)(param_3 + 4) = 6;
      iVar2 = 0x20;
      goto LAB_004429af;
    }
  }
  *(undefined4 *)(param_3 + 4) = 0;
  iVar2 = 0;
LAB_004429af:
  *(uint *)(param_3 + 8) = ((param_2 & 0x7f) - iVar2) + 1;
  return;
}

