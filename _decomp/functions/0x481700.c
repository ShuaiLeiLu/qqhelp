// rea decompile_all
// name: FUN_00481700
// address: 0x481700
// body: available
// range: 0x481700-0x481767 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00481700(int *param_1,undefined1 *param_2,undefined1 *param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  byte *pbVar7;
  byte local_104;
  char cStack_103;
  undefined1 auStack_102 [254];
  
  iVar3 = 0;
  if (param_3 != (undefined1 *)0x0) {
    iVar3 = *(int *)(param_3 + -4);
  }
  iVar2 = 0;
  if (param_2 != (undefined1 *)0x0) {
    iVar2 = *(int *)(param_2 + -4);
  }
  uVar1 = CONCAT31((int3)((uint)iVar3 >> 8),(char)iVar3 + (char)iVar2) + 1;
  local_104 = (byte)uVar1;
  cStack_103 = (char)iVar2;
  puVar6 = auStack_102;
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = *param_2;
    param_2 = param_2 + 1;
    puVar6 = puVar6 + 1;
  }
  for (; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = *param_3;
    param_3 = param_3 + 1;
    puVar6 = puVar6 + 1;
  }
  uVar4 = uVar1;
  pbVar5 = puVar6 + -1;
  pbVar7 = puVar6 + -1;
  do {
    *pbVar7 = *pbVar5 ^ local_104 ^ 0xeb;
    uVar4 = uVar4 - 1;
    pbVar5 = pbVar5 + -1;
    pbVar7 = pbVar7 + -1;
  } while (uVar4 != 0);
  (**(code **)(*param_1 + 0x10))(param_1,&local_104,(uVar1 & 0xff) + 1);
  return;
}

