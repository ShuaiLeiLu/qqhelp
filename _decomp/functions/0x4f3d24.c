// rea decompile_all
// name: FUN_004f3d24
// address: 0x4f3d24
// body: available
// range: 0x4f3d24-0x4f3dd5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f3d24(int param_1,undefined4 *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 *puVar7;
  byte bVar8;
  
  bVar8 = 0;
  *(undefined4 *)(param_1 + 0xb0) = 0;
  *(undefined4 *)(param_1 + 0xb4) = 0;
  iVar3 = *(int *)(param_1 + 0xac);
  if (*(char *)(iVar3 + 0x208) == '\0') {
    *(undefined4 *)(param_1 + 0xbc) = *(undefined4 *)(iVar3 + 0x4c);
    uVar2 = FUN_004f4168(param_1);
    *(undefined4 *)(param_1 + 0xb8) = uVar2;
    iVar3 = FUN_0055aa54(param_1 + 0xb0,0);
    uVar1 = *(uint *)(*(int *)(param_1 + 0xac) + 0x48);
    iVar6 = (int)uVar1 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar1 & 1) != 0);
    }
    if (iVar6 < iVar3) {
      *(int *)(param_1 + 0xb8) = iVar6;
    }
  }
  else {
    *(undefined4 *)(param_1 + 0xb8) = *(undefined4 *)(iVar3 + 0x48);
    uVar2 = FUN_004f4168(param_1);
    *(undefined4 *)(param_1 + 0xbc) = uVar2;
    iVar3 = FUN_0055aa68(param_1 + 0xb0,0);
    uVar1 = *(uint *)(*(int *)(param_1 + 0xac) + 0x4c);
    iVar6 = (int)uVar1 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar1 & 1) != 0);
    }
    if (iVar6 < iVar3) {
      *(int *)(param_1 + 0xbc) = iVar6;
    }
  }
  puVar7 = param_2 + (uint)bVar8 * -2 + 1;
  puVar4 = (undefined4 *)(param_1 + 0xb4 + (uint)bVar8 * -8);
  *param_2 = *(undefined4 *)(param_1 + 0xb0);
  puVar5 = puVar4 + (uint)bVar8 * -2 + 1;
  *puVar7 = *puVar4;
  puVar7[(uint)bVar8 * -2 + 1] = *puVar5;
  (puVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] = puVar5[(uint)bVar8 * -2 + 1];
  return;
}

