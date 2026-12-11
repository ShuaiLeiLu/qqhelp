// rea decompile_all
// name: FUN_005f8b44
// address: 0x5f8b44
// body: available
// range: 0x5f8b44-0x5f8d31 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f8b44(int param_1,int param_2,short *param_3,int param_4,int *param_5)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int local_58 [16];
  int *local_18;
  undefined1 local_11;
  int local_10;
  int *local_c;
  int local_8;
  
  local_10 = *(int *)(param_1 + 0x144) + 0x80;
  piVar1 = local_58;
  local_c = *(int **)(param_2 + 0x50);
  iVar3 = 8;
  do {
    if (((iVar3 != 6) && (iVar3 != 4)) && (iVar3 != 2)) {
      if (((param_3[8] == 0) && (param_3[0x18] == 0)) &&
         ((param_3[0x28] == 0 && (param_3[0x38] == 0)))) {
        iVar4 = (int)*param_3 * *local_c * 4;
        *piVar1 = iVar4;
        piVar1[8] = iVar4;
      }
      else {
        local_8 = (int)*param_3 * *local_c * 0x8000;
        iVar4 = (int)param_3[0x38] * local_c[0x38] * -0x1712 +
                (int)param_3[0x28] * local_c[0x28] * 0x1b37 +
                (int)param_3[0x18] * local_c[0x18] * -0x28ba + (int)param_3[8] * local_c[8] * 0x73fc
        ;
        *piVar1 = local_8 + iVar4 + 0x1000 >> 0xd;
        piVar1[8] = (local_8 - iVar4) + 0x1000 >> 0xd;
      }
    }
    param_3 = param_3 + 1;
    local_c = local_c + 1;
    piVar1 = piVar1 + 1;
    iVar3 = iVar3 + -1;
  } while (0 < iVar3);
  piVar1 = local_58;
  local_18 = param_5;
  iVar3 = 0;
  do {
    puVar2 = (undefined1 *)(*local_18 + param_4);
    if (((piVar1[1] == 0) && (piVar1[3] == 0)) && ((piVar1[5] == 0 && (piVar1[7] == 0)))) {
      local_11 = *(undefined1 *)(local_10 + (*piVar1 + 0x10 >> 5 & 0x3ffU));
      *puVar2 = local_11;
      puVar2[1] = local_11;
    }
    else {
      local_8 = *piVar1 * 0x8000;
      iVar4 = piVar1[7] * -0x1712 + piVar1[5] * 0x1b37 + piVar1[3] * -0x28ba + piVar1[1] * 0x73fc;
      *puVar2 = *(undefined1 *)(local_10 + (local_8 + iVar4 + 0x80000 >> 0x14 & 0x3ffU));
      puVar2[1] = *(undefined1 *)(local_10 + ((local_8 - iVar4) + 0x80000 >> 0x14 & 0x3ffU));
    }
    piVar1 = piVar1 + 8;
    iVar3 = iVar3 + 1;
    local_18 = local_18 + 1;
  } while (iVar3 < 2);
  return;
}

