// rea decompile_all
// name: FUN_0054e3c8
// address: 0x54e3c8
// body: available
// range: 0x54e3c8-0x54e4db inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054e3c8(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  byte bVar6;
  int aiStack_1800 [1532];
  int local_10;
  
  bVar6 = 0;
  FUN_0054d5a0(param_1,aiStack_1800 + 0x5f7);
  piVar4 = (int *)(param_1 + 100 + (uint)bVar6 * -8);
  *(int *)(param_1 + 0x60) = aiStack_1800[0x5f7];
  piVar5 = piVar4 + (uint)bVar6 * -2 + 1;
  *piVar4 = aiStack_1800[(uint)bVar6 * -2 + 0x5f8];
  *piVar5 = aiStack_1800[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x5f9];
  piVar5[(uint)bVar6 * -2 + 1] =
       (aiStack_1800 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x5f9)[(uint)bVar6 * -2 + 1];
  uVar1 = FUN_0055aa54(param_1 + 0x60,0);
  iVar2 = (int)uVar1 >> 1;
  if (iVar2 < 0) {
    iVar2 = iVar2 + (uint)((uVar1 & 1) != 0);
  }
  *(int *)(param_1 + 0xa4) = iVar2 + *(int *)(param_1 + 0x60);
  uVar1 = FUN_0055aa68(param_1 + 0x60,0);
  iVar2 = (int)uVar1 >> 1;
  if (iVar2 < 0) {
    iVar2 = iVar2 + (uint)((uVar1 & 1) != 0);
  }
  *(int *)(param_1 + 0xac) = iVar2 + *(int *)(param_1 + 100);
  *(double *)(param_1 + 0x90) =
       (double)(*(int *)(param_1 + 0xa4) - *(int *)(param_1 + 0xa0)) /
       (double)*(int *)(param_1 + 0xf8);
  aiStack_1800[0x5fb] = *(int *)(param_1 + 0xac) - *(int *)(param_1 + 0xa8);
  *(double *)(param_1 + 0x98) = (double)aiStack_1800[0x5fb] / (double)*(int *)(param_1 + 0xf8);
  iVar2 = FUN_0055aa54(param_1 + 0x50,0);
  aiStack_1800[0x5fb] = FUN_0055aa54(param_1 + 0x60,0);
  aiStack_1800[0x5fb] = iVar2 - aiStack_1800[0x5fb];
  local_10 = *(int *)(param_1 + 0xf8) * 2;
  *(double *)(param_1 + 0xb0) = (double)aiStack_1800[0x5fb] / (double)local_10;
  iVar2 = FUN_0055aa68(param_1 + 0x50,0);
  iVar3 = FUN_0055aa68(param_1 + 0x60,0);
  *(double *)(param_1 + 0xb8) = (double)(iVar2 - iVar3) / (double)(*(int *)(param_1 + 0xf8) * 2);
  *(undefined1 *)(param_1 + 0xc1) = 0;
  return;
}

