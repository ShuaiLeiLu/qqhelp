// rea decompile_all
// name: FUN_004f48c0
// address: 0x4f48c0
// body: available
// range: 0x4f48c0-0x4f4a2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f48c0(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  undefined1 auStack_30 [4];
  int local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  float10 local_1c;
  undefined4 local_10;
  
  bVar6 = 0;
  iVar2 = *(int *)(param_1 + 0xac);
  if (*(char *)(iVar2 + 0x208) == '\0') {
    if (*(int *)(iVar2 + 0x214) == *(int *)(iVar2 + 0x210)) {
      FUN_004f3d24(param_1,auStack_30);
      *(undefined4 *)(param_1 + 0xf0) = local_28;
    }
    else {
      local_20 = FUN_004f4608(param_1);
      local_1c = (float10)local_20;
      local_10 = FUN_004f4a34(param_1);
      uVar1 = FUN_004034f4();
      *(undefined4 *)(param_1 + 0xf0) = uVar1;
    }
    *(undefined4 *)(param_1 + 0xf4) = 0;
    iVar2 = FUN_004f4a34(param_1);
    *(int *)(param_1 + 0xf8) = iVar2 + *(int *)(param_1 + 0xf0);
    *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(*(int *)(param_1 + 0xac) + 0x4c);
  }
  else {
    if (*(int *)(iVar2 + 0x214) == *(int *)(iVar2 + 0x210)) {
      FUN_004f3d24(param_1,auStack_30);
      *(undefined4 *)(param_1 + 0xf4) = local_24;
    }
    else if (*(int *)(iVar2 + 0x214) - *(int *)(iVar2 + 0x218) == *(int *)(iVar2 + 0x20c)) {
      FUN_004f3dd8(param_1,auStack_30);
      iVar2 = FUN_004f4a34(param_1);
      *(int *)(param_1 + 0xf4) = local_2c - iVar2;
    }
    else {
      local_20 = FUN_004f4608(param_1);
      local_1c = (float10)local_20;
      local_10 = FUN_004f4a34(param_1);
      uVar1 = FUN_004034f4();
      *(undefined4 *)(param_1 + 0xf4) = uVar1;
    }
    *(undefined4 *)(param_1 + 0xf0) = 0;
    *(undefined4 *)(param_1 + 0xf8) = *(undefined4 *)(*(int *)(param_1 + 0xac) + 0x48);
    iVar2 = FUN_004f4a34(param_1);
    *(int *)(param_1 + 0xfc) = iVar2 + *(int *)(param_1 + 0xf4);
  }
  puVar5 = param_2 + (uint)bVar6 * -2 + 1;
  puVar3 = (undefined4 *)(param_1 + 0xf4 + (uint)bVar6 * -8);
  *param_2 = *(undefined4 *)(param_1 + 0xf0);
  puVar4 = puVar3 + (uint)bVar6 * -2 + 1;
  *puVar5 = *puVar3;
  puVar5[(uint)bVar6 * -2 + 1] = *puVar4;
  (puVar5 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1] = puVar4[(uint)bVar6 * -2 + 1];
  return;
}

