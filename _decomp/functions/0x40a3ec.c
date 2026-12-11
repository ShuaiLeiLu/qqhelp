// rea decompile_all
// name: FUN_0040a3ec
// address: 0x40a3ec
// body: available
// range: 0x40a3ec-0x40a5b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined1 FUN_0040a3ec(int *param_1,int *param_2,char param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  undefined1 local_14;
  int *local_10;
  int *local_c;
  
  local_14 = 0;
  local_10 = (int *)*param_1;
  if (local_10 != (int *)0x0) {
    while (local_10[4] <= param_2[4]) {
      if (((local_10[2] == param_2[2]) && (local_10[3] == param_2[3])) &&
         ((local_10[4] == param_2[4] ||
          (((param_3 == '\0' && (local_10[4] < param_2[4])) &&
           ((local_10[1] == 0 || (param_2[4] < *(int *)(local_10[1] + 0x10))))))))) {
        if (local_10[5] + param_2[5] < 0) {
          return 0;
        }
        local_10[5] = local_10[5] + param_2[5];
        if (local_10[5] == 0) {
          if (local_10[1] != 0) {
            *(int *)local_10[1] = *local_10;
          }
          if (*local_10 == 0) {
            *param_1 = local_10[1];
          }
          else {
            *(int *)(*local_10 + 4) = local_10[1];
          }
          local_10[1] = DAT_0078a884[1];
          DAT_0078a884[1] = (int)local_10;
        }
        return 1;
      }
      piVar3 = (int *)local_10[1];
      if ((piVar3 == (int *)0x0) || (local_10 = piVar3, piVar3 == (int *)0x0)) goto LAB_0040a4f6;
    }
    local_10 = (int *)*local_10;
  }
LAB_0040a4f6:
  if (0 < param_2[5]) {
    local_c = (int *)DAT_0078a884[1];
    if (local_c == (int *)0x0) {
      if (0xaa7 < *DAT_0078a884) {
        return 0;
      }
      local_c = DAT_0078a884 + *DAT_0078a884 * 6 + 5;
      *DAT_0078a884 = *DAT_0078a884 + 1;
    }
    else {
      DAT_0078a884[1] = local_c[1];
    }
    piVar3 = local_c;
    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
      *piVar3 = *param_2;
      param_2 = param_2 + 1;
      piVar3 = piVar3 + 1;
    }
    *local_c = (int)local_10;
    if (local_10 == (int *)0x0) {
      puVar1 = (undefined4 *)*param_1;
      local_c[1] = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        *puVar1 = local_c;
      }
      *param_1 = (int)local_c;
    }
    else {
      puVar1 = (undefined4 *)local_10[1];
      local_c[1] = (int)puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        *puVar1 = local_c;
      }
      local_10[1] = (int)local_c;
    }
    local_14 = 1;
  }
  return local_14;
}

