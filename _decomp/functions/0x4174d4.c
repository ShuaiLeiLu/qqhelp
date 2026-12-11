// rea decompile_all
// name: FUN_004174d4
// address: 0x4174d4
// body: available
// range: 0x4174d4-0x4174d4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte * FUN_004174d4(byte *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  bool bVar5;
  
  if (param_1 == (byte *)0x0) {
    return (byte *)0x0;
  }
  if (param_2 == 0) {
    return (byte *)0x0;
  }
  iVar1 = *(int *)(param_1 + -4);
  iVar2 = (*(int *)(param_2 + -4) + param_2) - iVar1;
  pbVar3 = (byte *)(param_3 + -1 + param_2);
  if (iVar2 < (int)pbVar3) {
    return (byte *)0x0;
  }
  if (1 < iVar1) {
    do {
      if ((&DAT_0078aa10)[*pbVar3] == (&DAT_0078aa10)[*param_1]) {
        uVar4 = iVar1 - 2U;
        while (((&DAT_0078aa10)[param_1[uVar4]] == (&DAT_0078aa10)[pbVar3[uVar4]] &&
               ((&DAT_0078aa10)[param_1[uVar4 + 1]] == (&DAT_0078aa10)[pbVar3[uVar4 + 1]]))) {
          bVar5 = uVar4 < 2;
          uVar4 = uVar4 - 2;
          if (bVar5) goto LAB_004175f7;
        }
      }
      if ((&DAT_0078aa10)[*param_1] == (&DAT_0078aa10)[pbVar3[1]]) {
        uVar4 = iVar1 - 2U;
        while (((&DAT_0078aa10)[param_1[uVar4]] == (&DAT_0078aa10)[pbVar3[uVar4 + 1]] &&
               ((&DAT_0078aa10)[param_1[uVar4 + 1]] == (&DAT_0078aa10)[pbVar3[uVar4 + 2]]))) {
          bVar5 = uVar4 < 2;
          uVar4 = uVar4 - 2;
          if (bVar5) goto LAB_004175f0;
        }
      }
      pbVar3 = pbVar3 + 2;
      if (iVar2 < (int)pbVar3) {
        return (byte *)0x0;
      }
    } while( true );
  }
  if (iVar1 < 1) {
    return (byte *)0x0;
  }
  while ((&DAT_0078aa10)[*pbVar3] != (&DAT_0078aa10)[*param_1]) {
    if ((&DAT_0078aa10)[pbVar3[1]] == (&DAT_0078aa10)[*param_1]) goto LAB_004175f0;
    pbVar3 = pbVar3 + 2;
    if (iVar2 < (int)pbVar3) {
      return (byte *)0x0;
    }
  }
LAB_004175f7:
  return pbVar3 + (1 - param_2);
LAB_004175f0:
  if (iVar2 <= (int)pbVar3) {
    return (byte *)0x0;
  }
  pbVar3 = pbVar3 + 1;
  goto LAB_004175f7;
}

