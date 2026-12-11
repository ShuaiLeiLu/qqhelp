// rea decompile_all
// name: FUN_00481b1c
// address: 0x481b1c
// body: available
// range: 0x481b1c-0x481c0a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00481b1c(int param_1)

{
  undefined1 uVar1;
  DWORD DVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar1 = FUN_0047f108();
  *(undefined1 *)(param_1 + 0x14c) = uVar1;
  DVar2 = GetTickCount();
  uVar3 = DVar2 - *(int *)(param_1 + 0x144);
  uVar4 = uVar3 / 1000;
  *(uint *)(param_1 + 0x150) = uVar4;
  iVar5 = FUN_004034f4(0,uVar3 % 1000,1000,*(undefined4 *)(param_1 + 0x13c),0,
                       *(undefined4 *)(param_1 + 0x140),0,uVar4,0);
  *(uint *)(param_1 + 0x154) = iVar5 - uVar4;
  *(float *)(param_1 + 0x158) = (float)*(uint *)(param_1 + 0x140) / _DAT_00481c0c;
  if (*(uint *)(param_1 + 0x150) != 0) {
    *(float *)(param_1 + 0x158) = *(float *)(param_1 + 0x158) / (float)*(uint *)(param_1 + 0x150);
  }
  return;
}

