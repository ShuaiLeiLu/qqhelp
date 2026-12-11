// rea decompile_all
// name: FUN_004a7e30
// address: 0x4a7e30
// body: available
// range: 0x4a7e30-0x4a7ee9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a7e30(int param_1,undefined1 *param_2,uint param_3,uint param_4,uint param_5)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  
  uVar3 = (*(uint **)(param_1 + 4))[1];
  if (uVar3 == (int)param_3 >> 0x1f) {
    if (**(uint **)(param_1 + 4) < param_3) {
LAB_004a7eda:
      FUN_004a6d6c(param_1,param_2);
      return;
    }
  }
  else if ((int)uVar3 < (int)param_3 >> 0x1f) goto LAB_004a7eda;
  FUN_00406a60(*(undefined4 *)(param_1 + 4),PTR_DAT_004a5cf0,0,param_2 + 4,param_3 + 1);
  uVar3 = *(uint *)(*(int *)(param_2 + 4) + 4 + param_3 * 8);
  iVar1 = *(int *)(param_2 + 4);
  *(uint *)(iVar1 + param_3 * 8) = *(uint *)(*(int *)(param_2 + 4) + param_3 * 8) & param_4;
  *(uint *)(iVar1 + 4 + param_3 * 8) = uVar3 & param_5;
  for (uVar3 = param_3;
      ((*(int *)(*(int *)(param_2 + 4) + 4 + uVar3 * 8) == 0 &&
       (*(int *)(*(int *)(param_2 + 4) + uVar3 * 8) == 0)) && (1 < (int)uVar3)); uVar3 = uVar3 - 1)
  {
  }
  if ((int)uVar3 < (int)param_3) {
    FUN_00406a34(param_2 + 4,PTR_DAT_004a5cf0,1,uVar3 + 1);
  }
  puVar2 = *(uint **)(param_2 + 4);
  *puVar2 = uVar3;
  puVar2[1] = (int)uVar3 >> 0x1f;
  *param_2 = 1;
  return;
}

