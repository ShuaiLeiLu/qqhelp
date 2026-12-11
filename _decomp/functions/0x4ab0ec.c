// rea decompile_all
// name: FUN_004ab0ec
// address: 0x4ab0ec
// body: available
// range: 0x4ab0ec-0x4ab17a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004ab11c) */
/* WARNING: Removing unreachable block (ram,0x004ab10b) */
/* WARNING: Removing unreachable block (ram,0x004ab138) */

void FUN_004ab0ec(int param_1,byte param_2)

{
  LANGID LVar1;
  int iVar2;
  uint *puVar3;
  byte bVar4;
  uint uVar5;
  
  *(byte *)(param_1 + 0xc) = param_2;
  if (param_2 == 0) {
    param_2 = 1;
    LVar1 = GetSystemDefaultLangID();
    uVar5 = LVar1 & 0x800003ff;
    iVar2 = (int)(uint)LVar1 >> 10;
    if (uVar5 == 0x16) {
      if (iVar2 == 1) {
        param_2 = 7;
      }
      else {
        param_2 = 6;
      }
    }
    else if (uVar5 == 4) {
      if (iVar2 == 2) {
        param_2 = 0x16;
      }
      else {
        param_2 = 0x15;
      }
    }
    else {
      bVar4 = 1;
      puVar3 = &DAT_00777a6c;
      do {
        if (uVar5 == *puVar3) {
          param_2 = bVar4;
          break;
        }
        bVar4 = bVar4 + 1;
        puVar3 = puVar3 + 1;
      } while (bVar4 != 0x1a);
    }
  }
  DAT_00777a64 = (param_2 - 1) * 0x32 + -0x5fd8;
  return;
}

