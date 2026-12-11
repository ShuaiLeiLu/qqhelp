// rea decompile_all
// name: FUN_0062c310
// address: 0x62c310
// body: available
// range: 0x62c310-0x62c395 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0062c33c) */

void FUN_0062c310(int param_1,undefined4 *param_2)

{
  char *pcVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  int local_74;
  byte local_70 [2];
  byte local_6e [31];
  char acStack_4f [67];
  
  pbVar6 = local_70;
  for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined4 *)pbVar6 = *param_2;
    param_2 = param_2 + 1;
    pbVar6 = pbVar6 + 4;
  }
  *(undefined2 *)pbVar6 = *(undefined2 *)param_2;
  acStack_4f[1] = 0;
  iVar4 = 1;
  local_74 = ((int)(uint)local_70[0] >> 1) + 1;
  pbVar6 = local_6e;
  pbVar5 = (byte *)(param_1 + 2);
  do {
    bVar2 = *pbVar6;
    pcVar1 = acStack_4f + iVar4;
    acStack_4f[iVar4 + 1] = bVar2 >> 4;
    iVar3 = iVar4 + 1;
    acStack_4f[iVar4 + 2] = bVar2 & 0xf;
    iVar4 = iVar4 + 2;
    *pbVar5 = *pcVar1 << 4 | acStack_4f[iVar3] & 0xfU;
    pbVar5 = pbVar5 + 1;
    pbVar6 = pbVar6 + 1;
    local_74 = local_74 + -1;
  } while (local_74 != 0);
  if (iVar4 < 0x20) {
    *(undefined1 *)(param_1 + 2 + iVar4) = 0;
  }
  return;
}

